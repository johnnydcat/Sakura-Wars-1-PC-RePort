/* 10 functions from 0x00485A70 to 0x004862C0: one of the game's original objects (its .data from 0x545CE8: two
   tables of state handlers, then the strings of StartEleboxDamageEffect). Two kinds of map object: one that reacts to a unit
   standing on its cell (JokiStandWatchCell), and the "Elebox", whose damage effect (StartEleboxDamageEffect) plays on the acting
   unit and on its targets. */
#include "common.h"
#include <windows.h>
#include "slg.h"
int SlgSetAnimePos(...); int SlgMoveAnime(...); int SlgSetAnimeBank(...);
int SlgRestartActorAnime(...); int SlgSetActorState(...);
extern unsigned short g_aiTarget;


void JokiStandWatchCell(SlgActor* self, int pos);
void DengekiBakoDraw(SlgActor* self, int pos);
void DengekiBakoAttackStart(int a0, int a1);
void DengekiBakoAttack(SlgActor* self, int pos);
void DengekiBakoAttackEnd(int a0, int a1);
void EleboxDamageEffectTask(SlgTask*);
void ActMapObjDead(int p,int q);

/* The object's data, in the order the game has it (.data from 0x545CE8, .bss from 0xAF9164). The tables are the
   state handlers of the two kinds of map object, indexed by the actor's field_01 (its state: 15 is
   ActMapObjDead's; JokiStandRunAction and DengekiBakoRunAction call them). */
typedef void (*Handler_00545CE8)(int, int);
Handler_00545CE8 D_00545CE8[16] = {
    (Handler_00545CE8)JokiStandWatchCell, (Handler_00545CE8)JokiStandWatchCell, (Handler_00545CE8)JokiStandWatchCell,
    (Handler_00545CE8)JokiStandWatchCell, (Handler_00545CE8)JokiStandWatchCell, (Handler_00545CE8)JokiStandWatchCell,
    (Handler_00545CE8)JokiStandWatchCell, (Handler_00545CE8)JokiStandWatchCell, (Handler_00545CE8)JokiStandWatchCell,
    (Handler_00545CE8)JokiStandWatchCell, (Handler_00545CE8)JokiStandWatchCell, (Handler_00545CE8)JokiStandWatchCell,
    (Handler_00545CE8)JokiStandWatchCell, (Handler_00545CE8)JokiStandWatchCell, (Handler_00545CE8)JokiStandWatchCell,
    ActMapObjDead,
};
typedef void (*Handler_00545D28)(unsigned char*, unsigned int);
Handler_00545D28 D_00545D28[16] = {
    (Handler_00545D28)DengekiBakoDraw, (Handler_00545D28)DengekiBakoDraw, (Handler_00545D28)DengekiBakoDraw,
    (Handler_00545D28)DengekiBakoDraw, (Handler_00545D28)DengekiBakoDraw, (Handler_00545D28)DengekiBakoAttackStart,
    (Handler_00545D28)DengekiBakoAttack, (Handler_00545D28)DengekiBakoAttackEnd, (Handler_00545D28)DengekiBakoDraw,
    (Handler_00545D28)DengekiBakoDraw, (Handler_00545D28)DengekiBakoDraw, (Handler_00545D28)DengekiBakoDraw,
    (Handler_00545D28)DengekiBakoDraw, (Handler_00545D28)DengekiBakoDraw, (Handler_00545D28)DengekiBakoDraw,
    (Handler_00545D28)ActMapObjDead,
};
signed char D_00AF9164[12] = {0};   /* the first kind's step, by the actor's kind (its map placement) */
char D_00AF9170[12] = {0};          /* (SlgNewAnime's third parameter, which it ignores) */
unsigned char D_00AF917C = 0;       /* 1: the Elebox's effect has finished (its tasks end) */
int D_00AF9180[10] = {0}; /* (nothing refers to it by its address) */
int D_00AF91A8[4] = {0};

