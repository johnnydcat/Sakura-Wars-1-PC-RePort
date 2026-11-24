/* 42 functions from 0x0042D8C0 to 0x00430EC0: the map (CSakuraMap, include/map.h: its places, routes and floors;
   its global object's initialiser at 0x42D8C0 first). */
#include "common.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "task.h"
#include "gamestate.h"
#include "display.h"
#include "map.h"
unsigned int MapLoadSprites();

/* The map's data, in the order the game has it (.data from 0x53B0E4, then its strings; .bss from 0x609A88). */
/* The first map's places (to the one numbered 0) and its routes: for each place, its number, then the places it
   leads to (0 separating groups), ended by 255 (MapFindPathTeito); then the hit areas of the three floors, MapSpots
   indexed from 1 by the spot (TEITO_SPOTS: from 0x53B554, 0x53B574 and 0x53B598; the first pair of each is the
   bytes before it). One array: a table of its own would be 4-aligned, the game's aren't. */
MapPlace g_teitoPlaces[84] = {
  {1,50,152},{2,72,103},{3,102,97},{4,102,147},{5,102,168},{6,152,152},{7,194,88},{8,201,152},{9,225,97},{10,225,73},
  {11,257,83},{12,235,124},{13,152,97},{14,50,140},{15,74,97},{16,74,103},{17,74,140},{18,74,152},{19,194,97},{20,225,83},
  {21,235,97},{101,278,155},{102,245,171},{103,245,217},{104,231,193},{105,153,171},{106,76,190},{107,72,155},{108,72,119},{109,74,133},
  {110,50,97},{111,50,86},{112,72,64},{113,104,71},{114,141,71},{115,166,71},{116,156,44},{117,187,44},{118,177,71},{119,273,186},
  {120,122,155},{121,196,155},{122,123,71},{123,74,64},{124,74,71},{125,74,86},{126,74,97},{127,74,119},{128,74,155},{129,74,190},
  {130,153,155},{131,156,71},{132,245,155},{133,245,186},{134,245,193},{201,270,155},{202,213,180},{203,244,199},{204,74,187},{205,74,159},
  {206,74,136},{207,74,102},{208,74,69},{209,52,69},{210,278,199},{211,72,39},{212,72,102},{213,72,136},{214,102,63},{215,130,63},
  {216,156,63},{217,102,74},{218,130,74},{219,156,74},{220,88,199},{221,201,199},{222,74,39},{223,102,69},{224,88,187},{225,130,69},
  {226,156,69},{227,201,155},{228,201,180},{0,0,0}
};
unsigned char g_teitoRoutes[728] = {
  0,255,1,18,255,2,16,255,3,4,5,0,15,16,17,18,2,14,1,0,13,255,4,5,
  0,3,255,5,4,255,6,8,0,13,255,7,19,255,8,6,255,9,21,12,0,20,10,11,
  0,19,255,10,20,255,11,20,255,12,21,255,13,6,8,0,19,7,10,20,9,11,21,12,
  0,3,255,14,17,255,15,16,2,14,1,17,18,0,3,255,16,2,0,17,18,14,1,0,
  15,255,17,14,0,18,1,0,16,255,18,1,0,17,255,19,7,0,9,10,20,11,21,12,
  0,13,255,20,10,0,11,0,9,255,21,12,0,9,255,101,132,255,102,133,134,103,104,119,
  0,132,255,103,134,255,104,134,255,105,130,255,106,129,255,107,128,255,108,127,255,109,128,107,
  129,120,106,130,105,121,132,102,133,134,103,104,101,119,0,127,255,110,126,255,111,125,255,112,
  123,255,113,122,114,116,131,117,115,118,0,124,255,114,131,116,117,115,118,0,122,255,115,118,
  0,131,255,116,117,0,131,255,117,116,255,118,115,255,119,133,255,120,130,105,121,104,132,102,
  133,134,103,101,119,0,128,255,121,132,104,102,133,134,103,101,119,0,130,255,122,114,116,131,
  117,115,118,0,113,255,123,112,0,124,255,124,123,112,0,113,122,114,116,131,117,115,118,0,
  125,255,125,124,112,123,113,122,114,131,116,117,115,118,0,111,0,126,255,126,110,0,125,111,
  112,123,124,113,122,114,116,131,117,115,118,0,127,255,127,108,0,126,125,124,123,112,111,110,
  113,122,114,116,131,117,115,118,0,109,255,128,107,0,129,106,0,120,130,105,121,104,132,102,
  133,134,103,101,119,0,109,255,129,106,0,128,255,130,105,0,121,104,132,102,133,134,103,101,
  119,0,120,255,131,116,117,0,115,118,0,114,255,132,101,0,102,133,134,103,104,119,0,121,
  255,133,119,0,134,103,104,0,102,255,134,103,0,104,0,133,255,201,227,255,202,228,255,203,
  210,0,221,255,204,224,220,227,228,221,201,202,203,210,0,205,255,205,204,224,220,227,228,221,
  201,202,203,210,0,206,255,206,213,0,205,204,224,220,227,228,221,201,202,203,210,0,207,255,
  207,212,0,206,213,205,204,224,220,221,228,227,201,202,203,210,0,208,255,208,209,0,222,211,
  0,223,214,217,215,225,218,216,226,219,0,207,255,209,208,255,210,203,255,211,222,255,212,207,
  255,213,206,255,214,223,255,215,225,255,216,226,255,217,223,255,218,225,255,219,226,255,220,221,
  228,227,201,202,203,210,0,224,255,221,203,210,0,228,227,201,202,0,220,255,222,211,0,208,
  255,223,214,0,217,0,225,215,218,216,226,219,0,208,255,224,220,227,228,221,201,202,203,210,
  0,204,255,225,215,0,218,0,226,216,219,0,223,255,226,216,0,219,0,225,255,227,201,0,
  228,255,228,227,201,0,202,0,221,255,0,0,79,211,86,209,80,212,81,213,73,214,74,215,
  75,216,76,217,77,218,78,219,82,204,84,201,83,202,86,210,85,203,0,0,87,112,88,108,
  89,107,91,113,93,114,94,116,96,117,90,106,92,105,102,110,103,111,101,104,99,102,100,103,
  102,119,98,101,97,118,95,115,104,2,105,4,107,6,108,5,109,8,110,12,111,11,112,10,
  106,7,114,1,113,14,0,0
};
/* The second map's places and routes. */
MapPlace g_fukagawaPlaces[56] = {
  {1,54,191},{2,129,182},{3,191,177},{4,266,177},{5,273,111},{6,227,71},{7,227,38},{8,101,121},{9,51,79},{10,92,51},
  {11,92,33},{12,158,114},{13,99,191},{14,99,182},{15,156,182},{16,156,177},{17,191,135},{18,223,135},{19,223,118},{20,266,118},
  {21,266,111},{22,223,71},{23,223,38},{24,101,135},{25,102,79},{26,102,51},{27,102,33},{28,127,135},{29,127,114},{101,81,166},
  {102,172,174},{103,267,178},{104,272,130},{105,69,101},{106,51,79},{107,92,51},{108,92,33},{109,227,71},{110,227,38},{111,102,166},
  {112,102,174},{113,172,178},{114,267,130},{115,172,130},{116,102,130},{117,102,101},{118,69,79},{119,102,79},{120,102,51},{121,102,33},
  {122,251,130},{123,251,101},{124,223,101},{125,223,71},{126,223,38},{0,0,0}
};
unsigned char g_fukagawaRoutes[423] = {
  0,255,1,13,255,2,14,13,1,0,15,255,3,4,0,16,15,2,14,13,1,0,17,255,
  4,20,21,5,19,22,23,7,6,0,3,255,5,21,255,6,22,255,7,23,255,8,24,255,
  9,25,255,10,26,255,11,27,255,12,29,255,13,1,0,14,255,14,13,1,0,2,255,15,
  2,14,13,1,0,16,255,16,15,2,14,13,1,0,3,255,17,3,4,16,15,2,14,13,
  1,0,28,29,12,24,8,0,18,255,18,19,20,21,5,22,6,23,7,0,17,255,19,22,
  23,6,7,0,20,21,5,4,0,18,255,20,21,5,0,4,0,19,255,21,5,0,20,255,
  22,23,7,0,6,0,19,255,23,7,0,22,255,24,8,0,28,255,25,9,0,26,255,26,
  25,9,0,10,0,27,255,27,11,0,26,255,28,24,8,0,29,12,0,17,255,29,12,0,
  28,255,101,111,255,102,113,103,0,112,11,101,0,115,255,103,113,102,112,111,101,0,114,255,
  104,114,255,105,118,106,119,120,107,121,108,0,117,255,106,118,255,107,120,255,108,121,255,109,
  125,255,110,126,255,111,101,0,112,255,112,111,101,0,102,255,113,103,114,104,0,102,255,114,
  104,0,103,0,122,255,115,122,126,110,125,109,124,123,114,104,103,0,102,113,112,111,101,0,
  116,255,116,117,105,106,118,119,120,107,121,108,0,115,255,117,105,118,119,106,107,120,121,108,
  0,124,125,126,110,109,123,122,114,104,103,0,116,255,118,106,0,119,120,121,108,107,0,105,
  255,119,120,121,107,108,0,118,255,120,121,108,0,107,0,119,255,121,108,0,120,255,122,114,
  104,103,0,115,116,101,111,112,102,113,0,123,255,123,124,125,126,110,109,117,105,106,118,119,
  120,121,108,107,0,122,255,124,125,126,110,109,0,117,116,105,106,118,119,107,120,121,108,0,
  123,255,125,109,0,126,110,0,124,255,126,110,0,125,255
};
/* Fukagawa's hit areas, per floor (indexed from 1 by the spot: the code reads them from 0x53B8A9 and 0x53B8C9). */
MapFukaSpot g_fukagawaSpots2F[10] = {
  {76,104,1},{77,103,1},{73,102,1},{72,101,1},{71,105,1},{76,106,2},{69,108,2},{70,107,2},{74,110,3},{75,109,3}
};
MapFukaSpot g_fukagawaSpots1F[12] = {
  {85,7,1},{86,6,1},{87,5,1},{88,4,1},{84,3,1},{83,2,1},{81,1,1},{80,8,1},{87,9,2},{78,11,2},{79,10,2},{82,12,4}
};
/* A step in each of the four directions (x, y). */
int g_moveSteps[4][2] = {
  {0,2},{0,-2},{-2,0},{2,0}
};

