/* 37 functions from 0x0047BB40 to 0x0047EB00: one original object (its .data from 0x5459B8; no .bss: the map's tables are
   an earlier object's). */
#include "common.h"
#include <string.h>
#include <stdlib.h>
#include "slg.h"

/* A position on the map in pixels, or a cell (column, row) (SlgPixelToCell makes one of the other). */
struct MapPos {
    short x, y;
};

/* A cell of the map by its index (column + row * 22), read unsigned as the game's code reads it. */
#define MAP_CELL(index) (((unsigned*)g_slgState.mapCells)[index])

/* The reachable cells (slg.h's D_00AF5040, D_00AF5850 of them) as positions. */
#define REACH_CELLS ((MapPos*)D_00AF5040)

/* Set every cell's distance (D_00AF3D00) to 255, not reached: a column at a time, as the game's loops go. */
#define CLEAR_DISTANCES() \
    for (short* col = D_00AF3D00; (int)col < (int)D_00AF3D2C; ++col) { \
        short* q = col; \
        int n = 88; \
        do { *q = 255; q += 22; } while (--n); \
    }

/* Its data, in the order the game has it. */
/* g_slgRangeMode is a variable the game has in .data though it starts at 0 (a zero initialiser goes to .bss without the
   pragma, which puts the globals of the object in a .data section of their own: all of them, so they stay in order). */
/* PORT: the `#pragma data_seg(".data")` here (to its `#pragma data_seg()`) is left out: with a current compiler it
   puts all the globals between in one section, in the compiler's order. tools/canon.py puts each where the original
   has it instead, the zero ones too. */
short g_slgRangeMode = 0;
short D_005459BA = 0; /* (nothing refers to it by its address) */
int D_005459BC = 0; /* (nothing refers to it by its address) */
int g_slgRangeMarkerAnimes[7] = {0, 5, 3, 2, 2, 4, 1};
short g_slgLineDrops[12] = {0, -3, -5, -7, -8, 0, 0, -3, -5, -7, -8, 0};
short g_slgAllyLineDrops[6] = {0, -3, -5, -7, -8, 0};
short g_slgMariaLineDrops[6] = {-1, -3, -5, -7, -8, 0};
/* PORT: (`#pragma data_seg()` left out, as above) */

/* The other objects' data it uses (text_004788F0's, the map's tables, but where said). */
extern short D_00AF3D00[], D_00AF3D2C[];  /* the search's distances by cell (88 rows of 22; 255: not reached); the
                                           * clearing loops go a column at a time, up to D_00AF3D2C, its first row's end */
extern unsigned short g_slgCellActors[];  /* (slg.h: the actor on each cell, -1: none) */
extern unsigned char D_00AF4C38;          /* the side searching (an int read as its low byte) */
extern short* D_00AF5848;                 /* the search's stack: its top (an int; the stack is at D_00AF34FC) */
extern int D_00AF5C54;                    /* (the end of the markers' handles; its low half: the path's steps) */
extern int D_00AEADE8;                    /* the search's middle (a MapPos; text_0046D500's) */
extern short g_slgAttackRanges[];                /* the attacks' reach (ATTACK_RANGES; text_00479BA0's) */
extern short D_00AF38FC[], D_00AF4C3C[];  /* the markers' positions and steps (MARKERS, MARKER_STEPS) */
extern int D_00AF5854[];                  /* the markers' animations' handles */
extern int D_00AE88A0, D_00AE88A4;        /* the walk cursor's image set and animation (WALK_CURSOR; text_0046D500's) */
extern int D_00AF5D64;                    /* 1: the walk cursor was drawn this frame */
extern short g_slgWalkDestX, g_slgWalkDestY;
extern short g_slgPathSteps;
extern short D_00AF5444, D_00AF5446;      /* the walk's start (ints read as 16 bits) */
extern short D_00AF5448[];                /* the path's cells (PATH_CELLS) */
extern unsigned char g_slgPath[];
extern short D_00AF584E, D_00AF503C;      /* SlgFindLineCellsAllies's heights: the cell's and the one before (ints read as 16 bits) */
unsigned short SlgGetCellActor(void*);
void SlgTurnActor(void*, int);
void SlgSnapToCell(void*, int, int), SlgPixelToCell(void*, int, int);
void SlgSearchPush(void*);
int SlgIsEnemySide(short);
void SlgFindLineCells(void*, short, short, int, int, short); /* (its first callers' prototype: 16-bit steps and mode) */
void SlgFindSquareCells(MapPos* from, int size, int unused, int withCenter);
void SlgFindLineAhead(SlgActor* actor, short count, short mode);
void SlgFindCrossCellsAllies(MapPos*, int, int, int);
void SlgFindAllyActorCells(SlgActor*);
void SlgFindLineCellsAllies(void*, int, int, int, int, int);

/* The markers of the reachable cells (SlgDrawRangeMarkers): their positions (pixels), their steps a frame while they spread
   out from the middle (D_00AEADE8) or gather back to it, and their animations' handles. */
#define MARKERS ((MapPos*)D_00AF38FC)
#define MARKER_STEPS ((MapPos*)D_00AF4C3C)
/* The walk's destination cursor (SlgDrawWalkCursor): an animation (text_0046D500's ints from 0xAE88A4) and its image set
   D_00AE88A0. */
#define WALK_CURSOR (*(SlgAnime*)&D_00AE88A4)

/* Draw the reachable cells' markers, by D_00AF4C34: 0 they start spreading out from the middle (D_00AF4C28 frames:
   12, 3 with the fast button), 1 spreading (plane 2 fading), 2 shown, 3 they start gathering back, 4 gathering, 127
   over (their animations stopped). */
