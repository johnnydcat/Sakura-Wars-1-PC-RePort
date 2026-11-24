/* 17 functions from 0x004CB860 to 0x004CC530: the AI of Soukaku (23 SOUKAKU: g_unitAiProcs's SoukakuAiRun) and its
   steps (g_soukakuAiSteps, by g_aiStep; the command it follows, g_soukakuAiCommand: aim at the nearest). One original object: its
   data is its C's.

   As Amateras's (text_004C88F0, whose first comment says what the steps and the modes are), but only in the battle
   4 (elsewhere the common AI's turn's end); with nothing in reach it moves to AiPickCellNearPlayers's cell, or hops to a
   cell 3 to 7 away (SoukakuAiHop). */
#include "common.h"
#include <stdlib.h>
#include "slg.h"
#include "gamestate.h"


/* g_slgFlags and the byte after it, as the modes' functions get them (&g_slgFlags). */
struct SlgModeFlags {
    unsigned short flags;       /* +0x00 g_slgFlags (1: the mode runs, 8: it is over) */
    unsigned char step;         /* +0x02 the mode's own step (g_slgModeStep: SlgSetMode zeroes it) */
};
LAYOUT_CHECK(SlgModeFlags, OFFSET_IS(SlgModeFlags, step, 0x02));

/* The command an AI follows (g_aiCommand: [0] its kind, [1] what it aims at, [2] whom: 'i' the nearest ...). */
struct AiCommand { char kind, aim, whom, field_03; int field_04[4]; };

typedef void (*AiStep)(SlgMainState* state);
void SoukakuAiPickAction(void);
void SoukakuAiCheckTarget(void);
void SoukakuAiApproachTarget(SlgMainState* state);
void SoukakuAiScrollForAttack(void);
void SoukakuAiStartAttack(SlgMainState* state);
void SoukakuAiMoveNearPlayers(SlgMainState* state);
void SoukakuAiScrollAndPickMode();
void SoukakuAiEnd(SlgMainState* state);
void SoukakuAiStartDefend(SlgMainState* state);
void SoukakuAiStartMode8(SlgMainState* state);
void SoukakuAiHop(SlgMainState* state);
void SoukakuAiCheckSpecialTarget(void);
void SoukakuAiScrollForSpecial(void);
void SoukakuAiStartSpecial(SlgMainState* state);