/* The theatre's hit areas on a floor (0..2), indexed from 1 by the spot. */
#define TEITO_SPOTS_0 ((MapSpot*)&g_teitoRoutes[700])
#define TEITO_SPOTS_1 ((MapSpot*)&g_teitoRoutes[664])
#define TEITO_SPOTS_2 ((MapSpot*)&g_teitoRoutes[632])

/* The map's global object (.bss from 0x609A88): what it has loaded, where Ogami is, the floor changes on his way. */
CSakuraMap g_map = {0};

/* The runtime calls func_0042D8C0 at startup: the initialiser of the map's global object (func_0042D8D0 builds it,
   func_0042D960 registers func_0042D970, which frees it, with atexit). As for the debug menu's (text_0040D410), the
   compiler's four functions are written out as functions and their entry in the initialisers' list too. */
void func_0042D8C0();
#pragma data_seg(".CRT$XCU")
void (*D_00529060)() = func_0042D8C0;
#pragma data_seg()

void func_0042D8D0();
void func_0042D960(void);
void func_0042D970(void);

int DestroyMessageWindow();
int SetKeyMouse(int on);
int DebugTrace0(const char* text);
int DebugTrace1(const char* format, ...);
int DebugTrace3(const char* format, ...);
int LoadPicture(const char* name, int x, int y, int color, int surface);
MapAreas* LoadHitAreas(const char* name);
int GetCursorX();
int GetCursorY();
void MapSeq(CGameTask* task);
int MapLoadTeito(MapSeqState* s);
int MapLoadFukagawa(MapSeqState* s);

void func_0042D8C0() { func_0042D8D0(); func_0042D960(); }

/* The map's global object's constructor. */
void func_0042D8D0()
{
    g_map.areas[0] = 0; g_map.surface = -1; g_map.areas[1] = 0; g_map.drawnLevel = 255; g_map.areas[2] = 0;
    g_map.place = 0; g_map.floor = 0; g_map.destPlace = 0; g_map.destMode = 0; g_map.placeX = 0; g_map.placeY = 0;
    g_map.loaded = 0;
    g_map.drawnNight = 255; g_map.drawnFukagawa = 255; g_map.drawnFukaLevel = 255;
    g_map.stairsCount = 0; g_map.papetName = 0; g_map.cursorX = 0; g_map.cursorY = 0; g_map.papetTimer = 0; g_map.scroll = 0;
    g_map.sprites = 0; g_map.papetAnime = 0; g_map.floorAnime = 0;
}

void func_0042D960(void) { atexit((void (__cdecl*)(void))func_0042D970); }

/* Its destructor. */
void func_0042D970()
{
    for (int i = 0; i < (int)sizeof(g_map.areas); i += sizeof(MapAreas*)) { MapAreas* p = *(MapAreas**)((char*)g_map.areas + i); if (p) ::operator delete(p); }   /* (by the byte offset, as the game's loop counts) */
    if (g_map.papetName) ::operator delete(g_map.papetName);
}

void MapUpdateCursor(void) { g_map.cursorX = GetCursorX(); g_map.cursorY = GetCursorY(); }

/* Opens the map on a floor, Ogami at place: starts MapSeq. */
int MapOpen(CGameTask* owner, short place, short floor)
{
    if (!g_map.stairsCount) {
        SetPlaneEnabled(5, 0); SetPlaneEnabled(6, 0); SetPlaneEnabled(7, 0); SetPlaneEnabled(8, 0);
        Plane* plane = GetPlane(5);
        plane->scrollX = 0; plane->scrollY = 0; plane->x = 0; plane->y = 0; plane->viewWidth = 640; plane->viewHeight = 480;
        plane = GetPlane(6);
        plane->scrollX = 0; plane->scrollY = 0; plane->x = 0; plane->y = 0; plane->viewWidth = 640; plane->viewHeight = 480;
        plane = GetPlane(7);
        plane->scrollX = 0; plane->scrollY = 0; plane->x = 0; plane->y = 0; plane->viewWidth = 640; plane->viewHeight = 480;
        ClearSurface(5, 1); ClearSurface(6, 1); ClearSurface(7, 1); DestroyMessageWindow();
        unsigned order6 = GetPlaneOrder(6); unsigned order5 = GetPlaneOrder(5);
        if (order5 > order6) SwapPlaneOrder(5, 6);
    }
    MapSeqState* s = (MapSeqState*)::operator new(sizeof(MapSeqState));
    s->state = 0;
    s->night = GetGameState()->night; s->level = GetGameState()->mapLevel;
    s->place = place; s->floor = floor; s->spot = 0; s->lastSpot = 0;
    StartTask(owner, MapSeq, "CSakuraMap::MapSeq", s, 0);
    SetKeyMouse(1);
    return 1;
}

int EndTask(CGameTask* task);
int ResetAdvPlanes();
int ShowMessageWindow();

/* Ends MapSeq; back to the adventure's planes, unless Ogami is on his way through the stairs. */
void MapClose(void)
{
    CGameTask* task = FindTask("CSakuraMap::MapSeq");
    if (!task) return;
    EndTask(task);
    DebugTrace1("CloseMapSeq (%d)\n", g_map.stairsCount);
    if ((short)g_map.stairsCount == 0) {
        Plane* plane = GetPlane(5);
        plane->scrollX = 0;
        plane->scrollY = 0;
        if (plane->poolSurface != -1) {
            SwapPlaneSurface(5, plane->poolSurface);
            ClearSurface(5, 1);
            plane->width = 640;
            plane->height = 480;
            g_map.surface = plane->poolSurface;
            plane->poolSurface = -1;
        } else {
            g_map.surface = -1;
        }
        ResetAdvPlanes();
        if ((short)g_map.stairsCount == 0) SetPlaneEnabled(5, 0);
        SetPlaneEnabled(6, 0);
        SetPlaneEnabled(7, 0);
        SetPlaneEnabled(8, 1);
        ShowMessageWindow();
    } else {
        SetPlaneEnabled(8, 0);
    }
    SetKeyMouse(0);
}

/* MapSeq's step (MapSeqState::state), or -1 if the map isn't open. */
unsigned int MapGetSeqState()
{
    CGameTask* task = FindTask("CSakuraMap::MapSeq");
    if (!task) return -1;
    return ((MapSeqState*)task->data)->state;
}

void MapSetSeqState(unsigned char state)
{
    CGameTask* task = FindTask("CSakuraMap::MapSeq");
    if (task != 0) {
        ((MapSeqState*)task->data)->state = state;
    }
}

MapSeqState* MapGetSeqData(void)
{
    CGameTask* task = FindTask("CSakuraMap::MapSeq");
    if (task == 0) {
        return 0;
    }
    return (MapSeqState*)task->data;
}

