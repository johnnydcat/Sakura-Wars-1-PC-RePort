/* 21 functions from 0x00484620 to 0x00485A70: one of the game's original objects (the map's unit handlers by kind and
   a damage task; its .data from 0x545BAC: two handler tables and two sprite tables, then its string). */
#include "common.h"
#include "slg.h"

/* The object's data, in the order the game has it. */
typedef void (*Handler_T)(int, int);
typedef void (*HandlerP_T)(unsigned char*, int);
void func_0048D710(int,int);
void SlgRunAction(int,int);
void KoumaRunAction(int,int);
void KamuiRunAction(int,int);
void SamuraiRunAction(int,int);
void SoukakuRunAction(int,int);
void GinkakuRunAction(int,int);
void KujakuRunAction(int,int);
void AmaterasRunAction(int,int);
void KarinRunAction(int,int);
void SatanRunAction(int,int);
void BenibachiRunAction(int,int);
void KonoeRunAction(int,int);
void SteamRocketRunAction(int,int);
void MapPropRunAction(int,int);
void FakeWakijiRunAction(int,int);
void WakijiFactoryRunAction(SlgActor* actor, int pos);
void KoumaGenRunAction(int,int);
void DengekiBakoRunAction(int,int);
void JokiStandRunAction(int,int);
void WakijiFactoryDraw(SlgActor* actor, int* pos);
void WakijiFactoryGenerate(SlgActor* actor, int* pos);
void WakijiFactoryDestroyed(SlgActor* actor, int* pos);
Handler_T D_00545BAC[52] = {0, 0, 0, 0, (Handler_T)func_0048D710, 0, 0, 0, 0, 0, 0, 0, 0, 0, (Handler_T)SlgRunAction, (Handler_T)SlgRunAction, (Handler_T)SlgRunAction, (Handler_T)KoumaRunAction, (Handler_T)KoumaRunAction, (Handler_T)KoumaRunAction, (Handler_T)KamuiRunAction, (Handler_T)SamuraiRunAction, (Handler_T)SamuraiRunAction, (Handler_T)SoukakuRunAction, (Handler_T)GinkakuRunAction, (Handler_T)KujakuRunAction, (Handler_T)AmaterasRunAction, (Handler_T)AmaterasRunAction, (Handler_T)KarinRunAction, (Handler_T)KarinRunAction, (Handler_T)KarinRunAction, (Handler_T)KamuiRunAction, (Handler_T)KamuiRunAction, (Handler_T)SatanRunAction, (Handler_T)BenibachiRunAction, (Handler_T)KonoeRunAction, 0, 0, (Handler_T)SteamRocketRunAction, (Handler_T)MapPropRunAction, (Handler_T)MapPropRunAction, (Handler_T)MapPropRunAction, (Handler_T)FakeWakijiRunAction, (Handler_T)WakijiFactoryRunAction, (Handler_T)KoumaGenRunAction, (Handler_T)DengekiBakoRunAction, (Handler_T)MapPropRunAction, (Handler_T)MapPropRunAction, (Handler_T)KoumaRunAction, (Handler_T)KoumaRunAction, (Handler_T)KoumaRunAction, (Handler_T)JokiStandRunAction};
HandlerP_T D_00545C7C[16] = {(HandlerP_T)WakijiFactoryDraw, (HandlerP_T)WakijiFactoryDraw, (HandlerP_T)WakijiFactoryDraw, (HandlerP_T)WakijiFactoryDraw, (HandlerP_T)WakijiFactoryDraw, (HandlerP_T)WakijiFactoryDraw, (HandlerP_T)WakijiFactoryGenerate, (HandlerP_T)WakijiFactoryDraw, (HandlerP_T)WakijiFactoryDraw, (HandlerP_T)WakijiFactoryDraw, (HandlerP_T)WakijiFactoryDraw, (HandlerP_T)WakijiFactoryDraw, (HandlerP_T)WakijiFactoryDraw, (HandlerP_T)WakijiFactoryDraw, (HandlerP_T)WakijiFactoryDraw, (HandlerP_T)WakijiFactoryDestroyed};
int D_00545CBC[4] = {13, 12, 0x10000c, 0x10000d};
int D_00545CCC[4] = {11, 10, 0x10000a, 0x10000b};
unsigned char D_00AF9004 = 0;
char D_00AF9008[4] = {0};
SlgActor* D_00AF900C = 0;          /* the unit WakijiFactoryGenerate brings out */
/* three slots of three objects each, 12 bytes apart (not a struct: this object's .bss is only 4-aligned, at 0xAF9004) */
int D_00AF9010 = 0;
int D_00AF9014 = 0;
int D_00AF9018 = 0;
int D_00AF901C[6] = {0}; /* (the other slots: the code reaches them from the first slot's names) */
short D_00AF9034 = 0;
short D_00AF9036 = 0; /* (nothing refers to it by its address) */
int D_00AF9038[2] = {0}; /* (nothing refers to it by its address) */
short D_00AF9040 = 0;
short D_00AF9042 = 0; /* (nothing refers to it by its address) */
int D_00AF9044 = 0; /* (nothing refers to it by its address) */
int D_00AF9048 = 0;
int D_00AF904C = 0;
int *D_00AF9050[64] = {0};
short D_00AF9150 = 0;
short D_00AF9152 = 0; /* (nothing refers to it by its address) */
int D_00AF9154[4] = {0}; /* (nothing refers to it by its address) */


