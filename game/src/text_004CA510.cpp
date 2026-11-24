/* 21 functions from 0x004CA510 to 0x004CB860: the AI of Ginkaku (24 GINKAKU: g_unitAiProcs's GinkakuAiRun) and its
   steps (g_ginkakuAiSteps, by g_aiStep; the command it follows, g_ginkakuAiCommand: aim at the nearest). One original object: its
   data is its C's.

   As Amateras's (text_004C88F0, whose first comment says what the steps and the modes are), with a pull: while the
   battle's flag 0x9F is set, it may draw a player's unit to a free cell beside it (the one whose flag 0x1AE + its
   character is set, else the one with the most hp: GinkakuAiPullStrongest, GinkakuAiPull), and sets its unit type's flag
   (400 + the unit type); two turns after the first pull it sets the flag 0x199. Without the flag 0x9F it attacks
   only the units inside an area of the map (GinkakuAiGuardArea). */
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
void GinkakuAiPickAction();
void GinkakuAiCheckTarget();
void GinkakuAiScrollAfterPull(void);
void GinkakuAiScrollForAttack(void);
void GinkakuAiStartAttack(SlgMainState* state);
void GinkakuAiApproachTarget(SlgMainState* state);
void GinkakuAiEnd(SlgMainState* state);
void GinkakuAiScrollAndPickMode();
void GinkakuAiStartDefend(SlgMainState* state);
void GinkakuAiStartMode8(SlgMainState* state);
void GinkakuAiPullStrongest(void);
void GinkakuAiGuardArea(SlgMainState* state);
void GinkakuAiPull(void);

AiCommand g_ginkakuAiCommand = {2, 0, 'i', -1, {-1, -1, -1, -1}};
AiStep g_ginkakuAiSteps[13] = {
    (AiStep)GinkakuAiPickAction,
    (AiStep)GinkakuAiCheckTarget,
    (AiStep)GinkakuAiScrollForAttack,
    GinkakuAiStartAttack,
    GinkakuAiApproachTarget,
    GinkakuAiEnd,
    (AiStep)GinkakuAiScrollAndPickMode,
    GinkakuAiStartDefend,
    GinkakuAiStartMode8,
    (AiStep)GinkakuAiScrollAfterPull,
    (AiStep)GinkakuAiPullStrongest,
    GinkakuAiGuardArea,
    (AiStep)GinkakuAiPull,
};

short g_ginkakuTurns = 0;   /* its turns (the first step counts them; after a pull, the turns since) */
char g_ginkakuPulled = 0;    /* 1 once it has pulled a unit */
int D_00B008A4[10] = {0};   /* (nothing refers to it by its address) */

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
unsigned SlgGetEventFlag(unsigned flag);     /* the battle's flag (one of 2048 bits) */
void SlgSetEventFlag(unsigned flag);         /* sets one */
int SlgRand(...);

/* The first step: without the flag 0x9F, the area's attack (11); with the kiai full and a unit of the side 0 in
   reach of the special, aim with the special (g_aiSpecial 1, step 1); a player's unit in reach, step 1; else the
   pull (10). */
void GinkakuAiPickAction() {
    short cell[2];
    short i;
    SlgActor* actor;
    g_ginkakuTurns++;
    actor = &g_slgState.actors[g_slgActorIndex];
    if (!SlgGetEventFlag(0x9f)) {
        g_aiStep = 11;
        return;
    }
    if (actor->unit.maxKiai == actor->unit.kiai && actor->unit.maxKiai) {
        AiFindStrikeCells(1);
        for (i = 0; i < D_00AF5850; i++) {
            SlgPixelToCell(cell, D_00AF5040[i*2], D_00AF5040[i*2 + 1]);
            unsigned short id = g_slgCellActors[cell[1]*22 + cell[0]];
            if (id != 0xffff && !g_slgState.actors[id].side) {
                g_aiSpecial = 1;
                g_aiStep = 1;
                return;
            }
        }
    }
    g_aiSpecial = 0;
    AiFindStrikeCells(0);
    for (i = 0; i < D_00AF5850; i++) {
        SlgPixelToCell(cell, D_00AF5040[i*2], D_00AF5040[i*2 + 1]);
        unsigned short id = g_slgCellActors[cell[1]*22 + cell[0]];
        if (id != 0xffff && !g_slgState.actors[id].field_07) {
            g_aiStep = 1;
            return;
        }
    }
    g_aiStep = 10;
}