int IsTaskAlive(CGameTask* task);
int MapStartPapet(CGameTask* owner, const char* name, int x, int y);
int StartCrossFade(int plane, int speed);
int IsCrossFadeDone();
void MapShowFloorAnime(MapSeqState* s);
void MapStartSlideFloor(CGameTask* owner, unsigned short floor, int mode);
int MapIsSlideFloorDone();
void StopAnime(int* anime);
unsigned short MapHitTestTeito(MapSeqState* s);
int IsButtonPressed(int button);
void MapDrawHighlight(unsigned short floor, unsigned short spot, unsigned short lastSpot, unsigned short x, unsigned short y);
unsigned short MapPushStairsTeito(unsigned short floor, unsigned short spot);
unsigned short MapSpotToPlace(unsigned short floor, unsigned short spot);
void MapSetPapetState(int state);
unsigned int MapGetPapetState();

/* The index of a place in a map's table (only its number's low byte compared, as in the game). */
static __inline int find_place(MapPlace* places, unsigned short place)
{
    int i = 0;
    while ((unsigned short)(unsigned char)places[i].id != place) ++i;
    return i;
}

/* The map's task: shows the map, lets the player choose a spot (or walks Ogami where the script says), and the
   floor changes on the way. */
void MapSeq(CGameTask* task)
{
    MapSeqState* s = (MapSeqState*)task->data;
    if (!IsTaskAlive(task->owner)) MapClose();
    MapUpdateCursor();
    switch (s->state) {
    case 0:   /* draw the map, place Ogami */
        if (!(short)g_map.stairsCount) MapLoadTeito(s);
        g_map.place = s->place; g_map.floor = s->floor;
        switch (g_map.loaded) {
        case 1: { int i = find_place(g_teitoPlaces, s->place);
            MapStartPapet(task, "OogamiPapet", g_teitoPlaces[i].x * 2, g_teitoPlaces[i].y * 2); break; }
        case 2: { int i = find_place(g_fukagawaPlaces, s->place);
            MapStartPapet(task, "OogamiPapet", g_fukagawaPlaces[i].x * 2, g_fukagawaPlaces[i].y * 2); break; }
        }
        s->state = (short)g_map.stairsCount ? 5 : 1;
        return;
    case 1:   /* fade it in */
        ComposePlanes(8, 9);
        SetPlaneEnabled(5, 1); SetPlaneEnabled(6, 1); SetPlaneEnabled(7, 1); SetPlaneEnabled(8, 1);
        StartCrossFade(8, 62); MapShowFloorAnime(s); s->state = 2;
        return;
    case 2: if (IsCrossFadeDone()) s->state = 3; return;
    case 3: s->state = 4; return;
    case 4: case 9: return;   /* waiting for the script */
    case 5:   /* on the way through the stairs: slide to the floor */
        if (GetPlaneOrder(5) > GetPlaneOrder(6)) SwapPlaneOrder(5, 6);
        MapStartSlideFloor(task, s->floor, 0); StopAnime(&g_map.floorAnime); s->state = 6;
        return;
    case 6: if (MapIsSlideFloorDone()) { MapShowFloorAnime(s); s->state = 4; } return;
    case 7: s->state = (short)g_map.stairsCount ? 14 : 8; return;
    case 8:   /* the player chooses */
        if (s->ticks < 500) ++s->ticks;
        s->lastSpot = s->spot; s->spot = MapHitTestTeito(s);
        if (s->spot != s->lastSpot) { s->spotX = g_map.cursorX; s->spotY = g_map.cursorY; }
        if (IsButtonPressed(1)) DebugTrace1("col = %d\n", (unsigned)s->spot);
        if (s->spot) {
            MapDrawHighlight(s->floor, s->spot, s->lastSpot, s->spotX, s->spotY);
            if (IsButtonPressed(0)) {
                unsigned short floor = MapPushStairsTeito(s->floor, s->spot);
                if (floor == 65535) { s->state = 12; return; }
                s->floor = floor; s->state = 10;
            }
        }
        return;
    case 10: MapStartSlideFloor(task, s->floor, 2); StopAnime(&g_map.floorAnime); s->state = 11; return;
    case 11: if (MapIsSlideFloorDone()) { MapShowFloorAnime(s); s->state = 8; } return;
    case 12:   /* chosen: back to the first floor of the way, if it went through stairs */
        if ((short)g_map.stairsCount) {
            g_map.stairs[g_map.stairsCount][STAIRS_SPOT] = s->spot;
            g_map.stairs[g_map.stairsCount][STAIRS_FLOOR] = s->floor;
            s->floor = g_map.stairs[0][STAIRS_FLOOR]; s->spot = g_map.stairs[0][STAIRS_SPOT];
            if (s->floor != g_map.stairs[g_map.stairsCount][STAIRS_FLOOR]) MapStartSlideFloor(task, s->floor, 0);
        }
        StopAnime(&g_map.floorAnime); s->state = 13;
        return;
    case 13: if (MapIsSlideFloorDone()) { s->spot = MapSpotToPlace(s->floor, s->spot); MapShowFloorAnime(s); s->state = 9; } return;
    case 14: {   /* the script's way goes on: the next floor change */
        unsigned i = 0;
        if (i < g_map.stairsCount) {
            unsigned short* q = g_map.stairs[0];
            do { unsigned short* n = q + 4; q[0] = n[0]; ++i; q[1] = n[1]; q[2] = n[2]; q[3] = n[3]; q = n; }
            while (i < g_map.stairsCount);
        }
        s->floor = g_map.stairs[0][STAIRS_FLOOR]; s->spot = g_map.stairs[0][STAIRS_SPOT]; --g_map.stairsCount; s->state = 15;
        return;
    }
    case 15: s->spot = MapSpotToPlace(s->floor, s->spot); s->state = 9; return;
    case 16:   /* the script sends Ogami to destPlace */
        g_map.destPlace = s->destPlace; g_map.destMode = s->destMode;
        if (!g_map.destMode && g_map.place == g_map.destPlace) { s->state = 18; g_map.stairsCount = 0; return; }
        MapSetPapetState(4); s->state = 17;
        return;
    case 17: if (MapGetPapetState() == 8) s->state = 18; return;
    case 18: s->state = (short)g_map.stairsCount ? 21 : 19; return;
    case 19:   /* fade out */
        ComposePlanes(8, 9);
        SetPlaneEnabled(5, 0); SetPlaneEnabled(6, 0); SetPlaneEnabled(7, 0); SetPlaneEnabled(8, 0);
        StopAnime(&g_map.floorAnime); StartCrossFade(8, 62); s->state = 20;
        return;
    case 20: if (IsCrossFadeDone()) s->state = 21; return;
    case 21: SetPlaneEnabled(8, 1); return;
    default: MapClose();
    }
}

/* The pictures of the theatre's floors, by floor (0..2), night and mapLevel. */
#define TMAP_PRINTF(buf, which) wsprintfA(buf, "%s%s" which "%s", "sakura1\\MAP\\", "TMAP", ".spr")

/* Draws the theatre's three floors on the map's 640x1440 surface (unless they're drawn for this GameState) and
   loads their hit areas; plane 5 shows the floor. Fukagawa's if GameState says so. 0 if a picture is missing. */