struct Point_00484640 { int x, y; };

/* The map object's group (its map placement's byte +0x0A: 0-3), which shares D_00AF9008's step and the three
   animation objects of D_00AF9010. */
#define GROUP_OF(a) ((signed char)g_slgState.mapData->units[(unsigned char)(a)->kind].group)
#define GROUP_ANIME0(off) (*(SlgAnime**)((char*)&D_00AF9010 + (off)))
#define GROUP_ANIME1(off) (*(SlgAnime**)((char*)&D_00AF9014 + (off)))
#define GROUP_ANIME2(off) (*(SlgAnime**)((char*)&D_00AF9018 + (off)))

/* An actor's step: its unit type's handler (D_00545BAC). */
void SlgRunUnitTypeHandler(SlgActor* actor, int* pos) {
    if (D_00545BAC[actor->unitType] != 0) {
        D_00545BAC[actor->unitType]((int)actor, (int)pos);
    }
}

/* Draw the map object of unit type 43 (it brings out units: WakijiFactoryGenerate) and its group's three parts around
   it. */
void WakijiFactoryDraw(SlgActor* actor, int* pos) {
    int SlgSetAnimePos(...), SlgMoveAnime(...), SlgSetAnimeDepth(...), func_00481350(...), SlgSetAnimeHandleDepth(...);
    int idx = GROUP_OF(actor);
    struct { int screen[2]; Point_00484640 map; } v;   /* a part's screen position, then its map position (its depth) */
    if (D_00AF9008[idx] <= 1) {
        SlgSetAnimePos(actor->anime, pos);
        SlgMoveAnime(actor->anime->handle, pos);
    }
    v.screen[0] = pos[0] + 0x300000;
    v.screen[1] = pos[1] - 0x180000;
    v.map = *(Point_00484640*)&actor->x;
    v.map.y -= 0xc0000;
    SlgAnime* part0 = GROUP_ANIME0(idx * 12);
    SlgSetAnimeDepth(part0, &v.map);
    func_00481350(part0, v.screen);
    SlgMoveAnime(part0->handle, v.screen);
    v.screen[0] = pos[0];
    v.screen[1] = pos[1] - 0x180000;
    v.map = *(Point_00484640*)&actor->x;
    SlgAnime* part1 = GROUP_ANIME1(idx * 12);
    v.screen[0] -= 0x300000;
    v.map.y += 0xc0000;
    SlgSetAnimeDepth(part1, &v.map);
    func_00481350(part1, v.screen);
    SlgMoveAnime(part1->handle, v.screen);
    v.screen[0] = pos[0] - 0x900000;
    v.screen[1] = pos[1] - 0x180000;
    SlgAnime* part2 = GROUP_ANIME2(idx * 12);
    part2->depth = 0x101;
    SlgSetAnimeHandleDepth(part2->handle, 0x101);
    func_00481350(part2, v.screen);
    SlgMoveAnime(part2->handle, v.screen);
}

/* That object's state 6: make the unit of the map placement (its group + 10) where it stands, move it out (12
   frames, 4 and 2 pixels a frame), put it on its cell, then back to state 0. */