void SlgDrawRangeMarkers(void) {
    int GetGameTime();
    void StopAnime(int* anime);
    int IsButtonHeld(int);
    void SetRedraw(int, int);
    int SlgIsOnScreen(int, int);
    int SlgPlayAnime(int images, int anime, SlgAnime*, int);
    void SlgMoveAnime(int anime, SlgPoint* at);
    void SlgMarkersSpreadAlpha(int), SlgMarkersGatherAlpha(int);
    extern int D_00AF4C24, D_00AF5D64, D_00AF4C28, D_00AF4C34, D_00AF5440;
    extern short D_00AEADEA;
    extern int D_00AE88A0;
    int now, frames, i, x, y;
    SlgAnime anime;
    MapPos cell;
    SlgPoint* at = (SlgPoint*)&anime.x;
    int* handle;
    now = GetGameTime();
    frames = (now >= D_00AF4C24 ? now - D_00AF4C24 : now - D_00AF4C24) * 60 / 1000; /* (both the same: the game's) */
    if (D_00AF5D64 == 0) StopAnime(&WALK_CURSOR.handle);
    D_00AF5D64 = 0;
    switch (D_00AF4C34) {
    case 0:
        D_00AF4C28 = 12;
        if (IsButtonHeld(2)) D_00AF4C28 /= 4;
        for (handle = D_00AF5854; (int)handle < (int)&D_00AF5C54; ++handle) StopAnime(handle);
        for (i = 0; i < D_00AF5850; ++i) {
            int center = D_00AEADE8;
            int dx = REACH_CELLS[i].x;
            short centerY = D_00AEADEA;
            MARKERS[i].x = (short)center;
            dx -= (short)center;
            MARKERS[i].y = centerY;
            MARKER_STEPS[i].x = (short)(dx / D_00AF4C28);
            MARKER_STEPS[i].y = (short)((REACH_CELLS[i].y - D_00AEADEA) / D_00AF4C28);
        }
        D_00AF5440 = 0;
        D_00AF4C34++;
        D_00AF4C24 = now;
        break;
    case 1:
        if (frames > D_00AF4C28 - 1) {
            for (i = 0; i < D_00AF5850; ++i) {
                MARKERS[i].x = REACH_CELLS[i].x;
                MARKERS[i].y = REACH_CELLS[i].y;
            }
            SlgMarkersSpreadAlpha(D_00AF4C28);
            D_00AF4C34++;
        } else {
            for (i = 0; i < D_00AF5850; ++i) {
                MARKERS[i].x = (short)(MARKER_STEPS[i].x * frames + (short)D_00AEADE8);
                MARKERS[i].y = (short)(MARKER_STEPS[i].y * frames + D_00AEADEA);
            }
            SlgMarkersSpreadAlpha(frames);
            SetRedraw(0xe, 1);
        }
        break;
    case 3:
        D_00AF4C28 = 12;
        if (IsButtonHeld(2)) D_00AF4C28 /= 4;
        for (i = 0; i < D_00AF5850; ++i) {
            MARKERS[i].x = REACH_CELLS[i].x;
            MARKERS[i].y = REACH_CELLS[i].y;
            MARKER_STEPS[i].x = (short)(((short)D_00AEADE8 - REACH_CELLS[i].x) / D_00AF4C28);
            MARKER_STEPS[i].y = (short)((D_00AEADEA - REACH_CELLS[i].y) / D_00AF4C28);
        }
        D_00AF5440 = 0;
        D_00AF4C34++;
        D_00AF4C24 = now;
        break;
    case 4:
        if (frames > D_00AF4C28 - 1) {
            SlgMarkersGatherAlpha(D_00AF4C28);
            D_00AF4C34 = 0x7f;
            for (i = 0; i < D_00AF5850; ++i) StopAnime(&D_00AF5854[i]);
            return;
        }
        for (i = 0; i < D_00AF5850; ++i) {
            MARKERS[i].x = (short)(MARKER_STEPS[i].x * frames + REACH_CELLS[i].x);
            MARKERS[i].y = (short)(MARKER_STEPS[i].y * frames + REACH_CELLS[i].y);
        }
        SlgMarkersGatherAlpha(frames);
        SetRedraw(0xe, 1);
        D_00AF5440++;
        break;
    case 2:
    default: break;
    case 0x7f: return;
    }
    for (i = 0; i < D_00AF5850; ++i) {
        SlgPixelToCell(&cell, MARKERS[i].x, MARKERS[i].y);
        x = MARKERS[i].x - g_slgState.scrollX - 0x140;
        y = MARKERS[i].y - (MAP_CELL(cell.x + cell.y * 22) & 0x1f) * 0x30 - g_slgState.scrollY - 0xd9;
        if (SlgIsOnScreen((short)(x >> 16), (short)(y >> 16))) {
            at->x = x << 16;
            at->y = y << 16;
            if (D_00AF5854[i] == 0) {
                anime.flags = 0;
                anime.depth = 0x100;
                anime.handle = 0;
                anime.flip = 0;
                D_00AF5854[i] = SlgPlayAnime(D_00AE88A0, g_slgRangeMarkerAnimes[(*(int*)&g_slgRangeMode) & 0xffff], &anime, 4);
            }
            SlgMoveAnime(D_00AF5854[i], at);
        }
    }
}

/* The markers' spreading: plane 2 fades from 256 to 128 over the D_00AF4C28 frames of it ... */
void SlgMarkersSpreadAlpha(int frame) {
    void SlgSetPlaneAlpha(int plane, int alpha);
    extern int D_00AF4C28;
    SlgSetPlaneAlpha(2, 0x100 - (frame << 7) / D_00AF4C28);
}

/* ... and back to 256 as they gather again. */
void SlgMarkersGatherAlpha(int frame) {
    void SlgSetPlaneAlpha(int plane, int alpha);
    extern int D_00AF4C28;
    SlgSetPlaneAlpha(2, ((frame - D_00AF4C28) << 7) / D_00AF4C28 + 0x100);
}

/* The attack's spreading search, one step: the cell at (x, y) is depth + 1 away unless it is a wall (0x400), nearer
   already, or held by an actor of the searching side; it is pushed to search from, and is in range from minRange
   on. */
void SlgSearchAttackStep(int depth, int minRange, int x, int y) {
    int oldy = y;
    int oldx = x;
    MapPos cell, next;
    SlgSnapToCell(&cell, oldx, oldy);
    SlgPixelToCell(&cell, cell.x, cell.y);
    int index = cell.x + cell.y * 22;
    if (!(MAP_CELL(index) & 0x400) && D_00AF3D00[index] > depth) {
        unsigned short id = SlgGetCellActor(&cell);
        if (id != 65535 && !SlgIsEnemySide((unsigned char)g_slgState.actors[id].side)) return;
        index = cell.x + cell.y * 22;
        if (D_00AF3D00[index] != depth + 1) {
            D_00AF3D00[index] = (short)(depth + 1);
            next.x = (short)oldx;
            next.y = (short)oldy;
            SlgSearchPush(&next);
            if (depth >= minRange) {
                REACH_CELLS[D_00AF5850].x = (short)oldx;
                REACH_CELLS[D_00AF5850].y = (short)oldy;
                ++D_00AF5850;
            }
        }
    }
}

/* Whether an actor of this side is an enemy of the side searching (D_00AF4C38): the Flower Division (0) against
   all the others. */
int SlgIsEnemySide(short side) {
    if (D_00AF4C38 == 0) {
        return side != 0;
    }
    return side == 0;
}

/* Push a position on the search's stack (D_00AF5848, from D_00AF34FC; D_00AF503E counts them). */
void SlgSearchPush(MapPos* p) {
    extern short D_00AF503E;
    void DebugTrace0(const char* format, ...);
    D_00AF5848[0] = p->x;
    D_00AF5848[1] = p->y;
    D_00AF5848 += 2;
    if (++D_00AF503E > 0x100) {
        DebugTrace0("Read Error\n");
    }
}

/* Four lines from from, one each way (SlgFindLineCells: count cells, the first skip left out, by mode). */
void SlgFindCrossCells(MapPos* from, int count, int skip, int mode) {
    CLEAR_DISTANCES();
    MapPos cell;
    MapPos& start = *(MapPos*)&from; /* (the game reuses the parameter's slot) */
    SlgSnapToCell(&start, from->x, from->y);
    *(MapPos*)&D_00AEADE8 = start;
    SlgPixelToCell(&cell, start.x, start.y);
    D_00AF3D00[cell.x + cell.y * 22] = 0;
    D_00AF5850 = 0;
    SlgFindLineCells(&start, 48, -24, count, skip, mode);
    SlgFindLineCells(&start, 48, 24, count, skip, mode);
    SlgFindLineCells(&start, -48, 24, count, skip, mode);
    SlgFindLineCells(&start, -48, -24, count, skip, mode);
}

/* A line of cells from from (pixels) by (dx, dy) a step: count steps, the first skip left out; it stops at the map's
   edge. A wall (0x400) uses up a step without moving on (the game's: the line then stays on it). mode 0: on one
   height only (it stops at a change); 1: a step may go up by 1, down by g_slgLineDrops[step] at most; 2: any. A cell held
   by an actor of the searching side is left out. Each cell is reachable, its distance the step (D_00AF4C20: the
   cell's height, D_00AF4C2C: the one before).
 * Steering (meaning-preserving): VC6's register allocator weighs each candidate per basic block, and the game has
 * step in ebx and the old height in ebp. The delta and else-arm exits do the whole advance step themselves and join it
 * after ++step; the copies count for step when registers are chosen and are merged into the advance afterwards. With
 * step chosen before the old height, the old height is kept out of the byte registers and gets ebp. */