int MapLoadTeito(MapSeqState* s)
{
    RECT src, dst;
    Plane* plane; char* buf; unsigned i;
    if (GetGameState()->fukagawa) return MapLoadFukagawa(s);
    plane = GetPlane(5); plane->scrollX = 0; plane->scrollY = 0;
    if (plane->poolSurface != -1) { SwapPlaneSurface(5, plane->poolSurface); ClearSurface(5, 1); ReleasePoolSurface(plane->poolSurface); plane->width = 640; plane->height = 480; plane->poolSurface = -1; }
    if (g_map.drawnLevel != GetGameState()->mapLevel || g_map.drawnNight != GetGameState()->night ||
        g_map.drawnFukagawa != GetGameState()->fukagawa || g_map.drawnFukaLevel != GetGameState()->fukaLevel) {
        if (g_map.surface != -1) ReleasePoolSurface(g_map.surface);
        g_map.surface = -1;
    }
    if (g_map.surface == -1 || !GetPoolSurface(g_map.surface)) {
        g_map.surface = CreatePoolSurface(640, 1440);
        if (g_map.surface == -1) { DebugTrace0("Surface Resize Failed\n"); s->state = 22; return 0; }
        DebugTrace3("Create UserSurface No=%d Width=%d Height=%d\n", g_map.surface, 640, 1440);
        SwapPlaneSurface(5, g_map.surface); ClearSurface(5, 1);
        plane->width = 640; plane->height = 1440; plane->poolSurface = g_map.surface;
        if (plane->viewWidth + plane->x > 640) plane->viewWidth = 640 - plane->x;
        if (plane->y + plane->viewHeight > 1440) plane->viewHeight = 1440 - plane->y;
        buf = (char*)::operator new(256);
        TMAP_PRINTF(buf, "0");
        if (!LoadPicture(buf, 0, 0, 0, 12)) { DebugTrace0("BG Open Failed\n"); ::operator delete(buf); if (plane->poolSurface != -1) { SwapPlaneSurface(5, plane->poolSurface); ClearSurface(5, 1); ReleasePoolSurface(plane->poolSurface); plane->width = 640; plane->height = 480; plane->poolSurface = -1; g_map.surface = -1; } s->state = 22; return 0; }
        SetRect(&src, 0, 0, 640, 480); SetRect(&dst, 0, 960, 640, 1440); BltSurface(12, src, 5, dst, 0);
        if (!GetGameState()->night) TMAP_PRINTF(buf, "1h"); else TMAP_PRINTF(buf, "1y");
        if (!LoadPicture(buf, 0, 0, 0, 12)) { DebugTrace0("BG Open Failed\n"); ::operator delete(buf); if (plane->poolSurface != -1) { SwapPlaneSurface(5, plane->poolSurface); ClearSurface(5, 1); ReleasePoolSurface(plane->poolSurface); plane->width = 640; plane->height = 480; plane->poolSurface = -1; g_map.surface = -1; } s->state = 22; return 0; }
        SetRect(&src, 0, 0, 640, 480); SetRect(&dst, 0, 480, 640, 960); BltSurface(12, src, 5, dst, 0);
        if (!GetGameState()->night) {
            switch (GetGameState()->mapLevel) { case 0: TMAP_PRINTF(buf, "2ah"); break; case 1: TMAP_PRINTF(buf, "2bh"); break; case 2: TMAP_PRINTF(buf, "2ch"); break; }
        } else {
            switch (GetGameState()->mapLevel) { case 0: TMAP_PRINTF(buf, "2ay"); break; case 1: TMAP_PRINTF(buf, "2by"); break; case 2: TMAP_PRINTF(buf, "2cy"); break; }
        }
        if (!LoadPicture(buf, 0, 0, 0, 12)) { DebugTrace0("BG Open Failed\n"); ::operator delete(buf); if (plane->poolSurface != -1) { SwapPlaneSurface(5, plane->poolSurface); ClearSurface(5, 1); ReleasePoolSurface(plane->poolSurface); plane->width = 640; plane->height = 480; plane->poolSurface = -1; g_map.surface = -1; } s->state = 22; return 0; }
        SetRect(&src, 0, 0, 640, 480); SetRect(&dst, 0, 0, 640, 480); BltSurface(12, src, 5, dst, 0);
        ::operator delete(buf);
        g_map.drawnLevel = GetGameState()->mapLevel;
        g_map.drawnNight = GetGameState()->night;
        g_map.drawnFukagawa = GetGameState()->fukagawa;
        g_map.drawnFukaLevel = GetGameState()->fukaLevel;
        DebugTrace3("maplevel=%d fukagawa=%d fukalevel=%d\n", (unsigned)g_map.drawnLevel, (unsigned)g_map.drawnFukagawa, (unsigned)g_map.drawnFukaLevel);
    } else { SwapPlaneSurface(5, g_map.surface); plane->width = 640; plane->height = 1440; plane->poolSurface = g_map.surface; }
    plane->scrollX = 0; plane->scrollY = 960 - s->floor * 480;
    if (g_map.loaded != 1) {
        MapLoadSprites();
        /* (a signed comparison of the addresses, as the game's) */
        for (MapAreas** a = g_map.areas; (int)a < (int)(g_map.areas + 3); ++a) { if (*a) { ::operator delete(*a); *a = 0; } }
    }
    buf = (char*)::operator new(256);
    for (i = 0; i < 3; ++i) {
        if (!g_map.areas[i]) {
            switch (i) {
            case 0: TMAP_PRINTF(buf, "0"); break;
            case 1: if (!GetGameState()->night) TMAP_PRINTF(buf, "1h"); else TMAP_PRINTF(buf, "1y"); break;
            case 2:
                if (!GetGameState()->night) {
                    switch (GetGameState()->mapLevel) { case 0: TMAP_PRINTF(buf, "2ah"); break; case 1: TMAP_PRINTF(buf, "2bh"); break; case 2: TMAP_PRINTF(buf, "2ch"); break; }
                } else {
                    switch (GetGameState()->mapLevel) { case 0: TMAP_PRINTF(buf, "2ay"); break; case 1: TMAP_PRINTF(buf, "2by"); break; case 2: TMAP_PRINTF(buf, "2cy"); break; }
                }
                break;
            }
            g_map.areas[i] = LoadHitAreas(buf);
            if (!g_map.areas[i]) { ::operator delete(buf); return 0; }
        }
    }
    ::operator delete(buf);
    g_map.loaded = 1;
    return 1;
}

#define FUKA_PRINTF(buf, which) wsprintfA(buf, "%s%s" which "%s", "sakura1\\MAP\\", "FUKA", ".spr")

/* Fukagawa's two floors, as MapLoadTeito the theatre's (the floors' pictures by fukaLevel). */
int MapLoadFukagawa(MapSeqState* s)
{
    RECT src, dst;
    Plane* plane; char* buf; unsigned i;
    if (!GetGameState()->fukagawa) return MapLoadTeito(s);
    plane = GetPlane(5); plane->scrollX = 0; plane->scrollY = 0;
    if (plane->poolSurface != -1) { SwapPlaneSurface(5, plane->poolSurface); ClearSurface(5, 1); ReleasePoolSurface(plane->poolSurface); plane->width = 640; plane->height = 480; plane->poolSurface = -1; }
    if (g_map.drawnLevel != GetGameState()->mapLevel || g_map.drawnNight != GetGameState()->night ||
        g_map.drawnFukagawa != GetGameState()->fukagawa || g_map.drawnFukaLevel != GetGameState()->fukaLevel) {
        if (g_map.surface != -1) ReleasePoolSurface(g_map.surface);
        g_map.surface = -1;
    }
    if (g_map.surface == -1 || !GetPoolSurface(g_map.surface)) {
        g_map.surface = CreatePoolSurface(640, 1440);
        if (g_map.surface == -1) { DebugTrace0("Surface Resize Failed\n"); s->state = 22; return 0; }
        DebugTrace3("Create UserSurface No=%d Width=%d Height=%d\n", g_map.surface, 640, 1440);
        SwapPlaneSurface(5, g_map.surface); ClearSurface(5, 1);
        plane->width = 640; plane->height = 1440; plane->poolSurface = g_map.surface;
        if (plane->viewWidth + plane->x > 640) plane->viewWidth = 640 - plane->x;
        if (plane->y + plane->viewHeight > 1440) plane->viewHeight = 1440 - plane->y;
        buf = (char*)::operator new(256);
        switch (GetGameState()->fukaLevel) {
        case 0: FUKA_PRINTF(buf, "1F1"); break;
        case 1: FUKA_PRINTF(buf, "1F1"); break;
        case 2: FUKA_PRINTF(buf, "1F2"); break;
        case 3: FUKA_PRINTF(buf, "1F2"); break;
        case 4: FUKA_PRINTF(buf, "1F3"); break;
        }
        if (!LoadPicture(buf, 0, 0, 0, 12)) { DebugTrace0("BG Open Failed\n"); ::operator delete(buf); if (plane->poolSurface != -1) { SwapPlaneSurface(5, plane->poolSurface); ClearSurface(5, 1); ReleasePoolSurface(plane->poolSurface); plane->width = 640; plane->height = 480; plane->poolSurface = -1; g_map.surface = -1; } s->state = 22; return 0; }
        SetRect(&src, 0, 0, 640, 480); SetRect(&dst, 0, 960, 640, 1440); BltSurface(12, src, 5, dst, 0);
        switch (GetGameState()->fukaLevel) {
        case 0: FUKA_PRINTF(buf, "2F1"); break;
        case 1: FUKA_PRINTF(buf, "2F1"); break;
        case 2: FUKA_PRINTF(buf, "2F2"); break;
        case 3: FUKA_PRINTF(buf, "2F3"); break;
        case 4: FUKA_PRINTF(buf, "2F3"); break;
        }
        if (!LoadPicture(buf, 0, 0, 0, 12)) { DebugTrace0("BG Open Failed\n"); ::operator delete(buf); if (plane->poolSurface != -1) { SwapPlaneSurface(5, plane->poolSurface); ClearSurface(5, 1); ReleasePoolSurface(plane->poolSurface); plane->width = 640; plane->height = 480; plane->poolSurface = -1; g_map.surface = -1; } s->state = 22; return 0; }
        SetRect(&src, 0, 0, 640, 480); SetRect(&dst, 0, 480, 640, 960); BltSurface(12, src, 5, dst, 0);
        ::operator delete(buf);
        g_map.drawnLevel = GetGameState()->mapLevel;
        g_map.drawnNight = GetGameState()->night;
        g_map.drawnFukagawa = GetGameState()->fukagawa;
        g_map.drawnFukaLevel = GetGameState()->fukaLevel;
        DebugTrace3("maplevel=%d fukagawa=%d fukalevel=%d\n", (unsigned)g_map.drawnLevel, (unsigned)g_map.drawnFukagawa, (unsigned)g_map.drawnFukaLevel);
    } else { SwapPlaneSurface(5, g_map.surface); plane->width = 640; plane->height = 1440; plane->poolSurface = g_map.surface; }
    plane->scrollX = 0; plane->scrollY = 960 - s->floor * 480;
    if (g_map.loaded != 2) {
        MapLoadSprites();
        for (MapAreas** a = g_map.areas; (int)a < (int)(g_map.areas + 3); ++a) { if (*a) { ::operator delete(*a); *a = 0; } }
    }
    buf = (char*)::operator new(256);
    for (i = 0; i < 2; ++i) {
        if (!g_map.areas[i]) {
            switch (i) {
            case 0:
                switch (GetGameState()->fukaLevel) { case 0: FUKA_PRINTF(buf, "1F1"); break; case 1: FUKA_PRINTF(buf, "1F1"); break; case 2: FUKA_PRINTF(buf, "1F2"); break; case 3: FUKA_PRINTF(buf, "1F2"); break; case 4: FUKA_PRINTF(buf, "1F3"); break; }
                break;
            case 1:
                switch (GetGameState()->fukaLevel) { case 0: FUKA_PRINTF(buf, "2F1"); break; case 1: FUKA_PRINTF(buf, "2F1"); break; case 2: FUKA_PRINTF(buf, "2F2"); break; case 3: FUKA_PRINTF(buf, "2F3"); break; case 4: FUKA_PRINTF(buf, "2F3"); break; }
                break;
            }
            g_map.areas[i] = LoadHitAreas(buf);
            if (!g_map.areas[i]) { ::operator delete(buf); return 0; }
        }
    }
    ::operator delete(buf);
    g_map.loaded = 2;
    return 1;
}

