/* 17 functions from 0x004CD6F0 to 0x004CE190: the AI of Kamui (20 KAMUI: g_unitAiProcs's KamuiAiRun) and its steps
   (g_kamuiAiSteps, by g_aiStep; the command it follows, g_kamuiAiCommand: aim at the nearest). One original object: its data is
   its C's.

   As Amateras's (text_004C88F0, whose first comment says what the steps and the modes are), but only while the
   battle's flag 0x74 is set (else the common AI's turn's end), and without the special. */
#include "common.h"
#include <stdlib.h>
#include "slg.h"


/* g_slgFlags and the byte after it, as the modes' functions get them (&g_slgFlags). */
struct SlgModeFlags {
    unsigned short flags;       /* +0x00 g_slgFlags (1: the mode runs, 8: it is over) */
    unsigned char step;         /* +0x02 the mode's own step (g_slgModeStep: SlgSetMode zeroes it) */
};
LAYOUT_CHECK(SlgModeFlags, OFFSET_IS(SlgModeFlags, step, 0x02));

/* The command an AI follows (g_aiCommand: [0] its kind, [1] what it aims at, [2] whom: 'i' the nearest ...). */
struct AiCommand { char kind, aim, whom, field_03; int field_04[4]; };

typedef void (*AiStep)(SlgMainState* state);
void KamuiAiPickAction();
void KamuiAiStartHeal(SlgMainState* state);
void KamuiAiCheckTarget();
void func_004CD900();
void KamuiAiCheckTargetAfterHeal();
void KamuiAiApproachTarget(SlgMainState* state);
void KamuiAiScrollForAttack(void);
void KamuiAiEnd(SlgMainState* state);
void KamuiAiStartAttack(SlgMainState* state);
void KamuiAiMove(SlgMainState* state);
void KamuiAiMoveElseStay(SlgMainState* state);
void KamuiAiScrollAndPickMode();
void KamuiAiStartDefend(SlgMainState* state);
void KamuiAiStartMode8(SlgMainState* state);

AiCommand g_kamuiAiCommand = {2, 0, 'i', -1, {-1, -1, -1, -1}};
AiStep g_kamuiAiSteps[14] = {
    (AiStep)KamuiAiPickAction,
    KamuiAiStartHeal,
    (AiStep)KamuiAiCheckTarget,
    (AiStep)func_004CD900,
    (AiStep)KamuiAiCheckTargetAfterHeal,
    KamuiAiApproachTarget,
    (AiStep)KamuiAiScrollForAttack,
    KamuiAiEnd,
    KamuiAiStartAttack,
    KamuiAiMove,
    KamuiAiMoveElseStay,
    (AiStep)KamuiAiScrollAndPickMode,
    KamuiAiStartDefend,
    KamuiAiStartMode8,
};

extern short g_aiAlly;                 /* the actor the mode 9 acts on */
extern unsigned short g_slgCellActors[]; /* the cells' actors (0xFFFF: none), 22 to a row */
extern unsigned short g_aiTarget;        /* the AI's target (AiPickTarget picks it) */
extern char g_slgModeStep;                  /* the mode's own step (SlgModeFlags's) */
extern char g_slgActionsDone;                  /* what the actor did this turn: 1 moved, 2 attacked, 4 another command */
extern char g_slgAttackKind;                  /* 1: the attack is the special */
void AiFindStrikeCells(int special);         /* the cells the actor can reach (D_00AF5040; special: for the special) */
void AiPickTarget();                    /* picks the target among the player's units on them (field_07 0) */
void SlgScrollToActor(int actor);           /* starts the screen's scroll to an actor */
void SlgPixelToCell(short* cell, int x, int y); /* the cell (column, row) of a point in pixels */
void SlgSetActorState(SlgActor* actor, int state);
void SlgSnapToCell(short* out, int x, int y);  /* a point (pixels) moved to its cell's middle */
int SlgScrollStep(void* slg);            /* the scroll's frame: 1 once it is over */
void SlgSetMode(SlgMainState* state, unsigned char mode);  /* (text_0046D500: zeroes g_slgModeStep) */
void AiEndTurn(SlgMainState*);       /* the common AI's last step: the turn's end */

extern short g_aiMoveX, g_aiMoveY;     /* the point the move goes to */

