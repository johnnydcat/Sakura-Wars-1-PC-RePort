/* 40 functions from 0x004788F0 to 0x00479BA0: the map's data (one original object: its .data from 0x5452C4, its .bss from
   0xAF2590, the map's tables, which the next object uses): which actor stands on each cell, the actors' animation
   objects and their resources, and a unit's walk along a path. */
#include "common.h"
#include <windows.h>
#include "string.h"
#include "slg.h"



/* Its data, in the order the game has it. */
short D_005452C4[20] = {1, 1, 1, 1, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 1};  /* the walk's frames that
                                                                                    don't move the unit */

short g_slgCellActors[88][22] = {0};     /* the actor on each cell, -1: none */
unsigned g_slgWalkFast = 0;            /* 1: the walk is sped up (OK or the fast button) */
int D_00AF34B4 = 0;                 /* when it was */
int D_00AF34B8 = 0;
int D_00AF34BC[2] = {0};  /* (nothing refers to it by its address) */
int D_00AF34C4 = 0;
int D_00AF34C8 = 0;
int D_00AF34CC = 0;
int D_00AF34D0 = 0;
int D_00AF34D4 = 0;
int D_00AF34D8 = 0;
int D_00AF34DC = 0;
int D_00AF34E0 = 0;
int D_00AF34E4 = 0;
int D_00AF34E8 = 0;
int D_00AF34EC = 0;
int D_00AF34F0 = 0;
int D_00AF34F4[2] = {0};  /* (nothing refers to it by its address) */
int D_00AF34FC = 0;
int D_00AF3500[254] = {0};/* (nothing refers to it by its address) */
short D_00AF38F8 = 0;         /* (nothing refers to it by its address) */
short D_00AF38FA = 0;
short D_00AF38FC[514] = {0};
short D_00AF3D00[88][22] = {0};     /* by cell, 255: out of reach (SlgGetActorAtPoint; the next object fills it) */
int D_00AF4C20 = 0;
int D_00AF4C24 = 0;
int D_00AF4C28 = 0;
int D_00AF4C2C = 0;
short g_slgWalkDestX = 0;               /* the walk's destination, in pixels */
short g_slgWalkDestY = 0;
int D_00AF4C34 = 0;
int D_00AF4C38 = 0;
short D_00AF4C3C[512] = {0};
int D_00AF503C = 0;
short D_00AF5040[512] = {0};
int D_00AF5440 = 0;
int D_00AF5444 = 0;
short D_00AF5448[510] = {0};
int D_00AF5844 = 0;
int D_00AF5848 = 0;
short g_slgPathSteps = 0;               /* the path's steps left (g_slgPath) */
short D_00AF584E = 0;
int D_00AF5850 = 0;
int D_00AF5854 = 0;
int D_00AF5858[255] = {0};/* (nothing refers to it by its address) */
int D_00AF5C54 = 0;
int D_00AF5C58 = 0;
unsigned char g_slgPath[264] = {0};    /* the path: a direction per step, from the last */
int D_00AF5D64 = 0;
extern unsigned int D_00AEAF04;

/* (the game's code reads the count as 32 bits, every time: volatile) */
#define ACTOR_COUNT_V (*(volatile unsigned*)&g_slgState.actorCount)
#define CELL_ACTOR(col, row) g_slgCellActors[0][(col) + (row) * 22]

/* Empty the cells' actors (-1). */
void SlgClearCellActors() {
    short* col = &g_slgCellActors[0][0];
    do {
        short* p = col;
        int n = 88;
        do {
            *p = -1;
            p += 22;
        } while (--n);
        ++col;
    } while ((int)col < (int)&g_slgCellActors[0][22]);
}

/* Record the actor on its cell (if it has flag 0x2000). (The game's code keeps the cell in the parameter's own
   stack slot: volatile.) */
void SlgPutActorOnCell(SlgActor* volatile actor) {
    int SlgPixelToCell(...);
    SlgActor* self = actor;
    SlgCell& cell = *(SlgCell*)&actor;   /* (the parameter's slot) */
    if (self->flags & 0x2000) {
        SlgPixelToCell(&cell, (int)(short)(self->x >> 16), (int)(short)(self->y >> 16));
        CELL_ACTOR(cell.x, cell.y) = self->index;
    }
}

/* The actor on a cell (-1: none). */
short SlgGetCellActor(short* cell) { return CELL_ACTOR(cell[0], cell[1]); }