short ByteSwap16(short v);

/* Fukagawa's hit test: the spot under the cursor, if it's open at this fukaLevel. The areas are read as
   MapHitTestTeito reads them: through the area's start and its second corner (c, at +5; as the game's code has them). */
static inline unsigned short hit_test_fukagawa(MapSeqState* s)
{
    unsigned short i = 0; unsigned char* r = (unsigned char*)g_map.areas[s->floor]; unsigned short count = *r++;
    unsigned char* c = r + 5;
    do {
        unsigned short x = ByteSwap16(*(short*)(c - 4)) * 2;
        unsigned short y = ByteSwap16(*(short*)(c - 2)) * 2;
        unsigned short xx = ByteSwap16(*(short*)(c)) * 2;
        unsigned short yy = ByteSwap16(*(short*)(c + 2)) * 2;
        if (x > xx) { unsigned short t = x; x = xx; xx = t; }
        if (y > yy) { unsigned short t = y; y = yy; yy = t; }
        if (g_map.cursorX >= x && g_map.cursorX <= xx && g_map.cursorY >= y && g_map.cursorY <= yy) {
            break;
        }
        r += sizeof(MapArea); c += sizeof(MapArea);
        if (++i > count) return 0;
    } while (1);
    unsigned short spot = *r;
    if (spot) {
        unsigned short level;
        switch (s->floor) { case 0: level = g_fukagawaSpots1F[spot - 1].level; break; case 1: level = g_fukagawaSpots2F[spot - 1].level; break; }
        if (level > GetGameState()->fukaLevel) return 0;
    }
    return (short)spot;
}

unsigned short MapHitTestFukagawa(MapSeqState* s);

/* The theatre's hit test: the spot under the cursor (0: none), but those the scene keeps closed. The areas are read
   through two pointers, the area's start and its second corner (as the game's code has them). */
unsigned short MapHitTestTeito(MapSeqState* s)
{
    if (GetGameState()->fukagawa) return MapHitTestFukagawa(s);
    unsigned short result = 0;
    unsigned short i = 0;
    unsigned char* p = (unsigned char*)g_map.areas[s->floor];
    unsigned short count = *p++;
    if (i < count) {
        unsigned char* c = p + 5;
        while (i < count) {
            unsigned short x1 = ByteSwap16(*(short*)(c - 4)) * 2;
            unsigned short y1 = ByteSwap16(*(short*)(c - 2)) * 2;
            unsigned short x2 = ByteSwap16(*(short*)c) * 2;
            unsigned short y2 = ByteSwap16(*(short*)(c + 2)) * 2;
            if (x1 > x2) { unsigned short t = x1; x1 = x2; x2 = t; }
            if (y1 > y2) { unsigned short t = y1; y1 = y2; y2 = t; }
            if (g_map.cursorX >= x1 && g_map.cursorX <= x2 && g_map.cursorY >= y1 && g_map.cursorY <= y2) { result = *p; break; }
            p += sizeof(MapArea); c += sizeof(MapArea); ++i;
        }
    }
    if (s->floor == 1) {
        if ((GetGameState()->scene & 0xff00) == 0x100 && result == 12) result = 0;
        if (s->floor == 1 && (short)GetGameState()->scene == 0x108) { if (result == 11) result = 0; else if (result == 16) result = 0; }
    }
    if (s->floor == 2 && (short)GetGameState()->scene == 0x109) { if (result == 3) result = 0; else if (result == 15) result = 0; }
    return result;
}

#pragma optimize("p", off)
unsigned short MapHitTestFukagawa(MapSeqState* s)
{
    return hit_test_fukagawa(s);
}
#pragma optimize("", on)

int GetAnimeUnitSet(int anime);
RECT GetUnitRect(int units, int unit, int x, int y);
int DrawUnit(int units, int unit, int x, int y, int plane, int priority);

/* Highlights the spot under the cursor: its unit, drawn at the cursor (kept on the screen). Some of the theatre's
   second floor's places show as closed (unit 115) until the story opens them. */
void MapDrawHighlight(unsigned short floor, unsigned short spot, unsigned short lastSpot, unsigned short x, unsigned short y)
{
    unsigned short unit, lastUnit;
    switch (g_map.loaded) {
    case 2:
        switch (floor) {
        case 1: lastUnit = g_fukagawaSpots2F[lastSpot - 1].unit; unit = g_fukagawaSpots2F[spot - 1].unit; goto draw;
        case 0: lastUnit = g_fukagawaSpots1F[lastSpot - 1].unit; unit = g_fukagawaSpots1F[spot - 1].unit; goto draw;
        }
        break;
    case 1:
        if (floor >= 0) {
            switch (floor) {
            case 2:
                lastUnit = TEITO_SPOTS_2[lastSpot].unit; unit = TEITO_SPOTS_2[spot].unit;
                if (!GetGameState()->minigame) {
                    if (unit == 74) { if (GetGameState()->mapLevel <= 1) unit = 115; }
                    else if (unit == 76) { if (!GetGameState()->mapLevel) unit = 115; }
                    else if (unit == 80) { int chapter = GetGameState()->scene; chapter &= ~255; if (chapter < 768) unit = 115; }
                }
                goto draw;
            case 1: lastUnit = TEITO_SPOTS_1[lastSpot].unit; unit = TEITO_SPOTS_1[spot].unit; goto draw;
            case 0: lastUnit = TEITO_SPOTS_0[lastSpot].unit; unit = TEITO_SPOTS_0[spot].unit; goto draw;
            }
        }
        break;
    }
    unit = lastSpot;   /* lastUnit is left unset here, as in the game: VC6 gives it lastSpot's dead stack slot */
draw:
    RECT r = GetUnitRect(GetAnimeUnitSet(g_map.sprites), unit, 0, 0);
    if (x - r.left + r.right >= 624) x = r.left - r.right + 624;
    DrawUnit(GetAnimeUnitSet(g_map.sprites), unit, (unsigned)x, (unsigned)y, 8, 1);
    if (unit != lastUnit) SetRedraw(8, 1);
}

void ReleaseSpriteSet(int* set);
int LoadSpriteSet(const char* name);
int GetUnitSprId(int set, int unit);
int* GetTexture(int id);