AiCommand g_soukakuAiCommand = {2, 0, 'i', -1, {-1, -1, -1, -1}};
AiStep g_soukakuAiSteps[14] = {
    (AiStep)SoukakuAiPickAction,
    (AiStep)SoukakuAiCheckTarget,
    SoukakuAiApproachTarget,
    (AiStep)SoukakuAiScrollForAttack,
    SoukakuAiStartAttack,
    SoukakuAiMoveNearPlayers,
    (AiStep)SoukakuAiScrollAndPickMode,
    SoukakuAiEnd,
    SoukakuAiStartDefend,
    SoukakuAiStartMode8,
    SoukakuAiHop,
    (AiStep)SoukakuAiCheckSpecialTarget,
    (AiStep)SoukakuAiScrollForSpecial,
    SoukakuAiStartSpecial,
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

extern char g_aiSpecial;                  /* 1: aim with the special (text_004BF210's, read as a byte) */
extern short g_aiMoveX, g_aiMoveY;     /* the point the move goes to */

/* The first step: with the kiai full and a unit of the side 0 in reach of the special, the special (11); one in
   reach, the attack (1); else 6. */
void SoukakuAiPickAction(void) {
    short cell[2], i;
    SlgActor* actor = &g_slgState.actors[g_slgActorIndex];
    if (actor->unit.maxKiai == actor->unit.kiai && actor->unit.maxKiai != 0) {
        AiFindStrikeCells(1);
        for (i = 0; i < D_00AF5850; i++) {
            unsigned short c;
            SlgPixelToCell(cell, D_00AF5040[i*2], D_00AF5040[i*2 + 1]);
            c = g_slgCellActors[cell[0] + 22*cell[1]];
            if ((short)c != -1 && !g_slgState.actors[c].side) {
                g_aiStep = 0xb;
                return;
            }
        }
    }
    AiFindStrikeCells(0);
    for (i = 0; i < D_00AF5850; i++) {
        unsigned short c;
        SlgPixelToCell(cell, D_00AF5040[i*2], D_00AF5040[i*2 + 1]);
        c = g_slgCellActors[cell[0] + 22*cell[1]];
        if ((short)c != -1 && !g_slgState.actors[c].side) {
            g_aiStep = 1;
            return;
        }
    }
    g_aiStep = 6;
}

void AiFindStrikeTarget(int special);         /* the cells it can reach (AiFindStrikeCells) and the target (AiPickTarget) */
void AiFindAttackCells(int special);         /* the cells it can attack from where it stands */

/* The attack: the target in reach from here, scroll and attack (3); else the move (2, then 3). */
void SoukakuAiCheckTarget(void) {
    short cell[2];
    short i;
    g_aiSpecial = 0;
    AiFindStrikeTarget(0);
    AiFindAttackCells(0);
    for (i = 0; i < D_00AF5850; ++i) {
        SlgPixelToCell(cell, D_00AF5040[i*2], D_00AF5040[i*2 + 1]);
        if (g_slgCellActors[cell[0] + 22*cell[1]] == g_aiTarget) {
            g_aiStep = 3;
            return;
        }
    }
    g_aiStep = 2;
    g_aiReturnStep = 3;
}

short AiFindAttackPositions(short special);       /* picks a cell to move to (its index in D_00AF5040; 0: none) */

/* The move toward the target (none: the step to go back to). */
void SoukakuAiApproachTarget(SlgMainState* state) {
    if (AiFindAttackPositions(g_aiSpecial) == 0) {
        g_aiStep = g_aiReturnStep;
        g_aiReturnStep = 7;
        return;
    }
    SlgSetMode(state, 1);
    g_aiStep = g_aiReturnStep;
    g_aiReturnStep = 7;
    g_slgModeStep = 0;
}

/* Scroll to itself, then attack (4, then 5). */
void SoukakuAiScrollForAttack(void) {
    SlgScrollToActor(g_slgActorIndex);
    g_aiStep = 4;
    g_aiReturnStep = 5;
}

/* The attack (mode 2, ATTACK_NORMAL), once the screen is on the actor. */
void SoukakuAiStartAttack(SlgMainState* state) {
    short pos[2];
    if (SlgScrollStep(&g_slgState) == 1) {
        SlgActor* actor = &g_slgState.actors[g_slgActorIndex];
        SlgSnapToCell(pos, (short)(actor->x >> 16), (short)(actor->y >> 16));
        g_slgState.mapX = pos[0];
        g_slgState.mapY = pos[1];
        actor->unit.attackKind = ATTACK_NORMAL;
        g_slgAttackKind = 0;
        g_slgModeStep = 0;
        SlgSetMode(state, 2);
        g_aiStep = g_aiReturnStep;
        g_aiReturnStep = 7;
    }
}

short AiPickCellNearPlayers();                   /* picks a cell to move to (its index in D_00AF5040; 0: none) */

/* The move to AiPickCellNearPlayers's cell (none: the step to go back to). */
void SoukakuAiMoveNearPlayers(SlgMainState* state) {
    short i = AiPickCellNearPlayers();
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

short SoukakuAiCountFar();

/* Nothing in reach: the defence (8) with the kiai full; the kiai (9) with fewer than three units far from the
   first actor; else the defence below half its hp, the kiai above; then the hop (10). */
void SoukakuAiScrollAndPickMode() {
    short pos[2];
    SlgScrollToActor(g_slgActorIndex);
    SlgActor* actor = &g_slgState.actors[g_slgActorIndex];
    SlgSnapToCell(pos, (short)(actor->x >> 16), (short)(actor->y >> 16));
    g_slgState.mapX = pos[0];
    g_slgState.mapY = pos[1];
    g_aiReturnStep = 10;
    if (actor->unit.maxKiai == actor->unit.kiai) {
        g_aiStep = 8;
        return;
    }
    if ((unsigned short)SoukakuAiCountFar() < 3) {
        g_aiStep = 9;
        return;
    }
    g_aiStep = (actor->unit.hp < (actor->unit.maxHp >> 1)) + 8;
}

/* An actor's member, by the address of its y as an integer (the game's walk over the actors). */
#define ACTOR_BY_Y(at, T, m) (*(T*)((at) - OFFSET_OF(SlgActor, y) + OFFSET_OF(SlgActor, m)))

/* How many actors of the side 0 stand three cells or more from the first actor. */
short SoukakuAiCountFar() {
    short cell[2], first[2];
    short count = 0;
    SlgSnapToCell(first, (short)(g_slgState.actors[0].x >> 16), (short)(g_slgState.actors[0].y >> 16));
    SlgPixelToCell(first, first[0], first[1]);
    if ((short)*(int*)&g_slgState.actorCount > 0) {   /* (the count read as 32 bits, as the game's code reads it) */
        unsigned at = (unsigned)&g_slgState.actors[0].y;
        int n = (short)*(int*)&g_slgState.actorCount;
        do {
            if (!ACTOR_BY_Y(at, char, side)) {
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

/* The end: the turn's end. */
void SoukakuAiEnd(SlgMainState* state) { AiEndTurn(state); }

/* The defence (mode 10), once the screen is on the actor. */
void SoukakuAiStartDefend(SlgMainState* state) {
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
void SoukakuAiStartMode8(SlgMainState* state) {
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

void AiFindMoveCells(void);                /* the cells the actor can move to (D_00AF5040) */
int SlgRand(...);

/* The hop: up to 20 tries of a cell it can move to, at random, 3 to 7 away (cells: two a column); then the end. */
void SoukakuAiHop(SlgMainState* state) {
    short here[2], cell[2];
    short i, tries;
    SlgSnapToCell(here, (short)(g_slgState.actors[g_slgActorIndex].x >> 16), (short)(g_slgState.actors[g_slgActorIndex].y >> 16));
    SlgPixelToCell(here, here[0], here[1]);
    AiFindMoveCells();
    tries = 20;
    while (tries-- > 0) {
        i = (short)(SlgRand() % D_00AF5850);
        SlgPixelToCell(cell, D_00AF5040[i*2], D_00AF5040[i*2 + 1]);
        int d = abs(here[0] - cell[0])*2 + abs(here[1] - cell[1]);
        if (d < 8 && d > 2) {
            g_aiMoveX = D_00AF5040[i*2];
            g_aiMoveY = D_00AF5040[i*2 + 1];
            SlgSetMode(state, 1);
            g_aiReturnStep = g_aiStep = 7;
            g_slgModeStep = 0;
            return;
        }
    }
    g_aiReturnStep = g_aiStep = 7;
}

/* The special: the target in reach of it from here, scroll and attack (12); else the move (2, then 12). */
void SoukakuAiCheckSpecialTarget(void) {
    short cell[2];
    short i;
    g_aiSpecial = 1;
    AiFindStrikeTarget(1);
    AiFindAttackCells(1);
    for (i = 0; i < D_00AF5850; ++i) {
        SlgPixelToCell(cell, D_00AF5040[i*2], D_00AF5040[i*2 + 1]);
        if (g_slgCellActors[cell[0] + 22*cell[1]] == g_aiTarget) {
            g_aiStep = 0xc;
            return;
        }
    }
    g_aiStep = 2;
    g_aiReturnStep = 0xc;
}

/* Scroll to itself, then the special (13, then 5). */
void SoukakuAiScrollForSpecial(void) {
    SlgScrollToActor(g_slgActorIndex);
    g_aiStep = 0xd;
    g_aiReturnStep = 5;
}

/* The special (mode 2, ATTACK_SPECIAL), once the screen is on the actor. */
void SoukakuAiStartSpecial(SlgMainState* state) {
    short pos[2];
    if (SlgScrollStep(&g_slgState) == 1) {
        SlgActor* actor = &g_slgState.actors[g_slgActorIndex];
        SlgSnapToCell(pos, (short)(actor->x >> 16), (short)(actor->y >> 16));
        g_slgState.mapX = pos[0];
        g_slgState.mapY = pos[1];
        actor->unit.attackKind = ATTACK_SPECIAL;
        g_slgAttackKind = 1;
        g_slgModeStep = 0;
        SlgSetMode(state, 2);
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
int SoukakuAiMode8(SlgMainState* state, SlgActor* actor, SlgModeFlags* flags);

/* Soukaku's AI task (in the battle 4 only): the modes the AI starts, its steps in mode 80. */
void SoukakuAiRun(SlgMainState* state) {
    if (GetSystemData()->slgStage != 4) {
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
        int r = SoukakuAiMode8(state, &g_slgState.actors[g_slgActorIndex], (SlgModeFlags*)&g_slgFlags);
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
        g_aiCommand = (char*)&g_soukakuAiCommand;
        g_soukakuAiSteps[g_aiStep](state);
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
int SoukakuAiMode8(SlgMainState* state, SlgActor* actor, SlgModeFlags* flags) {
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