/* Take the actor off its cell. (Its cell goes in the parameter's slot, as the game's.) */
void SlgTakeActorOffCell(SlgActor* actor) {
    int SlgSnapToCell(...), SlgPixelToCell(...);
    SlgCell& cell = *(SlgCell*)&actor;   /* (the parameter's slot) */
    SlgSnapToCell(&cell, (int)(short)(actor->x >> 16), (int)(short)(actor->y >> 16));
    SlgPixelToCell(&cell, cell.x, cell.y);
    CELL_ACTOR(cell.x, cell.y) = -1;
}

/* Load the anime resources the actor's unit type uses. */
void SlgLoadActorAnimes(SlgActor* actor) {
    void func_00478AE0(SlgActor*), func_00478B20(SlgActor*), func_00478B60(SlgActor*);
    int SlgLoadActorAnime(...);
    switch (actor->unitType) {
    case 0: case 7: func_00478AE0(actor); SlgLoadActorAnime(actor, 22); return;
    case 4: case 11: func_00478AE0(actor); SlgLoadActorAnime(actor, 18); SlgLoadActorAnime(actor, 19); return;
    case 1: case 2: case 3: case 5: case 6: case 8: case 9: case 10: case 12: case 13: func_00478AE0(actor); return;
    case 14: case 15: case 16: case 17: case 18: case 19: case 34: case 35: case 48: case 49: case 50:
        func_00478B20(actor); SlgLoadActorAnime(actor, 21); return;
    case 20: case 21: case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29: case 30: case 31:
    case 32:
        func_00478B60(actor); return;
    case 33: SlgLoadActorAnime(actor, 6); SlgLoadActorAnime(actor, 8); SlgLoadActorAnime(actor, 9);
    }
}

/* The Flower Division's resources: 0 and 4, and 5 and 6 when D_00AEAF04 isn't 0. */
void func_00478AE0(SlgActor* actor) {
    int SlgLoadActorAnime(...);
    SlgLoadActorAnime(actor, 0);
    SlgLoadActorAnime(actor, 4);
    if ((*(int*)&D_00AEAF04) != 0) {
        SlgLoadActorAnime(actor, 5);
        SlgLoadActorAnime(actor, 6);
    }
}

void func_00478B20(SlgActor* actor) {
    int SlgLoadActorAnime(...);
    SlgLoadActorAnime(actor, 0); SlgLoadActorAnime(actor, 4);
    if ((int)D_00AEAF04 < 0 || (int)D_00AEAF04 > 1) { SlgLoadActorAnime(actor, 5); SlgLoadActorAnime(actor, 6); }
}

void func_00478B60(SlgActor* actor) {
    int SlgLoadActorAnime(...);
    SlgLoadActorAnime(actor, 0); SlgLoadActorAnime(actor, 4); SlgLoadActorAnime(actor, 21);
    if ((int)D_00AEAF04 < 0 || (int)D_00AEAF04 > 2) { SlgLoadActorAnime(actor, 5); SlgLoadActorAnime(actor, 6); }
}

int IsButtonPressed(...), IsButtonHeld(...), SetAnimeSpeed(...), GetAnimeCurrentFrame(...), SlgPixelToCell(...), SlgSetActorState(...);
int GetGameTime(...), GetAnimeFrameCount(...), GetAnimeFrameDuration(...);
int SlgMoveActorAhead(SlgActor*, int, int);

/* Put an actor on the map: snap it to its cell, at the cell's height, load its resources and make its animation
   object as its map entry's field_07 says. */
void SlgPlaceActor(SlgActor* actor) {
    int SlgSnapToCell(...), SlgPixelToCell(...), SlgLoadActorAnimes(...), SlgSetActorState(...);
    int func_004814C0(unsigned char);
    int func_00478DA0(...), func_00478DE0(...), func_00478DD0(...);
    extern unsigned g_slgMapCells2[];
    SlgActor* self = actor;
    short point[2];
    SlgSnapToCell(point, (int)(short)(self->x >> 16), (int)(short)(self->y >> 16));
    int x = point[0], y = point[1];
    self->x = x << 16;
    self->y = y << 16;
    self->lift = 0;
    SlgPixelToCell(point, x, y);
    unsigned cell = g_slgMapCells2[point[0] + point[1] * 22];
    *(unsigned*)&self->cell = cell;
    int h = (cell & 31) * 0x300000;
    self->height = h;
    self->y += h;
    SlgLoadActorAnimes(self);
    switch ((unsigned char)self->field_07) {
    case 0: func_00478DA0(self, self->x, self->y, func_004814C0(self->unitType)); SlgSetActorState(self, 0); return;
    case 1: func_00478DA0(self, self->x, self->y, func_004814C0(self->unitType)); return;
    case 2: func_00478DE0(self, self->x, self->y, func_004814C0(self->unitType)); return;
    case 4: func_00478DD0(self, self->x, self->y, func_004814C0(self->unitType)); return;
    }
}

