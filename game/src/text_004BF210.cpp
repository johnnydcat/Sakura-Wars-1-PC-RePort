/* 65 functions from 0x004BF210 to 0x004C3340: one of the game's original objects (the enemies' AI, its common part;
   its .data from 0x548CC0: three tables of AI steps, no strings).

   An enemy's AI task (region G's g_unitAiProcs, by the unit) runs, at its mode 80, the step g_aiStep of its
   table: g_wakijiAiSteps (WakijiAi: the Wakiji and the Kouma, units 14-19), g_dengekiBakoAiSteps
   (DengekiBakoAi and DengekiBakoAiRun: unit 45, DENGEKI_BAKO), g_satanAiSteps (SatanAi: unit 33, SATAN).
   The steps follow the AI's command (g_aiCommand: an AiCommand of the stage's EnThkNN.DAT, g_aiCommands), which step
   0 (AiStepPickCommand) picks from the stage's change table (EnTabNN.DAT, g_aiChangeTable: by the actor's placement's group)
   by the conditions of EnCndNN.DAT (g_aiConditions, AiTestCondition). The Wakiji's steps: 1-3 test what is in reach
   and where the actor is, 4-5 and 9 pick the actor to attack (g_aiTarget) and the cell to move to (g_aiMoveX/6),
   2 and 11 the wounded ally to help (g_aiAlly), 14-17 and 19-22 move, scroll and attack, 18 ends the turn.
   Satan's: a random attack on a random player unit, or the summoning of three Seimajo units (steps 1-9).
   The helpers: the cells an actor can reach (D_00AF5040, D_00AF5850 of them: AiFindStrikeCells after a move,
   AiFindAttackCells from where it stands, AiFindMoveCells to move to), the walking distances on the map from a start
   (AiFindDistances, a breadth-first search through a ring of cells), the actors' finders, a line through two
   points (AiLineThrough: its slope and offset). A step or task gets the SLG main task's state (SlgMainState), whose
   mode SlgSetMode sets.
   The player units are the actors whose field_07 is 0 (the AI's tests; Satan's step 0 tests SlgActor::side). */
#include "common.h"
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include "gamestate.h"
#include "slg.h"
extern short g_slgCellActors[];         /* the actor on each cell (x + y*22), -1 none (text_004788F0's [88][22]) */
extern int g_slgMapCells2[];                /* a second set of the map's cells, 22 a row (text_00474EF0: 0x800 the cursor
                                         * can't stand there; the low 5 bits the height; text_0046D500 defines it
                                         * over separate globals) */
extern unsigned short g_slgOrderCount;
extern unsigned int g_slgOrder[];       /* the actors' order of play (their indices, in the low 16 bits) */
extern char g_slgModeStep;     /* the mode's own step (SlgSetMode zeroes it) */
extern char g_slgActionsLeft, g_slgActionsDone; /* (unclear: g_slgActionsDone gets 1 a move, 2 an attack, 4 mode 9, 10) */
extern char g_slgAttackKind;     /* 1: the attack is the special */
extern short D_00AF2360;                /* Satan's attack (text_004862C0: 0 none, 1 normal, 2, 3 the criticals) */

/* An AI command (a record of the stage's EnThkNN.DAT, "enemy think data", 20 bytes: g_aiCommand points at one). */
struct AiCommand {
    unsigned char kind;         /* +0x00 1: go into the area, 2: attack what is in reach, 3: both (AiStepCheckCommand) */
    signed char aim;            /* +0x01 what it aims at (AiFindDistances): 0, 1 an actor, 2 a point, 4 an area
                                 * (four points), 6 an area on the ground (four points, their cells' heights added),
                                 * 7 a point (5: unclear) */
    char whom;                  /* +0x02 the actor: 'i' the nearest player unit, 'k' the strongest, 'j' the actor
                                 * itself (a point from it), else a character's number */
    char pad_03;
    short points[8];            /* +0x04 x, y pairs, in pixels */
};
LAYOUT_CHECK(AiCommand, sizeof(AiCommand) == 20 && OFFSET_IS(AiCommand, points, 4));

/* A condition (a record of the stage's EnCndNN.DAT, "enemy jouken data", 20 bytes; AiTestCondition tests it). */
struct AiCondition {
    unsigned char kind;         /* +0x00 */
    char pad_01;
    unsigned char whom;         /* +0x02 'd' (100) every player unit, 'h' (104) the actor itself, else a character */
    char pad_03;
    short args[8];              /* +0x04 x, y pairs (a line), a height, an event flag */
};
LAYOUT_CHECK(AiCondition, sizeof(AiCondition) == 20 && OFFSET_IS(AiCondition, args, 4));

#define AI_COMMAND ((AiCommand*)g_aiCommand)

/* AiFindDistances's ring of cells to visit: 256 (x, y) pairs, g_aiRing (the first), g_aiRingRest ... g_aiRingLast
   (the last), separate globals in the game's data (g_aiQueueHead, g_aiQueueTail point into it). */
#define AI_RING ((short*)&g_aiRing)
#define AI_RING_LAST (&g_aiRingLast)
/* (a cell's x, y pair, short point[2], is copied as one int, as the game's code copies it) */

/* The SLG main task's state (text_0046D500's SlgMainState): what the AI steps and tasks get; its mode is
   SlgSetMode's (1 the move, 2 the attack (g_slgAttackKind 1: the special), 9 the action on g_aiAlly (a heal: unclear),
   10 the defence, 80 the AI's steps, 81 waiting for the actors' destruction (state 15) ...). */

/* A point of the map, 16.16 (AiLineThrough's points and its result: the slope and the offset). */
struct AiPoint { int x, y; };

/* The object's data, in the order the game has it. */
typedef void (*AiStep)(SlgMainState* state);   /* an AI step */
void AiStepPickCommand();
void AiStepCheckTarget();
void AiStepFindWoundedAlly(void);
void AiStepCheckCommand();
void AiStepAttackOrApproach(void);
void AiStepAttackInArea(void);
void func_004C1A50(void);
void func_004C1A60(void);
void func_004C1A70(void);
void AiStepApproachTarget();
void func_004C1E60(void);
void AiStepGoToAlly(SlgMainState* state);
void AiStepAttackFromHere(void);
void func_004C1FD0(void);
void AiStepMove(SlgMainState* state);
void AiStepScrollForMode10(void);
void AiStepStartMode10(SlgMainState* state);
void AiStepScrollForAttack(void);
void AiStepStartAttack(SlgMainState* state);
void AiStepScrollForMode9(void);
void AiStepStartMode9(SlgMainState* state);
void AiEndTurn(SlgMainState* state);
void AiStepMoveToAttack(SlgMainState* state);
void DengekiBakoAiCheck();
void DengekiBakoAiScroll(void);
void DengekiBakoAiEnd(SlgMainState* state);
void DengekiBakoAiAttack(SlgMainState* state);
void SatanAiPickAttack(SlgMainState* state);
void SatanAiScrollToSummon(void);
void SatanAiWaitScroll(void);
void SatanAiSummonFirst(void);
void SatanAiStartFade();
void SatanAiSummonSecond(void);
void SatanAiStartFade2(void);
void SatanAiSummonThird(void);
void SatanAiStartFade3(void);
void SatanAiFadeInLast(void);
void SatanAiEnd(SlgMainState* state);
/* the AI's steps, by g_aiStep: the Wakiji's and Kouma's (WakijiAi), the command DENGEKI_BAKO always follows
   (DengekiBakoAiRun points g_aiCommand at it: aim at the nearest), its steps, Satan's (SatanAi) */
AiStep g_wakijiAiSteps[24] = {
    (AiStep)AiStepPickCommand, (AiStep)AiStepCheckTarget, (AiStep)AiStepFindWoundedAlly, (AiStep)AiStepCheckCommand,
    (AiStep)AiStepAttackOrApproach, (AiStep)AiStepAttackInArea, (AiStep)func_004C1A50, (AiStep)func_004C1A60,
    (AiStep)func_004C1A70, (AiStep)AiStepApproachTarget, (AiStep)func_004C1E60, (AiStep)AiStepGoToAlly,
    (AiStep)AiStepAttackFromHere, (AiStep)func_004C1FD0, (AiStep)AiStepMove, (AiStep)AiStepScrollForMode10,
    (AiStep)AiStepScrollForAttack, (AiStep)AiStepScrollForMode9, (AiStep)AiEndTurn, (AiStep)AiStepMoveToAttack,
    (AiStep)AiStepStartAttack, (AiStep)AiStepStartMode9, (AiStep)AiStepStartMode10, 0};
