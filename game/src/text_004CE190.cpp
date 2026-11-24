/* 3 functions from 0x004CE190 to 0x004CE3E0: the AI of Iris (4 IRIS: g_unitAiProcs's IrisAiRun; in the battles
   the AI runs her unit in: she keeps away from Ogami) and its two steps (g_irisAiSteps, by g_aiStep). One original
   object: its data is its C's. */
#include "common.h"
#include <stdlib.h>
#include <string.h>
#include "slg.h"


typedef void (*AiStep)(SlgMainState* state);
void IrisAiFlee(SlgMainState* state);
void IrisAiEnd(SlgMainState* state);
AiStep g_irisAiSteps[2] = {
    IrisAiFlee,
    IrisAiEnd,
};

extern char g_slgModeStep;                  /* the mode's own step (g_slgFlags + 2) */
extern char g_slgActionsDone;                  /* what the actor did this turn: 1 moved, 2 attacked, 4 another command */
extern short g_aiScores[256];            /* (text_004BF210's) the reachable cells' distances */
extern short g_aiMoveX, g_aiMoveY;     /* the point the move goes to */
void AiFindMoveCells(void);                /* the cells the actor can move to (D_00AF5040) */
void SlgPixelToCell(short* cell, int x, int y); /* the cell (column, row) of a point in pixels */
void SlgSetMode(SlgMainState* state, unsigned char mode);  /* (text_0046D500: zeroes g_slgModeStep) */

/* The move to the cell it can reach farthest from Ogami's unit (cells: two a column); then the end (1). */
void IrisAiFlee(SlgMainState* state) {
    short ogami[2], cell[2];
    int n;
    short j;
    short i, best, bestj;
    AiFindMoveCells();
    memset(g_aiScores, 0, 0x200);
    i = 0;
    n = SLG_ACTOR_COUNT32;
    for (; i < n; ++i) {
        if (g_slgState.actors[i].unitType == UNIT_OOGAMI) break;
    }
    SlgPixelToCell(ogami, (short)(g_slgState.actors[i].x >> 16), (short)(g_slgState.actors[i].y >> 16));
    j = 0;
    if (D_00AF5850 > 0) {
        do {
            SlgPixelToCell(cell, D_00AF5040[j*2], D_00AF5040[j*2 + 1]);
            g_aiScores[j] = (short)(abs(cell[0] - ogami[0])*2 + abs(cell[1] - ogami[1]));
            ++j;
        } while (j < D_00AF5850);
    }
    j = 0;
    best = 0;
    bestj = 0;
    if (D_00AF5850 > 0) {
        do {
            if (best <= g_aiScores[j]) {
                best = g_aiScores[j];
                bestj = j;
            }
            ++j;
        } while (j < D_00AF5850);
    }
    if (bestj == 0) {
        g_aiStep = 1;
        return;
    }
    g_aiMoveX = D_00AF5040[bestj*2];
    g_aiMoveY = D_00AF5040[bestj*2 + 1];
    SlgSetMode(state, 1);
    g_aiStep = 1;
    g_aiReturnStep = 1;
    g_slgModeStep = 0;
}

void AiEndTurn(SlgMainState*);       /* the common AI's last step: the turn's end */

/* The end: the turn's end. */
void IrisAiEnd(SlgMainState* state) { AiEndTurn(state); }

void SlgRunCommonMode(SlgMainState* state);    /* the other modes' frame (text_0046D500) */
int AiMove(SlgMainState* state, SlgActor* actor, unsigned short* flags);   /* the move's frame */
void SlgSetActorState(SlgActor* actor, int state);
int SlgScrollStep(void* slg);            /* the scroll's frame: 1 once it is over */
void SlgScrollToActor(int actor);           /* starts the screen's scroll to an actor */

/* Iris's AI task: the move it starts, its steps in mode 80. */
void IrisAiRun(SlgMainState* state) {
    switch (state->mode) {
    case 0:
        state->mode = 0x50;
        g_aiStep = 0;
        SlgScrollToActor(g_slgActorIndex);
        break;
    case 1:
        if (!AiMove(state, &g_slgState.actors[g_slgActorIndex], &g_slgFlags)) {
            g_slgActionsDone |= 1;
            SlgSetActorState(&g_slgState.actors[g_slgActorIndex], 0);
            SlgSetMode(state, 0x50);
        }
        SlgScrollStep(&g_slgState);
        break;
    case 80:
        g_irisAiSteps[g_aiStep](state);
        break;
    default:
        SlgRunCommonMode(state);
        break;
    }
}