/* The first other actor in play (field_28 not 255) standing on the cell of `cell`; 0 if none. */
char SlgFindActorOnSameCell(SlgActor* self, short* cell) {
    int SlgSnapToCell(...), SlgPixelToCell(...);
    short n = (short)*(unsigned*)&g_slgState.actorCount;
    for (short i = 0; i < n; ++i) {
        SlgActor* other = &g_slgState.actors[i];
        if (self == other) continue;
        if (other->step == 0xff) continue;
        short t[2];
        SlgSnapToCell(t, (short)(other->x >> 16), (short)(other->y >> 16));
        SlgPixelToCell(t, t[0], t[1]);
        if (cell[0] == t[0] && cell[1] == t[1]) return i;
    }
    return 0;
}

/* The first kind's handler: when a unit steps on its cell it plays animation 1 and marks the unit (its byte at +0x53
   becomes this actor's index; a unit in state 4 gets flag 0x800); when the cell is left, animation 2, then back to
   0. */
void JokiStandWatchCell(SlgActor* self, int pos) {
    int SlgSnapToCell(...), SlgPixelToCell(...), IsAnimeFinished(...), SlgSetAnimeHandleDepth(...);
    short cell[2];
    SlgSetAnimePos(self->anime, pos);
    SlgMoveAnime(self->anime->handle, pos);
    SlgSnapToCell(cell, (int)(short)(self->x >> 16), (int)(short)(self->y >> 16));
    SlgPixelToCell(cell, (int)cell[0], (int)cell[1]);
    switch (D_00AF9164[(unsigned char)self->kind]) {
    case 0: {
        char n = SlgFindActorOnSameCell(self, cell);
        if (n) {
            g_slgState.actors[n].unit.attackKind = self->index;
            D_00AF9164[(unsigned char)self->kind] = 1;
            SlgSetAnimeBank(self->anime, 1);
            self->anime->flags = 1;
            SlgRestartActorAnime(self, 4);
            return;
        }
        break;
    }
    case 1: {
        char n = SlgFindActorOnSameCell(self, cell);
        if (n) {
            SlgActor* other = &g_slgState.actors[n];
            if (other->state == 4) other->flags |= 0x800;
        }
        if (IsAnimeFinished(self->anime->handle)) {
            D_00AF9164[(unsigned char)self->kind] = 2;
            return;
        }
        break;
    }
    case 2:
        SlgSetAnimeHandleDepth(self->anime->handle, 258);
        if (!SlgFindActorOnSameCell(self, cell)) {
            D_00AF9164[(unsigned char)self->kind] = 3;
            SlgSetAnimeBank(self->anime, 2);
            self->anime->flags = 1;
            SlgRestartActorAnime(self, 4);
            return;
        }
        break;
    case 3:
        if (IsAnimeFinished(self->anime->handle)) {
            D_00AF9164[(unsigned char)self->kind] = 0;
            SlgSetAnimeBank(self->anime, 0);
            self->anime->flags = 0;
            SlgRestartActorAnime(self, 4);
        }
    }
}

/* The first kind's step: on flag 0x400 (re)make its animation object at animation 0; then its state's handler. */
void JokiStandRunAction(SlgActor* self, int pos) {
    int SlgLoadActorAnime(...);
    int SlgNewAnime(...);
    int SlgInitActorAnime(...);
    char unused[12];
    if ((self->flags & 0x400) != 0) {
        self->flags = self->flags ^ 0x400;
        SlgLoadActorAnime(self, 0);
        self->facing = 0;
        self->anime = (SlgAnime*)SlgNewAnime(0, 0, unused);
        SlgInitActorAnime(self);
        self->anime->userState = 0;
        self->anime->flags = 0;
        SlgSetAnimeBank(self->anime, 0);
        SlgRestartActorAnime(self, 4);
        D_00AF9164[(unsigned char)self->kind] = 0;
    }
    D_00545CE8[(unsigned char)self->state]((int)self, pos);
}

/* A state that only moves the actor's animation to pos. */
void DengekiBakoDraw(SlgActor* self, int pos) {
    SlgSetAnimePos(self->anime, pos);
    SlgMoveAnime(self->anime->handle, pos);
}

void DengekiBakoAttackStart(int a0, int a1) {
    int SlgAttackStartInPlace(...);
    SlgAttackStartInPlace(a0, a1, (int)&D_00AF91A8);
}

/* The Elebox's state 6: start its damage effect (an animation object over the acting unit, and StartEleboxDamageEffect's
   tasks), then wait for it to finish and go to state 7. */