void WakijiFactoryGenerate(SlgActor* actor, int* pos) {
    int GetGameTime(...), SlgNewActor(SlgPlacement*, char), SlgPlaceActor(...), SlgSumUnitValues(...),
        SlgSetAnimeBank(...), SlgRestartActorAnime(...), SlgPlaySe(...), IsAnimeFinished(...), SlgSetActorState(...),
        SlgSnapToCell(...), SlgPixelToCell(...);
    extern short g_slgOrderCount, g_slgOrder[], g_slgCellActors[];
    short cell[2];
    int now = GetGameTime();
    SlgAnime* anime = actor->anime;
    int start = anime->userStartTime;
    int t = (now >= start ? now - start : now - start) * 60 / 1000;
    switch (actor->step) {
    case 0: {
        D_00AF9008[((unsigned int)GROUP_OF(actor) & 255u)] = 1;
        char id = g_slgState.mapData->units[(unsigned char)actor->kind].group + 10;
        int off = id * 16;
        D_00AF900C = &g_slgState.actors[SlgNewActor(&g_slgState.mapData->units[id], id)];
        SlgPlaceActor(D_00AF900C, &g_slgState.mapData->units[id]);
        D_00AF900C->x = actor->x;
        D_00AF900C->y = actor->y;
        D_00AF900C->height = actor->height;
        SlgSumUnitValues(&D_00AF900C->unit);
        g_slgOrder[g_slgOrderCount++ * 2] = D_00AF900C->index;
        ++actor->step;
        break;
    }
    case 1:
        SlgSetAnimeBank(anime, 1);
        actor->anime->flags = 1;
        SlgRestartActorAnime(actor, 4);
        SlgPlaySe(34);
        ++actor->step;
        break;
    case 2:
        if (IsAnimeFinished(anime->handle)) {
            SlgSetActorState(D_00AF900C, 1);
            D_00AF9034 = 12;
            actor->anime->userStartTime = now;
            D_00AF9008[(unsigned char)*(volatile char*)&g_slgState.mapData->units[(unsigned char)actor->kind].group] = 2;
            ++actor->step;
        }
        break;
    case 3:
        D_00AF900C->x = actor->x + t * 0x40000;
        D_00AF900C->y = actor->y + t * 0x20000;
        if (D_00AF9034 <= t) {
            SlgPlaySe(34);
            SlgSetActorState(D_00AF900C, 0);
            SlgSetAnimeBank(actor->anime, 2);
            SlgRestartActorAnime(actor, 4);
            SlgSnapToCell(cell, (int)(short)(D_00AF900C->x >> 16), (int)(short)(D_00AF900C->y >> 16));
            SlgPixelToCell(cell, (int)cell[0], (int)cell[1]);
            g_slgCellActors[cell[0] + cell[1] * 22] = D_00AF900C->index;
            D_00AF9008[(unsigned char)*(volatile char*)&g_slgState.mapData->units[(unsigned char)actor->kind].group] = 1;
            ++actor->step;
        }
        break;
    case 4:
        if (IsAnimeFinished(anime->handle)) {
            SlgSetActorState(actor, 0);
            D_00AF9008[(unsigned char)*(volatile char*)&g_slgState.mapData->units[(unsigned char)actor->kind].group] = 0;
        }
        break;
    }
    SlgPixelToCell(cell, (int)(short)(actor->x >> 16), (int)(short)(actor->y >> 16));
    g_slgCellActors[cell[0] + cell[1] * 22] = actor->index;
    WakijiFactoryDraw(actor, pos);
}

/* That object's death (state 15): the map objects' death, SlgSetEventFlag(0x1AB + its group) (unclear), then free its
   group's parts and clear the bit 0x400 of the cells around it. */
void WakijiFactoryDestroyed(SlgActor* actor, int* pos) {
    int SlgGetKillerCharacter(...);
    int SlgSetEventFlag(...);
    int ActMapObjDead(...);
    int SlgFreeAnime(...);
    int func_00484BD0(...);
    int idx = (unsigned int)GROUP_OF(actor) & 255u;
    if (actor->anime->userState == 0) {
        D_00AF9004 = SlgGetKillerCharacter();
        SlgSetEventFlag((short)idx + 0x1ab);
    }
    ActMapObjDead(actor, pos);
    if (actor->step == 0xff) {
        int off = (short)idx * 0xc;
        SlgFreeAnime(GROUP_ANIME0(off));
        SlgFreeAnime(GROUP_ANIME1(off));
        SlgFreeAnime(GROUP_ANIME2(off));
        GROUP_ANIME0(off) = 0;
        GROUP_ANIME1(off) = 0;
        GROUP_ANIME2(off) = 0;
        int* at = &actor->x;
        func_00484BD0(at, 0xffffffd0, 0x18);
        func_00484BD0(at, 0x30, 0xffffffe8);
        func_00484BD0(at, 0xffffffa0, 0);
        func_00484BD0(at, 0xffffffd0, 0xffffffe8);
        func_00484BD0(at, 0, 0xffffffd0);
        func_00484BD0(at, 0xffffff70, 0xffffffe8);
        func_00484BD0(at, 0xffffffa0, 0xffffffd0);
        func_00484BD0(at, 0xffffffd0, 0xffffffb8);
    }
}