/* The map's sprites: the theatre's tmap2.spr (two of its units half transparent) or fukagawa.spr. */
unsigned int MapLoadSprites()
{
    if (g_map.sprites) ReleaseSpriteSet(&g_map.sprites);
    if (!GetGameState()->fukagawa) {
        g_map.sprites = LoadSpriteSet("Sakura1\\map\\tmap2.spr");
        GetTexture(GetUnitSprId(g_map.sprites, 95))[4] = 128;   /* (the texture's alpha) */
        GetTexture(GetUnitSprId(g_map.sprites, 97))[4] = 128;
    } else { g_map.sprites = LoadSpriteSet("Sakura1\\map\\fukagawa.spr"); }
    return g_map.sprites != 0;
}

void MapFreeSprites(void)
{
    if (g_map.sprites != 0) {
        ReleaseSpriteSet(&g_map.sprites);
        g_map.sprites = 0;
    }
}

/* PapetSeq's task data: Ogami's puppet walking on the map. */
struct PapetState {
    unsigned char state;    /* +0x00 0..3 standing (idle anime after 300 frames), 4..5 walking, 6..7 arriving, 8 there */
    unsigned char pad_01[3];
    int x;                  /* +0x04 where he is */
    int y;                  /* +0x08 */
    int targetX;            /* +0x0C standing: the cursor; walking: the next place */
    int targetY;            /* +0x10 */
    unsigned short next;    /* +0x14 the next place on the way */
    unsigned short dir;     /* +0x16 0 down, 1 up, 2 left, 3 right (g_moveSteps) */
    unsigned short ticks;   /* +0x18 */
    unsigned char pad_1A[10];
    unsigned char count;    /* +0x24 arriving: frames */
    unsigned char limit;    /* +0x25 */
    unsigned char pad_26[2];
    unsigned elapsed;       /* +0x28 ms walked */
};
LAYOUT_CHECK(PapetState, sizeof(PapetState) == 0x2C && OFFSET_IS(PapetState, next, 0x14) && OFFSET_IS(PapetState, elapsed, 0x28));

void MapPapetSeq(CGameTask* task);

/* Starts Ogami's puppet (its sprite's name kept; the game passes where he is too, which this doesn't use). */
int MapStartPapet(CGameTask* owner, const char* name, int x, int y)
{
    if (g_map.papetName) ::operator delete(g_map.papetName);
    g_map.papetName = (char*)::operator new(lstrlen(name) + 1);
    memset(g_map.papetName, 0, lstrlen(name) + 1);
    lstrcpy(g_map.papetName, name);
    PapetState* p = (PapetState*)::operator new(sizeof(PapetState));
    p->state = 0; p->x = 0; p->y = 0; p->targetX = 0; p->targetY = 0;
    p->next = 0; p->dir = 0; p->ticks = 0;
    StartTask(owner, MapPapetSeq, "CSakuraMap::PapetSeq", p, 0);
    return 1;
}

void MapEndPapet()
{
    StopAnime(&g_map.papetAnime);
    CGameTask* task = FindTask("CSakuraMap::PapetSeq");
    if (task) EndTask(task);
}

unsigned int MapGetPapetState()
{
    CGameTask* task = FindTask("CSakuraMap::PapetSeq");
    if (!task) return 0;
    return ((PapetState*)task->data)->state;
}

void MapSetPapetPos(unsigned short x, unsigned short y)
{
    CGameTask* task = FindTask("CSakuraMap::PapetSeq");
    if (task) { PapetState* p = (PapetState*)task->data; p->x = x; p->y = y; }
}

void MapSetPapetState(unsigned char state)
{
    CGameTask* task = FindTask("CSakuraMap::PapetSeq");
    if (task != 0) {
        ((PapetState*)task->data)->state = state;
    }
}

HWND GetMainWindow();
int PlayAnime(int set, int anime, int x, int y, int loop, int plane, int priority);
int IsAnimeFinished(int anime);
unsigned CreateTimer();
unsigned GetTimerElapsed(unsigned timer, int mode, int reset);
int IsButtonHeld(int button);
void MoveAnime(int anime, int x, int y);
int MapIsOnStairs(unsigned short place);
void RestartTimer(unsigned timer);
unsigned short MapFindPathTeito(unsigned short from, unsigned short to);
void MapLocatePlace(unsigned short place);

/* Ogami's puppet: stands where he is (the mouse put there), then walks place by place to g_map.destPlace, at 60
   steps a second (twice as fast with button 2 held), and goes up or down the stairs at the end. */
void MapPapetSeq(CGameTask* task)
{
    POINT pt;
    if (!IsTaskAlive(task->owner)) { MapEndPapet(); return; }
    PapetState* s = (PapetState*)task->data;
    switch (s->state) {
    case 0:
        MapLocatePlace(g_map.place);
        pt.x = g_map.placeX; pt.y = g_map.placeY;
        ClientToScreen(GetMainWindow(), &pt);
        SetCursorPos(pt.x, pt.y);
        s->x = g_map.placeX; s->y = g_map.placeY;
        StopAnime(&g_map.papetAnime); g_map.papetAnime = PlayAnime(g_map.sprites, 5, s->x, s->y, 1, 6, 1); s->ticks = 0; s->state = 1;
        break;
    case 1:
        if (++s->ticks >= 300) { StopAnime(&g_map.papetAnime); g_map.papetAnime = PlayAnime(g_map.sprites, 6, s->x, s->y, 0, 6, 1); s->state = 2; }
        if (s->targetX != (int)g_map.cursorX || s->targetY != g_map.cursorY) s->ticks = 0;
        break;
    case 2:
        if (IsAnimeFinished(g_map.papetAnime)) { StopAnime(&g_map.papetAnime); g_map.papetAnime = PlayAnime(g_map.sprites, 7, s->x, s->y, 1, 6, 1); s->state = 3; }
    case 3:
        if (s->targetX != (int)g_map.cursorX || s->targetY != g_map.cursorY) {
            StopAnime(&g_map.papetAnime); g_map.papetAnime = PlayAnime(g_map.sprites, 5, s->x, s->y, 1, 6, 1); s->ticks = 0; s->state = 1;
        }
        break;
    case 4:   /* the next place on the way */
        s->next = MapFindPathTeito(g_map.place, g_map.destPlace);
        if (g_map.place == g_map.destPlace) { s->state = 6; break; }
        MapLocatePlace(s->next);
        s->targetX = g_map.placeX; s->targetY = g_map.placeY;
        if (s->targetX < s->x) s->dir = 2; else if (s->targetX > s->x) s->dir = 3; else if (s->targetY < s->y) s->dir = 1; else if (s->targetY > s->y) s->dir = 0;
        StopAnime(&g_map.papetAnime); g_map.papetAnime = PlayAnime(g_map.sprites, s->dir, s->x, s->y, 1, 6, 1);
        g_map.papetTimer = CreateTimer(); s->elapsed = 0; s->state = 5;
    case 5: {   /* walking to it */
        unsigned delta = GetTimerElapsed(g_map.papetTimer, 1, 0) - s->elapsed;
        if (delta >= 16) {
            unsigned frames = delta * 60 / 1000;
            unsigned speed = IsButtonHeld(2) ? 4 : 2;
            unsigned steps = speed * frames;
            unsigned step;
            for (step = 0; step < steps; ++step) {
                if (s->x == s->targetX && s->y == s->targetY) {
                    s->elapsed += (step + 1) / speed * 16; g_map.place = s->next; s->state = 4;
                    MoveAnime(g_map.papetAnime, s->x, s->y); SetRedraw(6, 1); GetTimerElapsed(g_map.papetTimer, 0, 1);
                    break;
                }
                s->x = g_moveSteps[s->dir][0] + s->x; s->y += g_moveSteps[s->dir][1];
            }
            s->elapsed += frames * 1000 / 60;
            MoveAnime(g_map.papetAnime, s->x, s->y); SetRedraw(6, 1);
        }
    } break;
    case 6:   /* there: up or down the stairs, or stop */
        if (g_map.destMode == 0) {
            StopAnime(&g_map.papetAnime); g_map.papetAnime = PlayAnime(g_map.sprites, s->dir + 13, s->x, s->y, 1, 6, 1); s->limit = 30;
            if (!MapIsOnStairs(s->next)) { DebugTrace0("MapStackPointer Force Clear\n"); g_map.stairsCount = 0; }
        } else {
            StopAnime(&g_map.papetAnime); g_map.papetAnime = PlayAnime(g_map.sprites, s->dir + 9, s->x, s->y, 1, 6, 1); s->limit = 80; g_map.stairsCount = 0;
        }
        s->count = 0; g_map.papetTimer = CreateTimer(); s->state = 7;
        break;
    case 7:
        if (GetTimerElapsed(g_map.papetTimer, 0, 0) >= 1) {
            RestartTimer(g_map.papetTimer);
            if (++s->count == s->limit) { GetTimerElapsed(g_map.papetTimer, 0, 1); s->state = 8; }
        }
        break;
    }
    if (s->state <= 3) { s->targetX = g_map.cursorX; s->targetY = g_map.cursorY; }
}