/* Make the actor's animation object, its bank and flip by its facing. */
void SlgMakeActorAnime(SlgActor* actor, int kind) {
    int SlgNewAnime(...);
    switch ((unsigned char)actor->facing) {
    case 0: actor->anime = (SlgAnime*)SlgNewAnime(3, 0, kind); return;
    case 1: actor->anime = (SlgAnime*)SlgNewAnime(2, 0, kind); return;
    case 2: actor->anime = (SlgAnime*)SlgNewAnime(2, 0x10, kind); return;
    case 3: actor->anime = (SlgAnime*)SlgNewAnime(3, 0x10, kind);
    }
}

/* Set up a new animation object: state 0, its depth and field_1E from where it stands, and record it on its
   cell. */
void SlgInitActorAnime(SlgActor* actor) {
    int SlgSetAnimeDepth(...);
    int func_00478ED0(...);
    int SlgPutActorOnCell(...);
    if (actor->anime != 0) {
        actor->anime->field_2E = 0x10;
        actor->anime->flags = 2;
        actor->state = 0;
        SlgSetAnimeDepth(actor->anime, &actor->x);
        func_00478ED0(actor);
        SlgPutActorOnCell(actor);
    }
}

void func_00478DA0(SlgActor* actor, int x, int y, int kind) {
    int SlgMakeActorAnime(...);
    int SlgInitActorAnime(...);
    actor->anime = 0;
    actor->effect = 0;
    SlgMakeActorAnime(actor, kind);
    SlgInitActorAnime(actor);
}

/* An actor drawn by no animation object (its map entry's field_07 4). */
void func_00478DD0(SlgActor* actor) {
    actor->anime = 0;
    actor->effect = 0;
}

void func_00478DE0(SlgActor* actor, int x, int y, int kind) {
    int SlgMakeActorAnime(...);
    int SlgInitActorAnime(...);
    actor->anime = 0;
    actor->effect = 0;
    SlgMakeActorAnime(actor, kind);
    SlgInitActorAnime(actor);
}

/* Turn the actor to a facing (0-3): its bank and flip, and restart its animation (sped up with the walk). */
void SlgTurnActor(unsigned char* p, unsigned facing) {
    int SlgChangeAnimeBank(...); int SlgRestartActorAnime(...); int SetAnimeSpeed(...);
    SlgActor* actor = (SlgActor*)p;
    switch (facing) {
    case 0: actor->facing = 0; SlgChangeAnimeBank(actor->anime, 1); actor->anime->flip = 0; break;
    case 1: actor->facing = 1; SlgChangeAnimeBank(actor->anime, 0); actor->anime->flip = 0; break;
    case 2: actor->facing = 2; SlgChangeAnimeBank(actor->anime, 0); actor->anime->flip = 16; break;
    case 3: actor->facing = 3; SlgChangeAnimeBank(actor->anime, 1); actor->anime->flip = 16; break;
    }
    SlgRestartActorAnime(actor, 4);
    if (g_slgWalkFast) SetAnimeSpeed(actor->anime->handle, 1024);
}

/* The animation object's field_1E by the bits 16-17 of the actor's cell. */
void func_00478ED0(SlgActor* actor) {
    switch ((*(unsigned*)&actor->cell >> 16) & 3) {
    case 0: actor->anime->field_1E = 8192; break;
    case 1: actor->anime->field_1E = 16384; break;
    case 2: actor->anime->field_1E = 0; break;
    }
}

/* Set flag 8 on every actor. */
void SlgSetActorsFlag8() {
    int i = 0;
    unsigned* p;
    if (*(unsigned short*)&g_slgState.actorCount > 0) {
        p = &g_slgState.actors[0].flags;
        do {
            *p |= 8;
            p += 53;
            ++i;
        } while (i < (int)(ACTOR_COUNT_V & 65535));
    }
}

