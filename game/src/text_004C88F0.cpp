/* 17 functions from 0x004C88F0 to 0x004C9780: the AI of Amateras (26 AMATERAS, 27 AMATERAS2: g_unitAiProcs's
   AmaterasAiRun) and its steps (g_amaterasAiSteps, by g_aiStep; the command it follows, g_amaterasAiCommand: aim at the nearest).
   One original object: its data is its C's.

   The AI's common part is text_004BF210's (its first comment). Like the other bosses' AI (text_004C9780 ...), each
   step picks the next (g_aiStep, and g_aiReturnStep the one to go back to) or the battle's mode (SlgSetMode): 1 the
   move (to g_aiMoveX/6, or the cell AiFindAttackPositions picks), 2 the attack (g_slgAttackKind 1: the special), 8 the kiai
   (unclear: the actor's action 11 until it stands still), 9 the action on g_aiAlly (its own, when its hp is low:
   unclear, a heal), 10 the defence (unclear); 80 runs the steps, 81 waits for the actors' destruction (action 15). */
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
void AmaterasAiPickAction();
void func_004C8AD0(void);
void AmaterasAiCheckSpecialTarget();
void AmaterasAiCheckTarget();
void AmaterasAiScrollAndPickMode();
void AmaterasAiStartHeal(SlgMainState* state);
void AmaterasAiStartSpecial(SlgMainState* state);
void AmaterasAiStartAttack(SlgMainState* state);
void AmaterasAiEnd(SlgMainState* state);
void AmaterasAiApproachTarget(SlgMainState* state);
void AmaterasAiStartDefend(SlgMainState* state);
void AmaterasAiStartMode8(SlgMainState* state);
void AmaterasAiApproachForSpecial(SlgMainState* state);