/* The first step: low on hp, the action 9 on itself (1); a player's unit in reach, the attack (2); else 3. */
void KamuiAiPickAction() {
    short cell[2];
    SlgActor* actor = &g_slgState.actors[g_slgActorIndex];
    if (actor->unit.hp < (actor->unit.maxHp >> 2) && actor->unit.heals) {
        g_aiStep = 1;
        g_aiAlly = g_slgActorIndex;
        return;
    }
    AiFindStrikeCells(0);
    for (short i = 0; i < D_00AF5850; ++i) {
        SlgPixelToCell(cell, D_00AF5040[i*2], D_00AF5040[i*2 + 1]);
        unsigned short id = g_slgCellActors[cell[0] + cell[1]*22];
        if (id != 65535 && g_slgState.actors[id].field_07 == 0) {
            g_aiStep = 2;
            return;
        }
    }
    g_aiStep = 3;
}

/* The action 9 (mode 9, on itself), once the screen is on the actor; then 4. */
void KamuiAiStartHeal(SlgMainState* state) {
    short pos[2];
    if (SlgScrollStep(&g_slgState) == 1) {
        SlgSnapToCell(pos, (short)(g_slgState.actors[g_slgActorIndex].x >> 16), (short)(g_slgState.actors[g_slgActorIndex].y >> 16));
        g_slgState.mapX = pos[0];
        g_slgState.mapY = pos[1];
        g_slgModeStep = 0;
        SlgSetMode(state, 9);
        g_aiStep = 4;
    }
}

void AiFindStrikeTarget(int special);         /* the cells it can reach (AiFindStrikeCells) and the target (AiPickTarget) */
void AiFindAttackCells(int special);         /* the cells it can attack from where it stands */

/* The target in reach from here: scroll and attack (6, then 10); else the move (9, then 6). */
void KamuiAiCheckTarget() {
    short cell[2];
    AiFindStrikeTarget(0);
    AiFindAttackCells(0);
    for (short i = 0; i < D_00AF5850; ++i) {
        SlgPixelToCell(cell, D_00AF5040[i*2], D_00AF5040[i*2 + 1]);
        if ((short)g_slgCellActors[cell[0] + cell[1]*22] == (short)g_aiTarget) {
            g_aiStep = 6;
            g_aiReturnStep = 10;
            return;
        }
    }
    g_aiStep = 9;
    g_aiReturnStep = 6;
}

void func_004CD900() {
    g_aiStep = 9;
    g_aiReturnStep = 11;
}

/* After the action 9: a target in reach from here, scroll and attack (6); else the move (5); then the end (7). */
void KamuiAiCheckTargetAfterHeal() {
    AiFindAttackCells(0);
    AiPickTarget();
    g_aiStep = 5;
    if (g_aiTarget != 0xffff)
        g_aiStep = 6;
    g_aiReturnStep = 7;
}

short AiFindAttackPositions(int special);       /* picks a cell to move to toward the target (its index; 0: none) */

/* The move toward the target (none: the step to go back to). */
void KamuiAiApproachTarget(SlgMainState* state) {
    if (AiFindAttackPositions(0) == 0) {
        g_aiStep = g_aiReturnStep;
        g_aiReturnStep = 7;
        return;
    }
    SlgSetMode(state, 1);
    g_aiStep = g_aiReturnStep;
    g_aiReturnStep = 7;
    g_slgModeStep = 0;
}

/* Scroll to itself, then attack (8). */
void KamuiAiScrollForAttack(void) {
    SlgScrollToActor(g_slgActorIndex);
    g_aiStep = 8;
}

/* The end: the turn's end. */
void KamuiAiEnd(SlgMainState* state) { AiEndTurn(state); }

/* The attack (mode 2), once the screen is on the actor. */
void KamuiAiStartAttack(SlgMainState* state) {
    short pos[2];
    if (SlgScrollStep(&g_slgState) == 1) {
        SlgSnapToCell(pos, (short)(g_slgState.actors[g_slgActorIndex].x >> 16), (short)(g_slgState.actors[g_slgActorIndex].y >> 16));
        g_slgState.mapX = pos[0];
        g_slgState.mapY = pos[1];
        g_slgModeStep = 0;
        g_slgAttackKind = 0;
        SlgSetMode(state, 2);
        g_aiStep = g_aiReturnStep;
        g_aiReturnStep = 7;
    }
}

short AiPickMoveCell();                   /* picks a cell to move to (its index in D_00AF5040; 0: none) */