/* Clear the bit 0x400 of the cell at an offset (pixels) from a map position. (The cell goes in y's slot, as the
   game's.) */
void func_00484BD0(int* at, short x, short y) {
    int SlgSnapToCell(...), SlgPixelToCell(...);
    SlgCell& cell = *(SlgCell*)&y;   /* (y's slot) */
    SlgSnapToCell(&cell, (int)(short)(at[0] >> 16) + x, (int)(short)(at[1] >> 16) + y);
    SlgPixelToCell(&cell, cell.x, cell.y);
    g_slgState.mapCells[cell.y][cell.x] &= ~0x400;
}

/* That object's step: on flag 0x400 load its resources (0-3, 21), make its animation object and its group's three
   parts (resources 1-3); then its state's handler (D_00545C7C). */
void WakijiFactoryRunAction(SlgActor* actor, int pos) {
    int SlgLoadActorAnime(...), SlgNewAnime(...), SlgInitActorAnime(...), SlgPlayAnime(...);
    char unused[12];
    if (actor->flags & 0x400) {
        actor->flags ^= 0x400;
        SlgLoadActorAnime(actor, 0); SlgLoadActorAnime(actor, 1); SlgLoadActorAnime(actor, 2); SlgLoadActorAnime(actor, 3);
        SlgLoadActorAnime(actor, 21);
        D_00AF9008[(unsigned int)GROUP_OF(actor) & 255u] = 0;
        SlgMapData* map = g_slgState.mapData;
        actor->facing = 0;
        SlgPlacement* entry = &map->units[(unsigned char)actor->kind];
        actor->anime = (SlgAnime*)SlgNewAnime(0, 0, unused);
        SlgInitActorAnime(actor);
        SlgAnime* obj = actor->anime;
        SlgPlayAnime(actor->animes[0], obj->bank, obj, 4);
        obj = (SlgAnime*)SlgNewAnime(0, 0, unused);
        obj->field_1E = actor->anime->field_1E;
        GROUP_ANIME0(((unsigned int)(signed char)entry->group & 255u) * 12) = obj;
        SlgPlayAnime(actor->animes[1], obj->bank, obj, 4);
        obj = (SlgAnime*)SlgNewAnime(0, 0, unused);
        obj->field_1E = actor->anime->field_1E;
        GROUP_ANIME1(((unsigned int)(signed char)entry->group & 255u) * 12) = obj;
        SlgPlayAnime(actor->animes[2], obj->bank, obj, 4);
        obj = (SlgAnime*)SlgNewAnime(0, 0, unused);
        obj->field_1E = actor->anime->field_1E;
        GROUP_ANIME2(((unsigned int)(signed char)entry->group & 255u) * 12) = obj;
        SlgPlayAnime(actor->animes[3], obj->bank, obj, 4);
    }
    D_00545C7C[(unsigned char)actor->state]((unsigned char*)actor, pos);
}

/* SlgHideActor for the Wakiji factory: SlgHideAnime on its animations and its group's, if it is in play. */
void WakijiFactoryHide(SlgActor* actor) {
    int SlgHideAnime(...);
    int off;
    if (actor->step != 0xff) {
        off = (signed char)g_slgState.mapData->units[(unsigned char)actor->kind].group * 0xc;
        SlgHideAnime(GROUP_ANIME0(off)->handle);
        SlgHideAnime(GROUP_ANIME1(off)->handle);
        SlgHideAnime(GROUP_ANIME2(off)->handle);
        SlgHideAnime(actor->anime->handle);
    }
}

/* SlgShowActor for it: SlgShowAnime on them. */
void WakijiFactoryShow(SlgActor* actor) {
    int SlgShowAnime(...);
    int off;
    if (actor->step != 0xff) {
        off = (signed char)g_slgState.mapData->units[(unsigned char)actor->kind].group * 0xc;
        SlgShowAnime(GROUP_ANIME0(off)->handle);
        SlgShowAnime(GROUP_ANIME1(off)->handle);
        SlgShowAnime(GROUP_ANIME2(off)->handle);
        SlgShowAnime(actor->anime->handle);
    }
}