void AiFindStrikeTarget(short special);         /* the cells it can reach (AiFindStrikeCells) and the target (AiPickTarget) */
void AiFindAttackCells(short special);         /* the cells it can attack from where it stands */

/* The target in reach from here: scroll to it and attack (2, then 3); else the move (4, then 9). */
void GinkakuAiCheckTarget() {
    short cell[2];
    AiFindStrikeTarget(g_aiSpecial);
    AiFindAttackCells(g_aiSpecial);
    for (short i = 0; i < D_00AF5850; ++i) {
        SlgPixelToCell(cell, D_00AF5040[i*2], D_00AF5040[i*2 + 1]);
        if (g_slgCellActors[cell[0] + cell[1]*22] == g_aiTarget) {
            g_aiStep = 2;
            g_aiReturnStep = 3;
            return;
        }
    }
    g_aiStep = 4;
    g_aiReturnStep = 9;
}

/* After a pull: scroll to itself, then attack (3, then 5). */
void GinkakuAiScrollAfterPull(void) {
    SlgScrollToActor(g_slgActorIndex);
    g_aiStep = 3;
    g_aiReturnStep = 5;
}

/* Scroll to itself, then attack (3, then 6). */
void GinkakuAiScrollForAttack(void) {
    SlgScrollToActor(g_slgActorIndex);
    g_aiStep = 3;
    g_aiReturnStep = 6;
}

/* The attack (mode 2: the special if g_aiSpecial), once the screen is on the actor. */
void GinkakuAiStartAttack(SlgMainState* state) {
    short pos[2];
    if (SlgScrollStep(&g_slgState) == 1) {
        SlgActor* actor = &g_slgState.actors[g_slgActorIndex];
        SlgSnapToCell(pos, (short)(actor->x >> 16), (short)(actor->y >> 16));
        g_slgState.mapX = pos[0];
        g_slgState.mapY = pos[1];
        if (g_aiSpecial == 1) {
            actor->unit.attackKind = ATTACK_SPECIAL;
            g_slgAttackKind = 1;
        } else {
            actor->unit.attackKind = ATTACK_NORMAL;
            g_slgAttackKind = 0;
        }
        g_slgModeStep = 0;
        SlgSetMode(state, 2);
        g_aiStep = g_aiReturnStep;
        g_aiReturnStep = 5;
    }
}

short AiFindAttackPositions(short special);       /* picks a cell to move to (its index in D_00AF5040; 0: none) */

/* The move toward the target (none: 6). */
void GinkakuAiApproachTarget(SlgMainState* state) {
    if (AiFindAttackPositions(g_aiSpecial) == 0) {
        g_aiStep = 6;
        g_aiReturnStep = 5;
        return;
    }
    SlgSetMode(state, 1);
    g_aiStep = g_aiReturnStep;
    g_aiReturnStep = 5;
    g_slgModeStep = 0;
}

/* The end: the turn's end. */
void GinkakuAiEnd(SlgMainState* state) { AiEndTurn(state); }

short GinkakuAiCountNear();

/* Nothing in reach: the defence (7) with the kiai full; the kiai (8) with fewer than three player's units near the
   first actor; else the defence below half its hp, the kiai above. */
void GinkakuAiScrollAndPickMode() {
    short pos[2];
    SlgScrollToActor(g_slgActorIndex);
    SlgActor* actor = &g_slgState.actors[g_slgActorIndex];
    SlgSnapToCell(pos, (short)(actor->x >> 16), (short)(actor->y >> 16));
    g_slgState.mapX = pos[0];
    g_slgState.mapY = pos[1];
    g_aiReturnStep = 5;
    if (actor->unit.maxKiai == actor->unit.kiai) {
        g_aiStep = 7;
        return;
    }
    if ((unsigned short)GinkakuAiCountNear() < 3) {
        g_aiStep = 8;
        return;
    }
    g_aiStep = (actor->unit.hp < (actor->unit.maxHp >> 1)) + 7;
}

/* An actor's member, by the address of its y as an integer (the game's walk over the actors). */
#define ACTOR_BY_Y(at, T, m) (*(T*)((at) - OFFSET_OF(SlgActor, y) + OFFSET_OF(SlgActor, m)))