void SlgFindLineCells(void* from, int dx, int dy, int count, int skip, int mode) {
    extern short D_00AF4C20, D_00AF4C2C;
    extern unsigned short g_slgCellActors[];
    MapPos* start = (MapPos*)from;
    struct {
        MapPos pos;
        int startHeight;
    } walk;
    MapPos cell;
    short step;
    walk.pos.x = start->x;
    walk.pos.y = start->y;
    SlgSnapToCell(&cell, walk.pos.x, walk.pos.y);
    SlgPixelToCell(&cell, cell.x, cell.y);
    step = 0;
    D_00AF4C20 = (unsigned short)MAP_CELL(cell.x + cell.y * 22) & 31;
    D_00AF4C2C = D_00AF4C20;
    walk.startHeight = *(int*)&D_00AF4C20;
    walk.pos.x = start->x;
    walk.pos.y = start->y;
    walk.pos.x += dx;
    walk.pos.y += dy;
    while ((short)count--) {
        if ((short)--skip >= 0) {
            walk.pos.x += dx;
            walk.pos.y += dy;
            ++step;
            continue;
        }
        SlgSnapToCell(&cell, walk.pos.x, walk.pos.y);
        SlgPixelToCell(&cell, cell.x, cell.y);
        int index = cell.x + cell.y * 22;
        if (MAP_CELL(index) & 0x400) continue;
        D_00AF4C2C = D_00AF4C20;
        D_00AF4C20 = MAP_CELL(index) & 31;
        unsigned short id = g_slgCellActors[index];
        int allowed;
        if ((short)mode == 0) {
            if (D_00AF4C2C != D_00AF4C20) return;
            if (id != 65535) {
                allowed = SlgIsEnemySide((unsigned char)g_slgState.actors[id].side);
                goto testAllowed;
            }
        } else if ((short)mode == 1) {
            {
                int initial = (short)walk.startHeight;
                int height = D_00AF4C20;
                int delta = height - initial;
                if (delta < g_slgLineDrops[step]) {
                    walk.pos.x += dx;
                    walk.pos.y += dy;
                    ++step;
                    goto adv3;
                }
                if (delta > 1) {
                    walk.pos.x += dx;
                    walk.pos.y += dy;
                    ++step;
                    goto adv3;
                }
            }
            if (id != 65535) {
                allowed = SlgIsEnemySide((unsigned char)g_slgState.actors[id].side);
            testAllowed:
                if (!allowed) goto advance;
            }
        } else if (id != 65535 && !SlgIsEnemySide((unsigned char)g_slgState.actors[id].side)) {
            walk.pos.x += dx;
            walk.pos.y += dy;
            ++step;
            goto adv3;
        }
        index = cell.x + cell.y * 22;
        D_00AF3D00[index] = step;
        REACH_CELLS[D_00AF5850++] = walk.pos;
    advance:
        walk.pos.x += dx;
        walk.pos.y += dy;
        ++step;
    adv3:
        if (walk.pos.x < 0 || walk.pos.x > 2048 || walk.pos.y < 0 || walk.pos.y > 2048) return;
    }
}

void SlgFindLineCellsMaria(void*, int, int, int, int, int);
/* The same with SlgFindLineCellsMaria's lines (Maria's attack). */
void SlgFindCrossCellsMaria(MapPos* from, int count, int skip, int mode) {
    CLEAR_DISTANCES();
    MapPos cell;
    MapPos& start = *(MapPos*)&from; /* (the game reuses the parameter's slot) */
    SlgSnapToCell(&start, from->x, from->y);
    *(MapPos*)&D_00AEADE8 = start;
    SlgPixelToCell(&cell, start.x, start.y);
    D_00AF3D00[cell.x + cell.y * 22] = 0;
    D_00AF5850 = 0;
    SlgFindLineCellsMaria(&start, 48, -24, count, skip, mode);
    SlgFindLineCellsMaria(&start, 48, 24, count, skip, mode);
    SlgFindLineCellsMaria(&start, -48, 24, count, skip, mode);
    SlgFindLineCellsMaria(&start, -48, -24, count, skip, mode);
}

/* As SlgFindLineCells (Maria's lines: g_slgMariaLineDrops's heights; D_00AF5844 and D_00AF5C58 its heights), but a blocked cell
   (0x80001c00) is stepped over.
 * Steering (meaning-preserving): VC6's register allocator
 * orders its candidates by a weight summed over basic blocks (uses weigh in, blocks a value only lives through count
 * against it). Here it must pick dx before step, or step takes ebx and dx ebp.
 * - The two dead volatile stores keep dy and initial out of the candidates (they live in memory anyway, as in the
 *   game); with dy a candidate it would always tie dx.
 * - The tile, delta and else-arm exits do the position step themselves and join the advance after it. The copies
 *   count as uses of dx when registers are chosen, and are merged into the advance's copy afterwards. */
void SlgFindLineCellsMaria(void* from, short dx, short dy, int count, int skip, int mode) {
    extern short D_00AF5844, D_00AF5C58;
    extern unsigned short g_slgCellActors[];
    MapPos* start = (MapPos*)from;
    MapPos pos, cell;
    int initial;
    short step;
    if (0) *(volatile short*)&dy = 0;
    if (0) *(volatile int*)&initial = 0;
    pos.x = start->x;
    pos.y = start->y;
    SlgSnapToCell(&cell, pos.x, pos.y);
    SlgPixelToCell(&cell, cell.x, cell.y);
    step = 0;
    D_00AF5844 = (unsigned short)MAP_CELL(cell.x + cell.y * 22) & 31;
    D_00AF5C58 = D_00AF5844;
    initial = *(int*)&D_00AF5844;
    pos.x = start->x + dx;
    pos.y = start->y + dy;
    while ((short)count--) {
        if ((short)--skip >= 0) {
            pos.x += dx;
            pos.y += dy;
            ++step;
            continue;
        }
        SlgSnapToCell(&cell, pos.x, pos.y);
        SlgPixelToCell(&cell, cell.x, cell.y);
        int index = cell.x + cell.y * 22;
        unsigned int value = MAP_CELL(index);
        if (value & 0x80001c00) {
            pos.y += dy;
            pos.x += dx;
            goto stepped;
        }
        {
            unsigned short id = g_slgCellActors[index];
            D_00AF5C58 = D_00AF5844;
            D_00AF5844 = value & 31;
            int allowed;
            if ((short)mode == 0) {
                if (D_00AF5C58 != D_00AF5844) return;
                if (id != 65535) {
                    allowed = SlgIsEnemySide((unsigned char)g_slgState.actors[id].side);
                    goto testAllowed;
                }
            } else if ((short)mode == 1) {
                {
                    int delta = D_00AF5844 - (short)initial;
                    if (delta < g_slgMariaLineDrops[step] || delta > 1) {
                        pos.y += dy;
                        pos.x += dx;
                        goto stepped;
                    }
                }
                if (id != 65535) {
                    allowed = SlgIsEnemySide((unsigned char)g_slgState.actors[id].side);
                testAllowed:
                    if (!allowed) goto advance;
                }
            } else if (id != 65535 && !SlgIsEnemySide((unsigned char)g_slgState.actors[id].side)) {
                pos.y += dy;
                pos.x += dx;
                goto stepped;
            }
            index = cell.x + cell.y * 22;
            D_00AF3D00[index] = step;
            REACH_CELLS[D_00AF5850++] = pos;
        }
    advance:
        pos.y += dy;
        pos.x += dx;
    stepped:
        ++step;
        if (pos.x < 0 || pos.x > 2048 || pos.y < 0 || pos.y > 2048) return;
    }
}