char g_dengekiBakoAiCommand[20] = {2, 0, 105, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
AiStep g_dengekiBakoAiSteps[4] = {(AiStep)DengekiBakoAiCheck, (AiStep)DengekiBakoAiScroll, (AiStep)DengekiBakoAiAttack,
                                  (AiStep)DengekiBakoAiEnd};
AiStep g_satanAiSteps[11] = {(AiStep)SatanAiPickAttack, (AiStep)SatanAiScrollToSummon, (AiStep)SatanAiWaitScroll, (AiStep)SatanAiSummonFirst,
                             (AiStep)SatanAiStartFade, (AiStep)SatanAiSummonSecond, (AiStep)SatanAiStartFade2, (AiStep)SatanAiSummonThird,
                             (AiStep)SatanAiStartFade3, (AiStep)SatanAiFadeInLast, (AiStep)SatanAiEnd};
char *g_aiCommand = 0;
int g_aiSpecial = 0;                /* set by region G's steps (text_004CA510): attack with the special (unclear) */
AiCommand *g_aiCommands = 0;         /* the stage's commands (EnThkNN.DAT, text_0046D500 loads them) */
int g_aiRing = 0;
short g_aiRingRest[508] = {0}; /* (with g_aiRing before it: AiFindDistances's ring of cells, x, y, to g_aiRingLast) */
short g_aiRingLast = 0;
short g_aiScores[256] = {0};       /* the reachable cells' scores (the step functions pick the best) */
short g_aiStep = 0;
unsigned char *g_aiChangeTable = 0;     /* the stage's change table (EnTabNN.DAT): by group, four (condition, command) */
unsigned short g_aiTarget = 0;     /* the actor the AI attacks (its index; 0xFFFF none) */
int g_aiLine = 0;                  /* AiLineThrough's result: the slope, then (g_aiLineOffset) the offset */
int g_aiLineOffset = 0;
short *g_aiQueueTail = 0;          /* where the ring's next cell goes (g_aiQueueHead: the next to visit) */
AiCondition *g_aiConditions = 0;       /* the stage's conditions (EnCndNN.DAT) */
short g_aiDistances[1936] = {0}; /* the walking distance to each cell (22 a row, 88 rows; -1 not reached, -2 blocked) */
short g_aiReturnStep = 0;
short g_aiAlly = 0;              /* the ally the AI helps (AiStepFindWoundedAlly: a wounded one in reach) */
short g_aiMoveX = 0;              /* the cell the AI moves to (AiMoveToCell) */
short g_aiMoveY = 0;
short *g_aiQueueHead = 0;
int D_00B007EC[3] = {0}; /* (nothing refers to it by its address) */
char g_dengekiBakoAiActive = 0;               /* DENGEKI_BAKO's AI: a target was in reach */
int D_00B007FC[3] = {0}; /* (nothing refers to it by its address) */
unsigned int g_satanFadeFrames = 0;       /* Satan's summoning: the frames a summoned unit fades in */
int D_00B0080C[4] = {0}; /* (nothing refers to it by its address) */
int g_satanSummoned = 0;                /* the actor Satan summoned last (its index) */
int g_satanStepStart = 0;                /* when the summoning's step started (GetGameTime's ms) */
short g_satanWaitFrames = 0;              /* the frames to wait */
int D_00B00828[2] = {0}; /* (nothing refers to it by its address) */
char g_satanAiStarted = 0;               /* Satan's AI: its first turn is over */
int D_00B00834[2] = {0};

/* A member or an element at a byte offset from another (g_slgState.actors[0]'s member, a cell array's first): the game's
   code addresses them so where it computes an offset (an actor's index * 212, a cell's * 2) once and uses it for
   several (an index compiles otherwise). */
template <class T> inline T& AtOffset(T& member, int off) { return *(T*)((char*)&member + off); }

/* What the AI calls (the SLG core's, text_00474EF0 ... text_0047BB40). */
int SlgPixelToCell(short* cell, int x, int y); /* the cell (column, row) at a point (pixels), clamped to the map */
int SlgSnapToCell(short* out, int x, int y); /* a position on the map (pixels) as the cells' grid counts it */
int SlgFindThreatCells(short* point, SlgActor* actor, int mode); /* the cells an actor can attack after a move */
int SlgFindAttackCells(short* point, SlgActor* actor, int mode); /* the cells it can attack from a point */
int SlgFindRangeCells(short* point, short range); /* the cells within range of a point */
int SlgFindMoveCells(short* point, short range); /* the cells it can move to, within range */
int SlgScrollStep(void* slgState); /* the scroll's step: 1 once it has arrived (passed &g_slgState) */
int SlgScrollToActor(int index); /* starts the scroll to an actor */
unsigned int SlgGetEventFlag(unsigned int flag); /* an event flag */
int SlgIsAnyActorInState(unsigned int state); /* 1: an actor is in this state */
int SlgFxMul(int a, int b);
int SlgFxDiv(int a, int b);
int SlgRand(void);
void SlgSetMode(SlgMainState* state, unsigned char mode);
int SlgFindPath(SlgMainState* state, short x, short y);       /* the move to a cell */
char SlgEndAction(unsigned short* slgFlags);                   /* the next mode, at a turn's end (unclear) */
int SlgNewActor(SlgPlacement* placement, short kind);
void SlgPlaceActor(SlgActor* actor, SlgPlacement* placement);   /* (the game passes the placement too) */
void SlgSumUnitValues(SlgUnitData* unit);                          /* the unit's totals (field_14) */
int SlgPlayVoice(int voice);
extern short D_00AEADE8[2];     /* the cell the attack's range is shown around (text_0047BB40's markers) */

/* The cells the acting actor can attack after a move (SlgFindThreatCells's: into D_00AF5040, at most 256); on stage 12
   two cells (1200, 672 and 1248, 696) blocked meanwhile (their 0x400). */
void AiFindStrikeCells(int mode)
{
    short cell[2];
    if (GetSystemData()->slgStage == 11) {
        SlgPixelToCell(cell, 1200, 672);
        g_slgState.mapCells[0][cell[0] + cell[1] * 22] |= 0x400;
        SlgPixelToCell(cell, 1248, 696);
        g_slgState.mapCells[0][cell[0] + cell[1] * 22] |= 0x400;
    }
    SlgSnapToCell(cell, (short)(g_slgState.actors[g_slgActorIndex].x >> 16), (short)(g_slgState.actors[g_slgActorIndex].y >> 16));
    SlgFindThreatCells(cell, &g_slgState.actors[g_slgActorIndex], mode);
    if (GetSystemData()->slgStage == 11) {
        SlgPixelToCell(cell, 1200, 672);
        g_slgState.mapCells[0][cell[0] + cell[1] * 22] &= ~0x400;
        SlgPixelToCell(cell, 1248, 696);
        g_slgState.mapCells[0][cell[0] + cell[1] * 22] &= ~0x400;
    }
    if (D_00AF5850 > 256) D_00AF5850 = 256;
}

/* The cells the acting actor can attack from where it stands (SlgFindAttackCells's; its cell kept in D_00AEADE8). */
void AiFindAttackCells(int mode)
{
    short point[2];
    int off = g_slgActorIndex * 212;
    SlgActor* actor = (SlgActor*)((char*)g_slgState.actors + off);

    SlgSnapToCell(point, (short)(AtOffset(g_slgState.actors[0].x, off) >> 16), (short)(actor->y >> 16));
    SlgSnapToCell(D_00AEADE8, point[0], point[1]);
    SlgFindAttackCells(point, actor, mode);
    if (D_00AF5850 > 0x100) D_00AF5850 = 0x100;
}

/* The cells the acting actor can move to (within its move range, unit.move) that no other actor holds; on
   stage 12 the two cells blocked meanwhile, as AiFindStrikeCells. */
void AiFindMoveCells(void)
{
    short cell[2];
    if (GetSystemData()->slgStage == 11) {
        SlgPixelToCell(cell, 1200, 672);
        g_slgState.mapCells[0][cell[0] + cell[1] * 22] |= 0x400;
        SlgPixelToCell(cell, 1248, 696);
        g_slgState.mapCells[0][cell[0] + cell[1] * 22] |= 0x400;
    }
    SlgSnapToCell(cell, (short)(g_slgState.actors[g_slgActorIndex].x >> 16), (short)(g_slgState.actors[g_slgActorIndex].y >> 16));
    SlgFindMoveCells(cell, g_slgState.actors[g_slgActorIndex].unit.move);
    if (GetSystemData()->slgStage == 11) {
        SlgPixelToCell(cell, 1200, 672);
        g_slgState.mapCells[0][cell[0] + cell[1] * 22] &= ~0x400;
        SlgPixelToCell(cell, 1248, 696);
        g_slgState.mapCells[0][cell[0] + cell[1] * 22] &= ~0x400;
    }
    int kept = 0;
    for (short i = 0; i < D_00AF5850; ++i) {
        ((int*)D_00AF5040)[kept] = ((int*)D_00AF5040)[i];
        SlgPixelToCell(cell, D_00AF5040[i * 2], D_00AF5040[i * 2 + 1]);
        unsigned short id = g_slgCellActors[cell[0] + cell[1] * 22];
        if (id == 0xffff || id == g_slgActorIndex) ++kept;
    }
    D_00AF5850 = kept;
    if (kept > 256) D_00AF5850 = 256;
}

/* The actor of a character that is in play; -1 if none. */
char AiFindCharacter(char character)
{
    int n = *(int*)&g_slgState.actorCount; /* (read as 32 bits, as the game's) */
    for (short i = 0; i < (short)n; ++i) {
        if (g_slgState.actors[i].character == character && g_slgState.actors[i].step != 0xff) return (char)i;
    }
    return -1;
}

void AiFindDistances(int);
void AiFindMoveCells(void);
void AiVisitCell(short, short, short, unsigned);
AiPoint* AiLineThrough(AiPoint*, AiPoint*);
char AiFindStrongest(void);
signed char AiFindNearest();

/* The walking distances on the map (g_aiDistances): from the actor the AI attacks (fromTarget != 0) or from what
   the command aims at (an actor, a point, an area); cells with 0x400 blocked, and (fromTarget == 0) those of the
   other actors whose field_07 is 4. */
void AiFindDistances(int fromTarget)
{
    char found;
    short row;
    short column;
    int x;
    int y;
    int cells;
    short point[2];
    AiPoint a, b;
    int rows;
    /* the four edge lines (slope, offset) as plain scalars: VC6 spills them to the stack */
    int s0, o0, s1, o1, s2, o2, s3, o3;

    y = 0;
    rows = 88;
    do {
        x = 0;
        cells = 22;
        do {
            if ((char)fromTarget == 0) {
                unsigned short id = g_slgCellActors[y * 22 + x];
                if (id != 65535 && (unsigned)id != (int)g_slgActorIndex) {
                    if (g_slgState.actors[id].field_07 == 4) g_aiDistances[y * 22 + x] = -2;
                } else if (g_slgState.mapCells[y][x] & 1024)
                    g_aiDistances[y * 22 + x] = -2;
                else
                    g_aiDistances[y * 22 + x] = -1;
            } else {
                if (g_slgState.mapCells[y][x] & 1024)
                    g_aiDistances[y * 22 + x] = -2;
                else
                    g_aiDistances[y * 22 + x] = -1;
            }
            ++x;
        } while (--cells);
        y++;
    } while (--rows);
    if (GetSystemData()->slgStage == 11) {
        SlgPixelToCell(point, 1200, 672);
        g_aiDistances[point[0] + point[1] * 22] = -2;
        SlgPixelToCell(point, 1248, 696);
        g_aiDistances[point[0] + point[1] * 22] = -2;
    }
    if ((char)fromTarget != 0) {
        int off = (*(unsigned*)&g_aiTarget & 0xffff) * 212; /* (read as 32 bits and masked, as the game's) */
        row = (short)(AtOffset(g_slgState.actors[0].y, off) >> 16);
        column = (short)(AtOffset(g_slgState.actors[0].x, off) >> 16);
        SlgSnapToCell(point, column, row);
        SlgPixelToCell(point, point[0], point[1]);
        g_aiDistances[point[0] + point[1] * 22] = 1;
        g_aiQueueHead = AI_RING;
        g_aiQueueTail = g_aiRingRest;
        g_aiRing = *(int*)point;
    } else {
        switch (AI_COMMAND->aim) {
        case 0:
        case 1:
            if (AI_COMMAND->whom == 'i')
                found = AiFindNearest();
            else if (AI_COMMAND->whom == 'k')
                found = AiFindStrongest();
            else
                found = AiFindCharacter(AI_COMMAND->whom);
            SlgSnapToCell(point, (short)(g_slgState.actors[found].x >> 16), (short)(g_slgState.actors[found].y >> 16));
            SlgPixelToCell(point, point[0], point[1]);
            g_aiQueueHead = AI_RING;
            g_aiQueueTail = g_aiRingRest;
            g_aiDistances[point[0] + point[1] * 22] = 1;
            g_aiRing = *(int*)point;
            break;
        case 2:
            if (AI_COMMAND->whom == 'j') {
                point[0] = (short)(g_slgState.actors[g_slgActorIndex].x >> 16);
                point[1] = (short)(g_slgState.actors[g_slgActorIndex].y >> 16);
                SlgSnapToCell(point, AI_COMMAND->points[0], AI_COMMAND->points[1]);
                SlgPixelToCell(point, point[0], point[1]);
            } else {
                SlgSnapToCell(point, AI_COMMAND->points[0], AI_COMMAND->points[1]);
                SlgPixelToCell(point, point[0], point[1]);
                a.y = ((unsigned char)g_slgMapCells2[point[0] + point[1] * 22] & 31) * 48; /* (a.y: the cell's height) */
                SlgSnapToCell(point, AI_COMMAND->points[0], AI_COMMAND->points[1] + a.y);
                SlgPixelToCell(point, point[0], point[1]);
            }
            g_aiDistances[point[0] + point[1] * 22] = 1;
            g_aiQueueHead = AI_RING;
            g_aiQueueTail = g_aiRingRest;
            g_aiRing = *(int*)point;
            break;
        case 7:
            if (AI_COMMAND->whom == 'j') {
                point[0] = (short)(g_slgState.actors[g_slgActorIndex].x >> 16);
                point[1] = (short)(g_slgState.actors[g_slgActorIndex].y >> 16);
                SlgSnapToCell(point, AI_COMMAND->points[0], AI_COMMAND->points[1]);
                SlgPixelToCell(point, point[0], point[1]);
            } else {
                *(int*)point = *(int*)AI_COMMAND->points;
            }
            g_aiDistances[point[0] + point[1] * 22] = 1;
            g_aiQueueHead = AI_RING;
            g_aiQueueTail = g_aiRingRest;
            g_aiRing = *(int*)point;
            break;
        case 4:
            a.x = AI_COMMAND->points[0] << 16;
            b.x = AI_COMMAND->points[2] << 16;
            a.y = AI_COMMAND->points[1] << 16;
            b.y = AI_COMMAND->points[3] << 16;
            a = *AiLineThrough(&a, &b);
            s0 = a.x;
            o0 = a.y;
            a.x = AI_COMMAND->points[2] << 16;
            b.x = AI_COMMAND->points[4] << 16;
            a.y = AI_COMMAND->points[3] << 16;
            b.y = AI_COMMAND->points[5] << 16;
            a = *AiLineThrough(&a, &b);
            s1 = a.x;
            o1 = a.y;
            a.x = AI_COMMAND->points[4] << 16;
            b.x = AI_COMMAND->points[6] << 16;
            a.y = AI_COMMAND->points[5] << 16;
            b.y = AI_COMMAND->points[7] << 16;
            a = *AiLineThrough(&a, &b);
            s2 = a.x;
            o2 = a.y;
            a.x = AI_COMMAND->points[6] << 16;
            b.x = AI_COMMAND->points[0] << 16;
            a.y = AI_COMMAND->points[7] << 16;
            b.y = AI_COMMAND->points[1] << 16;
            a = *AiLineThrough(&a, &b);
            s3 = a.x;
            o3 = a.y;
            g_aiQueueTail = AI_RING;
            g_aiQueueHead = AI_RING;
            row = 0;
            do {
                column = 0;
                do {
                    if ((row > SlgFxMul(s0, column) + o0) && (row > SlgFxMul(s1, column) + o1) &&
                        (row < SlgFxMul(s2, column) + o2) && (row < SlgFxMul(s3, column) + o3)) {
                        point[0] = column;
                        point[1] = row;
                        g_aiDistances[row * 22 + column] = 1;
                        *(int*)g_aiQueueTail = *(int*)point;
                        g_aiQueueTail += 2;
                    }
                    column++;
                } while (column < 22);
                row++;
            } while (row < 88);
            break;
        case 6:
            SlgPixelToCell(point, AI_COMMAND->points[0], AI_COMMAND->points[1]);
            a.y = ((unsigned char)g_slgMapCells2[point[0] + point[1] * 22] & 31) * 48;
            SlgPixelToCell(point, AI_COMMAND->points[0], AI_COMMAND->points[1] + a.y);
            a.x = point[0] << 16;
            a.y = point[1] << 16;
            SlgPixelToCell(point, AI_COMMAND->points[2], AI_COMMAND->points[3]);
            b.y = ((unsigned char)g_slgMapCells2[point[0] + point[1] * 22] & 31) * 48;
            SlgPixelToCell(point, AI_COMMAND->points[2], AI_COMMAND->points[3] + b.y);
            b.x = point[0] << 16;
            b.y = point[1] << 16;
            a = *AiLineThrough(&a, &b);
            s0 = a.x;
            o0 = a.y;
            a = b;
            SlgPixelToCell(point, AI_COMMAND->points[4], AI_COMMAND->points[5]);
            b.y = ((unsigned char)g_slgMapCells2[point[0] + point[1] * 22] & 31) * 48;
            SlgPixelToCell(point, AI_COMMAND->points[4], AI_COMMAND->points[5] + b.y);
            b.x = point[0] << 16;
            b.y = point[1] << 16;
            a = *AiLineThrough(&a, &b);
            s1 = a.x;
            o1 = a.y;
            a = b;
            SlgPixelToCell(point, AI_COMMAND->points[6], AI_COMMAND->points[7]);
            b.y = ((unsigned char)g_slgMapCells2[point[0] + point[1] * 22] & 31) * 48;
            SlgPixelToCell(point, AI_COMMAND->points[6], AI_COMMAND->points[7] + b.y);
            b.x = point[0] << 16;
            b.y = point[1] << 16;
            a = *AiLineThrough(&a, &b);
            s2 = a.x;
            o2 = a.y;
            a = b;
            SlgPixelToCell(point, AI_COMMAND->points[0], AI_COMMAND->points[1]);
            b.y = ((unsigned char)g_slgMapCells2[point[0] + point[1] * 22] & 31) * 48;
            SlgPixelToCell(point, AI_COMMAND->points[0], AI_COMMAND->points[1] + b.y);
            b.x = point[0] << 16;
            b.y = point[1] << 16;
            a = *AiLineThrough(&a, &b);
            s3 = a.x;
            o3 = a.y;
            g_aiQueueTail = AI_RING;
            g_aiQueueHead = AI_RING;
            for (row = 0; row < 88; row++) {
                for (column = 0; column < 22; column++) {
                    if ((row * 0x10000 >= SlgFxMul(s0, column * 0x10000) + o0) &&
                        (row * 0x10000 >= SlgFxMul(s1, column * 0x10000) + o1) &&
                        (row * 0x10000 <= SlgFxMul(s2, column * 0x10000) + o2) &&
                        (row * 0x10000 <= SlgFxMul(s3, column * 0x10000) + o3)) {
                        point[0] = column;
                        point[1] = row;
                        g_aiDistances[row * 22 + column] = 1;
                        *(int*)g_aiQueueTail = *(int*)point;
                        g_aiQueueTail += 2;
                    }
                }
            }
            break;
        }
    }
    while (1) {
        if (g_aiQueueTail == g_aiQueueHead) break;
        *(int*)point = *(int*)g_aiQueueHead;
        if (g_aiQueueHead == AI_RING_LAST)
            g_aiQueueHead = AI_RING;
        else
            g_aiQueueHead += 2;
        int index = point[0] + point[1] * 22;
        short distance = g_aiDistances[index] + 1;
        unsigned height = (unsigned char)g_slgState.mapCells[0][index] & 31;
        if (point[1] & 1) {
            AiVisitCell(point[0], point[1] - 1, distance, height);
            AiVisitCell(point[0], point[1] + 1, distance, height);
            AiVisitCell(point[0] + 1, point[1] + 1, distance, height);
            AiVisitCell(point[0] + 1, point[1] - 1, distance, height);
        } else {
            AiVisitCell(point[0] - 1, point[1] - 1, distance, height);
            AiVisitCell(point[0] - 1, point[1] + 1, distance, height);
            AiVisitCell(point[0], point[1] + 1, distance, height);
            AiVisitCell(point[0], point[1] - 1, distance, height);
        }
    }
}

/* Gives a cell the distance `distance` from a neighbour of height `from`, and queues it, unless it is blocked, too
   high to climb (one step up for an actor whose field_07 is 2, but Kage and the Samurai; two for the others), off
   the map or already nearer. */
void AiVisitCell(short x, short y, short distance, unsigned from)
{
    int index = x + y * 22;
    short v = g_aiDistances[index];
    if (v == -2) return;
    int off = (short)g_slgActorIndex * 212;
    if (AtOffset(g_slgState.actors[0].field_07, off) == 2 && AtOffset(g_slgState.actors[0].unitType, off) != UNIT_KAGE &&
        AtOffset(g_slgState.actors[0].unitType, off) != UNIT_SAMURAI) {
        if ((unsigned)((g_slgState.mapCells[0][index] & 31) + 1) <= (from & 0xffff)) return;
    } else {
        if ((unsigned)((g_slgState.mapCells[0][index] & 31) + 2) <= (from & 0xffff)) return;
    }
    if (x < 0 || x >= 22) return;
    if (y < 0 || y >= 88) return;
    if (v != -1 && v <= distance) return;
    g_aiDistances[index] = distance;
    g_aiQueueTail[0] = x;
    g_aiQueueTail[1] = y;
    if (g_aiQueueTail == AI_RING_LAST) {
        g_aiQueueTail = AI_RING;
    } else
        g_aiQueueTail += 2;
}

/* The player unit with the most hit points (the command's 'k'). */
char AiFindStrongest(void)
{
    char best = 0;
    short mostHp = 0;
    char i = 0;
    if ((int)SLG_ACTOR_COUNT32 > 0) {
        int index = 0;
        do {
            if (g_slgState.actors[index].field_07 == 0) {
                short hp = g_slgState.actors[index].unit.hp;
                if (hp > mostHp) {
                    mostHp = hp;
                    best = i;
                }
            }
            ++i;
            index = i;
        } while (index < (int)SLG_ACTOR_COUNT32);
    }
    return best;
}

/* The player unit nearest the acting actor (the command's 'i'; columns count twice). */
signed char AiFindNearest()
{
    signed char best = 0;
    short from[2], cell[2];
    unsigned short distance = 100;
    SlgSnapToCell(from, (short)(g_slgState.actors[g_slgActorIndex].x >> 16), (short)(g_slgState.actors[g_slgActorIndex].y >> 16));
    SlgPixelToCell(from, from[0], from[1]);
    signed char i = 0;
    if ((unsigned short)g_slgState.actorCount > 0) {
        do {
            if (g_slgState.actors[i].field_07 == 0 && g_slgState.actors[i].step != 255) {
                SlgPixelToCell(cell, (short)(g_slgState.actors[i].x >> 16), (short)(g_slgState.actors[i].y >> 16));
                int dx = abs(cell[0] - from[0]);
                int dy = abs(cell[1] - from[1]);
                if (distance > dy + dx * 2) {
                    distance = dy + dx * 2;
                    best = i;
                }
            }
            ++i;
        } while (i < (int)SLG_ACTOR_COUNT32);
    }
    return best;
}

/* The line through two points (16.16): its slope and offset in g_aiLine (a vertical one: its x, offset 0). */
AiPoint* AiLineThrough(AiPoint* a, AiPoint* b)
{
    int dx = a->x - b->x;
    if (dx != 0) {
        g_aiLine = SlgFxDiv(dx, a->y - b->y);
        g_aiLineOffset = a->y - SlgFxMul(g_aiLine, a->x);
        return (AiPoint*)&g_aiLine;
    }
    g_aiLine = a->x;
    g_aiLineOffset = 0;
    return (AiPoint*)&g_aiLine;
}

/* The move cell nearest (walking) what the command aims at: the cells' scores (20 - distance) * 5, -1000 out of
   reach; its index in D_00AF5040. */
short AiPickMoveCell()
{
    short cell[2];
    short best = 0;
    AiFindDistances(0);
    AiFindMoveCells();
    short i = 0;
    if (D_00AF5850 > 0) {
        do {
            SlgPixelToCell(cell, D_00AF5040[i * 2], D_00AF5040[i * 2 + 1]);
            short distance = g_aiDistances[cell[0] + cell[1] * 22];
            if (distance == -2 || distance == -1)
                g_aiScores[i] = -1000;
            else
                g_aiScores[i] = (20 - distance) * 5;
            i++;
        } while (i < D_00AF5850);
    }
    short max = -1000;
    for (short j = 0; j < D_00AF5850; j++) {
        short v = g_aiScores[j];
        if (max < v) {
            max = v;
            best = j;
        }
    }
    return best;
}

/* The cells (of the first 128 the acting actor can move to, free and in walking reach of the actor it attacks) it
   can attack that actor from (with the attack `mode`), at most 32: scored by how near the actor they are (columns
   count twice); the best into g_aiMoveX, g_aiMoveY. Returns how many. */
short AiFindAttackPositions(int mode)
{
    short cell[2], from[2];
    short j;
    short best_i = 0;
    short at[2];
    int left;
    short found[64];
    short moves[256];
    int i;
    short count;
    short n;
    short k;
    short best = -1000;
    int y, index, dx, dy;
    AiFindDistances(1);
    AiFindMoveCells();
    count = (short)D_00AF5850;
    if (count > 0x80) count = 0x80;
    {
        int *src = (int*)D_00AF5040, *dst = (int*)moves;
        for (short copy = count; copy > 0; --copy) *dst++ = *src++;
    }
    SlgSnapToCell(from, (short)(g_slgState.actors[g_slgActorIndex].x >> 16), (short)(g_slgState.actors[g_slgActorIndex].y >> 16));
    SlgPixelToCell(from, from[0], from[1]);
    SlgActor* actor = &g_slgState.actors[g_slgActorIndex];
    n = 0;
    if (count > 0) {
        short* point = moves;
        left = count;
        do {
            y = point[1];
            SlgSnapToCell(cell, point[0], y);
            SlgPixelToCell(at, cell[0], cell[1]);
            index = (at[0] + at[1] * 22) * 2;
            if ((unsigned short)AtOffset(g_slgCellActors[0], index) == 65535 &&
                (unsigned short)AtOffset(g_aiDistances[0], index) != 65534 &&
                (unsigned short)AtOffset(g_aiDistances[0], index) != 65535) {
                SlgFindAttackCells(cell, actor, mode);
                if (D_00AF5850 > 0x100) D_00AF5850 = 0x100;
                j = 0;
                if (D_00AF5850 > 0) {
                    do {
                        SlgPixelToCell(cell, D_00AF5040[j * 2], D_00AF5040[j * 2 + 1]);
                        index = cell[0] + cell[1] * 22;
                        if (g_slgCellActors[index] == (short)g_aiTarget) {
                            for (k = 0; k < n; ++k)
                                if (found[k * 2] == point[0] && found[k * 2 + 1] == point[1]) goto next;
                            {
                                *(int*)(found + n * 2) = *(int*)point;
                                SlgPixelToCell(cell, point[0], y);
                                dx = abs(cell[0] - from[0]);
                                dy = abs(cell[1] - from[1]);
                                g_aiScores[n] = (short)(((10 - dx) * 2 - dy) * 5);
                                ++n;
                                if (n > 0x20) n = 0;
                            }
                        }
                    next:;
                    } while (++j < D_00AF5850);
                }
            }
            point += 2;
        } while (--left);
    }
    for (i = 0, best = -1000; (short)i < n; ++i)
        if (best < g_aiScores[i]) {
            best = g_aiScores[i];
            best_i = i;
        }
    g_aiMoveX = found[best_i * 2];
    g_aiMoveY = found[best_i * 2 + 1];
    return n;
}

/* As AiFindAttackPositions, the cells next to the ally the AI helps (g_aiAlly), from all the cells it can move to. */
short AiFindCellsNextToAlly()
{
    short cell[2], from[2];
    short j;
    short best_i = 0;
    short at[2];
    int left;
    short found[64];
    short moves[256];
    int i;
    short count;
    short n;
    short k;
    short best = -1000;
    int x, y, index, dx, dy;
    AiFindDistances(0);
    AiFindMoveCells();
    count = (short)D_00AF5850;
    if (count > 0) {
        int *src = (int*)D_00AF5040, *dst = (int*)moves;
        for (short copy = count; copy > 0; --copy) *dst++ = *src++;
    }
    SlgActor* actor = &g_slgState.actors[g_slgActorIndex];
    SlgSnapToCell(from, (short)(actor->x >> 16), (short)(actor->y >> 16));
    SlgPixelToCell(from, from[0], from[1]);
    n = 0;
    if (count > 0) {
        short* point = moves;
        left = count;
        do {
            y = point[1];
            SlgSnapToCell(cell, point[0], y);
            SlgPixelToCell(at, cell[0], cell[1]);
            index = (at[0] + at[1] * 22) * 2;
            if ((unsigned short)AtOffset(g_slgCellActors[0], index) == 65535 &&
                (unsigned short)AtOffset(g_aiDistances[0], index) != 65534 &&
                (unsigned short)AtOffset(g_aiDistances[0], index) != 65535) {
                SlgFindRangeCells(cell, 1);
                j = 0;
                if (D_00AF5850 > 0) {
                    do {
                        SlgPixelToCell(cell, D_00AF5040[j * 2], D_00AF5040[j * 2 + 1]);
                        index = cell[0] + cell[1] * 22;
                        if (g_slgCellActors[index] == g_aiAlly) {
                            for (k = 0; k < n; ++k)
                                if (found[k * 2] == point[0] && found[k * 2 + 1] == point[1]) goto next;
                            {
                                *(int*)(found + n * 2) = *(int*)point;
                                SlgPixelToCell(cell, point[0], y);
                                dx = abs(cell[0] - from[0]);
                                dy = abs(cell[1] - from[1]);
                                g_aiScores[n] = (short)(((10 - dx) * 2 - dy) * 5);
                                ++n;
                            }
                        }
                    next:;
                    } while (++j < D_00AF5850);
                }
            }
            point += 2;
        } while (--left);
    }
    for (i = 0, best = -1000; (short)i < n; ++i)
        if (best < g_aiScores[i]) {
            best = g_aiScores[i];
            best_i = i;
        }
    g_aiMoveX = found[best_i * 2];
    g_aiMoveY = found[best_i * 2 + 1];
    return n;
}

/* The move cell nearest the player units: each adds 7 - its distance (columns count twice; 7 when farther); the
   last of the best. */
short AiPickCellNearPlayers()
{
    short best = 0;
    AiFindMoveCells();
    memset(g_aiScores, 0, 512);
    short i = 0;
    if (i < (unsigned short)SLG_ACTOR_COUNT32) {
        do {
            if (!g_slgState.actors[i].field_07) {
                short at[2], cell[2];
                SlgPixelToCell(at, (short)(g_slgState.actors[i].x >> 16), (short)(g_slgState.actors[i].y >> 16));
                for (short j = 0; j < D_00AF5850; ++j) {
                    SlgPixelToCell(cell, D_00AF5040[j * 2], D_00AF5040[j * 2 + 1]);
                    int weight = 7 - (short)(abs(cell[0] - at[0]) * 2 + abs(cell[1] - at[1]));
                    if (weight < 0) weight = 7;
                    g_aiScores[j] += weight;
                }
            }
            ++i;
        } while (i < (unsigned short)SLG_ACTOR_COUNT32);
    }
    short k = 0;
    short high = 0;
    for (; k < D_00AF5850; ++k)
        if (high <= g_aiScores[k]) {
            high = g_aiScores[k];
            best = k;
        }
    return best;
}

int AiTestCondition(unsigned char condition);

/* Step 0: picks the command. The change table's entry of the actor's group (its placement's) is four (condition,
   command) pairs: the first whose condition fails gives the command. */
void AiStepPickCommand()
{
    ++g_aiStep;
    /* (the group read signed and masked, as the game's) */
    int group = (unsigned int)(signed char)g_slgState.mapData->units[g_slgState.actors[g_slgActorIndex].kind].group & 255u;
    unsigned char* rule = g_aiChangeTable + group * 8;
    int r;
    do {
        r = AiTestCondition(*rule);
        if (r) rule += 2;
    } while (r);
    g_aiCommand = (char*)&g_aiCommands[rule[1]];
}

/* Tests a condition (its index in g_aiConditions): 1, 2 the actor is down (hp <= 0); 3, 4 it is hurt; 5, 6 (12, 13:
   the points on the ground, their cells' heights added) a player unit is above, below a line; 9 an event flag;
   11 a player unit stands as high as args[0]; 0 never. */
int AiTestCondition(unsigned char condition)
{
    AiPoint a, b;
    short i;
    AiCondition* c = &g_aiConditions[condition];
    SlgCell& cell = *(SlgCell*)&condition;   /* (cases 12, 13: the cells are kept in the parameter's slot, as the game's code keeps them) */
    switch (c->kind) {

    case 1:
    case 2: condition = (unsigned char)AiFindCharacter(c->whom); return g_slgState.actors[condition].unit.hp <= 0;
    case 3:
    case 4:
        if (c->whom == 104)
            condition = (unsigned char)g_slgActorIndex;
        else
            condition = (unsigned char)AiFindCharacter(c->whom);
        return g_slgState.actors[condition].unit.hp < g_slgState.actors[condition].unit.maxHp;
    case 5:
        if (c->whom == 100) {
            a.x = c->args[0] << 16;
            b.x = c->args[2] << 16;
            a.y = c->args[1] << 16;
            b.y = c->args[3] << 16;
            a = *AiLineThrough(&a, &b);
            int slope = a.x, offset = a.y;
            for (i = 0; i < (unsigned short)SLG_ACTOR_COUNT32; ++i) {
                if (AtOffset(g_slgState.actors[0].field_07, i * 212) == 0 &&
                    g_slgState.actors[i].y < SlgFxMul(slope, g_slgState.actors[i].x) + offset)
                    return 1;
            }
            return 0;
        }
        break;
    case 6:
        if (c->whom == 100) {
            a.x = c->args[0] << 16;
            b.x = c->args[2] << 16;
            a.y = c->args[1] << 16;
            b.y = c->args[3] << 16;
            a = *AiLineThrough(&a, &b);
            int slope = a.x, offset = a.y;
            for (i = 0; i < (unsigned short)SLG_ACTOR_COUNT32; ++i) {
                if (AtOffset(g_slgState.actors[0].field_07, i * 212) == 0 &&
                    g_slgState.actors[i].y > SlgFxMul(slope, g_slgState.actors[i].x) + offset)
                    return 1;
            }
            return 0;
        }
        break;
    case 12:
        if (c->whom == 100) {
            SlgPixelToCell((short*)&cell, c->args[0], c->args[1]);
            a.y = ((unsigned char)g_slgMapCells2[cell.x + cell.y * 22] & 31) * 0x300000;
            a.y += c->args[1] << 16;
            SlgPixelToCell((short*)&cell, c->args[2], c->args[3]);
            b.y = ((unsigned char)g_slgMapCells2[cell.x + cell.y * 22] & 31) * 0x300000;
            b.y += c->args[3] << 16;
            a.x = c->args[0] << 16;
            b.x = c->args[2] << 16;
            a = *AiLineThrough(&a, &b);
            int slope = a.x, offset = a.y;
            for (i = 0; i < (unsigned short)SLG_ACTOR_COUNT32; ++i) {
                if (AtOffset(g_slgState.actors[0].field_07, i * 212) == 0 &&
                    g_slgState.actors[i].y < SlgFxMul(slope, g_slgState.actors[i].x) + offset)
                    return 1;
            }
            return 0;
        }
        break;
    case 13:
        if (c->whom == 100) {
            SlgPixelToCell((short*)&cell, c->args[0], c->args[1]);
            a.y = ((unsigned char)g_slgMapCells2[cell.x + cell.y * 22] & 31) * 0x300000;
            a.y += c->args[1] << 16;
            SlgPixelToCell((short*)&cell, c->args[2], c->args[3]);
            b.y = ((unsigned char)g_slgMapCells2[cell.x + cell.y * 22] & 31) * 0x300000;
            b.y += c->args[3] << 16;
            a.x = c->args[0] << 16;
            b.x = c->args[2] << 16;
            a = *AiLineThrough(&a, &b);
            int slope = a.x, offset = a.y;
            for (i = 0; i < (unsigned short)SLG_ACTOR_COUNT32; ++i) {
                if (AtOffset(g_slgState.actors[0].field_07, i * 212) == 0 &&
                    g_slgState.actors[i].y > SlgFxMul(slope, g_slgState.actors[i].x) + offset)
                    return 1;
            }
            return 0;
        }
        break;
    case 9: return SlgGetEventFlag(c->args[0]);
    case 11:
        if (c->whom == 100) {
            /* (the cell read volatile: steering) */
            for (i = 0; i < (unsigned short)SLG_ACTOR_COUNT32; ++i)
                if (AtOffset(g_slgState.actors[0].field_07, i * 212) == 0 &&
                    (unsigned short)(*(volatile int*)&g_slgState.actors[i].cell & 31) >= (unsigned short)c->args[0])
                    return 1;
        }
        break;
    case 0: return 0;
    }
    return 0;
}

/* Step 1: on to step 2; to step 9 if the command aims at an actor (aim 0) and that actor is in reach. */
void AiStepCheckTarget()
{
    short cell[2];
    if (AI_COMMAND->aim) {
        g_aiStep = 2;
        return;
    }
    g_aiStep = 2;
    AiFindStrikeCells(0);
    char c = AI_COMMAND->whom;
    if (c == 'i')
        c = AiFindNearest();
    else if (c == 'k')
        c = AiFindStrongest();
    else
        c = AiFindCharacter(AI_COMMAND->whom);
    short id = c;
    for (short i = 0; i < D_00AF5850; ++i) {
        SlgPixelToCell(cell, D_00AF5040[i * 2], D_00AF5040[i * 2 + 1]);
        short n = g_slgCellActors[cell[1] * 22 + cell[0]];
        if (n != -1 && n == id) {
            g_aiStep = 9;
            return;
        }
    }
}

/* Step 2 (on to 3): an actor that helps (unit.heals > 0) looks for allies (field_07 1 or 2) within its move
   range + 1 under a quarter of their hit points: to step 11 if there are; the one to help (g_aiAlly) by its type
   (OOZUTU and SANDAN first, then HINAWA and EKISYA, then ASHIGARU and KAGIZUME, the weakest of each), the first of
   field_07 2 before them, else itself. */
void AiStepFindWoundedAlly(void)
{
    short cell[2];
    unsigned short list[16];
    short n, i, k, best;
    ++g_aiStep;
    g_aiAlly = 0;
    SlgActor* actor = &g_slgState.actors[g_slgActorIndex];
    if (actor->unit.heals > 0) {
        SlgSnapToCell(cell, (short)(actor->x >> 16), (short)(actor->y >> 16));
        SlgFindRangeCells(cell, actor->unit.move + 1);
        n = 0;
        for (i = 0; i < D_00AF5850; ++i) {
            SlgPixelToCell(cell, D_00AF5040[i * 2], D_00AF5040[i * 2 + 1]);
            unsigned short id = g_slgCellActors[cell[0] + cell[1] * 22];
            if (id != 0xffff) {
                SlgActor* q = &g_slgState.actors[id];
                if ((q->field_07 == 1 || q->field_07 == 2) && q->unit.maxHp > q->unit.hp * 4) {
                    list[n++] = id;
                    g_aiStep = 11;
                    if (n >= 16) break;
                }
            }
        }
        if (n != 0) {
            for (k = 0; k < n; ++k)
                if ((&g_slgState.actors[list[k]])->field_07 == 2) {
                    g_aiAlly = list[k];
                    return;
                }
            best = 100;
            g_aiAlly = 0;
            for (k = 0; k < n; ++k) {
                unsigned short id = list[k];
                SlgActor* q = &g_slgState.actors[id];
                if (q->unitType == UNIT_OOZUTU || q->unitType == UNIT_SANDAN) {
                    short hp = q->unit.hp;
                    if (hp < best) {
                        best = hp;
                        g_aiAlly = id;
                    }
                }
            }
            if (g_aiAlly != 0) return;
            for (k = 0; k < n; ++k) {
                unsigned short id = list[k];
                SlgActor* q = &g_slgState.actors[id];
                if (q->unitType == UNIT_HINAWA || q->unitType == UNIT_EKISYA) {
                    short hp = q->unit.hp;
                    if (hp < best) {
                        best = hp;
                        g_aiAlly = id;
                    }
                }
            }
            if (g_aiAlly != 0) return;
            for (k = 0; k < n; ++k) {
                unsigned short id = list[k];
                SlgActor* q = &g_slgState.actors[id];
                if (q->unitType == UNIT_ASHIGARU || q->unitType == UNIT_KAGIZUME) {
                    short hp = q->unit.hp;
                    if (hp < best) {
                        best = hp;
                        g_aiAlly = id;
                    }
                }
            }
            g_aiAlly = g_slgActorIndex;
        }
    }
}

/* AiLineThrough of two points in pixels. */
AiPoint* AiLineThroughPixels(short* a, short* b)
{
    AiPoint from;
    AiPoint to;
    from.x = a[0] << 16;
    from.y = a[1] << 16;
    to.x = b[0] << 16;
    to.y = b[1] << 16;
    return AiLineThrough(&from, &to);
}

/* 1: the acting actor is inside the area of four points (pixels: x, y pairs). */
int AiIsInArea(short* points)
{
    AiPoint* line = AiLineThroughPixels(points, points + 2);
    if (g_slgState.actors[g_slgActorIndex].y < SlgFxMul(line->x, g_slgState.actors[g_slgActorIndex].x) + line->y) return 0;
    line = AiLineThroughPixels(points + 2, points + 4);
    if (g_slgState.actors[g_slgActorIndex].y > SlgFxMul(line->x, g_slgState.actors[g_slgActorIndex].x) + line->y) return 0;
    line = AiLineThroughPixels(points + 4, points + 6);
    if (g_slgState.actors[g_slgActorIndex].y > SlgFxMul(line->x, g_slgState.actors[g_slgActorIndex].x) + line->y) return 0;
    line = AiLineThroughPixels(points + 6, points);
    return g_slgState.actors[g_slgActorIndex].y >= SlgFxMul(line->x, g_slgState.actors[g_slgActorIndex].x) + line->y;
}

/* Step 3: an attacking command (kind 2, 3) with a player unit in reach: step 9; a moving one (1, 3) already in
   its area (aim 4; 6 on the ground; 5 always): step 5; else step 4. */
void AiStepCheckCommand()
{
    short cell[2], points[8];
    if (AI_COMMAND->kind == 2 || AI_COMMAND->kind == 3) {
        AiFindStrikeCells(0);
        for (short i = 0; i < D_00AF5850; ++i) {
            SlgPixelToCell(cell, D_00AF5040[i * 2], D_00AF5040[i * 2 + 1]);
            unsigned short id = g_slgCellActors[cell[0] + cell[1] * 22];
            if (id != 65535 && !AtOffset(g_slgState.actors[0].field_07, id * 212)) {
                g_aiStep = 9;
                return;
            }
        }
    }
    if (AI_COMMAND->kind == 1 || AI_COMMAND->kind == 3) {
        switch (AI_COMMAND->aim) {
        case 4: {
            int inside = AiIsInArea(AI_COMMAND->points);
            g_aiStep = 5;
            if (inside) return;
            break;
        }
        case 5: g_aiStep = 5; return;
        case 6:
            SlgPixelToCell(cell, AI_COMMAND->points[0], AI_COMMAND->points[1]);
            points[1] = ((unsigned)g_slgMapCells2[cell[0] + cell[1] * 22] & 31) * 48;
            points[1] += AI_COMMAND->points[1];
            points[0] = AI_COMMAND->points[0];
            SlgPixelToCell(cell, AI_COMMAND->points[2], AI_COMMAND->points[3]);
            points[3] = ((unsigned)g_slgMapCells2[cell[0] + cell[1] * 22] & 31) * 48;
            points[3] += AI_COMMAND->points[3];
            points[2] = AI_COMMAND->points[2];
            SlgPixelToCell(cell, AI_COMMAND->points[4], AI_COMMAND->points[5]);
            points[5] = ((unsigned)g_slgMapCells2[cell[0] + cell[1] * 22] & 31) * 48;
            points[5] += AI_COMMAND->points[5];
            points[4] = AI_COMMAND->points[4];
            SlgPixelToCell(cell, AI_COMMAND->points[6], AI_COMMAND->points[7]);
            points[7] = ((unsigned)g_slgMapCells2[cell[0] + cell[1] * 22] & 31) * 48;
            points[7] += AI_COMMAND->points[7];
            points[6] = AI_COMMAND->points[6];
            if (AiIsInArea(points)) {
                g_aiStep = 5;
                return;
            }
            break;
        }
    }
    g_aiStep = 4;
}

void AiPickTarget();

/* Step 4: a player unit in reach from where it stands: attack it (step 16, then 10); else move to the cell
   AiPickMoveCell picks (step 14, then 16 if a player unit is in reach from there, else 18). */
void AiStepAttackOrApproach(void)
{
    int cell;
    AiFindAttackCells(0);
    AiPickTarget();
    if (g_aiTarget != 0xffff) {
        g_aiStep = 16;
        g_aiReturnStep = 10;
        return;
    }
    cell = ((int*)D_00AF5040)[AiPickMoveCell()];
    SlgFindAttackCells((short*)&cell, &g_slgState.actors[g_slgActorIndex], 0);
    AiPickTarget();
    g_aiStep = 14;
    g_aiReturnStep = 16;
    if (g_aiTarget == 0xffff) g_aiReturnStep = 18;
}

/* Step 5: in its area: attack a player unit in reach (16, then 15), else wait (14, then 18). */
void AiStepAttackInArea(void)
{
    AiFindAttackCells(0);
    AiPickTarget();
    if (g_aiTarget == 0xffff) {
        g_aiStep = 14;
        g_aiReturnStep = 18;
        return;
    }
    g_aiStep = 16;
    g_aiReturnStep = 15;
}

void func_004C1A50(void) {}

void func_004C1A60(void) {}

void func_004C1A70(void)
{
    g_aiStep = 14;
    g_aiReturnStep = 18;
}

/* Picks the actor to attack (g_aiTarget, 0xFFFF none) among the player units on the cells found: the one the
   command names (aim 0), else the weakest under 30 hit points, else the first of character 0 (Ogami), else the
   nearest. */
void AiPickTarget()
{
    short cell[2], from[2], targets[8] = {-1, -1, -1, -1, -1, -1, -1, -1};
    unsigned short n = 0;
    short i = 0;
    for (i = 0; i < D_00AF5850; ++i) {
        SlgPixelToCell(cell, D_00AF5040[i * 2], D_00AF5040[i * 2 + 1]);
        unsigned short id = g_slgCellActors[cell[0] + cell[1] * 22];
        if (id != 0xffff && !AtOffset(g_slgState.actors[0].field_07, id * 212)) {
            unsigned short j;
            for (j = 0; j < n; ++j)
                if (targets[j] == id) goto next;
            targets[n++] = id;
        next:;
        }
    }
    if (n == 0) {
        g_aiTarget = 0xffff;
        return;
    }
    if (!AI_COMMAND->aim) {
        short c;
        if (AI_COMMAND->whom == 'i')
            c = AiFindNearest();
        else if (AI_COMMAND->whom == 'k')
            c = AiFindStrongest();
        else
            c = AiFindCharacter(AI_COMMAND->whom);
        for (i = 0; i < 8; ++i) {
            if (targets[i] == -1) break;
            if (targets[i] == c) {
                g_aiTarget = c;
                return;
            }
        }
    }
    short best = 30;
    unsigned short best_i = 0;
    for (i = 0; i < 8; ++i) {
        if (targets[i] == -1) break;
        short hp = g_slgState.actors[targets[i]].unit.hp;
        if (hp < best) {
            best = hp;
            best_i = i;
        }
    }
    if (best < 30) {
        g_aiTarget = targets[best_i];
        return;
    }
    for (i = 0; i < 8; ++i) {
        if (targets[i] == -1) break;
        if (!g_slgState.actors[targets[i]].character) {
            g_aiTarget = targets[i];
            return;
        }
    }
    unsigned short distance = 100;
    SlgSnapToCell(from, (short)(g_slgState.actors[g_slgActorIndex].x >> 16), (short)(g_slgState.actors[g_slgActorIndex].y >> 16));
    SlgPixelToCell(from, from[0], from[1]);
    for (i = 0; i < D_00AF5850; ++i) {
        SlgPixelToCell(cell, D_00AF5040[i * 2], D_00AF5040[i * 2 + 1]);
        unsigned short id = g_slgCellActors[cell[0] + cell[1] * 22];
        if (id != 0xffff && !AtOffset(g_slgState.actors[0].field_07, id * 212)) {
            int dx = abs(cell[0] - from[0]);
            int dy = abs(cell[1] - from[1]);
            if (distance > dy + dx * 2) {
                distance = dy + dx * 2;
                g_aiTarget = g_slgState.actors[id].index;
            }
        }
    }
}

/* The cells it can attack after a move, and the actor to attack among them. */
void AiFindStrikeTarget(int mode)
{
    AiFindStrikeCells(mode);
    AiPickTarget();
}

/* Step 9: the actor to attack in reach after a move: if it is in reach from where it stands, attack (16, then
   10); else move (19, then 16). */
void AiStepApproachTarget()
{
    short cell[2];
    AiFindStrikeTarget(0);
    AiFindAttackCells(0);
    for (short i = 0; i < D_00AF5850; ++i) {
        SlgPixelToCell(cell, D_00AF5040[i * 2], D_00AF5040[i * 2 + 1]);
        if ((unsigned short)g_slgCellActors[cell[0] + cell[1] * 22] == g_aiTarget) {
            g_aiStep = 16;
            g_aiReturnStep = 10;
            return;
        }
    }
    g_aiStep = 19;
    g_aiReturnStep = 16;
}

void func_004C1E60(void)
{
    g_aiStep = 14;
    g_aiReturnStep = 18;
}

/* Step 11: the ally to help next to it: step 17 (then 12); else move next to it (17, then 18; mode 1), or wait
   (14, then 18). */
void AiStepGoToAlly(SlgMainState* state)
{
    short cell[2];
    SlgActor* actor = &g_slgState.actors[g_slgActorIndex];
    SlgSnapToCell(cell, (short)(actor->x >> 16), (short)(actor->y >> 16));
    SlgFindRangeCells(cell, 1);
    for (short i = 0; i < D_00AF5850; ++i) {
        SlgPixelToCell(cell, D_00AF5040[i * 2], D_00AF5040[i * 2 + 1]);
        if ((unsigned short)g_slgCellActors[cell[0] + cell[1] * 22] == (unsigned short)g_aiAlly) {
            g_aiStep = 17;
            g_aiReturnStep = 12;
            return;
        }
    }
    if (AiFindCellsNextToAlly()) {
        g_aiStep = 17;
        SlgSetMode(state, 1);
        g_aiReturnStep = 18;
        g_slgModeStep = 0;
        return;
    }
    g_aiStep = 14;
    g_aiReturnStep = 18;
}

/* Step 12: a player unit in reach from where it stands: attack (16, then 18); else step 13. */
void AiStepAttackFromHere(void)
{
    AiFindAttackCells(0);
    AiPickTarget();
    if (g_aiTarget == 0xffff) {
        g_aiStep = 13;
        return;
    }
    g_aiStep = 16;
    g_aiReturnStep = 18;
}

void func_004C1FD0(void)
{
    g_aiStep = 14;
    g_aiReturnStep = 18;
}

/* Step 14: moves to the cell AiPickMoveCell picks (mode 1; none if it is the first: stays), then the return step. */
void AiStepMove(SlgMainState* state)
{
    short i = AiPickMoveCell();
    if (i == 0) {
        g_aiStep = g_aiReturnStep;
        g_aiReturnStep = 18;
        return;
    }
    g_aiMoveX = D_00AF5040[i * 2];
    g_aiMoveY = D_00AF5040[i * 2 + 1];
    SlgSetMode(state, 1);
    g_aiStep = g_aiReturnStep;
    g_aiReturnStep = 18;
    g_slgModeStep = 0;
}

/* Step 15: the scroll to the actor, then step 22. */
void AiStepScrollForMode10(void)
{
    SlgScrollToActor(g_slgActorIndex);
    g_aiStep = 22;
}

/* Step 22: once the scroll has arrived, the cursor on the actor and mode 10. */
void AiStepStartMode10(SlgMainState* state)
{
    short point[2];
    if (SlgScrollStep(&g_slgState) == 1) {
        SlgSnapToCell(point, (short)(g_slgState.actors[g_slgActorIndex].x >> 16),
                      (short)(g_slgState.actors[g_slgActorIndex].y >> 16));
        g_slgState.mapX = point[0];
        g_slgState.mapY = point[1];
        g_slgModeStep = 0;
        SlgSetMode(state, 10);
        g_aiStep = g_aiReturnStep;
        g_aiReturnStep = 18;
    }
}

/* Step 16: the scroll to the actor, then step 20. */
void AiStepScrollForAttack(void)
{
    SlgScrollToActor(g_slgActorIndex);
    g_aiStep = 20;
}

/* Step 20: once the scroll has arrived, the attack (mode 2, a normal attack) on the actor picked, if any is still
   in reach (else step 18). */
void AiStepStartAttack(SlgMainState* state)
{
    short point[2];
    if (SlgScrollStep(&g_slgState) == 1) {
        AiFindAttackCells(0);
        AiPickTarget();
        if (g_aiTarget == 0xffff) {
            g_aiStep = 18;
            return;
        }
        SlgSnapToCell(point, (short)(g_slgState.actors[g_slgActorIndex].x >> 16),
                      (short)(g_slgState.actors[g_slgActorIndex].y >> 16));
        g_slgState.mapX = point[0];
        g_slgState.mapY = point[1];
        g_slgModeStep = 0;
        g_slgAttackKind = 0;
        g_slgState.actors[g_slgActorIndex].unit.attackKind = ATTACK_NORMAL;
        SlgSetMode(state, 2);
        g_aiStep = g_aiReturnStep;
        g_aiReturnStep = 18;
    }
}

/* Step 17: the scroll to the actor, then step 21. */
void AiStepScrollForMode9(void)
{
    SlgScrollToActor(g_slgActorIndex);
    g_aiStep = 21;
}

/* Step 21: once the scroll has arrived, mode 9. */
void AiStepStartMode9(SlgMainState* state)
{
    short point[2];
    if (SlgScrollStep(&g_slgState) == 1) {
        SlgSnapToCell(point, (short)(g_slgState.actors[g_slgActorIndex].x >> 16),
                      (short)(g_slgState.actors[g_slgActorIndex].y >> 16));
        g_slgState.mapX = point[0];
        g_slgState.mapY = point[1];
        g_slgModeStep = 0;
        SlgSetMode(state, 9);
        g_aiStep = g_aiReturnStep;
        g_aiReturnStep = 18;
    }
}

/* Step 18: the actor's turn ends (flags' 0x800: mode 9 first). */
void AiEndTurn(SlgMainState* state)
{
    if (g_slgState.actors[g_slgActorIndex].flags & 0x800) {
        g_slgModeStep = 0;
        SlgSetMode(state, 9);
        g_aiStep = 18;
        g_aiReturnStep = 18;
    }
    g_slgModeStep = 0;
    g_slgActionsLeft = 0;
    state->mode = SlgEndAction(&g_slgFlags);
    g_slgFlags |= 2;
}

/* Step 19: moves to a cell to attack the actor picked from (mode 1), else waits (14, then 18). */
void AiStepMoveToAttack(SlgMainState* state)
{
    if (AiFindAttackPositions(0)) {
        SlgSetMode(state, 1);
        g_aiStep = g_aiReturnStep;
        g_aiReturnStep = 18;
        return;
    }
    g_aiStep = 14;
    g_aiReturnStep = 18;
}

/* The actions an AI task runs (text_00479BA0: 0 once over), the end of a turn's modes (text_0046D500). */
int AiAttack(SlgMainState* state, SlgActor* actor, unsigned short* slgFlags); /* mode 2: the attack */
int AiMove(SlgMainState* state, SlgActor* actor, unsigned short* slgFlags); /* mode 1: the move */
int AiHeal(SlgMainState* state, SlgActor* actor, unsigned short* slgFlags); /* mode 9 (2: mode 17) */
int AiDefend(SlgMainState* state, SlgActor* actor, unsigned short* slgFlags); /* mode 10 (2: mode 17) */
void SlgSetActorState(SlgActor* actor, int state);
void SlgRunCommonMode(SlgMainState* state);
void func_0047F630(int unused);

/* The Wakiji's and the Kouma's AI task (units 14-19, by the SLG's mode): 0 starts it (the scroll to the actor, step
   0), 80 runs g_wakijiAiSteps[g_aiStep], 81 waits for the actors in state 15; the actions' modes go back to 80 (an
   attack's by 81, then step 18). */
void WakijiAi(SlgMainState* state)
{
    switch (state->mode) {
    case 2: {
        int r = AiAttack(state, &g_slgState.actors[g_slgActorIndex], &g_slgFlags);
        if (!r) {
            g_slgActionsDone |= 2;
            SlgSetActorState(&g_slgState.actors[g_slgActorIndex], r);
            g_aiReturnStep = 18;
            SlgSetMode(state, 81);
        }
        break;
    }
    case 1: {
        int r = AiMove(state, &g_slgState.actors[g_slgActorIndex], &g_slgFlags);
        if (!r) {
            g_slgActionsDone |= 1;
            SlgSetActorState(&g_slgState.actors[g_slgActorIndex], r);
            g_aiReturnStep = 18;
            SlgSetMode(state, 80);
        }
        SlgScrollStep(&g_slgState);
        break;
    }
    case 9: {
        int r = AiHeal(state, &g_slgState.actors[g_slgActorIndex], &g_slgFlags);
        if (!r) {
            g_slgActionsDone |= 4;
            SlgSetActorState(&g_slgState.actors[g_slgActorIndex], r);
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
            SlgSetActorState(&g_slgState.actors[g_slgActorIndex], r);
            SlgSetMode(state, 80);
            return;
        }
        if (r == 2) {
            func_0047F630(0);
            SlgSetMode(state, 17);
        }
        break;
    }
    case 80: g_wakijiAiSteps[g_aiStep](state); break;
    case 81:
        if (!SlgIsAnyActorInState(15)) SlgSetMode(state, 80);
        break;
    case 0:
        state->mode = 80;
        g_aiStep = 0;
        SlgScrollToActor(g_slgActorIndex);
        break;
    default: SlgRunCommonMode(state); break;
    }
}

void RunUnitAi(SlgMainState* state);

/* Runs the acting unit's AI (g_slgFlags: 0x8 off, 0x1 on). */
void AiRunTurn(SlgMainState* state)
{
    *(unsigned short*)&g_slgFlags = (*(unsigned int*)&g_slgFlags & 0xfff7) | 1; /* (read as 32 bits, as the game's) */
    RunUnitAi(state);
}

/* Moves the acting actor to the cell the AI picked (g_aiMoveX, g_aiMoveY). */
#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void AiMoveToCell(SlgMainState* state)
{
    SlgFindPath(state, g_aiMoveX, g_aiMoveY);
}
#pragma optimize("", on)

/* DENGEKI_BAKO's step 0: the actor to attack in reach from where it stands: step 1; else step 3 (its turn ends). */
void DengekiBakoAiCheck()
{
    short cell[2];
    AiFindAttackCells(0);
    AiPickTarget();
    if (g_aiTarget != 65535) {
        for (short i = 0; i < D_00AF5850; ++i) {
            SlgPixelToCell(cell, D_00AF5040[i * 2], D_00AF5040[i * 2 + 1]);
            if (g_slgCellActors[cell[0] + cell[1] * 22] == (short)g_aiTarget) {
                g_aiStep = 1;
                return;
            }
        }
    }
    g_aiStep = 3;
}

/* DENGEKI_BAKO's step 1: the scroll to the actor, then step 2. */
void DengekiBakoAiScroll(void)
{
    SlgScrollToActor(g_slgActorIndex);
    g_aiStep = 2;
}

/* DENGEKI_BAKO's step 3: its turn ends. */
void DengekiBakoAiEnd(SlgMainState* state)
{
    AiEndTurn(state);
    g_dengekiBakoAiActive = 0;
}

/* DENGEKI_BAKO's step 2: once the scroll has arrived, the attack (mode 2, a normal one), then step 3. */
void DengekiBakoAiAttack(SlgMainState* state)
{
    short point[2];
    if (SlgScrollStep(&g_slgState) == 1) {
        SlgActor* actor = &g_slgState.actors[g_slgActorIndex];
        SlgSnapToCell(point, (short)(actor->x >> 16), (short)(actor->y >> 16));
        g_slgState.mapX = point[0];
        g_slgState.mapY = point[1];
        g_slgModeStep = 0;
        actor->unit.attackKind = ATTACK_NORMAL;
        g_slgAttackKind = 0;
        SlgSetMode(state, 2);
        g_aiStep = 3;
    }
}

void DengekiBakoAiRun(SlgMainState* state);

/* DENGEKI_BAKO's AI task: its turn ends at once if no player unit is in reach from where it stands. */
void DengekiBakoAi(SlgMainState* state)
{
    if (g_dengekiBakoAiActive == 0) {
        AiFindAttackCells(0);
        AiPickTarget();
        if (g_aiTarget == 0xffff) {
            AiEndTurn(state);
            return;
        }
        g_dengekiBakoAiActive = 1;
    }
    DengekiBakoAiRun(state);
}

/* DENGEKI_BAKO's AI task: as WakijiAi, its command always g_dengekiBakoAiCommand. */
void DengekiBakoAiRun(SlgMainState* state)
{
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
    case 81:
        if (!SlgIsAnyActorInState(15)) SlgSetMode(state, 80);
        break;
    case 80:
        g_aiCommand = g_dengekiBakoAiCommand;
        g_dengekiBakoAiSteps[g_aiStep](state);
        break;
    case 0:
        state->mode = 80;
        g_aiStep = 0;
        SlgScrollToActor(g_slgActorIndex);
        break;
    default: SlgRunCommonMode(state); break;
    }
}