void DengekiBakoAttack(SlgActor* self, int pos) {
    int SlgNewAnime(...), IsAnimeFinished(...), SlgFreeAnime(...), SlgStartActorEffect(...), StartEleboxDamageEffect(...);
    switch (self->anime->userState) {
    case 0: {
        SlgAnime* effect = (SlgAnime*)SlgNewAnime(2, 0, &D_00AF9170);
        self->effect = effect;
        int at[2];
        at[0] = g_slgState.actors[g_aiTarget].x;
        at[1] = g_slgState.actors[g_aiTarget].y;
        effect->x = at[0] - (g_slgState.scrollX + 320) * 65536;
        self->effect->y = at[1] - (g_slgState.scrollY + 216) * 65536 - self->height;
        self->effect->flags = 1;
        SlgSetAnimeBank(self->effect, 2);
        SlgStartActorEffect(self, 4);
        ++self->anime->userState;
        StartEleboxDamageEffect();
        D_00AF917C = 0;
        break;
    }
    case 1:
        if (IsAnimeFinished(self->effect->handle)) {
            D_00AF917C = 1;
            SlgSetActorState(self, 7);
            SlgFreeAnime(self->effect);
            self->effect = 0;
            return;
        }
        break;
    }
    SlgSetAnimePos(self->effect, &self->effect->x);
    SlgSetAnimePos(self->anime, pos);
    SlgMoveAnime(self->effect->handle, &self->effect->x);
    SlgMoveAnime(self->anime->handle, pos);
}

/* The data of a damage effect's task (EleboxDamageEffectTask): its position (where it is drawn). */
struct DamageEffect {
    short field_00;                 /* +0x00 zeroed (unclear) */
    char pad_02[6];
    int x;                          /* +0x08 16.16, on the screen */
    int y;                          /* +0x0C */
    char pad_10[0x20 - 0x10];
    char target;                    /* +0x20 the target's actor index */
    char pad_21[3];
};
LAYOUT_CHECK(DamageEffect_00485EF0, sizeof(DamageEffect) == 0x24 && OFFSET_IS(DamageEffect, target, 0x20));

/* Start the Elebox's damage effect: a task "Elebox::DamageEffect" over the acting unit (g_aiTarget) and one
   "Elebox::DamageEffect:%d" over each of its g_slgDamageCount targets (g_slgDamageMembers[]). 0 if a task or its data can't be
   had. */
int StartEleboxDamageEffect(void) {
    int SlgAlloc(...), SlgStartTask(...), SlgIsTaskAlive(...), SlgFree(...), SlgNewAnime(...),
        SlgSetAnimeBank(...), SlgLoadUnitImages(...), DebugTrace4(...), SlgPlayAnime(...), GeneralManeger(...);
    extern signed char g_slgDamageCount, g_slgDamageMembers[];
    char name[256];
    DamageEffect* data = (DamageEffect*)SlgAlloc(0x24);
    if (!data) return 0;
    SlgTask* task = (SlgTask*)SlgStartTask(GeneralManeger, EleboxDamageEffectTask, "Elebox::DamageEffect");
    if (!SlgIsTaskAlive(task)) {
        SlgFree(data);
        return 0;
    }
    task->data[1] = data;
    data->field_00 = 0;
    SlgAnime* anime = (SlgAnime*)SlgNewAnime(1, 0, &D_00AF9170);
    task->data[0] = anime;
    SlgSetAnimeBank(anime, 1);
    SlgActor* actor = &g_slgState.actors[g_aiTarget];
    ((DamageEffect*)task->data[1])->x = actor->x - ((g_slgState.scrollX + 320) * 65536);
    ((DamageEffect*)task->data[1])->y = actor->y - ((g_slgState.scrollY + 216) * 65536) - actor->height;
    ((SlgAnime*)task->data[0])->depth = actor->anime->depth - 1;
    int res = SlgLoadUnitImages(0x2d, 4);
    DebugTrace4("unitanm%d bank%d pos%d %d\n", res, ((SlgAnime*)task->data[0])->bank,
                (int)(short)(((DamageEffect*)task->data[1])->x >> 16),
                (int)(short)(((DamageEffect*)task->data[1])->y >> 16));
    SlgPlayAnime(res, ((SlgAnime*)task->data[0])->bank, task->data[0], 4);
    short i;
    for (i = 0; i < g_slgDamageCount; i++) {
        DamageEffect* data2 = (DamageEffect*)SlgAlloc(0x24);
        if (!data2) return 0;
        wsprintfA(name, "Elebox::DamageEffect:%d", (int)i);
        SlgTask* task2 = (SlgTask*)SlgStartTask(GeneralManeger, EleboxDamageEffectTask, name);
        if (!SlgIsTaskAlive(task2)) {
            SlgFree(data2);
            return 0;
        }
        task2->data[1] = data2;
        data2->field_00 = 0;
        SlgAnime* anime2 = (SlgAnime*)SlgNewAnime(0, 0, &D_00AF9170);
        task2->data[0] = anime2;
        SlgSetAnimeBank(anime2, 0);
        char target = g_slgDamageMembers[i];
        SlgActor* t = &g_slgState.actors[target];
        ((DamageEffect*)task2->data[1])->target = target;
        ((DamageEffect*)task2->data[1])->x = t->x - ((g_slgState.scrollX + 320) * 65536);
        ((DamageEffect*)task2->data[1])->y = t->y - ((g_slgState.scrollY + 216) * 65536) - t->height;
        ((SlgAnime*)task2->data[0])->depth = t->anime->depth - 1;
        int res2 = SlgLoadUnitImages(0x2d, 4);
        SlgPlayAnime(res2, ((SlgAnime*)task2->data[0])->bank, task2->data[0], 4);
    }
    return 1;
}