/* A band three cells wide straight ahead of the actor (its facing), count cells long (SlgFindLineCells's lines, by mode). */
void SlgFindBandAhead(SlgActor* actor, int count, int mode) {
    void SlgFindLineCells(void*, int, int, int, int, int);
    MapPos start;
    MapPos center;
    CLEAR_DISTANCES();
    SlgSnapToCell(&center, (short)(actor->x >> 16), (short)(actor->y >> 16));
    *(MapPos*)&D_00AEADE8 = center;
    SlgPixelToCell(&start, center.x, center.y);
    D_00AF5850 = 0;
    D_00AF3D00[start.x + start.y * 22] = 0;
    switch (actor->facing) {
    case FACING_UP_RIGHT:
        start = center;
        start.x -= 0x30;
        start.y -= 0x18;
        SlgFindLineCells(&start, 0x30, -0x18, count, 0, mode);
        start = center;
        SlgFindLineCells(&start, 0x30, -0x18, count, 0, mode);
        start = center;
        start.x += 0x30;
        start.y += 0x18;
        SlgFindLineCells(&start, 0x30, -0x18, count, 0, mode);
        return;
    case FACING_DOWN_RIGHT:
        start = center;
        start.x += 0x30;
        start.y -= 0x18;
        SlgFindLineCells(&start, 0x30, 0x18, count, 0, mode);
        start = center;
        SlgFindLineCells(&start, 0x30, 0x18, count, 0, mode);
        start = center;
        start.x -= 0x30;
        start.y += 0x18;
        SlgFindLineCells(&start, 0x30, 0x18, count, 0, mode);
        return;
    case FACING_DOWN_LEFT:
        start = center;
        start.x += 0x30;
        start.y += 0x18;
        SlgFindLineCells(&start, -0x30, 0x18, count, 0, mode);
        start = center;
        SlgFindLineCells(&start, -0x30, 0x18, count, 0, mode);
        start = center;
        start.x -= 0x30;
        start.y -= 0x18;
        SlgFindLineCells(&start, -0x30, 0x18, count, 0, mode);
        return;
    case FACING_UP_LEFT:
        start = center;
        start.x += 0x30;
        start.y -= 0x18;
        SlgFindLineCells(&start, -0x30, -0x18, count, 0, mode);
        start = center;
        SlgFindLineCells(&start, -0x30, -0x18, count, 0, mode);
        start = center;
        start.x -= 0x30;
        start.y += 0x18;
        SlgFindLineCells(&start, -0x30, -0x18, count, 0, mode);
        return;
    }
}

/* Five lines side by side, all going down left (unused: nothing calls it). */
void func_0047CB80(SlgActor* actor, int count, int mode) {
    void SlgFindLineCells(void*, int, int, int, int, int);
    CLEAR_DISTANCES();
    MapPos center;
    SlgSnapToCell(&center, (short)(actor->x >> 16), (short)(actor->y >> 16));
    *(MapPos*)&D_00AEADE8 = center;
    MapPos& start = *(MapPos*)&actor; /* (the game reuses the parameter's slot) */
    SlgPixelToCell(&start, center.x, center.y);
    D_00AF3D00[start.x + start.y * 22] = 0;
    D_00AF5850 = 0;
    start = center;
    start.x += 96;
    start.y += 48;
    SlgFindLineCells(&start, -48, 24, count, 0, mode);
    start = center;
    start.x += 48;
    start.y += 24;
    SlgFindLineCells(&start, -48, 24, count, 0, mode);
    start = center;
    SlgFindLineCells(&start, -48, 24, count, 0, mode);
    start = center;
    start.x -= 48;
    start.y -= 24;
    SlgFindLineCells(&start, -48, 24, count, 0, mode);
    start = center;
    start.x -= 96;
    start.y -= 48;
    SlgFindLineCells(&start, -48, 24, count, 0, mode);
}

/* The cells the acting actor can move to (mode 0): range steps from from (pixels). */
void SlgFindMoveCells(MapPos* from, short range) {
    void SlgSearchCells(MapPos * from, int range, int minRange, int noStart);
    g_slgRangeMode = 0;
    D_00AF5850 = 0;
    D_00AF4C38 = (unsigned char)g_slgState.actors[g_slgActorIndex].side;
    SlgSearchCells(from, range, 0, 0);
}

/* The spreading search from from (pixels): D_00AF3D00 gets every cell's distance in steps (255: not reached), the
   reachable cells (D_00AF5040) those within range, by the mode g_slgRangeMode: 0 a move (a step climbs at most one
   height: SlgSearchMoveStep), 1 and 2 an attack's range (minRange on, through anything but walls: SlgSearchAttackStep), 3 and 4
   a move ignoring the heights. noStart: from itself is not one of them. */
void SlgSearchCells(MapPos* from, int range, int minRange, int noStart) {
    void SlgSearchPush(void*);
    void SlgSearchPop(MapPos*);
    void SlgSearchMoveStep(int, int, int, int);
    void SlgSearchAttackStep(int, int, int, int);
    extern short D_00AF503E;
    extern char D_00AF34FC;
    MapPos at, cell;
    int index, depth, height;
    D_00AF503E = 0;
    D_00AF5848 = (short*)&D_00AF34FC;
    CLEAR_DISTANCES();
    SlgSnapToCell(&at, from->x, from->y);
    SlgPixelToCell(&cell, at.x, at.y);
    index = cell.x + cell.y * 22;
    D_00AF3D00[index] = 0;
    SlgSearchPush(&at);
    if (noStart == 0) {
        REACH_CELLS[D_00AF5850] = at;
        ++D_00AF5850;
    }
    do {
        SlgSearchPop(&at);
        SlgPixelToCell(&cell, at.x, at.y);
        index = cell.x + cell.y * 22;
        depth = D_00AF3D00[index];
        height = MAP_CELL(index) & 0x1f;
        if (depth < range) {
            switch (*(int*)&g_slgRangeMode & 0xffff) { /* (the mode read as 32 bits, as the game reads it) */
            case 3:
            case 4:
                SlgSearchMoveStep(depth, at.x + 0x30, at.y - 0x18, 0xffffffff);
                SlgSearchMoveStep(depth, at.x + 0x30, at.y + 0x18, 0xffffffff);
                SlgSearchMoveStep(depth, at.x - 0x30, at.y + 0x18, 0xffffffff);
                SlgSearchMoveStep(depth, at.x - 0x30, at.y - 0x18, 0xffffffff);
                break;
            case 0:
                SlgSearchMoveStep(depth, at.x + 0x30, at.y - 0x18, height);
                SlgSearchMoveStep(depth, at.x + 0x30, at.y + 0x18, height);
                SlgSearchMoveStep(depth, at.x - 0x30, at.y + 0x18, height);
                SlgSearchMoveStep(depth, at.x - 0x30, at.y - 0x18, height);
                break;
            case 1:
            case 2:
                SlgSearchAttackStep(depth, minRange, at.x + 0x30, at.y - 0x18);
                SlgSearchAttackStep(depth, minRange, at.x + 0x30, at.y + 0x18);
                SlgSearchAttackStep(depth, minRange, at.x - 0x30, at.y + 0x18);
                SlgSearchAttackStep(depth, minRange, at.x - 0x30, at.y - 0x18);
                break;
            }
        }
    } while (D_00AF5848 != (short*)&D_00AF34FC);
}

/* Pop a position from the search's stack. */
void SlgSearchPop(MapPos* p) {
    D_00AF5848 -= 2;
    p->x = ((MapPos*)D_00AF5848)->x;
    p->y = ((MapPos*)D_00AF5848)->y;
}

/* The move's spreading search, one step: the cell at (x, y) is depth + 1 away unless it is blocked (0x80001c00), more
   than one height above height (-1: any height), nearer already, or held by an actor of another side than the
   searching one; it is pushed to search from and is reachable. */