/* Satan's step 0: picks a player unit in play at random to attack (g_aiTarget) and the attack (D_00AF2360): the
   first turn the second critical (2); with its kiai full the critical (3, a special attack); else, by the event
   flags 150 and 140 and at random, the normal attack (1), the second critical, or the summoning (0: step 1). The
   attacks: mode 2, then step 10. */
void SatanAiPickAttack(SlgMainState* state)
{
    short n, r, count = 0, i, m;
    unsigned char t;
    SlgActor* actor = &g_slgState.actors[g_slgActorIndex];
    for (i = 0; i < (int)SLG_ACTOR_COUNT32; i++) {
        if (g_slgState.actors[i].side == 0 && g_slgState.actors[i].step != 0xff) count++;
    }
    m = (SlgRand() >> 3) % count;
    r = m;
    for (i = 0, n = 0; i < (int)SLG_ACTOR_COUNT32; i++) {
        if (g_slgState.actors[i].side == 0 && g_slgState.actors[i].step != 0xff) {
            if (n == r) {
                g_aiTarget = i;
                break;
            }
            n++;
        }
    }
    if (!g_satanAiStarted) {
        g_satanAiStarted = 1;
        D_00AF2360 = 2;
        actor->unit.attackKind = ATTACK_NORMAL;
        g_slgAttackKind = 0;
        g_slgModeStep = 0;
        SlgSetMode(state, 2);
        g_aiStep = 10;
        return;
    } else if (actor->unit.maxKiai == actor->unit.kiai) {
        D_00AF2360 = 3;
        actor->unit.attackKind = ATTACK_SPECIAL;
        g_slgAttackKind = 1;
        g_slgModeStep = 0;
        SlgSetMode(state, 2);
        g_aiStep = 10;
        return;
    } else {
        if (SlgGetEventFlag(150)) {
            D_00AF2360 = 0;
            g_aiStep = 1;
            return;
        }
        if (SlgGetEventFlag(140)) {
            if (SlgRand() & 8) {
                D_00AF2360 = 0;
                g_aiStep = 1;
                return;
            }
            D_00AF2360 = 1;
            actor->unit.attackKind = ATTACK_NORMAL;
        } else {
            t = (SlgRand() >> 3) % 10;
            if (t < 4) {
                D_00AF2360 = 0;
                g_aiStep = 1;
                return;
            }
            if (t < 8) {
                D_00AF2360 = 1;
                actor->unit.attackKind = ATTACK_NORMAL;
                g_slgAttackKind = 0;
                g_slgModeStep = 0;
                SlgSetMode(state, 2);
                g_aiStep = 10;
                return;
            }
            D_00AF2360 = 2;
            actor->unit.attackKind = ATTACK_NORMAL;
            g_slgAttackKind = 0;
            g_slgModeStep = 0;
            SlgSetMode(state, 2);
            g_aiStep = 10;
            return;
        }
    }
    g_slgAttackKind = 0;
    g_slgModeStep = 0;
    SlgSetMode(state, 2);
    g_aiStep = 10;
}