/* State 0 of the other units: replay the standing animation after a random wait. */
void SlgUnitIdle(SlgActor* actor, int* pos) {
    int GetGameTime(...), func_00485670(...), SlgRestartActorAnime(...), SlgRand(...), SlgSetAnimeBank(...),
        SlgMoveAnime(...);
    int now = GetGameTime();
    if (actor->flags & 0x4000) {
        func_00485670(actor, pos);
        return;
    }
    switch (actor->anime->userState) {
    case 1: {
        int start = actor->anime->userStartTime;
        int elapsed = now >= start ? now - start : now - start;
        if (actor->anime->wait <= elapsed * 60 / 1000) {
            actor->anime->flags = 1;
            SlgRestartActorAnime(actor, 4);
            actor->anime->wait = (SlgRand() >> 4) & 255;
            actor->anime->userStartTime = now;
        }
        break;
    }
    case 0:
        switch ((unsigned char)actor->facing) {
        case 1: SlgSetAnimeBank(actor->anime, 2); break;
        case 2: SlgSetAnimeBank(actor->anime, 2); break;
        case 0: SlgSetAnimeBank(actor->anime, 3); break;
        case 3: SlgSetAnimeBank(actor->anime, 3); break;
        }
        actor->anime->flags = 2;
        SlgRestartActorAnime(actor, 4);
        actor->anime->wait = 0;
        actor->anime->userStartTime = now;
        ++actor->anime->userState;
    }
    SlgMoveAnime(actor->anime->handle, pos);
}

/* State 1, walking: start the walk's animation (bank 0 or 1 by facing; sped up with the walk). */
void SlgUnitWalk(SlgActor* actor, int* pos) {
    int SlgSetAnimeBank(...), SlgRestartActorAnime(...), SetAnimeSpeed(...), SlgMoveAnime(...), SlgSetAnimePos(...);
    extern int g_slgWalkFast;
    if (actor->anime->userState == 0) {
        switch ((unsigned char)actor->facing) {
        case 1: case 2: SlgSetAnimeBank(actor->anime, 0); break;
        case 0: case 3: SlgSetAnimeBank(actor->anime, 1); break;
        }
        actor->anime->flags = 0;
        SlgRestartActorAnime(actor, 4);
        if (g_slgWalkFast) SetAnimeSpeed(actor->anime->handle, 0x400);
        ++actor->anime->userState;
    }
    SlgMoveAnime(actor->anime->handle, pos);
    SlgSetAnimePos(actor->anime, pos);
}

int SlgSetAnimePos(...); int SlgMoveAnime(...); int SlgSetAnimeBank(...);
int SlgRestartActorAnime(...); int SlgSetActorState(...);
extern int g_slgWalkFast;

/* Stand (bank 2 or 3 by facing), then state 8. */
void func_00485040(SlgActor* actor, int* pos) {
    switch ((unsigned char)actor->facing) {
    case 1: case 2: SlgSetAnimeBank(actor->anime, 2); break;
    case 0: case 3: SlgSetAnimeBank(actor->anime, 3); break;
    }
    SlgRestartActorAnime(actor, 4);
    SlgMoveAnime(actor->anime->handle, pos);
    SlgSetActorState(actor, 8);
    SlgSetAnimePos(actor->anime, pos);
}

/* State 3: draw, then state 1. */
void func_004850B0(SlgActor* actor, int* pos) {
    SlgMoveAnime(actor->anime->handle, pos);
    SlgSetAnimePos(actor->anime, pos);
    SlgSetActorState(actor, 1);
}

/* State 4, the walk's end: stand (bank 2 or 3), then state 2 (8 when the walk was sped up). */
void SlgUnitWalkEnd(SlgActor* actor, int* pos) {
    SlgMoveAnime(actor->anime->handle, pos);
    SlgSetAnimePos(actor->anime, pos);
    switch ((unsigned char)actor->facing) {
    case 1: SlgSetAnimeBank(actor->anime, 2); break;
    case 2: SlgSetAnimeBank(actor->anime, 2); break;
    case 0: SlgSetAnimeBank(actor->anime, 3); break;
    case 3: SlgSetAnimeBank(actor->anime, 3); break;
    }
    SlgRestartActorAnime(actor, 4);
    SlgMoveAnime(actor->anime->handle, pos);
    if (!g_slgWalkFast) SlgSetActorState(actor, 2);
    else SlgSetActorState(actor, 8);
}

/* State 10, a step up or down (the cell ahead is at another height): crouch (banks 4/5), jump (6/7) until
   StartCtrlJumpEffect says it has reached the next cell's height (D_00AF904C: +5 or -5 pixels, unclear), land (8/9), then
   walk on (state 1, its step 0 if the path goes on). */