void SlgSearchMoveStep(int depth, int x, int y, int height) {
    void SlgSearchPush(void*);
    int oldy = y;
    int oldx = x;
    MapPos cell, next;
    SlgSnapToCell(&cell, oldx, oldy);
    SlgPixelToCell(&cell, cell.x, cell.y);
    int index = cell.x + cell.y * 22;
    unsigned int value = MAP_CELL(index);
    int cellHeight = value & 0x1f;
    if (height == -1) cellHeight = 0;
    if (!(value & 0x80001c00) && cellHeight - height <= 1 && D_00AF3D00[index] > depth) {
        unsigned short id = SlgGetCellActor(&cell);
        if (id == 65535 || (unsigned char)g_slgState.actors[id].side == D_00AF4C38) {
            index = cell.x + cell.y * 22;
            if (D_00AF3D00[index] != depth + 1) {
                D_00AF3D00[index] = (short)(depth + 1);
                next.x = (short)oldx;
                next.y = (short)oldy;
                SlgSearchPush(&next);
                REACH_CELLS[D_00AF5850].x = (short)oldx;
                REACH_CELLS[D_00AF5850].y = (short)oldy;
                ++D_00AF5850;
            }
        }
    }
}

/* The cells a character can move to from from, range steps (mode 4: Iris (4) teleports, anywhere in a square; the
   others walk), as the reachable cells in the order of the map's rows, at the cells' middles. */
void SlgFindCharacterMoveCells(short character, MapPos* from, short range) {
    MapPos pos;
    unsigned char cells[1936];
    g_slgRangeMode = 0;
    D_00AF5850 = 0;
    D_00AF4C38 = (unsigned char)g_slgState.actors[g_slgActorIndex].side;
    if (character == 4)
        SlgFindSquareCells(from, range, 0, 0);
    else
        SlgSearchCells(from, range, 0, 0);
    for (int x = 0; x < 22; ++x) {
        unsigned char* q = cells + x;
        int count = 88;
        do {
            *q = 255;
            q += 22;
        } while (--count);
    }
    for (int i = 0; i < D_00AF5850; ++i) {
        SlgPixelToCell(&pos, REACH_CELLS[i].x, REACH_CELLS[i].y);
        cells[pos.x + pos.y * 22] = 0;
    }
    D_00AF5850 = 0;
    int y = 0;
    for (; y < 88; ++y) {
        for (int x = 0; x < 22; ++x) {
            if (cells[y * 22 + x] == 0) {
                pos.x = (short)(((y & 1) + x * 2) * 48);
                pos.y = (short)(y * 24);
                SlgSnapToCell(&pos, pos.x, pos.y);
                REACH_CELLS[D_00AF5850].x = pos.x;
                REACH_CELLS[D_00AF5850].y = pos.y;
                ++D_00AF5850;
            }
        }
    }
}

/* The cells of a square round from, size cells from its middle to each side (on the map's two lattices of cells: the
   rows of the square, then the cells between them), but the blocked ones (0x80001c00) and those held by the searching
   side; its middle only withCenter. They are the reachable cells, at distance 0. */
void SlgFindSquareCells(MapPos* from, int size, int unused, int withCenter) {
    MapPos corner;
    int y;
    extern char D_00AF34FC;
    D_00AF5848 = (short*)&D_00AF34FC;
    D_00AF5850 = 0;
    CLEAR_DISTANCES();
    SlgSnapToCell(&corner, from->x, from->y);
    MapPos& cell = *(MapPos*)&from; /* (the game reuses the parameter's slot) */
    SlgPixelToCell(&cell, corner.x, corner.y);
    D_00AF3D00[cell.x + cell.y * 22] = 254;
    int limit = size + 1;
    corner.x -= size * 48;
    corner.y -= size * 24;
    for (y = 0; y < limit; ++y) {
        for (int x = 0; x < size + 1; ++x) {
            int px = corner.x + x * 96;
            int py;
            if (px >= 0 && px <= 2000 && (py = corner.y + y * 48) >= 0 && py <= 2024) {
                SlgPixelToCell(&cell, corner.x + x * 96, corner.y + y * 48);
                int index = cell.x + cell.y * 22;
                {
                    if (!(MAP_CELL(index) & 0x80001c00) && (D_00AF3D00[index] != 254 || withCenter)) {
                        unsigned short id = SlgGetCellActor(&cell);
                        if (id == 65535 || SlgIsEnemySide((unsigned short)(unsigned char)g_slgState.actors[id].side)) {
                            D_00AF3D00[cell.x + cell.y * 22] = 0;
                            REACH_CELLS[D_00AF5850].x = x * 96 + corner.x;
                            REACH_CELLS[D_00AF5850].y = y * 48 + corner.y;
                            ++D_00AF5850;
                        }
                    }
                }
            }
        }
    }
    corner.x += 48;
    corner.y += 24;
    for (y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            int px = corner.x + x * 96;
            int py;
            if (px >= 0 && px <= 2000 && (py = corner.y + y * 48) >= 0 && py <= 2024) {
                SlgPixelToCell(&cell, corner.x + x * 96, corner.y + y * 48);
                int index = cell.x + cell.y * 22;
                {
                    if (!(MAP_CELL(index) & 0x80001c00) && (D_00AF3D00[index] != 254 || withCenter)) {
                        unsigned short id = SlgGetCellActor(&cell);
                        if (id == 65535 || SlgIsEnemySide((unsigned short)(unsigned char)g_slgState.actors[id].side)) {
                            D_00AF3D00[cell.x + cell.y * 22] = 0;
                            REACH_CELLS[D_00AF5850].x = x * 96 + corner.x;
                            REACH_CELLS[D_00AF5850].y = y * 48 + corner.y;
                            ++D_00AF5850;
                        }
                    }
                }
            }
        }
    }
}

/* The cells in reach of the acting actor's attack's area (mode 2): range steps from from. */
void SlgFindAreaCells(MapPos* from, short range) {
    g_slgRangeMode = 2;
    D_00AF5850 = 0;
    D_00AF4C38 = (unsigned char)g_slgState.actors[g_slgActorIndex].side;
    SlgSearchCells(from, range, 0, 0);
}

/* The cells within range steps of from, whatever the heights (mode 3; the searching side is left as it is). */
void SlgFindCellsAnyHeight(MapPos* from, short range) {
    g_slgRangeMode = 3;
    D_00AF5850 = 0;
    SlgSearchCells(from, range, 0, 0);
}

/* The cells within an attack's range of from (mode 1; the searching side is left as it is). */
void SlgFindRangeCells(MapPos* from, short range) {
    g_slgRangeMode = 1;
    D_00AF5850 = 0;
    SlgSearchCells(from, range, 0, 0);
}

/* An attack's reach (g_slgAttackRanges[unitType * 2 + attack], text_00479BA0's: 16 bytes): the cells it can aim at, and the
   area it hits round the cell aimed at. */
struct SlgAttackRange {
    short kind; /* +0x00 0: four lines (SlgFindCrossCells; Maria's: SlgFindCrossCellsMaria), 2: a square (SlgFindSquareCells),
                         *       5: a line ahead (SlgFindLineAhead), 1: the area round the actor itself (not aimed) */
    short range; /* +0x02 */
    short minRange; /* +0x04 the lines' cells skipped first */
    short mode; /* +0x06 how the lines go over heights (SlgFindLineCells) */
    short areaKind; /* +0x08 0: spreading (SlgSearchCells), 1: a line ahead, 2: a square (Iris's second: her
                         *       allies', SlgFindSquareAllyCells), 3: the four lines and the cell, 4: a band ahead (SlgFindBandAhead) */
    short areaRange; /* +0x0A */
    short areaMode; /* +0x0C */
    short withCenter; /* +0x0E a square's middle is in it too */
};
LAYOUT_CHECK(SlgAttackRange, sizeof(SlgAttackRange) == 16 && OFFSET_IS(SlgAttackRange, areaKind, 8));
#define ATTACK_RANGES ((SlgAttackRange*)g_slgAttackRanges)