int GetGameTime(void); /* the clock (ms) */
int SlgScrollToPoint(int* point); /* starts the scroll to a point of the map (16.16) */
void SlgSetAnimeAlpha(SlgAnime* anime, int alpha);
int SatanSummon(short n);

/* Satan's step 1: the scroll to its summoning's place (1656, 344), then step 2. */
void SatanAiScrollToSummon(void)
{
    int point[2];
    point[0] = 1656 << 16;
    point[1] = 344 << 16;
    SlgScrollToPoint(point);
    g_aiStep = 2;
    /* (g_slgFlags read as 32 bits, as the game's) */
    *(unsigned short*)&g_slgFlags = (*(unsigned int*)&g_slgFlags & 0xfffb) | 0x80;
}

/* Satan's step 2: once the scroll has arrived, a wait of 60 frames (step 3). */
void SatanAiWaitScroll(void)
{
    if (SlgScrollStep(&g_slgState) == 1) {
        g_satanWaitFrames = 60;
        g_satanStepStart = GetGameTime();
        g_aiStep = 3;
    }
}

/* Satan's step 3: after the wait, summons the first unit (SatanSummon(0); none: step 10), the scroll to it, then
   step 4. */
void SatanAiSummonFirst(void)
{
    int now = GetGameTime();
    int elapsed = now >= g_satanStepStart ? GetGameTime() - g_satanStepStart : GetGameTime() - g_satanStepStart;
    if (g_satanWaitFrames <= elapsed * 60 / 1000) {
        g_aiStep = 4;
        g_satanSummoned = SatanSummon(0);
        if (!g_satanSummoned) {
            g_aiStep = 10;
            return;
        }
        AiPoint at = *(AiPoint*)&g_slgState.actors[g_satanSummoned].x;
        SlgScrollToPoint(&at.x);
        g_slgState.actors[g_satanSummoned].anime->field_1E = 0x6000;
    }
}