/* Clear flag 8 on every actor. */
void SlgClearActorsFlag8() {
    int i = 0;
    unsigned* p;
    if (*(unsigned short*)&g_slgState.actorCount > 0) {
        p = &g_slgState.actors[0].flags;
        do {
            *p &= ~8;
            p += 53;
            ++i;
        } while (i < (int)(ACTOR_COUNT_V & 65535));
    }
}

/* Draw the unit sprite 0 of D_00AE8B4C under a unit at pos (on the screen, 16.16), unless g_slgFlags has 64. */
void func_00478F90(int* pos) {
    extern unsigned D_00AE8B4C;
    int GetUnitSprId(...); int SlgPutSprite(...);
    if (!(*(unsigned char*)&g_slgFlags & 64)) {
        int texture = D_00AE8B4C;
        short x = (short)(pos[0] >> 16);
        short y = (short)(pos[1] >> 16);
        int sx = x + 272;
        int sy = y + 216;
        SlgPutSprite(0, GetUnitSprId(texture, 0), sx, sy, 4, 1, 257, 0);
    }
}

/* The animation object's depth from a map position. */
void SlgSetAnimeDepth(SlgAnime* anime, int* xy) {
    int SlgDepthOfY(...); int SlgSetAnimeHandleDepth(...);
    if (anime) {
        short depth = SlgDepthOfY((short)(xy[0] >> 16), (short)(xy[1] >> 16));
        anime->depth = depth;
        SlgSetAnimeHandleDepth(anime->handle, (int)depth);
    }
}

/* An actor's frame: its depth, then its map entry kind's handler (g_slgState.actorHandlers) with its screen position. */
void SlgRunActor(SlgActor* actor) {
    int SlgActorScreenPos(...);
    char pos[8];
    SlgActorScreenPos(pos, actor);
    SlgSetAnimeDepth(actor->anime, &actor->x);
    void (*handler)(SlgActor*, void*) = g_slgState.actorHandlers[(unsigned char)actor->field_07];
    if (handler) handler(actor, pos);
}

/* A walk's step to the next cell: replay the frames since it started (moving on the frames D_005452C4 doesn't
   hold back, 4 times as fast once sped up); 1 when it has gone the cell's 48 pixels (42 sped up). */
int SlgWalkStep(SlgActor* actor) {
    long step = 0x20000, threshold, half = 0x10000, ticks;
    unsigned count, index, elapsed;
    if (actor->state == 10 && (actor->flags & 512)) {
        actor->moveFrame = 0;
        return 0;
    }
    {
        long now = GetGameTime(), start = actor->moveStart;
        ticks = (now >= start ? now - start : now - start) * 60 / 1000;
        threshold = (D_00AF34B4 >= start ? D_00AF34B4 - start : D_00AF34B4 - start) * 60 / 1000;
    }
    count = GetAnimeFrameCount(actor->anime->resource, actor->anime->bank);
    elapsed = 0;
    if (!count) count = 1;
    *(__int64*)&actor->x = *(__int64*)actor->moveFrom;
    actor->lift = actor->moveFrom[2];
    index = actor->moveFrame % count;
    for (int i = 0; i < ticks; ++i) {
        elapsed += 1;
        if (g_slgWalkFast && i >= threshold) {
            step = 0x80000;
            half = 0x40000;
            elapsed += 3;
        }
        if (actor->unitType != 25 && actor->state == 1) {
            unsigned duration = GetAnimeFrameDuration(actor->anime->resource, actor->anime->bank, index);
            if (elapsed >= duration || (short)duration < 0) {
                index = (index + 1) % count;
                elapsed = 0;
            }
            if (D_005452C4[index]) continue;
        }
        if (g_slgWalkFast && i >= threshold) {
            if ((short)(*(unsigned*)&actor->lift >> 16) >= 42) goto complete;
        } else if ((short)(*(unsigned*)&actor->lift >> 16) >= 48) goto complete;
        if (!SlgMoveActorAhead(actor, step, half)) return 0;
        actor->lift += step;
    }
    return 0;
complete:
    actor->lift = 0;
    return 1;
}

/* Move the actor by (dx, dy) in its facing's direction, if it stays on the map; its cell then. 0 if it would
   leave the map. */