/* The cells an actor's attack (its attack-th) can aim at from from (mode 1). */
void SlgFindAttackCells(MapPos* from, SlgActor* actor, short attack) {
    void SlgFindCrossCells(MapPos*, short, short, short);
    void SlgFindCrossCellsMaria(MapPos*, short, short, short);
    g_slgRangeMode = 1;
    D_00AF4C38 = actor->side;
    int i = attack + actor->unitType * 2;
    switch (ATTACK_RANGES[i].kind) {
    case 5: SlgFindLineAhead(actor, ATTACK_RANGES[i].range, ATTACK_RANGES[i].mode); return;
    case 2:
        D_00AF5850 = 0;
        i = attack + actor->unitType * 2;
        SlgFindSquareCells(from, ATTACK_RANGES[i].range, ATTACK_RANGES[i].minRange, ATTACK_RANGES[i].withCenter);
        return;
    case 0:
        if (actor->character == 3) {
            SlgFindCrossCellsMaria(from, ATTACK_RANGES[i].range, ATTACK_RANGES[i].minRange, ATTACK_RANGES[i].mode);
            return;
        }
        SlgFindCrossCells(from, ATTACK_RANGES[i].range, ATTACK_RANGES[i].minRange, ATTACK_RANGES[i].mode);
        return;
    }
}

/* A line straight ahead of the actor (its facing): count cells, by mode (SlgFindLineCells). */
void SlgFindLineAhead(SlgActor* actor, short count, short mode) {
    void SlgFindLineCells(void*, short, short, short, short, short);
    CLEAR_DISTANCES();
    MapPos cell, start;
    SlgSnapToCell(&start, (short)(actor->x >> 16), (short)(actor->y >> 16));
    *(MapPos*)&D_00AEADE8 = start;
    SlgPixelToCell(&cell, start.x, start.y);
    int index = cell.x + cell.y * 22;
    D_00AF3D00[index] = 0;
    D_00AF5850 = 0;
    switch (actor->facing) {
    case FACING_UP_RIGHT: SlgFindLineCells(&start, 48, -24, count, 0, mode); return;
    case FACING_DOWN_RIGHT: SlgFindLineCells(&start, 48, 24, count, 0, mode); return;
    case FACING_DOWN_LEFT: SlgFindLineCells(&start, -48, 24, count, 0, mode); return;
    case FACING_UP_LEFT: SlgFindLineCells(&start, -48, -24, count, 0, mode); return;
    }
}

/* The cells an actor's attack (its attack-th) hits round the cell aimed at, at (mode 2). */
void SlgFindAttackArea(MapPos* at, SlgActor* actor, short attack) {
    void SlgFindSquareAllyCells(MapPos*, short, short, short);
    void SlgFindCrossCells(MapPos*, short, int, short);
    void SlgFindBandAhead(SlgActor*, short, short); /* (passes 16-bit values) */
    g_slgRangeMode = 2;
    D_00AF4C38 = actor->side;
    switch (ATTACK_RANGES[attack + actor->unitType * 2].areaKind) {
    case 0:
        D_00AF5850 = 0;
        SlgSearchCells(at, ATTACK_RANGES[attack + actor->unitType * 2].areaRange, 0, 0);
        return;
    case 1:
        SlgFindLineAhead(actor, ATTACK_RANGES[attack + actor->unitType * 2].areaRange,
                      ATTACK_RANGES[attack + actor->unitType * 2].areaMode);
        return;
    case 2:
        D_00AF5850 = 0;
        if (actor->character == 4 && attack == 1) {
            SlgFindSquareAllyCells(at, ATTACK_RANGES[attack + actor->unitType * 2].range,
                          ATTACK_RANGES[attack + actor->unitType * 2].minRange,
                          ATTACK_RANGES[attack + actor->unitType * 2].withCenter);
            return;
        }
        SlgFindSquareCells(at, ATTACK_RANGES[attack + actor->unitType * 2].areaRange, 0,
                      ATTACK_RANGES[attack + actor->unitType * 2].withCenter);
        return;
    case 3:
        SlgFindCrossCells(at, ATTACK_RANGES[attack + actor->unitType * 2].areaRange, 0,
                      ATTACK_RANGES[attack + actor->unitType * 2].areaMode);
        SlgSnapToCell(at, at->x, at->y);
        REACH_CELLS[D_00AF5850++] = *at;
        return;
    case 4:
        SlgFindBandAhead(actor, ATTACK_RANGES[attack + actor->unitType * 2].areaRange,
                      ATTACK_RANGES[attack + actor->unitType * 2].areaMode);
        return;
    }
}

/* As SlgFindSquareCells, but the cells held by the other sides are left out (Iris's second attack, on her allies). */
void SlgFindSquareAllyCells(MapPos* from, int size, int unused, short withCenter) {
    MapPos corner;
    int y;
    extern char D_00AF34FC;
    D_00AF5848 = (short*)&D_00AF34FC;
    D_00AF5850 = 0;
    CLEAR_DISTANCES();
    SlgSnapToCell(&corner, from->x, from->y);
    MapPos& cell = *(MapPos*)&from; /* (the game reuses the parameter's slot) */
    SlgPixelToCell(&cell, corner.x, corner.y);
    D_00AF3D00[cell.x + cell.y * 22] = 254;
    corner.x -= (short)size * 48;
    corner.y -= (short)size * 24;
    int n = (short)size;
    int limit = n + 1;
    for (y = 0; y < limit; ++y) {
        for (int x = 0; x < n + 1; ++x) {
            int px = corner.x + x * 96;
            int py;
            if (px >= 0 && px <= 2000 && (py = corner.y + y * 48) >= 0 && py <= 2024) {
                SlgPixelToCell(&cell, corner.x + x * 96, corner.y + y * 48);
                int index = cell.x + cell.y * 22;
                {
                    if (!(MAP_CELL(index) & 0x80001c00) && (D_00AF3D00[index] != 254 || withCenter)) {
                        unsigned short id = SlgGetCellActor(&cell);
                        if (id == 65535 || (unsigned char)g_slgState.actors[id].side == D_00AF4C38) {
                            D_00AF3D00[cell.x + cell.y * 22] = 0;
                            REACH_CELLS[D_00AF5850].x = x * 96 + corner.x;
                            REACH_CELLS[D_00AF5850].y = y * 48 + corner.y;
                            ++D_00AF5850;
                        }
                    }
                }
            }
        }
    }
    corner.x += 48;
    corner.y += 24;
    for (y = 0; y < n; ++y) {
        for (int x = 0; x < (short)size; ++x) {
            int px = corner.x + x * 96;
            int py;
            if (px >= 0 && px <= 2000 && (py = corner.y + y * 48) >= 0 && py <= 2024) {
                SlgPixelToCell(&cell, corner.x + x * 96, corner.y + y * 48);
                int index = cell.x + cell.y * 22;
                {
                    if (!(MAP_CELL(index) & 0x80001c00) && (D_00AF3D00[index] != 254 || withCenter)) {
                        unsigned short id = SlgGetCellActor(&cell);
                        if (id == 65535 || (unsigned char)g_slgState.actors[id].side == D_00AF4C38) {
                            D_00AF3D00[cell.x + cell.y * 22] = 0;
                            REACH_CELLS[D_00AF5850].x = x * 96 + corner.x;
                            REACH_CELLS[D_00AF5850].y = y * 48 + corner.y;
                            ++D_00AF5850;
                        }
                    }
                }
            }
        }
    }
}

/* The cells of a square of 5 round at (mode 2), with its middle. */
void SlgFindSquareAround(MapPos* at, SlgActor* actor) {
    g_slgRangeMode = 2;
    D_00AF4C38 = actor->side;
    D_00AF5850 = 0;
    SlgFindSquareCells(at, 5, 0, 1);
}