void SlgUnitClimb(SlgActor* actor, int* pos) {
    int SlgSetAnimeBank(...), SlgRestartActorAnime(...), SetAnimeSpeed(...), IsAnimeFinished(...), SlgPixelToCell(...),
        GetGameTime(...), StartCtrlJumpEffect(...), SlgMoveAnime(...), SlgSetAnimePos(...);
    extern int g_slgWalkFast;
    extern short g_slgPathSteps;
    short xy[2];
    switch (actor->anime->userState) {
    case 0:
        if (actor->facing != 0 && actor->facing != 3) SlgSetAnimeBank(actor->anime, 4);
        else SlgSetAnimeBank(actor->anime, 5);
        actor->flags |= 0x200;
        actor->anime->flags = 1;
        SlgRestartActorAnime(actor, 4);
        if (g_slgWalkFast) SetAnimeSpeed(actor->anime->handle, 0x400);
        ++actor->anime->userState;
        break;
    case 1:
        if (!IsAnimeFinished(actor->anime->handle)) break;
        if (actor->facing != 0 && actor->facing != 3) SlgSetAnimeBank(actor->anime, 6);
        else SlgSetAnimeBank(actor->anime, 7);
        SlgRestartActorAnime(actor, 4);
        if (g_slgWalkFast) SetAnimeSpeed(actor->anime->handle, 0x400);
        ++actor->anime->userState;
    case 2:
        xy[0] = (short)(actor->x >> 16);
        xy[1] = (short)(actor->y >> 16);
        if (actor->facing != 0 && actor->facing != 3) {
            if (actor->facing == 1) {
                xy[0] += 0x30;
                xy[1] += 0x18;
            } else {
                xy[0] -= 0x30;
                xy[1] += 0x18;
            }
        } else {
            if (actor->facing == 0) xy[0] += 0x30;
            else xy[0] -= 0x30;
            xy[1] -= 0x18;
        }
        SlgPixelToCell(xy, xy[0], xy[1]);
        {
            int height = (g_slgState.mapCells[xy[1]][xy[0]] & 0x1f) * 0x300000;
            D_00AF904C = ((height >= actor->height) - 1 & 0xfffb0000) + 0x50000;
            if (StartCtrlJumpEffect(actor, height, D_00AF904C, D_00AF9048 = 0x4000)) {
                actor->moveStart = GetGameTime();
                actor->moveFrom[0] = actor->x;
                actor->moveFrom[1] = actor->y;
                actor->moveFrom[2] = actor->lift;
                actor->flags &= ~0x200;
                ++actor->anime->userState;
            }
        }
        break;
    case 4:
        if (actor->facing != 0 && actor->facing != 3) SlgSetAnimeBank(actor->anime, 8);
        else SlgSetAnimeBank(actor->anime, 9);
        SlgRestartActorAnime(actor, 4);
        if (g_slgWalkFast) SetAnimeSpeed(actor->anime->handle, 0x400);
        actor->flags |= 0x200;
        ++actor->anime->userState;
        break;
    case 3:
        break;
    default:
        if (IsAnimeFinished(actor->anime->handle)) {
            actor->moveStart = GetGameTime();
            actor->moveFrom[0] = actor->x;
            actor->moveFrom[1] = actor->y;
            actor->moveFrom[2] = actor->lift;
            actor->flags &= ~0x200;
            actor->state = 1;
            if (g_slgPathSteps > 0) actor->anime->userState = 0;
            else actor->anime->userState = 1;
        }
    }
    SlgMoveAnime(actor->anime->handle, pos);
    SlgSetAnimePos(actor->anime, pos);
}

int SlgRestartActorAnime(...);
int SlgMoveAnime(...);
int SlgSetAnimePos(...);
/* State 8 (its animation's flags 0 once; unclear). */
void func_00485460(SlgActor* actor, int* pos) {
    if (actor->anime->userState == 0) {
        actor->anime->flags = 0;
        SlgRestartActorAnime(actor, 4);
        ++actor->anime->userState;
    }
    SlgMoveAnime(actor->anime->handle, pos);
    SlgSetAnimePos(actor->anime, pos);
}

/* State 11: PlayKiaiEffect's effect, then the kiai gauge (ShowActorKiaiGauge); when it is gone, SlgApplyAction(11) and
   state 8. */
void func_004854B0(SlgActor* actor, int* pos) {
    int SlgSetAnimeFlags(...);
    int IsGaugeShown(short);
    int SlgApplyAction(...);
    int PlayKiaiEffect(...);
    short ShowActorKiaiGauge(...);
    int PauseAnime(...);
    switch (actor->anime->userState) {
    case 0:
        SlgSetAnimeFlags(actor->anime, 2);
        PauseAnime(actor->anime->handle, 1);
        ++actor->anime->userState;
    case 1:
        if (PlayKiaiEffect(actor, pos) == 0) {
            D_00AF9040 = ShowActorKiaiGauge(actor, -1);
            ++actor->anime->userState;
        }
        break;
    default:
        if (IsGaugeShown(D_00AF9040) == 0) {
            SlgApplyAction(actor, 0xb);
            SlgSetActorState(actor, 8);
        }
        break;
    }
    SlgMoveAnime(actor->anime->handle, pos);
    SlgSetAnimePos(actor->anime, pos);
}