int SlgMoveActorAhead(SlgActor* actor, int dx, int dy) {
    int SlgPixelToCell(...), func_00478ED0(...);
    int x, y, a, b;
    short point[2];
    switch ((unsigned char)actor->facing) {
    case 0: x = dx; x += actor->x; y = actor->y - dy; a = x + 0xe0000; b = y - 0x80000; goto check;
    case 1: x = dx; x += actor->x; y = dy; y += actor->y; a = x + 0xe0000; b = y + 0x80000; goto check;
    case 2: x = actor->x - dx; y = dy; y += actor->y; a = x - 0xe0000; b = y + 0x80000; goto check;
    case 3: x = actor->x - dx; y = actor->y - dy; a = x - 0xe0000; b = y - 0x80000; goto check;
    default: while (dx || !dx) {}   /* (the game's code loops forever on another facing) */
    }
check:
    if (a <= 0) return 0;
    if (a >= 0x8000000) return 0;
    if (b <= 0) return 0;
    if (b >= 0x8000000) return 0;
    point[0] = (short)(x >> 16);
    point[1] = (short)(y >> 16);
    SlgPixelToCell(point, (int)point[0], (int)point[1]);
    *(unsigned*)&actor->cell = ((unsigned*)g_slgState.mapCells)[point[0] + point[1] * 22];
    func_00478ED0(actor);
    actor->y = y;
    actor->x = x;
    return 1;
}

/* The map cell ahead of the actor (in its facing's direction). */
int SlgGetCellAhead(SlgActor* actor) {
    int SlgPixelToCell(...);
    int y, x;
    short pt[2];
    switch ((unsigned char)actor->facing) {
    case 0: x = (short)(actor->x >> 16) + 48; goto Y;
    case 1: x = (short)(actor->x >> 16) + 48; y = (short)(actor->y >> 16) + 24; goto T;
    case 2: x = (short)(actor->x >> 16) - 48; y = (short)(actor->y >> 16) + 24; goto T;
    case 3: x = (short)(actor->x >> 16) - 48; goto Y;
    default: while (actor || !actor) {}   /* (the game's code loops forever on another facing) */
    }
Y:
    y = (short)(actor->y >> 16) - 24;
T:
    SlgPixelToCell(pt, x, y);
    return ((unsigned*)g_slgState.mapCells)[pt[0] + pt[1] * 22];
}

/* If the cell ahead is at another height than the actor's, go to state 10 (and 1). (The cell goes in the
   parameter's slot, as the game's.) */
int func_00479440(SlgActor* actor) {
    int SlgPixelToCell(...);
    SlgActor* self = actor;
    SlgPixelToCell(&actor, (int)(short)(actor->x >> 16), (int)(short)(actor->y >> 16));
    unsigned ahead = SlgGetCellAhead(self) & 31;
    unsigned here = *(unsigned*)&self->cell & 31;
    if (here != ahead) {
        self->state = 10;
        self->anime->userState = 0;
        return 1;
    }
    return 0;
}

/* Walk the actor along the path (g_slgPath, g_slgPathSteps steps) to g_slgWalkDestX/32, a cell at a time; OK or the
   fast button speeds it up. 1 when it has arrived. */