/* The move to AiPickMoveCell's cell (none: the step to go back to). */
void KamuiAiMove(SlgMainState* state) {
    short i = AiPickMoveCell();
    if (i == 0) {
        g_aiStep = g_aiReturnStep;
        g_aiReturnStep = 7;
        return;
    }
    g_aiMoveX = D_00AF5040[i*2];
    g_aiMoveY = D_00AF5040[i*2 + 1];
    SlgSetMode(state, 1);
    g_aiStep = g_aiReturnStep;
    g_aiReturnStep = 7;
    g_slgModeStep = 0;
}

/* The move to AiPickMoveCell's cell (none: 11). */
void KamuiAiMoveElseStay(SlgMainState* state) {
    short i = AiPickMoveCell();
    if (i == 0) {
        g_aiStep = 11;
        g_aiReturnStep = 7;
        return;
    }
    g_aiMoveX = D_00AF5040[i*2];
    g_aiMoveY = D_00AF5040[i*2 + 1];
    SlgSetMode(state, 1);
    g_aiStep = g_aiReturnStep;
    g_aiReturnStep = 7;
    g_slgModeStep = 0;
}

short KamuiAiCountFar();

/* Nothing in reach: the defence (12) with the kiai full; the kiai (13) with fewer than three units far from the
   first actor; else the kiai from half its hp up, the defence below. */
void KamuiAiScrollAndPickMode() {
    short pos[2];
    SlgScrollToActor(g_slgActorIndex);
    SlgActor* actor = &g_slgState.actors[g_slgActorIndex];
    SlgSnapToCell(pos, (short)(actor->x >> 16), (short)(actor->y >> 16));
    g_slgState.mapX = pos[0];
    g_slgState.mapY = pos[1];
    if (actor->unit.maxKiai == actor->unit.kiai) {
        g_aiStep = 12;
        return;
    }
    if ((unsigned short)KamuiAiCountFar() < 3) {
        g_aiStep = 13;
        return;
    }
    g_aiStep = (actor->unit.hp >= (actor->unit.maxHp >> 1)) + 12;
}

/* An actor's member, by the address of its y as an integer (the game's walk over the actors). */
#define ACTOR_BY_Y(at, T, m) (*(T*)((at) - OFFSET_OF(SlgActor, y) + OFFSET_OF(SlgActor, m)))

/* How many actors (field_07 0) stand three cells or more from the first actor. */
short KamuiAiCountFar() {
    short cell[2], first[2];
    short count = 0;
    SlgSnapToCell(first, (short)(g_slgState.actors[0].x >> 16), (short)(g_slgState.actors[0].y >> 16));
    SlgPixelToCell(first, first[0], first[1]);
    if ((short)*(int*)&g_slgState.actorCount > 0) {   /* (the count read as 32 bits, as the game's code reads it) */
        unsigned at = (unsigned)&g_slgState.actors[0].y;
        int n = (short)*(int*)&g_slgState.actorCount;
        do {
            if (!ACTOR_BY_Y(at, char, field_07)) {
                SlgSnapToCell(cell, (short)(ACTOR_BY_Y(at, int, x) >> 16), (short)(ACTOR_BY_Y(at, int, y) >> 16));
                SlgPixelToCell(cell, cell[0], cell[1]);
                if (abs(first[1] - cell[1]) + 2*abs(first[0] - cell[0]) >= 3)
                    ++count;
            }
            at += sizeof(SlgActor);
        } while (--n);
    }
    return count;
}

/* The defence (mode 10), once the screen is on the actor. */
void KamuiAiStartDefend(SlgMainState* state) {
    short pos[2];
    if (SlgScrollStep(&g_slgState) == 1) {
        SlgSnapToCell(pos, (short)(g_slgState.actors[g_slgActorIndex].x >> 16), (short)(g_slgState.actors[g_slgActorIndex].y >> 16));
        g_slgState.mapX = pos[0];
        g_slgState.mapY = pos[1];
        g_slgModeStep = 0;
        SlgSetMode(state, 10);
        g_aiStep = g_aiReturnStep;
        g_aiReturnStep = 7;
    }
}

/* The kiai (mode 8), once the screen is on the actor. */
void KamuiAiStartMode8(SlgMainState* state) {
    short pos[2];
    if (SlgScrollStep(&g_slgState) == 1) {
        SlgSnapToCell(pos, (short)(g_slgState.actors[g_slgActorIndex].x >> 16), (short)(g_slgState.actors[g_slgActorIndex].y >> 16));
        g_slgState.mapX = pos[0];
        g_slgState.mapY = pos[1];
        g_slgModeStep = 0;
        SlgSetMode(state, 8);
        g_aiStep = g_aiReturnStep;
        g_aiReturnStep = 7;
    }
}