/* How many actors (field_07 0) stand four cells or nearer to the first actor. */
short GinkakuAiCountNear() {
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
                if (abs(first[1] - cell[1]) + 2*abs(first[0] - cell[0]) <= 4)
                    ++count;
            }
            at += sizeof(SlgActor);
        } while (--n);
    }
    return count;
}

/* A point on the map, in pixels. */
struct AiPos { short x, y; };

/* The defence (mode 10), once the screen is on the actor. */
void GinkakuAiStartDefend(SlgMainState* state) {
    short pos[2];
    if (SlgScrollStep(&g_slgState) == 1) {
        SlgSnapToCell(pos, (short)(g_slgState.actors[g_slgActorIndex].x >> 16), (short)(g_slgState.actors[g_slgActorIndex].y >> 16));
        g_slgState.mapX = pos[0];
        g_slgState.mapY = pos[1];
        g_slgModeStep = 0;
        SlgSetMode(state, 10);
        g_aiStep = g_aiReturnStep;
        g_aiReturnStep = 5;
    }
}

/* The kiai (mode 8), once the screen is on the actor. */
void GinkakuAiStartMode8(SlgMainState* state) {
    short pos[2];
    if (SlgScrollStep(&g_slgState) == 1) {
        SlgSnapToCell(pos, (short)(g_slgState.actors[g_slgActorIndex].x >> 16), (short)(g_slgState.actors[g_slgActorIndex].y >> 16));
        g_slgState.mapX = pos[0];
        g_slgState.mapY = pos[1];
        g_slgModeStep = 0;
        SlgSetMode(state, 8);
        g_aiStep = g_aiReturnStep;
        g_aiReturnStep = 5;
    }
}

int GinkakuHasFreeCellBeside(AiPos* at);
void GinkakuPullBeside(unsigned char actor, AiPos* at);

/* The pull (a free cell beside it, and 81 times in 100): the player's unit with the most hp; then scroll
   and attack (9). Else 6. */
void GinkakuAiPullStrongest(void) {
    AiPos pos;
    unsigned char i, best;
    short max;
    SlgSnapToCell((short*)&pos, (short)(g_slgState.actors[g_slgActorIndex].x >> 16), (short)(g_slgState.actors[g_slgActorIndex].y >> 16));
    if (!GinkakuHasFreeCellBeside(&pos)) {
        g_aiStep = 6;
        return;
    }
    if (SlgRand() % 100 > 80) {
        g_aiStep = 6;
        return;
    }
    max = 0;
    best = 0;
    for (i = 0; i < (unsigned short)g_slgState.actorCount; i++) {
        if (!g_slgState.actors[i].field_07 && g_slgState.actors[i].unit.hp > max) {
            max = g_slgState.actors[i].unit.hp;
            best = i;
        }
    }
    SlgSetEventFlag(g_slgState.actors[best].unitType + 400);
    GinkakuPullBeside(best, &pos);
    g_aiStep = 9;
    g_ginkakuPulled = 1;
}

int GinkakuIsCellFree(AiPos* cell);

/* 1 if one of the four cells beside a point (pixels) is free. */
int GinkakuHasFreeCellBeside(AiPos* at) {
    AiPos cell;
    SlgPixelToCell((short*)&cell, at->x + 48, at->y + 24);
    if (GinkakuIsCellFree(&cell) == 1) return 1;
    SlgPixelToCell((short*)&cell, at->x + 48, at->y - 24);
    if (GinkakuIsCellFree(&cell) == 1) return 1;
    SlgPixelToCell((short*)&cell, at->x - 48, at->y + 24);
    if (GinkakuIsCellFree(&cell) == 1) return 1;
    SlgPixelToCell((short*)&cell, at->x - 48, at->y - 24);
    return GinkakuIsCellFree(&cell) == 1;
}

/* 1 if a cell is free: no actor on it, and its 0x400 clear. */
int GinkakuIsCellFree(AiPos* cell) {
    int i = cell->x + cell->y*22;
    if (g_slgCellActors[i] != 0xffff) return 0;
    return ~(unsigned)g_slgState.mapCells[0][i] >> 10 & 1;
}

void GinkakuPutActorAt(unsigned char actor, short x, short y);