short SlgFindPlacementOfType(unsigned short unitType);

/* Satan's summoning: a unit of type SEIMAJO_KAGIZUME + n (the stage's placement of that type) on a free cell at
   random (x 848-1487, y 464-943), invisible (flags' 0x80 off) and fading in; it joins the order of play. Its
   index; 0 with 32 actors on the map already. */
int SatanSummon(short n)
{
    if ((unsigned short)g_slgState.actorCount >= 32) return 0;
    short cell[2];
    short x, y;
    int index;
    do {
        x = (SlgRand() >> 3) % 640 + 848;
        y = (SlgRand() >> 3) % 480 + 464;
        SlgPixelToCell(cell, x, y);
        index = cell[0] + cell[1] * 22;
    } while ((g_slgState.mapCells[0][index] & 0x400) || (unsigned short)g_slgCellActors[index] != 0xffff);
    short placement = SlgFindPlacementOfType(n + UNIT_SEIMAJO_KAGIZUME);
    int r = SlgNewActor(&g_slgState.mapData->units[placement], placement);
    SlgActor* actor = &g_slgState.actors[r];
    actor->x = x << 16;
    actor->y = y << 16;
    actor->facing = (SlgRand() >> 3) & 3;
    SlgPlaceActor(actor, &g_slgState.mapData->units[placement]);
    actor->anime->field_20 = (n + 8) * 0x80 / 2;
    actor->field_08 = 0;
    *(unsigned short*)&g_slgOrder[(short)g_slgOrderCount++] = actor->index;
    SlgSumUnitValues(&actor->unit);
    actor->flags &= ~0x80;
    return r;
}