int SlgWalkPath(SlgActor* actor) {
    int SlgPutActorOnCell(...); int SlgTakeActorOffCell(...);
    short pos[2];
    if ((IsButtonPressed(0) || IsButtonHeld(2)) && !g_slgWalkFast) {
        SetAnimeSpeed(actor->anime->handle, 1024);
        D_00AF34B4 = GetGameTime();
        g_slgWalkFast = 1;
    }
    switch (*(unsigned*)&actor->step) {
    case 0:
        SlgTakeActorOffCell(actor);
        if ((unsigned char)actor->character == 4) {
            if ((unsigned char)actor->state == 1 || (unsigned char)actor->state == 10) actor->step = 3;
            return 0;
        }
        SlgPixelToCell(pos, (int)(short)(actor->x >> 16), (int)(short)(actor->y >> 16));
        *(unsigned*)&actor->cell = ((unsigned*)g_slgState.mapCells)[pos[0] + pos[1] * 22];
        func_00479440(actor);
        g_slgWalkFast = 0;
        if ((unsigned char)actor->state == 1 || (unsigned char)actor->state == 10) {
            actor->moveFrame = GetAnimeCurrentFrame(actor->anime->handle);
            actor->moveStart = GetGameTime();
            actor->moveFrom[0] = actor->x;
            actor->moveFrom[1] = actor->y;
            actor->moveFrom[2] = actor->lift;
            ++actor->step;
        }
        break;
    case 1:
        SlgSetAnimeDepth(actor->anime, &actor->x);
        if (SlgWalkStep(actor)) ++actor->step;
        break;
    case 2: {
        if ((unsigned char)actor->state == 10) break;
        int* xy = &actor->x;
        SlgSetAnimeDepth(actor->anime, xy);
        SlgPixelToCell(pos, (int)(short)(xy[0] >> 16), (int)(short)(actor->y >> 16));
        *(unsigned*)&actor->cell = ((unsigned*)g_slgState.mapCells)[pos[0] + pos[1] * 22];
        if (!g_slgPathSteps) {
            ++actor->step;
            break;
        }
        unsigned short old = (unsigned char)actor->facing;
        --g_slgPathSteps;
        unsigned char dir = (g_slgPath[g_slgPathSteps] - 2) & 3;
        actor->facing = dir;
        if ((unsigned short)(unsigned char)actor->facing != old)
            SlgTurnActor((unsigned char*)actor, (unsigned char)actor->facing);
        unsigned ahead = SlgGetCellAhead(actor) & 31;
        unsigned here = *(unsigned*)&actor->cell & 31;
        if (here != ahead) SlgSetActorState(actor, 10);
        actor->step = 1;
        actor->moveFrame = GetAnimeCurrentFrame(actor->anime->handle);
        actor->moveStart = GetGameTime();
        *(__int64*)actor->moveFrom = *(__int64*)&actor->x;
        actor->moveFrom[2] = actor->lift;
        break;
    }
    case 3:
        if ((unsigned char)actor->state == 10) break;
        actor->x = (int)g_slgWalkDestX << 16;
        actor->y = (int)g_slgWalkDestY << 16;
        SlgPixelToCell(pos, (int)(short)(actor->x >> 16), (int)(short)(actor->y >> 16));
        *(unsigned*)&actor->cell = ((unsigned*)g_slgState.mapCells)[pos[0] + pos[1] * 22];
        actor->height = (*(unsigned*)&actor->cell & 31) * 0x300000;
        func_00478ED0(actor);
        SlgPutActorOnCell(actor);
        return 1;
    }
    return 0;
}

/* 1 if a point (from the screen's centre) is on the screen, with a margin. */
int SlgIsOnScreen(int x, int y) {
    if ((((-0x1c0 < x) && (x < 0x1c0)) && (-0x120 < y)) && (y < 0x160)) {
        return 1;
    }
    return 0;
}

/* The actor on the cell at a map point, if the cell isn't out of reach (D_00AF3D00 255); -1 if not. (The cell
   goes in y's slot, as the game's.) */
short SlgGetActorAtPoint(int x, int y) {
    int SlgSnapToCell(...); int SlgPixelToCell(...);
    SlgCell& cell = *(SlgCell*)&y;   /* (y's slot) */
    SlgSnapToCell(&cell, x, y);
    SlgPixelToCell(&cell, cell.x, cell.y);
    int i = (cell.x + cell.y * 22) * 2;
    if (*(short*)((char*)D_00AF3D00 + i) != 255) return *(short*)((char*)g_slgCellActors + i);
    return -1;
}

/* Which way (0-3) the actor would face to look at actor `id`. */
int SlgGetFacingTowards(SlgActor* actor, unsigned id) {
    int off = (id & 65535) * 212;
    int y = *(int*)((char*)&g_slgState.actors[0].y + off) - actor->y;
    int x = *(int*)((char*)&g_slgState.actors[0].x + off) - actor->x;
    if (x > 0) return y > 0;
    return 2 + (y <= 0);
}

/* How many actors have flag 1. */
int SlgCountFlag1Actors() {
    short i = 0;
    int count = 0;
    if ((int)(SLG_ACTOR_COUNT32) > 0) {
        int index = 0;
        do {
            if (*(unsigned char*)&g_slgState.actors[index].flags & 1) ++count;
            ++i;
            index = i;
        } while (index < (int)(SLG_ACTOR_COUNT32));
    }
    return count;
}