unsigned short MapFindPathFukagawa(unsigned short from, unsigned short to);

/* The next place on the way from one place to another (the theatre's routes: for each place, groups of the places
   reached through a neighbour, the neighbour first). */
unsigned short MapFindPathTeito(unsigned short from, unsigned short to)
{
    if (from == to) return from;
    if (GetGameState()->fukagawa) return MapFindPathFukagawa(from, to);
    unsigned short i = 0;
    while (g_teitoRoutes[i++] != from) { while (g_teitoRoutes[i++] != 255) {} }
    unsigned short result;
    for (;;) {
        result = g_teitoRoutes[i];
        while (g_teitoRoutes[i] != 0 && g_teitoRoutes[i] != 255) {
            if (g_teitoRoutes[i] == to) return result;
            ++i;
        }
        if (g_teitoRoutes[i] == 255) return result;
        ++i;
    }
}

unsigned short MapFindPathFukagawa(unsigned short from, unsigned short to)
{
    if (from == to) return from;
    if (!GetGameState()->fukagawa) return MapFindPathTeito(from, to);
    unsigned short i = 0;
    while (g_fukagawaRoutes[i++] != from) { while (g_fukagawaRoutes[i++] != 255) {} }
    unsigned short result;
    for (;;) {
        result = g_fukagawaRoutes[i];
        while (g_fukagawaRoutes[i] != 0 && g_fukagawaRoutes[i] != 255) {
            if (g_fukagawaRoutes[i] == to) return result;
            ++i;
        }
        if (g_fukagawaRoutes[i] == 255) return result;
        ++i;
    }
}

/* The place a floor's spot leads to. */
unsigned short MapSpotToPlace(unsigned short floor, unsigned short spot)
{
    switch (g_map.loaded) {
    case 1:
        switch (floor) {
        case 0: spot = TEITO_SPOTS_0[spot].place; break;
        case 1: spot = TEITO_SPOTS_1[spot].place; break;
        case 2: spot = TEITO_SPOTS_2[spot].place; break;
        }
        break;
    case 2:
        switch (floor) {
        case 0: spot = g_fukagawaSpots1F[spot - 1].place; break;
        case 1: spot = g_fukagawaSpots2F[spot - 1].place; break;
        }
        break;
    }
    return spot;
}

/* Where a place is, in pixels: into g_map.placeX, g_map.placeY (only its number's low byte compared). */
void MapLocatePlace(unsigned short place)
{
    unsigned short i;
    switch (g_map.loaded) {
    case 1:
        for (i = 0; (unsigned char)g_teitoPlaces[i].id; ++i) {
            if ((unsigned char)g_teitoPlaces[i].id == place) { g_map.placeX = g_teitoPlaces[i].x * 2; g_map.placeY = g_teitoPlaces[i].y * 2; }
        }
        break;
    case 2:
        for (i = 0; (unsigned char)g_fukagawaPlaces[i].id; ++i) {
            if ((unsigned char)g_fukagawaPlaces[i].id == place) { g_map.placeX = g_fukagawaPlaces[i].x * 2; g_map.placeY = g_fukagawaPlaces[i].y * 2; }
        }
        break;
    }
}

/* The floor changes: going back down the stairs just taken undoes the last one. */
#define STAIRS_BACK(floor) ((short)g_map.stairsCount && g_map.stairs[g_map.stairsCount - 1][STAIRS_FLOOR] == (floor))
#define STAIRS_PUSH(floor, spot, toFloor, toSpot) { \
    g_map.stairs[g_map.stairsCount][STAIRS_FLOOR] = floor; g_map.stairs[g_map.stairsCount][STAIRS_SPOT] = spot; \
    g_map.stairs[g_map.stairsCount][STAIRS_TO_FLOOR] = toFloor; g_map.stairs[g_map.stairsCount][STAIRS_TO_SPOT] = toSpot; \
    ++g_map.stairsCount; }

/* The theatre's stairs: the floor a spot leads to (and the floor change noted), or 65535 if it isn't stairs. */
static __forceinline short push_stairs_teito(int floor, int spot)
{
    unsigned short to = 0xffff;
    switch (floor & 0xffff) {
    case 0:
        switch ((short)spot) { case 0xb:
            to = 1; if (STAIRS_BACK(to)) { --g_map.stairsCount; break; } STAIRS_PUSH(floor, spot, to, 0xc)
        } break;
    case 1: switch (spot & 0xffff) {
        case 0xb: to = 2; if (STAIRS_BACK(to)) { --g_map.stairsCount; break; } STAIRS_PUSH(floor, spot, to, 3) break;
        case 0xc: to = 0; if (STAIRS_BACK(to)) { --g_map.stairsCount; break; } STAIRS_PUSH(floor, spot, to, 0xb) break;
        case 0x10: to = 2; if (STAIRS_BACK(to)) { --g_map.stairsCount; break; } STAIRS_PUSH(floor, spot, to, 0xf) break;
        } break;
    case 2: switch (spot & 0xffff) {
        case 3: to = 1; if (STAIRS_BACK(to)) { --g_map.stairsCount; break; } STAIRS_PUSH(floor, spot, to, 0xb) break;
        case 0xf: to = 1; if (STAIRS_BACK(to)) { --g_map.stairsCount; break; } STAIRS_PUSH(floor, spot, to, 0x10) break;
        } break;
    }
    return to;
}

short MapPushStairsFukagawa(int floor, int spot);

#pragma optimize("p", off)
short MapPushStairsTeito(int floor, int spot)
{
    if (GetGameState()->fukagawa) return MapPushStairsFukagawa(floor, spot);
    return push_stairs_teito(floor, spot);
}
#pragma optimize("", on)

/* Fukagawa's (from fukaLevel 2 on, the stairs at 10 and 11 lead through the first floor's 3 and 9). */
static __forceinline short push_stairs_fukagawa(unsigned short floor, unsigned short spot)
{
    unsigned to = 65535;
    switch (floor & 65535) {
    case 1:
        switch (spot & 65535) {
        case 6: to = 0; if (STAIRS_BACK(0)) { --g_map.stairsCount; break; } STAIRS_PUSH(floor, spot, 0, 9) break;
        case 1: to = 0; if (STAIRS_BACK(0)) { --g_map.stairsCount; break; } STAIRS_PUSH(floor, spot, 0, 3) break;
        }
        break;
    case 0:
        switch (spot & 65535) {
        case 9:
            to = 1; if (STAIRS_BACK(1)) { --g_map.stairsCount; break; }
            g_map.stairs[g_map.stairsCount][STAIRS_FLOOR] = floor; g_map.stairs[g_map.stairsCount][STAIRS_SPOT] = spot;
            g_map.stairs[g_map.stairsCount][STAIRS_TO_FLOOR] = 1; g_map.stairs[g_map.stairsCount][STAIRS_TO_SPOT] = 6;
            if (GetGameState()->fukaLevel >= 2 && (g_map.place != 10 && g_map.place != 11)) {
                g_map.stairs[g_map.stairsCount][STAIRS_FLOOR] = 0; g_map.stairs[g_map.stairsCount][STAIRS_SPOT] = 3;
                g_map.stairs[g_map.stairsCount][STAIRS_TO_FLOOR] = 1; g_map.stairs[g_map.stairsCount][STAIRS_TO_SPOT] = 1;
            }
            ++g_map.stairsCount;
            break;
        case 3:
            to = 1; if (STAIRS_BACK(1)) { --g_map.stairsCount; break; }
            g_map.stairs[g_map.stairsCount][STAIRS_FLOOR] = floor; g_map.stairs[g_map.stairsCount][STAIRS_SPOT] = spot;
            g_map.stairs[g_map.stairsCount][STAIRS_TO_FLOOR] = 1; g_map.stairs[g_map.stairsCount][STAIRS_TO_SPOT] = 1;
            if (GetGameState()->fukaLevel >= 2 && (g_map.place == 10 || g_map.place == 11)) {
                g_map.stairs[g_map.stairsCount][STAIRS_FLOOR] = 0; g_map.stairs[g_map.stairsCount][STAIRS_SPOT] = 9;
                g_map.stairs[g_map.stairsCount][STAIRS_TO_FLOOR] = 1; g_map.stairs[g_map.stairsCount][STAIRS_TO_SPOT] = 6;
            }
            ++g_map.stairsCount;
            break;
        }
        break;
    }
    if (GetGameState()->fukaLevel >= 2 && (short)floor == 0) {
        if (g_map.floor == 1) {
            if (!g_map.stairsCount) return to;
            if ((short)spot != 10 && (short)spot != 11) {
                g_map.stairs[0][0] = 1; g_map.stairs[0][1] = 1; g_map.stairs[0][2] = 0; g_map.stairs[0][3] = 3; g_map.stairsCount = 1;
                return to;
            }
            DebugTrace0("!\n");
            g_map.stairs[0][0] = 1; g_map.stairs[0][1] = 6; g_map.stairs[0][2] = 0; g_map.stairs[0][3] = 9; g_map.stairsCount = 1;
        }
        if (g_map.floor == 0 && (unsigned short)to == 0xffff) {
            if (g_map.place != 10 && g_map.place != 11) {
                if ((short)spot == 10 || (short)spot == 11) {
                    g_map.stairs[0][0] = 0; g_map.stairs[0][1] = 3; g_map.stairs[0][2] = 1; g_map.stairs[0][3] = 1;
                    g_map.stairs[1][0] = 1; g_map.stairs[1][1] = 6; g_map.stairs[1][2] = 0; g_map.stairs[1][3] = 9;
                    g_map.stairs[2][0] = 0; g_map.stairs[2][1] = spot; g_map.stairsCount = 2;
                }
            } else {
                if ((short)spot != 10 && (short)spot != 11) {
                    g_map.stairs[0][0] = 0; g_map.stairs[0][1] = 9; g_map.stairs[0][2] = 1; g_map.stairs[0][3] = 6;
                    g_map.stairs[1][0] = 1; g_map.stairs[1][1] = 1; g_map.stairs[1][2] = 0; g_map.stairs[1][3] = 3;
                    g_map.stairs[2][0] = 0; g_map.stairs[2][1] = spot; g_map.stairsCount = 2;
                }
            }
        }
    }
    return to;
}