/* The stage's placement of a unit type (its index in units[]; 0xFF none). */
short SlgFindPlacementOfType(unsigned short unitType)
{
    SlgMapData* map = g_slgState.mapData;
    int n = map->numUnits;
    short i;

    for (i = 0; i < n; i = i + 1) {
        int entry = (signed char)map->units[i].unitEntry;
        if (map->unitTable[entry].unitType == unitType) {
            return i;
        }
    }
    return 0xff;
}

/* Satan's step 4: once the scroll has arrived, the fade of 31 frames starts, with voice 227 (step 5). */
void SatanAiStartFade()
{
    if (SlgScrollStep(&g_slgState) == 1) {
        g_satanFadeFrames = 31;
        g_satanStepStart = GetGameTime();
        SlgPlayVoice(227);
        g_aiStep = 5;
    }
}

/* Satan's step 5: the summoned unit fades in; then the second is summoned (none: step 10), the scroll to it, step 6. */
void SatanAiSummonSecond(void)
{
    int now = GetGameTime();
    unsigned elapsed = now >= g_satanStepStart ? GetGameTime() - g_satanStepStart : GetGameTime() - g_satanStepStart;
    unsigned t = elapsed * 60 / 1000;
    if (g_satanFadeFrames <= t) {
        SlgAnime** anime = &g_slgState.actors[g_satanSummoned].anime;
        g_slgState.actors[g_satanSummoned].flags |= 0x80;
        (*anime)->field_1E = 0;
        SlgSetAnimeAlpha(g_slgState.actors[g_satanSummoned].anime, 0x100);
        g_satanSummoned = SatanSummon(1);
        if (!g_satanSummoned) {
            g_aiStep = 10;
            return;
        }
        SlgScrollToPoint(&g_slgState.actors[g_satanSummoned].x);
        g_slgState.actors[g_satanSummoned].anime->field_1E = 0x6000;
        g_aiStep = 6;
        return;
    }
    g_slgState.actors[g_satanSummoned].flags |= 0x80;
    SlgSetAnimeAlpha(g_slgState.actors[g_satanSummoned].anime, (t << 8) / g_satanFadeFrames);
}