/* A damage effect's task: draws its animation where its data says, until D_00AF917C says the effect is over. */
void EleboxDamageEffectTask(SlgTask* task) {
    int SlgFreeAnime(...), SlgReleaseImages(...), SlgEndTask(...), SlgSetAnimePos(...), SlgMoveAnime(...);
    if ((unsigned char)D_00AF917C == 1) {
        SlgAnime* anime = (SlgAnime*)task->data[0];
        int copy = anime->resource;
        SlgFreeAnime(anime);
        task->data[0] = 0;
        SlgReleaseImages(&copy);
        SlgEndTask(task);
        return;
    }
    SlgSetAnimePos(task->data[0], &((DamageEffect*)task->data[1])->x);
    SlgMoveAnime(((SlgAnime*)task->data[0])->handle, &((DamageEffect*)task->data[1])->x);
}

void DengekiBakoAttackEnd(int a0, int a1) {
    int SlgAttackEndInPlace(...);
    SlgAttackEndInPlace(a0, a1, (int)&D_00AF91A8);
}

/* The Elebox's step: on flag 0x400 (re)make its animation object, at the animation its map placement's byte +0x0A
   says (0 or 1), and clear g_dengekiBakoAiActive; then its state's handler. */
void DengekiBakoRunAction(SlgActor* self, int pos) {
    int SlgLoadActorAnime(...), SlgNewAnime(...), SlgInitActorAnime(...), SlgPlayAnime(...);
    extern char g_dengekiBakoAiActive;
    char unused[12];
    if (self->flags & 0x400) {
        self->flags ^= 0x400;
        int kind;
        switch ((unsigned)*(volatile unsigned char*)&g_slgState.mapData->units[(unsigned char)self->kind].group) {
        case 1: kind = 1; break;
        case 0: kind = 0; break;
        default: goto D;
        }
        /* (steering: the game's code reads an uninitialised kind for other values; this keeps that read) */
        if (0) { D: kind = *(volatile int*)&self; }
        SlgLoadActorAnime(self, kind);
        SlgLoadActorAnime(self, 4);
        SlgLoadActorAnime(self, 21);
        self->facing = 0;
        self->anime = (SlgAnime*)SlgNewAnime(0, 0, unused);
        SlgInitActorAnime(self);
        SlgAnime* anime = self->anime;
        SlgPlayAnime(self->animes[kind], anime->bank, anime, 4);
        g_dengekiBakoAiActive = 0;
    }
    D_00545D28[(unsigned char)self->state]((unsigned char*)self, pos);
}