/* Moves an actor to the first free of the four cells beside a point. */
void GinkakuPullBeside(unsigned char actor, AiPos* at) {
    AiPos cell;
    SlgPixelToCell((short*)&cell, at->x + 48, at->y + 24);
    if (GinkakuIsCellFree(&cell) == 1) { GinkakuPutActorAt(actor, at->x + 48, at->y + 24); return; }
    SlgPixelToCell((short*)&cell, at->x + 48, at->y - 24);
    if (GinkakuIsCellFree(&cell) == 1) { GinkakuPutActorAt(actor, at->x + 48, at->y - 24); return; }
    SlgPixelToCell((short*)&cell, at->x - 48, at->y + 24);
    if (GinkakuIsCellFree(&cell) == 1) { GinkakuPutActorAt(actor, at->x - 48, at->y + 24); return; }
    SlgPixelToCell((short*)&cell, at->x - 48, at->y - 24);
    if (GinkakuIsCellFree(&cell) == 1) { GinkakuPutActorAt(actor, at->x - 48, at->y - 24); }
}

/* Puts an actor at a point (pixels): off its cell, on the new one; it becomes the target. */
void GinkakuPutActorAt(unsigned char actor, short x, short y) {
    AiPos cell;
    SlgSnapToCell((short*)&cell, (short)(g_slgState.actors[actor].x >> 16), (short)(g_slgState.actors[actor].y >> 16));
    SlgPixelToCell((short*)&cell, cell.x, cell.y);
    g_slgCellActors[cell.x + cell.y*22] = -1;
    g_slgState.actors[actor].x = x << 16;
    g_slgState.actors[actor].y = y << 16;
    SlgSnapToCell((short*)&cell, (short)(g_slgState.actors[actor].x >> 16), (short)(g_slgState.actors[actor].y >> 16));
    SlgPixelToCell((short*)&cell, cell.x, cell.y);
    g_aiTarget = actor;
    g_slgCellActors[cell.x + cell.y*22] = g_aiTarget;
}

int* AiLineThroughPixels(AiPos* a, AiPos* b);  /* the line through two points: its slope and offset (16.16) */
int SlgFxMul(int a, int b);

/* 1 if an actor stands inside an area of four corners (on or below the first two sides, above the third, on or
   above the fourth: the lines through them). */
int GinkakuIsActorInArea(AiPos* area, short n) {
    AiPos* b = area + 1;
    int* line = AiLineThroughPixels(area, b);
    if (g_slgState.actors[n].y < SlgFxMul(line[0], g_slgState.actors[n].x) + line[1]) return 0;
    AiPos* c = area + 2;
    line = AiLineThroughPixels(b, c);
    if (g_slgState.actors[n].y < SlgFxMul(line[0], g_slgState.actors[n].x) + line[1]) return 0;
    AiPos* d = area + 3;
    line = AiLineThroughPixels(c, d);
    if (g_slgState.actors[n].y > SlgFxMul(line[0], g_slgState.actors[n].x) + line[1]) return 0;
    line = AiLineThroughPixels(d, area);
    return g_slgState.actors[n].y <= SlgFxMul(line[0], g_slgState.actors[n].x) + line[1];
}

short AiPickMoveCell();                     /* picks a cell to move to (its index in D_00AF5040; 0: none) */
extern short g_aiMoveX, g_aiMoveY;       /* the point the move goes to */

/* Without the flag 0x9F: when a player's unit with hp stands in the area, as the first step (aim with the special
   or not, step 1), else a move (to AiPickMoveCell's cell) and 6; with none in the area, the pull (12). Two turns
   after a pull it sets the flag 0x199. */