/* State 12: PlayHealEffect's effect, then the gauge (ShowActorLifeGauge); when it is gone, SlgApplyAction(12) and state
   0. */
void func_00485560(SlgActor* actor, int* pos) {
    int IsGaugeShown(short);
    int SlgApplyAction(...);
    int PlayHealEffect(...);
    short ShowActorLifeGauge(...);
    int PauseAnime(...);
    switch (actor->anime->userState) {
    case 0:
        PlayHealEffect(actor, pos);
        actor->anime->flags = 2;
        PauseAnime(actor->anime->handle, 1);
        ++actor->anime->userState;
        break;
    case 1:
        if (PlayHealEffect(actor, pos) == 0) {
            D_00AF9150 = ShowActorLifeGauge(actor, -1);
            ++actor->anime->userState;
        }
        break;
    default:
        if (IsGaugeShown(D_00AF9150) == 0) {
            SlgApplyAction(actor, 0xc);
            SlgSetActorState(actor, 0);
        }
        break;
    }
    SlgMoveAnime(actor->anime->handle, pos);
    SlgSetAnimePos(actor->anime, pos);
}

/* State 13: PlayDefendEffect's effect, then state 8. */
void func_00485610(SlgActor* actor, int* pos) {
    int SetAnimeLoop(...);
    int PlayDefendEffect(...);
    int running;
    actor->anime->flags = 2;
    SetAnimeLoop(actor->anime->handle, 0);
    SlgMoveAnime(actor->anime->handle, pos);
    SlgSetAnimePos(actor->anime, pos);
    running = PlayDefendEffect(actor, pos);
    if (running == 0) {
        SlgSetActorState(actor, 8);
    }
}

/* State 20 (no handler). */
void func_00485670(void) {
}

/* State 9, hit: SlgActorDamaged with the banks of D_00545CBC and D_00545CCC. */
void SlgUnitHit(int a0, int a1) {
    int SlgActorDamaged(...);
    SlgActorDamaged(a0, a1, (int)&D_00545CBC[0], (int)&D_00545CCC[0]);
}

/* A unit's motion by its facing: the bank and the flip (the attack files' hit tables: g_karinHitMotions ...). */
struct UnitMotion { short motion, flip; };

/* An actor's being hit (SlgActorDamaged): what it shows meanwhile, D_00AF9050[its index] (SlgAlloc's 28 bytes). */
struct DamageState {
    int pad_00[3];                              /* +0x00 (nothing uses them) */
    int images;                                 /* +0x0C its own image set (the unit type's 20th) */
    SlgAnime* anime;                            /* +0x10 the animation shown: the actor's, or its own */
    void (*draw)(SlgAnime* anime, SlgPoint* at); /* +0x14 SlgSetAnimePos */
    int ownAnime;                               /* +0x18 1: anime and images are its own (freed at the end) */
};
LAYOUT_CHECK(DamageState, sizeof(DamageState) == 28 && OFFSET_IS(DamageState, images, 0x0C) &&
             OFFSET_IS(DamageState, ownAnime, 0x18));
#define DAMAGE_STATE(i) ((DamageState*)D_00AF9050[i])

/* Being hit ("Damaged"): the hit animation (the unit type's image set 20 for some units, else the motions normal or
   critical by its facing, as the attack was critical or not), drawn until the actor's unit.field_27[0] says the attack
   is over; then state 0. Its attacker is g_slgState.actors[actor->unit.attackKind] (unit.attackKind keeps its index
   here). */