AiCommand g_amaterasAiCommand = {2, 0, 'i', -1, {-1, -1, -1, -1}};
AiStep g_amaterasAiSteps[13] = {
    (AiStep)AmaterasAiPickAction,
    (AiStep)func_004C8AD0,
    (AiStep)AmaterasAiCheckSpecialTarget,
    (AiStep)AmaterasAiCheckTarget,
    (AiStep)AmaterasAiScrollAndPickMode,
    AmaterasAiStartHeal,
    AmaterasAiStartSpecial,
    AmaterasAiStartAttack,
    AmaterasAiEnd,
    AmaterasAiApproachTarget,
    AmaterasAiStartDefend,
    AmaterasAiStartMode8,
    AmaterasAiApproachForSpecial,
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

/* The first step: low on hp, the action 9 on itself; with the kiai full and the target in reach of the special,
   the special's (2); the target in reach, the attack's (3); else 4. */
void AmaterasAiPickAction() {
    short cell[2];
    SlgActor* actor = &g_slgState.actors[g_slgActorIndex];
    if (actor->unit.hp < (short)(actor->unit.maxHp >> 2) && actor->unit.heals) {
        g_aiStep = 1;
        g_aiAlly = g_slgActorIndex;
        return;
    }
    if (actor->unit.maxKiai == actor->unit.kiai && actor->unit.maxKiai) {
        AiFindStrikeCells(1);
        AiPickTarget();
        for (short i = 0; i < D_00AF5850; ++i) {
            SlgPixelToCell(cell, D_00AF5040[i*2], D_00AF5040[i*2 + 1]);
            unsigned short id = g_slgCellActors[cell[0] + cell[1]*22];
            if (id != 65535 && !g_slgState.actors[id].field_07 && id == g_aiTarget) {
                SlgScrollToActor(g_slgActorIndex);
                g_aiStep = 2;
                return;
            }
        }
    }
    AiFindStrikeCells(0);
    AiPickTarget();
    for (short i = 0; i < D_00AF5850; ++i) {
        SlgPixelToCell(cell, D_00AF5040[i*2], D_00AF5040[i*2 + 1]);
        unsigned short id = g_slgCellActors[cell[0] + cell[1]*22];
        if (id != 65535 && !g_slgState.actors[id].field_07 && id == g_aiTarget) {
            SlgScrollToActor(g_slgActorIndex);
            g_aiStep = 3;
            return;
        }
    }
    g_aiStep = 4;
}

void func_004C8AD0(void) {
    g_aiStep = 5;
}

void AiFindAttackCells(short special);       /* the cells it can attack from where it stands */

/* With the kiai full and the target in reach of the special from here: the special (6); else the move (12). */
void AmaterasAiCheckSpecialTarget() {
    short cell[2];
    SlgActor* actor = &g_slgState.actors[g_slgActorIndex];
    if (actor->unit.maxKiai == actor->unit.kiai && actor->unit.maxKiai) {
        AiFindStrikeCells(1);
        AiPickTarget();
        AiFindAttackCells(1);
        for (short i = 0; i < D_00AF5850; ++i) {
            SlgPixelToCell(cell, D_00AF5040[i*2], D_00AF5040[i*2 + 1]);
            unsigned short id = g_slgCellActors[cell[0] + cell[1]*22];
            if (id != 65535 && !g_slgState.actors[id].field_07 && id == g_aiTarget) {
                g_aiStep = 6;
                g_aiReturnStep = 8;
                return;
            }
        }
    }
    g_aiStep = 12;
    g_aiReturnStep = 6;
}

void AiFindStrikeTarget(int special);         /* AiFindStrikeCells and AiPickTarget */

/* The target in reach from here: the attack (7); else the move (9). */
void AmaterasAiCheckTarget() {
    short cell[2];
    AiFindStrikeTarget(0);
    AiFindAttackCells(0);
    for (short i = 0; i < D_00AF5850; ++i) {
        SlgPixelToCell(cell, D_00AF5040[i*2], D_00AF5040[i*2 + 1]);
        if (g_slgCellActors[cell[0] + cell[1]*22] == g_aiTarget) {
            g_aiStep = 7;
            g_aiReturnStep = 8;
            return;
        }
    }
    g_aiStep = 9;
    g_aiReturnStep = 7;
}

short AmaterasAiCountFar();

/* Nothing in reach: the defence (10) with the kiai full, or with its hp below half and three units or more far
   from the first actor; else the kiai (11). */
void AmaterasAiScrollAndPickMode() {
    short pos[2];
    SlgActor* actor = &g_slgState.actors[g_slgActorIndex];
    SlgScrollToActor(g_slgActorIndex);
    SlgSnapToCell(pos, (short)(actor->x >> 16), (short)(actor->y >> 16));
    g_slgState.mapX = pos[0];
    g_slgState.mapY = pos[1];
    if (actor->unit.maxKiai == actor->unit.kiai) {
        g_aiStep = 10;
        g_aiReturnStep = 8;
        return;
    }
    if ((unsigned short)AmaterasAiCountFar() < 3 || actor->unit.hp >= (actor->unit.maxHp >> 1))
        g_aiStep = 11;
    else
        g_aiStep = 10;
    g_aiReturnStep = 8;
}

/* How many actors (field_07 0) stand three cells or more from the first actor. */
/* An actor's member, by the address of its y as an integer (the game's walk over the actors). */
#define ACTOR_BY_Y(at, T, m) (*(T*)((at) - OFFSET_OF(SlgActor, y) + OFFSET_OF(SlgActor, m)))

/* How many actors (field_07 0) stand three cells or more from the first actor. */
short AmaterasAiCountFar() {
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

/* Once the screen is on it: the action 9 (on itself); then, as the first step, the special (6) or the attack (7)
   if the target is in reach from here, else the end (8). */
void AmaterasAiStartHeal(SlgMainState* state) {
    short cell[2];
    SlgActor* actor = &g_slgState.actors[g_slgActorIndex];
    if (SlgScrollStep(&g_slgState) == 1) {
        SlgSnapToCell(cell, (short)(g_slgState.actors[g_slgActorIndex].x >> 16), (short)(g_slgState.actors[g_slgActorIndex].y >> 16));
        g_slgState.mapX = cell[0];
        g_slgState.mapY = cell[1];
        g_slgModeStep = 0;
        SlgSetMode(state, 9);
        if (actor->unit.maxKiai == actor->unit.kiai && actor->unit.maxKiai) {
            AiFindAttackCells(1);
            AiPickTarget();
            for (short i = 0; i < D_00AF5850; ++i) {
                SlgPixelToCell(cell, D_00AF5040[i*2], D_00AF5040[i*2 + 1]);
                unsigned short id = g_slgCellActors[cell[0] + cell[1]*22];
                if (id != 65535 && !g_slgState.actors[id].field_07 && id == g_aiTarget) {
                    g_aiStep = 6;
                    g_aiReturnStep = 8;
                    return;
                }
            }
        }
        AiFindAttackCells(0);
        AiPickTarget();
        for (short i = 0; i < D_00AF5850; ++i) {
            SlgPixelToCell(cell, D_00AF5040[i*2], D_00AF5040[i*2 + 1]);
            unsigned short id = g_slgCellActors[cell[0] + cell[1]*22];
            if (id != 65535 && !g_slgState.actors[id].field_07 && id == g_aiTarget) {
                g_aiStep = 7;
                g_aiReturnStep = 8;
                return;
            }
        }
        g_aiStep = 8;
    }
}

int AmaterasAiTargetInReach(int special);

/* The special on the target (in reach from here, else the defence: 10), once the screen is on the actor. */
void AmaterasAiStartSpecial(SlgMainState* state) {
    short pos[2];
    if (!AmaterasAiTargetInReach(1)) {
        g_aiStep = 10;
        g_aiReturnStep = 8;
        return;
    }
    if (SlgScrollStep(&g_slgState) == 1) {
        SlgSnapToCell(pos, (short)(g_slgState.actors[g_slgActorIndex].x >> 16), (short)(g_slgState.actors[g_slgActorIndex].y >> 16));
        g_slgState.mapX = pos[0];
        g_slgState.mapY = pos[1];
        g_slgModeStep = 0;
        g_slgAttackKind = 1;
        SlgSetMode(state, 2);
        g_aiStep = g_aiReturnStep;
        g_aiReturnStep = 8;
    }
}

/* 1 if the target (a player's unit) is in reach from here (special: of the special). Its parameter's slot holds
   the cell, as the game's code has it. */
int AmaterasAiTargetInReach(int special) {
    SlgCell& cell = *(SlgCell*)&special;
    AiFindAttackCells((signed char)special);
    short i = 0;
    for (; i < D_00AF5850; ++i) {
        SlgPixelToCell((short*)&cell, D_00AF5040[i*2], D_00AF5040[i*2 + 1]);
        unsigned short id = g_slgCellActors[cell.x + cell.y*22];
        if (id == g_aiTarget && !g_slgState.actors[id].field_07)
            return 1;
    }
    return 0;
}

/* The attack on the target (as AmaterasAiStartSpecial, not the special). */
void AmaterasAiStartAttack(SlgMainState* state) {
    short pos[2];
    if (!AmaterasAiTargetInReach(0)) {
        g_aiStep = 10;
        g_aiReturnStep = 8;
        return;
    }
    if (SlgScrollStep(&g_slgState) == 1) {
        SlgSnapToCell(pos, (short)(g_slgState.actors[g_slgActorIndex].x >> 16), (short)(g_slgState.actors[g_slgActorIndex].y >> 16));
        g_slgState.mapX = pos[0];
        g_slgState.mapY = pos[1];
        g_slgModeStep = 0;
        g_slgAttackKind = 0;
        SlgSetMode(state, 2);
        g_aiStep = g_aiReturnStep;
        g_aiReturnStep = 8;
    }
}

/* The end: the turn's end. */
void AmaterasAiEnd(SlgMainState* state) { AiEndTurn(state); }

short AiFindAttackPositions(int special);       /* picks a cell to move to (its index in D_00AF5040; 0: none) */

/* The move toward the target (none: the end). */
void AmaterasAiApproachTarget(SlgMainState* state) {
    AiFindStrikeCells(0);
    AiPickTarget();
    if (!AiFindAttackPositions(0)) {
        g_aiStep = 8;
        g_aiReturnStep = 8;
        return;
    }
    SlgSetMode(state, 1);
    g_aiStep = g_aiReturnStep;
    g_aiReturnStep = 8;
    g_slgModeStep = 0;
}

/* The defence (mode 10), once the screen is on the actor. */
void AmaterasAiStartDefend(SlgMainState* state) {
    short pos[2];
    if (SlgScrollStep(&g_slgState) == 1) {
        SlgSnapToCell(pos, (short)(g_slgState.actors[g_slgActorIndex].x >> 16), (short)(g_slgState.actors[g_slgActorIndex].y >> 16));
        g_slgState.mapX = pos[0];
        g_slgState.mapY = pos[1];
        g_slgModeStep = 0;
        SlgSetMode(state, 10);
        g_aiStep = g_aiReturnStep;
        g_aiReturnStep = 8;
    }
}

/* The kiai (mode 8), once the screen is on the actor. */
void AmaterasAiStartMode8(SlgMainState* state) {
    short pos[2];
    if (SlgScrollStep(&g_slgState) == 1) {
        SlgSnapToCell(pos, (short)(g_slgState.actors[g_slgActorIndex].x >> 16), (short)(g_slgState.actors[g_slgActorIndex].y >> 16));
        g_slgState.mapX = pos[0];
        g_slgState.mapY = pos[1];
        g_slgModeStep = 0;
        SlgSetMode(state, 8);
        g_aiStep = g_aiReturnStep;
        g_aiReturnStep = 8;
    }
}

/* The move toward the target, in reach of the special. */
void AmaterasAiApproachForSpecial(SlgMainState* state) {
    AiFindStrikeCells(1);
    AiPickTarget();
    if (!AiFindAttackPositions(1)) {
        g_aiStep = 8;
        g_aiReturnStep = 8;
        return;
    }
    SlgSetMode(state, 1);
    g_aiStep = g_aiReturnStep;
    g_aiReturnStep = 8;
    g_slgModeStep = 0;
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
int AmaterasAiMode8(SlgMainState* state, SlgActor* actor, SlgModeFlags* flags);

/* Amateras's AI task: the modes the AI starts, its steps in mode 80. */
void AmaterasAiRun(SlgMainState* state) {
    switch (state->mode) {
    case 2: {
        int r = AiAttack(state, &g_slgState.actors[g_slgActorIndex], &g_slgFlags);
        if (!r) {
            g_slgActionsDone |= 2;
            SlgSetActorState(&g_slgState.actors[g_slgActorIndex], r);
            SlgSetMode(state, 81);
        }
        break;
    }
    case 1: {
        int r = AiMove(state, &g_slgState.actors[g_slgActorIndex], &g_slgFlags);
        if (!r) {
            g_slgActionsDone |= 1;
            SlgSetActorState(&g_slgState.actors[g_slgActorIndex], r);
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
        int r = AmaterasAiMode8(state, &g_slgState.actors[g_slgActorIndex], (SlgModeFlags*)&g_slgFlags);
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
        g_aiCommand = (char*)&g_amaterasAiCommand;
        g_amaterasAiSteps[g_aiStep](state);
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
int AmaterasAiMode8(SlgMainState* state, SlgActor* actor, SlgModeFlags* flags) {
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