/* The cells within 5 steps of at (mode 2). */
void SlgFindCellsAround(MapPos* at, SlgActor* actor) {
    g_slgRangeMode = 2;
    D_00AF4C38 = actor->side;
    D_00AF5850 = 0;
    SlgSearchCells(at, 5, 0, 0);
}

/* Mark the first count reachable cells in cells[] (by cell index; 0: not yet, 1: marked). */
void SlgMarkReachCells(char* cells, short count) {
    int i;
    MapPos* p;
    if (count > 0) {
        p = REACH_CELLS;
        i = count;
        do {
            MapPos cell;
            cell = *p;
            SlgPixelToCell(&cell, cell.x, cell.y);
            if (cells[cell.x + cell.y * 22] == 0) cells[cell.x + cell.y * 22] = 1;
            p++;
        } while (--i);
    }
}

/* Every cell the actor could hit with its attack-th attack after a move (mode 4): the attack's cells from each cell
   it can move to that is free (or its own), as the reachable cells, in the order of the map's rows (it keeps the move's cells in MARKERS meanwhile). */
void SlgFindThreatCells(MapPos* from, SlgActor* actor, int attack) {
    void SlgFindCharacterMoveCells(short, MapPos*, short);
    void SlgFindAttackCells(MapPos*, SlgActor*, int);
    char cells[1936];
    MapPos pos;
    MapPos cell;
    memset(cells, 0, sizeof(cells));
    g_slgRangeMode = 4;
    D_00AF5850 = 0;
    D_00AF4C38 = actor->side;
    SlgFindCharacterMoveCells(actor->character, from, actor->unit.move);
    SlgMarkReachCells(cells, (short)D_00AF5850);
    for (short i = 0; i < D_00AF5850; ++i) MARKERS[i] = REACH_CELLS[i];
    short x = actor->x >> 16;
    REACH_CELLS[D_00AF5850].x = x;
    MARKERS[D_00AF5850].x = x;
    short y = actor->y >> 16;
    REACH_CELLS[D_00AF5850].y = y;
    MARKERS[D_00AF5850].y = y;
    ++D_00AF5850;
    if ((short)D_00AF5850 > 0) {
        int n = (short)D_00AF5850;
        MapPos* p = MARKERS;
        do {
            pos = *p;
            SlgPixelToCell(&cell, pos.x, pos.y);
            unsigned short id = g_slgCellActors[cell.x + cell.y * 22];
            if (id == 65535) {
                SlgFindAttackCells(&pos, actor, attack);
                SlgMarkReachCells(cells, (short)D_00AF5850);
            } else if (g_slgState.actors[id].index == actor->index) {
                SlgFindAttackCells(&pos, actor, attack);
                SlgMarkReachCells(cells, (short)D_00AF5850);
            }
            ++p;
        } while (--n);
    }
    short* col = D_00AF3D00;
    int cols = 22;
    do {
        short* q = col;
        int rows = 88;
        do {
            *q = 255;
            q += 22;
        } while (--rows);
        ++col;
    } while (--cols);
    D_00AF5850 = 0;
    for (short row = 0; row < 88; row++)
        for (short column = 0; column < 22; column++)
            if (cells[row * 22 + column] == 1) {
                D_00AF3D00[row * 22 + column] = 0;
                pos.x = (column * 2 + (row & 1)) * 48;
                pos.y = row * 24;
                SlgSnapToCell(&pos, pos.x, pos.y);
                REACH_CELLS[D_00AF5850].x = pos.x;
                REACH_CELLS[D_00AF5850].y = pos.y;
                ++D_00AF5850;
            }
}

/* The cells for an actor by mode: 0 its move, 5 its allies' cells (SlgFindAllyActorCells), 6 the four cells next to it and its
   own. */
void SlgFindActorCells(SlgActor* actor, short mode, int unused) {
    MapPos pos;
    g_slgRangeMode = mode;
    D_00AF4C38 = actor->side;
    pos.x = (short)(actor->x >> 16);
    pos.y = (short)(actor->y >> 16);
    short range = actor->unit.move;
    switch (mode) {
    case 0:
        D_00AF5850 = 0;
        SlgSearchCells(&pos, range, 0, 0);
        break;
    case 5:
        ((void (*)(SlgActor*, int))SlgFindAllyActorCells)(actor, unused); /* (the game passes it a second argument) */
        break;
    case 6:
        SlgFindCrossCellsAllies(&pos, 1, 0, 2);
        REACH_CELLS[D_00AF5850].x = pos.x;
        REACH_CELLS[D_00AF5850].y = pos.y;
        ++D_00AF5850;
        break;
    }
}

/* The same with SlgFindLineCellsAllies's lines (the allies' cells). */
void SlgFindCrossCellsAllies(MapPos* from, int count, int skip, int mode) {
    CLEAR_DISTANCES();
    MapPos cell;
    MapPos& start = *(MapPos*)&from; /* (the game reuses the parameter's slot) */
    SlgSnapToCell(&start, from->x, from->y);
    *(MapPos*)&D_00AEADE8 = start;
    SlgPixelToCell(&cell, start.x, start.y);
    D_00AF3D00[cell.x + cell.y * 22] = 0;
    D_00AF5850 = 0;
    SlgFindLineCellsAllies(&start, 48, -24, count, skip, mode);
    SlgFindLineCellsAllies(&start, 48, 24, count, skip, mode);
    SlgFindLineCellsAllies(&start, -48, 24, count, skip, mode);
    SlgFindLineCellsAllies(&start, -48, -24, count, skip, mode);
}

/* A line of cells from point (pixels) by (dx, dy) a step: remaining steps, the first skip left out; it stops at a
   blocked cell (0x80001c00) or the map's edge; mode 0: on one height only (it stops at a change), 1: a step may go
   down by g_slgAllyLineDrops[step] at most, up by 1; cells held by another side than the searching one are left out. Each is
   reachable, its distance the step. */
void SlgFindLineCellsAllies(void* point, int dx, int dy, int remaining, int skip, int mode) {
    MapPos* start = (MapPos*)point;
    MapPos cell;
    MapPos pos;
    pos.x = start->x;
    pos.y = start->y;
    SlgSnapToCell(&cell, pos.x, pos.y);
    SlgPixelToCell(&cell, cell.x, cell.y);
    short step = 0;
    short height;
    D_00AF503C = D_00AF584E = MAP_CELL(cell.x + cell.y * 22) & 31;
    pos.x = start->x + dx;
    pos.y = start->y + dy;
    height = D_00AF584E;
    while ((short)remaining--) {
        short cur;
        unsigned short actor;
        int index;
        --skip;
        if ((short)skip >= 0) {
            pos.x = (short)(pos.x + dx);
            pos.y = (short)(pos.y + dy);
            ++step;
            continue;
        }
        SlgSnapToCell(&cell, pos.x, pos.y);
        SlgPixelToCell(&cell, cell.x, cell.y);
        index = cell.x + cell.y * 22;
        if (MAP_CELL(index) & 0x80001c00) break;
        cur = MAP_CELL(index) & 31;
        D_00AF503C = D_00AF584E;
        D_00AF584E = cur;
        actor = g_slgCellActors[index];
        if ((short)mode == 0) {
            if (D_00AF503C != cur) break;
            goto check;
        } else if ((short)mode == 1) {
            index = cell.x + cell.y * 22;
            {
                int diff = cur - height;
                if (diff <= g_slgAllyLineDrops[step] || diff > 1) goto next;
            }
        check:
            if (actor != 65535 && (unsigned char)g_slgState.actors[actor].side != D_00AF4C38) goto next;
        } else {
            if (actor != 65535 && (unsigned char)g_slgState.actors[actor].side != D_00AF4C38) goto next;
        }
        D_00AF3D00[index] = step;
        REACH_CELLS[D_00AF5850++] = pos;
    next:
        pos.x = (short)(pos.x + dx);
        pos.y = (short)(pos.y + dy);
        ++step;
        if (pos.x < 0 || pos.x > 2048 || pos.y < 0 || pos.y > 2048) break;
    }
}