/* The modes' frames (text_00479BA0): 0 when the mode is over (AiHeal, AiDefend: 2, the battle's
   end). */
int AiMove(SlgMainState* state, SlgActor* actor, unsigned short* flags);   /* the move */
int AiAttack(SlgMainState* state, SlgActor* actor, unsigned short* flags);   /* the attack */
int AiHeal(SlgMainState* state, SlgActor* actor, unsigned short* flags);   /* mode 9 */
int AiDefend(SlgMainState* state, SlgActor* actor, unsigned short* flags);   /* the defence */
void SlgRunCommonMode(SlgMainState* state);    /* the other modes' frame (text_0046D500) */
int SlgIsAnyActorInState(unsigned action);        /* 1 if an actor's action is this one */
int func_0047F630(...), SlgCommandDone(...);
int KamuiAiMode8(SlgMainState* state, SlgActor* actor, SlgModeFlags* flags);

unsigned SlgGetEventFlag(unsigned flag);     /* the battle's flag (one of 2048 bits) */

/* Kamui's AI task: the modes the AI starts, its steps in mode 80. */
void KamuiAiRun(SlgMainState* state) {
    if (!SlgGetEventFlag(0x74)) {
        AiEndTurn(state);
        return;
    }
    switch (state->mode) {
    case 2: {
        int r = AiAttack(state, &g_slgState.actors[g_slgActorIndex], &g_slgFlags);
        if (!r) {
            g_slgActionsDone |= 2;
            SlgSetActorState(&g_slgState.actors[g_slgActorIndex], r);
            g_aiReturnStep = 7;
            SlgSetMode(state, 81);
        }
        break;
    }
    case 1: {
        int r = AiMove(state, &g_slgState.actors[g_slgActorIndex], &g_slgFlags);
        if (!r) {
            g_slgActionsDone |= 1;
            SlgSetActorState(&g_slgState.actors[g_slgActorIndex], r);
            g_aiReturnStep = 7;
            SlgSetMode(state, 80);
        }
        SlgScrollStep(&g_slgState);
        break;
    }
    case 9: {
        int r = AiHeal(state, &g_slgState.actors[g_slgActorIndex], &g_slgFlags);
        if (!r) {
            g_slgActionsDone |= 4;
            SlgSetActorState(&g_slgState.actors[g_slgActorIndex], 0);
            SlgSetMode(state, 80);
            return;
        }
        if (r == 2) {
            func_0047F630(0);
            SlgSetMode(state, 17);
        }
        break;
    }
    case 10: {
        int r = AiDefend(state, &g_slgState.actors[g_slgActorIndex], &g_slgFlags);
        if (!r) {
            g_slgActionsDone |= 4;
            SlgSetActorState(&g_slgState.actors[g_slgActorIndex], 0);
            SlgSetMode(state, 80);
            return;
        }
        if (r == 2) {
            func_0047F630(0);
            SlgSetMode(state, 17);
        }
        break;
    }
    case 8: {
        int r = KamuiAiMode8(state, &g_slgState.actors[g_slgActorIndex], (SlgModeFlags*)&g_slgFlags);
        if (!r) {
            SlgCommandDone(17);
            g_slgActionsDone |= 4;
            SlgSetMode(state, 80);
            return;
        }
        if (r == 2) {
            func_0047F630(0);
            SlgSetMode(state, 17);
        }
        break;
    }
    case 81:
        if (!SlgIsAnyActorInState(15))
            SlgSetMode(state, 80);
        break;
    case 80:
        g_aiCommand = (char*)&g_kamuiAiCommand;
        g_kamuiAiSteps[g_aiStep](state);
        break;
    case 0:
        state->mode = 80;
        g_aiStep = 0;
        SlgScrollToActor(g_slgActorIndex);
        break;
    default:
        SlgRunCommonMode(state);
        break;
    }
}

/* The mode 8's frame: the actor's action 11 until it stands still (8). 0 when over. */
int KamuiAiMode8(SlgMainState* state, SlgActor* actor, SlgModeFlags* flags) {
    switch (flags->step) {
    case 0:
        SlgSetActorState(actor, 11);
        flags->step = 1;
        flags->flags = (flags->flags & 0xfff7) | 1;
        break;
    case 1:
        if (actor->state == 8) {
            flags->flags = (flags->flags & 0xfffe) | 8;
            return 0;
        }
        break;
    }
    return 1;
}