/* Satan's step 6: once the scroll has arrived, the fade starts (step 7). */
void SatanAiStartFade2(void)
{
    if (SlgScrollStep(&g_slgState) == 1) {
        g_satanFadeFrames = 31;
        g_satanStepStart = GetGameTime();
        g_aiStep = 7;
    }
}

/* Satan's step 7: as step 5, the third unit (step 8). */
void SatanAiSummonThird(void)
{
    int now = GetGameTime();
    unsigned elapsed = now >= g_satanStepStart ? GetGameTime() - g_satanStepStart : GetGameTime() - g_satanStepStart;
    unsigned t = elapsed * 60 / 1000;
    if (g_satanFadeFrames <= t) {
        SlgAnime** anime = &g_slgState.actors[g_satanSummoned].anime;
        g_slgState.actors[g_satanSummoned].flags |= 0x80;
        (*anime)->field_1E = 0;
        SlgSetAnimeAlpha(g_slgState.actors[g_satanSummoned].anime, 0x100);
        g_satanSummoned = SatanSummon(2);
        if (!g_satanSummoned) {
            g_aiStep = 10;
            return;
        }
        SlgScrollToPoint(&g_slgState.actors[g_satanSummoned].x);
        g_slgState.actors[g_satanSummoned].anime->field_1E = 0x6000;
        g_aiStep = 8;
        return;
    }
    g_slgState.actors[g_satanSummoned].flags |= 0x80;
    SlgSetAnimeAlpha(g_slgState.actors[g_satanSummoned].anime, (t << 8) / g_satanFadeFrames);
}