void SlgActorDamaged(SlgActor* actor, SlgPoint* at, UnitMotion* normal, UnitMotion* critical) {
    void* SlgAlloc(int);
    void SlgFree(void*);
    SlgAnime* SlgAllocAnime();
    int SlgFreeAnime(SlgAnime*);
    int SlgLoadUnitImages(int, int);
    void SlgReleaseImages(int*);
    void SlgHideActor(SlgActor*);
    int SlgPlayAnimeFlip(int images, int anime, SlgAnime*, int, short flip);
    void PauseAnime(int, int);
    int IsAnimeFinished(int);
    void DebugTrace0(const char*, ...);
    void SlgMoveAnime(int anime, SlgPoint* at);
    void SlgSetAnimePos(SlgAnime*, SlgPoint* at);
    void SlgSetAnimeBank(SlgAnime*, unsigned short motion);
    void SlgRestartActorAnime(SlgActor*, int);
    void SlgSetActorState(SlgActor*, int action);
    short index = actor->index;
    switch (actor->anime->userState) {
    case 1:
        if (actor->flags & 4) {
            DAMAGE_STATE(index)->anime->flags = 1;
            PauseAnime(DAMAGE_STATE(index)->anime->handle, 0);
            actor->flags &= ~4;
            DebugTrace0("Damaged\n");
        }
        if (IsAnimeFinished(DAMAGE_STATE(index)->anime->handle)) {
            DAMAGE_STATE(index)->anime->flags = 2;
            if (DAMAGE_STATE(index)->ownAnime)
                SlgPlayAnimeFlip(DAMAGE_STATE(index)->images, 0, DAMAGE_STATE(index)->anime, 4, 16);
            else
                SlgRestartActorAnime(actor, 4);
        }
        SlgMoveAnime(DAMAGE_STATE(index)->anime->handle, at);
        DAMAGE_STATE(index)->draw(DAMAGE_STATE(index)->anime, at);
        if (actor->unit.field_27[0] == 1) {
            if (DAMAGE_STATE(index)->ownAnime) {
                SlgFreeAnime(DAMAGE_STATE(index)->anime);
                SlgReleaseImages(&DAMAGE_STATE(index)->images);
            }
            SlgFree(DAMAGE_STATE(index));
            SlgSetActorState(actor, 0);
        }
        break;
    case 0:
        D_00AF9050[index] = (int*)SlgAlloc(sizeof(DamageState));
        {
            SlgActor* attacker = &g_slgState.actors[actor->unit.attackKind];
            if (attacker->unit.attackKind == ATTACK_SPECIAL && attacker->character != 15) {
                if (attacker->character) {
                    DAMAGE_STATE(index)->ownAnime = 0;
                    SlgFree(DAMAGE_STATE(index));
                    actor->flags &= ~128;
                    SlgSetActorState(actor, 0);
                    return;
                }
                if (attacker->state == 5) return;
                DAMAGE_STATE(index)->ownAnime = 1;
                DAMAGE_STATE(index)->anime = SlgAllocAnime();
                if ((unsigned char)actor->field_07 > 2) {  /* (read unsigned: slg.h has it signed) */
                    if (actor->field_07 == 4) {
                        if (actor->character != 22 && actor->character != 24 && actor->character != 25 &&
                            actor->character != 23) {
                            DAMAGE_STATE(index)->ownAnime = 0;
                            DAMAGE_STATE(index)->images = 0;
                            SlgFreeAnime(DAMAGE_STATE(index)->anime);
                            SlgFree(DAMAGE_STATE(index));
                            actor->flags &= ~128;
                            SlgHideActor(actor);
                            SlgSetActorState(actor, 0);
                            return;
                        }
                        DAMAGE_STATE(index)->images = SlgLoadUnitImages(actor->unitType, 20);
                    }
                } else
                    DAMAGE_STATE(index)->images = SlgLoadUnitImages(actor->unitType, 20);
                DAMAGE_STATE(index)->anime->field_1E = actor->anime->field_1E;
                DAMAGE_STATE(index)->anime->flags = 2;
                DAMAGE_STATE(index)->anime->depth = actor->anime->depth;
                DAMAGE_STATE(index)->anime->field_2E = actor->anime->field_2E;
                DAMAGE_STATE(index)->anime->field_20 = actor->anime->field_20;
                SlgPlayAnimeFlip(DAMAGE_STATE(index)->images, 0, DAMAGE_STATE(index)->anime, 4, 16);
                DAMAGE_STATE(index)->draw = SlgSetAnimePos;
                ++actor->anime->userState;
            } else {
                DAMAGE_STATE(index)->ownAnime = 0;
                unsigned facing;
                if (g_slgState.actors[actor->unit.attackKind].unit.attackKind == ATTACK_CRITICAL) {
                    facing = actor->facing;
                    SlgSetAnimeBank(actor->anime, critical[facing].motion);
                } else {
                    facing = actor->facing;
                    critical = normal;  /* (the game's: the critical motions' parameter reused) */
                    SlgSetAnimeBank(actor->anime, critical[facing].motion);
                }
                actor->anime->flip = critical[actor->facing].flip;
                actor->anime->flags = 2;
                DAMAGE_STATE(index)->anime = actor->anime;
                DAMAGE_STATE(index)->draw = SlgSetAnimePos;
                SlgRestartActorAnime(actor, 4);
                ++actor->anime->userState;
            }
        }
        SlgMoveAnime(DAMAGE_STATE(index)->anime->handle, at);
        DAMAGE_STATE(index)->draw(DAMAGE_STATE(index)->anime, at);
        break;
    }
}