void GinkakuAiGuardArea(SlgMainState* state) {
    short area[8] = {0x300, 0x1e8, 0x510, 0xd8, 0x780, 0x210, 0x570, 0x312};
    short pos[2];
    short i, r;
    SlgActor* actor;
    if (g_ginkakuPulled && g_ginkakuTurns++ >= 2)
        SlgSetEventFlag(0x199);
    actor = &g_slgState.actors[g_slgActorIndex];
    for (i = 0; i < (unsigned short)*(int*)&g_slgState.actorCount; i++) {   /* (the count read as 32 bits, as the game's code reads it) */
        if (!g_slgState.actors[i].field_07 && g_slgState.actors[i].unit.hp > 0 && GinkakuIsActorInArea((AiPos*)area, i)) {
            if (actor->unit.maxKiai == actor->unit.kiai && actor->unit.maxKiai != 0) {
                AiFindStrikeCells(1);
                for (i = 0; i < D_00AF5850; i++) {
                    unsigned short c;
                    SlgPixelToCell(pos, D_00AF5040[i*2], D_00AF5040[i*2 + 1]);
                    c = g_slgCellActors[pos[0] + 22*pos[1]];
                    if ((short)c != -1 && !g_slgState.actors[c].side) {
                        g_aiSpecial = 1;
                        g_aiStep = 1;
                        return;
                    }
                }
            }
            AiFindStrikeCells(0);
            for (i = 0; i < D_00AF5850; i++) {
                unsigned short c;
                SlgPixelToCell(pos, D_00AF5040[i*2], D_00AF5040[i*2 + 1]);
                c = g_slgCellActors[pos[0] + 22*pos[1]];
                if ((short)c != -1 && !g_slgState.actors[c].field_07) {
                    g_aiSpecial = 0;
                    g_aiStep = 1;
                    return;
                }
            }
            r = AiPickMoveCell();
            if (!r) {
                g_aiStep = 6;
                g_aiReturnStep = 5;
                return;
            }
            g_aiMoveX = D_00AF5040[r*2];
            g_aiMoveY = D_00AF5040[r*2 + 1];
            SlgSetMode(state, 1);
            g_aiStep = 6;
            g_aiReturnStep = 5;
            g_slgModeStep = 0;
            return;
        }
    }
    g_aiStep = 0xc;
}

char AiFindCharacter(char number);           /* the actor of a number (0xFF: none) */

/* The pull (a free cell beside it): the unit of the first character whose flag 0x1AE + its number is set, else the
   player's unit with the most hp; then scroll and attack (9). Else 6. */
void GinkakuAiPull(void) {
    AiPos pos;
    unsigned char best;
    short i, max;
    SlgSnapToCell((short*)&pos, (short)(g_slgState.actors[g_slgActorIndex].x >> 16), (short)(g_slgState.actors[g_slgActorIndex].y >> 16));
    if (!GinkakuHasFreeCellBeside(&pos)) {
        g_aiStep = 6;
        return;
    }
    for (i = 0x1ae; i <= 0x1b4; i++) {
        if (SlgGetEventFlag(i)) {
            best = AiFindCharacter((char)(i + 0x52));
            if (best != 0xff) {
                SlgSetEventFlag(g_slgState.actors[best].unitType + 400);
                GinkakuPullBeside(best, &pos);
                g_aiStep = 9;
                g_ginkakuPulled = 1;
                return;
            }
        }
    }
    max = 0;
    best = 0;
    for (i = 0; i < (unsigned short)*(int*)&g_slgState.actorCount; i++) {   /* (the count read as 32 bits, as the game's code reads it) */
        if (!g_slgState.actors[i].field_07 && g_slgState.actors[i].unit.hp > max) {
            max = g_slgState.actors[i].unit.hp;
            best = (unsigned char)i;
        }
    }
    SlgSetEventFlag(g_slgState.actors[best].unitType + 400);
    GinkakuPullBeside(best, &pos);
    g_aiStep = 9;
    g_ginkakuPulled = 1;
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
int GinkakuAiMode8(SlgMainState* state, SlgActor* actor, SlgModeFlags* flags);

/* Ginkaku's AI task: the modes the AI starts, its steps in mode 80. */
void GinkakuAiRun(SlgMainState* state) {
    switch (state->mode) {
    case 2: {
        int r = AiAttack(state, &g_slgState.actors[g_slgActorIndex], &g_slgFlags);
        if (!r) {
            g_slgActionsDone |= 2;
            SlgSetActorState(&g_slgState.actors[g_slgActorIndex], r);
            g_aiReturnStep = 5;
            SlgSetMode(state, 81);
        }
        break;
    }
    case 1: {
        int r = AiMove(state, &g_slgState.actors[g_slgActorIndex], &g_slgFlags);
        if (!r) {
            g_slgActionsDone |= 1;
            SlgSetActorState(&g_slgState.actors[g_slgActorIndex], r);
            g_aiReturnStep = 5;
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
        int r = GinkakuAiMode8(state, &g_slgState.actors[g_slgActorIndex], (SlgModeFlags*)&g_slgFlags);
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
        g_aiCommand = (char*)&g_ginkakuAiCommand;
        g_ginkakuAiSteps[g_aiStep](state);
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
int GinkakuAiMode8(SlgMainState* state, SlgActor* actor, SlgModeFlags* flags) {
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