/* Satan's step 8: once the scroll has arrived, the fade starts (step 9). */
void SatanAiStartFade3(void)
{
    if (SlgScrollStep(&g_slgState) == 1) {
        g_satanFadeFrames = 31;
        g_satanStepStart = GetGameTime();
        g_satanWaitFrames = 60;
        g_aiStep = 9;
    }
}

/* Satan's step 9: the last unit fades in, then step 10. */
void SatanAiFadeInLast(void)
{
    unsigned int t = (GetGameTime() >= (unsigned int)g_satanStepStart ? GetGameTime() - (unsigned int)g_satanStepStart
                                                                  : GetGameTime() - (unsigned int)g_satanStepStart) *
        60 / 1000;
    if (g_satanFadeFrames <= t) {
        SlgAnime** anime = &g_slgState.actors[g_satanSummoned].anime;
        g_slgState.actors[g_satanSummoned].flags |= 0x80;
        (*anime)->field_1E = 0;
        SlgSetAnimeAlpha(g_slgState.actors[g_satanSummoned].anime, 0x100);
        g_aiStep = 10;
        return;
    }
    g_slgState.actors[g_satanSummoned].flags |= 0x80;
    SlgSetAnimeAlpha(g_slgState.actors[g_satanSummoned].anime, t * 256 / g_satanFadeFrames);
}

/* Satan's step 10: its turn ends (g_slgFlags: 0x80 off, 0x4 on). */
void SatanAiEnd(SlgMainState* state)
{
    *(unsigned short*)&g_slgFlags = (*(unsigned int*)&g_slgFlags & 0xff7f) | 4; /* (read as 32 bits, as the game's) */
    AiEndTurn(state);
}

/* Satan's AI: a new battle (its first turn to come). */
void SatanAiReset(void)
{
    g_satanAiStarted = 0;
}

/* Satan's AI task (unit 33): its turn ends at once until event flag 110; else as WakijiAi with
   g_satanAiSteps. */
void SatanAi(SlgMainState* state)
{
    if (!SlgGetEventFlag(110)) {
        AiEndTurn(state);
        return;
    }
    switch (state->mode) {
    case 2:
        if (!AiAttack(state, &g_slgState.actors[g_slgActorIndex], &g_slgFlags)) {
            g_slgActionsDone |= 2;
            SlgSetActorState(&g_slgState.actors[g_slgActorIndex], 0);
            SlgSetMode(state, 81);
        }
        break;
    case 80: g_satanAiSteps[g_aiStep](state); break;
    case 81:
        if (!SlgIsAnyActorInState(15)) SlgSetMode(state, 80);
        break;
    default:
        SlgRunCommonMode(state);
        state->mode = 80;
        g_aiStep = 0;
        break;
    }
}