/* The cells of the Flower Division's actors in play (side 0): D_00AF3D00 has each one's index there, and the reachable
   cells (D_00AF5040) are those cells. (The actor's own cell is the middle, D_00AEADE8.) */
void SlgFindAllyActorCells(SlgActor* actor) {
    CLEAR_DISTANCES();
    MapPos cell;
    MapPos& at = *(MapPos*)&actor; /* (the game reuses the parameter's slot) */
    SlgSnapToCell(&at, (short)(actor->x >> 16), (short)(actor->y >> 16));
    *(MapPos*)&D_00AEADE8 = at;
    SlgPixelToCell(&cell, at.x, at.y);
    D_00AF3D00[cell.x + cell.y * 22] = 0;
    D_00AF5850 = 0;
    /* (the count read as 32 bits, as the game reads it) */
    for (int i = 0; i < (int)(unsigned short)*(unsigned*)&g_slgState.actorCount; i++) {
        SlgActor* a = &g_slgState.actors[i];
        if (a->side == 0 && a->step != 255) {
            SlgSnapToCell(&at, (short)(a->x >> 16), (short)(a->y >> 16));
            SlgPixelToCell(&cell, at.x, at.y);
            D_00AF3D00[cell.x + cell.y * 22] = a->index;
            REACH_CELLS[D_00AF5850++] = at;
        }
    }
}

/* Draw the walk's destination cursor on its cell (started if it isn't, as the mode's marker). */
void SlgDrawWalkCursor(void) {
    int SlgPlayAnime(int images, int anime, SlgAnime*, int);
    void SlgMoveAnime(int anime, SlgPoint* at);
    MapPos cell;
    SlgPixelToCell(&cell, g_slgWalkDestX, g_slgWalkDestY);
    WALK_CURSOR.x = (g_slgWalkDestX - g_slgState.scrollX - 0x140) << 16;
    WALK_CURSOR.depth = 0x100;
    WALK_CURSOR.y = (g_slgWalkDestY - (MAP_CELL(cell.x + cell.y * 22) & 0x1f) * 48 - g_slgState.scrollY - 0xd8) << 16;
    if (WALK_CURSOR.handle == 0) SlgPlayAnime(D_00AE88A0, g_slgRangeMarkerAnimes[(*(int*)&g_slgRangeMode) & 0xffff], &WALK_CURSOR, 4);
    SlgMoveAnime(WALK_CURSOR.handle, (SlgPoint*)&WALK_CURSOR.x);
    D_00AF5D64 = 1;
}

/* The path's cells, from the destination back (with g_slgPath's directions). */
#define PATH_CELLS ((MapPos*)D_00AF5448)

/* Find the actor's path to (x, y) (pixels) in the move's distances (D_00AF3D00): back from the destination, each step
   to a nearer cell no more than one height up. 0: the cell can't be reached (a wall, out of reach, or the actor's
   own). Else the path is set (g_slgPath, g_slgPathSteps) and the actor turned to its first step. */
int SlgFindPath(SlgActor* actor, short destX, short destY) {
    MapPos cell;
    short x, y;
    g_slgPathSteps = 0;
    SlgSnapToCell(&cell, destX, destY);
    x = cell.x;
    y = cell.y;
    g_slgWalkDestX = x;
    g_slgWalkDestY = y;
    D_00AF5444 = (short)(actor->x >> 16);
    D_00AF5446 = (short)(actor->y >> 16);
    SlgPixelToCell(&cell, x, y);
    int i = cell.x + 22 * cell.y;
    if (MAP_CELL(i) & 0x400) return 0;
    if (D_00AF3D00[i] == 255) return 0;
    if (D_00AF3D00[i] == 0) return 0;
    for (;;) {
        SlgPixelToCell(&cell, x, y);
        i = cell.x + 22 * cell.y;
        int height = MAP_CELL(i) & 31;
        int distance = D_00AF3D00[i];
        short next;
        SlgPixelToCell(&cell, x + (48), y + (-24));
        i = cell.x + 22 * cell.y;
        next = D_00AF3D00[i];
        if (distance > next && (int)(height - (MAP_CELL(i) & 31)) <= 1) {
            int n = g_slgPathSteps;
            PATH_CELLS[n].x = x;
            PATH_CELLS[n].y = y;
            g_slgPath[n] = 0;
            ++g_slgPathSteps;
            x += (48);
            y += (-24);
            if (!next) break;
            continue;
        }
        SlgPixelToCell(&cell, x + (48), y + (24));
        i = cell.x + 22 * cell.y;
        next = D_00AF3D00[i];
        if (distance > next && (int)(height - (MAP_CELL(i) & 31)) <= 1) {
            int n = g_slgPathSteps;
            PATH_CELLS[n].x = x;
            PATH_CELLS[n].y = y;
            g_slgPath[n] = 1;
            ++g_slgPathSteps;
            x += (48);
            y += (24);
            if (!next) break;
            continue;
        }
        SlgPixelToCell(&cell, x + (-48), y + (24));
        i = cell.x + 22 * cell.y;
        next = D_00AF3D00[i];
        if (distance > next && (int)(height - (MAP_CELL(i) & 31)) <= 1) {
            int n = g_slgPathSteps;
            PATH_CELLS[n].x = x;
            PATH_CELLS[n].y = y;
            g_slgPath[n] = 2;
            ++g_slgPathSteps;
            x += (-48);
            y += (24);
            if (!next) break;
            continue;
        }
        SlgPixelToCell(&cell, x + (-48), y + (-24));
        i = cell.x + 22 * cell.y;
        next = D_00AF3D00[i];
        if (distance > next && (int)(height - (MAP_CELL(i) & 31)) <= 1) {
            int n = g_slgPathSteps;
            PATH_CELLS[n].x = x;
            PATH_CELLS[n].y = y;
            g_slgPath[n] = 3;
            ++g_slgPathSteps;
            x += (-48);
            y += (-24);
            if (!next) break;
            continue;
        }
    }
    --g_slgPathSteps;
    (*(short*)&D_00AF5C54) = g_slgPathSteps;
    unsigned char facing = (g_slgPath[g_slgPathSteps] - 2) & 3; /* (the way back from its first step's) */
    actor->facing = facing;
    SlgTurnActor(actor, actor->facing);
    return 1;
}

/* The square of the distance between two positions. */
int SlgDistanceSquared(MapPos* a, MapPos* b) {
    int y = a->y;
    int by = b->y;
    int x = a->x;
    int bx = b->x;
    x -= bx;
    y -= by;
    return x * x + y * y;
}

/* The actor nearest to the actor among those on the reachable cells (its own index if there is none). */
short SlgFindNearestReachActor(SlgActor* actor) {
    int best = 0x7fffffff;
    short result = actor->index;
    MapPos pos;
    pos.x = (short)(actor->x >> 16);
    pos.y = (short)(actor->y >> 16);
    for (int i = 0; (short)i < D_00AF5850; ++i) {
        MapPos* p = &REACH_CELLS[(short)i];
        MapPos cell = *p;
        SlgPixelToCell(&cell, cell.x, cell.y);
        unsigned short id = SlgGetCellActor(&cell);
        if (id != 0xffff) {
            int d = SlgDistanceSquared(p, &pos);
            d = abs(d);
            if (d < best) {
                best = d;
                result = id;
            }
        }
    }
    return result;
}