/* The index of a character's actor (on side 0, 1 or 2); 0xffff if none. */
unsigned short SlgFindCharacterActor(unsigned short character) {
    for (short i = 0; i < (int)(SLG_ACTOR_COUNT32); ++i) {
        if ((unsigned short)(unsigned char)g_slgState.actors[i].character == character) {
            char side = g_slgState.actors[i].side;
            if (side == 0 || side == 1 || side == 2)
                return g_slgState.actors[i].index;
        }
    }
    return 0xffff;
}

/* Set the bits of a mask (its low byte) on every actor's flags. */
void SlgSetActorsFlags(int unused, unsigned mask) {
    short i = 0;
    unsigned count;
    for (; i < (unsigned short)(count = ACTOR_COUNT_V); ++i) g_slgState.actors[(int)i].flags |= mask & 255;
}

/* Clear them. */
void SlgClearActorsFlags(int unused, unsigned mask) {
    short i = 0;
    if (*(unsigned short*)&g_slgState.actorCount > i) {
        unsigned m = ~(mask & 255);
        int n = 0;
        unsigned count;
        do {
            g_slgState.actors[n].flags &= m;
            ++i;
            count = ACTOR_COUNT_V;
            n = i;
        } while (n < (int)(count & 65535));
    }
}

/* The animation object's bank by the actor's facing (2 or 3). */
void func_004799B0(unsigned char* p) {
    int SlgSetAnimeBank(...);
    SlgActor* actor = (SlgActor*)p;
    switch ((unsigned char)actor->facing) {
    case 1: SlgSetAnimeBank(actor->anime, 2); return;
    case 2: SlgSetAnimeBank(actor->anime, 2); return;
    case 0: SlgSetAnimeBank(actor->anime, 3); return;
    case 3: SlgSetAnimeBank(actor->anime, 3); return;
    }
}

/* Restart the actor's animation (its resource 0, at its object's bank), where it was drawn. */
void SlgRestartActorAnime(SlgActor* actor, int mode) {
    int GetAnimeAlpha(...); int GetAnimePos(...); int SlgPlayAnime(...); int MoveAnime(...); int SlgSetAnimeAlpha(...);
    int x;
    int y;
    int saved;
    SlgAnime* anime = actor->anime;
    if (anime) {
        int present = 0;
        if (anime->handle) {
            present = 1;
            saved = GetAnimeAlpha(anime->handle);
            GetAnimePos(anime->handle, &x, &y);
        } else saved = y;
        SlgPlayAnime(actor->animes[0], anime->bank, anime, mode);
        if (present) {
            MoveAnime(anime->handle, x, y);
            SlgSetAnimeAlpha(anime, saved);
        }
    }
}

/* Start the actor's second animation object (its resource 4). */
void SlgStartActorEffect(SlgActor* actor, int mode) {
    int SlgPlayAnime(...);
    SlgAnime* anime = actor->effect;
    if (anime != 0) {
        SlgPlayAnime(actor->animes[4], anime->bank, anime, mode);
    }
}

/* Load the actor's anime resource n (its unit type's) if it isn't. */
void SlgLoadActorAnime(SlgActor* actor, int n) {
    int SlgLoadUnitImages(...);
    if ((actor != 0) && (actor->animes[n] == 0)) {
        actor->animes[n] = SlgLoadUnitImages(actor->unitType, n);
    }
}

/* Free the actor's anime resource n. */
void SlgFreeActorAnime(SlgActor* actor, int n) {
    int SlgReleaseImages(...);
    int* resource;
    if ((actor != 0) && (resource = &actor->animes[n], *resource != 0)) {
        SlgReleaseImages(resource);
    }
}

/* Load the actor's resource 0 by SlgLoadNpcImages (unclear how it differs). */
void SlgLoadNpcActorImages(SlgActor* actor) {
    int SlgLoadNpcImages(...);
    if ((actor != 0) && (actor->animes[0] == 0)) {
        actor->animes[0] = SlgLoadNpcImages(actor->unitType);
    }
}

/* Stop the actor's animations and free its 23 resources. */
void SlgFreeActorAnimes(SlgActor* actor) {
    int StopAnime(...);
    if (actor->effect != 0) {
        StopAnime(&actor->effect->handle);
    }
    if (actor->anime != 0) {
        StopAnime(&actor->anime->handle);
    }
    int n = 0;
    do {
        SlgFreeActorAnime(actor, n);
        n = n + 1;
    } while (n < 0x17);
}