short MapPushStairsFukagawa(int floor, int spot)
{
    if (!GetGameState()->fukagawa) return MapPushStairsTeito(floor, spot);
    return push_stairs_fukagawa(floor, spot);
}

unsigned int MapOtherStairsTeito(unsigned int place);
unsigned int MapOtherStairsFukagawa(int place);

/* Whether the place Ogami arrived at is stairs (they lead elsewhere). */
int MapIsOnStairs(int place)
{
    if (GetGameState()->fukagawa == 0) { if ((short)place != (short)MapOtherStairsTeito(place)) { DebugTrace0("OnTmapKaidan\n"); return 1; } }
    else { if ((short)place != (short)MapOtherStairsFukagawa(place)) { DebugTrace0("OnFukagawaKaidan\n"); return 1; } }
    DebugTrace0("Not On Kaidan\n");
    return 0;
}

/* The place at the other end of the stairs (kaidan) at place; place if there are none. */
unsigned int MapOtherStairsTeito(unsigned int place)
{
    if (GetGameState()->fukagawa) return MapOtherStairsFukagawa(place);
    switch (place & 0xffff) {
    case 0xd1: return 0x6e;
    case 0xd2: return 0x77;
    case 0x6e: return 0xd1;
    case 0x6f: return 1;
    case 0x77: return 0xd2;
    case 1: place = 0x6f; break;
    }
    return place;
}

unsigned int MapOtherStairsFukagawa(int place)
{
    while (!GetGameState()->fukagawa) {}   /* (as the game's: it would wait forever) */
    switch ((unsigned short)place) {
    case 0x68: place = 5; break;
    case 0x6a: place = 9; break;
    case 5: place = 0x68; break;
    case 9: place = 0x6a; break;
    }
    return place;
}

/* SlideFloor's task data. */
struct SlideFloorState {
    unsigned char pad_00;
    unsigned char step;     /* +0x01 */
    unsigned char pad_02[2];
    int mode;               /* +0x04 0: to the floor; 1, 2: and Ogami to the stairs' other end (the first floor
                               change's spot, or its arrival) */
    unsigned short floor;   /* +0x08 */
    unsigned char pad_0A[6];
};
LAYOUT_CHECK(SlideFloorState, sizeof(SlideFloorState) == 0x10 && OFFSET_IS(SlideFloorState, floor, 8));

void MapSlideFloor(CGameTask* task);

/* Scrolls plane 5 to a floor (and moves Ogami there): starts SlideFloor. */
void MapStartSlideFloor(CGameTask* owner, unsigned short floor, int mode)
{
    SlideFloorState* s = (SlideFloorState*)::operator new(sizeof(SlideFloorState)); memset(s, 0, sizeof(SlideFloorState));
    s->mode = mode; s->floor = floor;
    StartTask(owner, MapSlideFloor, "CSakuraMap::SlideFloor", s, 0);
}

int MapIsSlideFloorDone() { return FindTask("CSakuraMap::SlideFloor") == 0; }

int StartPlaneScroll(int plane, int dx, int dy, int interval, int steps);
void SetHandleAutoClear(int* handle);

void MapSlideFloor(CGameTask* task)
{
    if (!task) return;
    SlideFloorState* s = (SlideFloorState*)task->data; int mode = s->mode; unsigned short floor = s->floor;
    switch (s->step) {
    case 0: {   /* scroll there in 32 steps */
        Plane* plane = GetPlane(5);
        g_map.scroll = StartPlaneScroll(5, 0, ((2 - (int)floor) * 480 - (int)plane->scrollY) / 32, 16, 32);
        SetHandleAutoClear(&g_map.scroll); StopAnime(&g_map.papetAnime);
        goto next;
    }
    case 1: if (g_map.scroll) return; GetPlane(5)->scrollY = 960 - floor * 480; ++s->step; return;
    case 2: {   /* Ogami there */
        unsigned short place;
        if ((short)g_map.stairsCount && mode) {
            if (mode == 1) place = g_map.stairs[g_map.stairsCount - 1][STAIRS_SPOT];
            else place = g_map.stairs[g_map.stairsCount - 1][STAIRS_TO_SPOT];
            place = MapSpotToPlace(floor, place);
        } else place = g_map.place;
        switch (g_map.loaded) {
        case 1: { int i = 0; while ((unsigned char)g_teitoPlaces[i].id != place) ++i;
            MoveAnime(g_map.papetAnime, (unsigned)g_teitoPlaces[i].x * 2, (unsigned)g_teitoPlaces[i].y * 2);
            MapSetPapetPos(g_teitoPlaces[i].x * 2, g_teitoPlaces[i].y * 2); StopAnime(&g_map.papetAnime);
            g_map.papetAnime = PlayAnime(g_map.sprites, 5, (unsigned)g_teitoPlaces[i].x * 2, (unsigned)g_teitoPlaces[i].y * 2, 1, 6, 1); break; }
        case 2: { int i = 0; while ((unsigned char)g_fukagawaPlaces[i].id != place) ++i;
            MoveAnime(g_map.papetAnime, (unsigned)g_fukagawaPlaces[i].x * 2, (unsigned)g_fukagawaPlaces[i].y * 2);
            MapSetPapetPos(g_fukagawaPlaces[i].x * 2, g_fukagawaPlaces[i].y * 2); StopAnime(&g_map.papetAnime);
            g_map.papetAnime = PlayAnime(g_map.sprites, 5, (unsigned)g_fukagawaPlaces[i].x * 2, (unsigned)g_fukagawaPlaces[i].y * 2, 1, 6, 1); break; }
        default: goto next;
        }
        ++s->step; return;
    }
    default: task->proc = 0; return;
    }
next:
    ++s->step;
}

/* The theatre's second floor's animation (night or day), over the map. */
void MapShowFloorAnime(MapSeqState* s)
{
    if (GetGameState()->fukagawa == 0) {
        StopAnime(&g_map.floorAnime);
        switch (s->floor) {
        case 2:
            if (s->night == 0) { g_map.floorAnime = PlayAnime(g_map.sprites, 17, 0, 0, 1, 7, 1); return; }
            g_map.floorAnime = PlayAnime(g_map.sprites, 18, 0, 0, 1, 7, 1);
        }
    }
}

int StartMinigame(int id, int mode);
int EndMinigame();
int IsMinigameRunning();
int RunMinigameFrame();
int GetMinigameRegister(int i);

/* The minigames, run from the adventure (StartMinigameTask starts MinigameTask as the task "mg_task"). */
int MinigameStart(int id, int mode) { return StartMinigame(id, mode); }

#pragma optimize("y", on)
void MinigameEnd() { EndMinigame(); }

int MinigameIsRunning(void) { return IsMinigameRunning(); }

int MinigameTask(void) { return RunMinigameFrame(); }

/* The minigame's result (its register 9 when the scene set GameState's minigame, else register 2). */
int MinigameResult() { if (GetGameState()->minigame) return GetMinigameRegister(9); return GetMinigameRegister(2); }
