/* 30 functions from 0x00471330 to 0x004725C0: the map's planes (one original object: its .data from 0x544908, its
   .bss from 0xAEAF38, its -65536.0f in .rdata at 0x51E878). A stage's sakura2\Map\MapNN\MapNN.TAB names its planes
   (Ground, Sky, Priority, UnderGround: tiled from sprite banks, scrolled, rastered, blended; AllMapImage: the whole
   map in one picture) and the priority file (the cells' heights); SlgDrawPlanes draws them each frame. */
#include "common.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "fileio.h"
#include <stdlib.h>
#include "slg.h"

/* Its data, in the order the game has it. */
/* A name table (SlgFindName looks a name up in one): {value, name}, up to {-1, 0}. */
struct Name_0046C060 { int value; const char* name; };
/* The planes' names, the TAB's commands, and AlphaMode's modes (the high half of a plane's alpha). */
Name_0046C060 g_slgPlaneNames[6] = {
    {0, "Ground:"}, {1, "Sky:"}, {2, "Priority:"}, {3, "UnderGround:"}, {4, "AllMapImage:"},
    {-1, 0}};
Name_0046C060 g_slgMapCommands[10] = {
    {0, "File:"}, {1, "FrameInt:"}, {2, "Scroll:"}, {3, "Raster:"}, {4, "Alpha:"},
    {5, "AlphaMode:"}, {7, "NightMode"}, {6, "PrioFile:"}, {8, "NoZako"}, {-1, 0}};
Name_0046C060 g_slgAlphaModes[10] = {
    {0, "Normal"}, {65536, "Add"}, {131072, "BlendBlack"}, {196608, "BlendWhite"}, {262144, "BlendRed"},
    {327680, "BlendGreen"}, {393216, "BlendBlue"}, {524288, "Shadow"}, {589824, "Mesh"}, {-1, 0}};
/* Each plane's drawing priority {plane, priority}, up to -1 (the last entry's the others'; 65535: drawn by its
   cells' heights, SlgDrawPriorityTile). */
int g_slgPlanePriorities[5][2] = {{3, 367}, {0, 357}, {2, 65535}, {1, -1099}, {-1, -1536}};

/* The SLG's globals before this object's own (0xAEADF0-0xAEAF38): text_0046D500's code uses them (it reads
   g_slgActorIndex 16 bits at a time, as the compiler reads a short another object defines) and this object's doesn't. */
short g_slgActorIndex = 0;
short D_00AEADF2 = 0;
char* D_00AEADF4 = 0;
int D_00AEADF8 = 0;
int D_00AEADFC = 0;
char g_slgOrder[256] = {0};   /* a short and D_00AEAE02's 254 bytes */
int D_00AEAF00 = 0;
int D_00AEAF04[2] = {0};
char D_00AEAF0C[12] = {0};
int D_00AEAF18 = 0;
int D_00AEAF1C = 0;
int D_00AEAF20 = 0;
int D_00AEAF24 = 0;
int D_00AEAF28 = 0;
int D_00AEAF2C = 0;
int D_00AEAF30 = 0;
int D_00AEAF34 = 0;

/* A sprite bank of a plane: the sprite file and, for each of the plane's tiles, its sprite (0: none). */
struct SlgPlaneBank {
    int sprites;                    /* the sprite file's handle (LoadSlgMapSet) */
    int* tiles;                     /* cols x rows */
};

struct SlgPlane;
int SlgPlanePriority(int);
/* A plane of the map (0x244 bytes; g_slgPlanes, by g_slgPlaneNames's number). Its banks are its animation's frames. */
struct SlgPlane {
    int tileW, tileH;               /* +0x00 a tile's size (its banks' sprites') */
    int cols, rows;                 /* +0x08 the tiles that cover 2048 x 2048 */
    int scrollX, scrollY;           /* +0x10 per frame, 16.16 ("Scroll:", negated) */
    int rasterW, rasterH;           /* +0x18 the wave ("Raster: Width: Height: TimeRad: LineRad:") */
    int rasterTime, rasterLine;     /* +0x20 */
    int x, y;                       /* +0x28 where it is (SlgSetPlanePos) */
    int priority;                   /* +0x30 g_slgPlanePriorities's */
    int frameInt;                   /* +0x34 frames per bank ("FrameInt:") */
    int alpha;                      /* +0x38 the alpha (low half, "Alpha:", 0x100 opaque) and mode (high, "AlphaMode:") */
    int numBanks;                   /* +0x3C */
    SlgPlaneBank banks[64];         /* +0x40 */
    int shown;                      /* +0x240 */
    void* operator new(unsigned n) { return (void*)::operator new(n); }
    SlgPlane(int n) {
        numBanks = 0; frameInt = 8; priority = SlgPlanePriority(n); alpha = 0x100;
        scrollX = 0; scrollY = 0; rasterW = 0; rasterH = 0; rasterTime = 0; rasterLine = 0; x = 0; y = 0;
        shown = 1;
    }
};
LAYOUT_CHECK(SlgPlane, sizeof(SlgPlane) == 0x244 && OFFSET_IS(SlgPlane, banks, 0x40) &&
             OFFSET_IS(SlgPlane, shown, 0x240));

unsigned g_slgNightMode = 0;      /* 1: the map is at night ("NightMode") */
SlgPlane* g_slgPlanes[5] = {0};
int D_00AEAF50 = 0;
unsigned g_slgNoZako = 0;      /* 1: "NoZako" (no small fry; unclear what it changes) */
int g_slgCellHeights[86][86] = {0}; /* the priority file's cells' heights, 24 pixels a cell ("PrioFile:") */
int g_slgAllMapImage = 0;           /* the AllMapImage's sprite */
unsigned g_slgPlaneClock = 0;      /* when the map was loaded (GetGameTime's ms): the planes' clock */
int D_00AF22F0[2] = {0};  /* (nothing refers to it by its address) */

int GetGameTime();
int SlgFindName(Name_0046C060* names, const char* name);
const char* SlgNameOf(Name_0046C060* names, int value);
int DebugTrace0(const char* text);
int DebugTrace1(const char* format, ...);
int DebugTrace2(const char* format, ...);
int DebugTrace3(const char* format, ...);
int DebugTrace4(const char* format, ...);
int LoadSlgMapSet(const char* name);
int ReleaseSlgMapSetVar(int* sprites);
int GetSlgMapSprId(int sprites, int item);
int GetSlgMapDataCount(int sprites);
int GetSlgMapData(int sprites, int i);
int GetSlgMapDataPos(int sprites, int i, unsigned* x, unsigned* y);
int GetSpriteSize(int sprite, unsigned* w, unsigned* h);
void SlgMapFile(const char* dir, const char* args, int plane);
void SlgLoadPlane(const char* dir, char* args, int plane);
void SlgFillPlaneBank(unsigned plane, unsigned bank);
void SlgFreePlane(int plane);
void SlgLoadAllMapImage(const char* dir, const char* args);
void SlgMapFrameInt(const char* args, int plane);
void SlgMapScroll(const char* args, int plane);
void SlgMapRaster(const char* args, int plane);
void SlgMapAlpha(const char* args, int plane);
void SlgMapAlphaMode(const char* args, int plane);
void SlgLoadPriorityFile(const char* dir, const char* args);
void SlgSetNightMode();
void SlgSetNoZakoMode();
void SlgDrawPriorityTile(int sprite, int tx, int ty, int tileW, int tileH, int x0, int y0, int layer, int alpha);

/* Loads stage n's MapNN.TAB: each line "<plane>: <command> <args>" ('#' a comment). */
void SlgLoadMapTab(int n)
{
    int number = 0;
    TextFile f;
    char name[256], dir[256], kind[256], path[256], args[0x4000], token[0x4000], line[0x4000];
    *(int*)&g_slgAllMapImage = 0;
    g_slgNightMode = 0;
    g_slgNoZako = 0;
    g_slgPlaneClock = GetGameTime();
    memset(&g_slgCellHeights, 0, 0x7390);
    wsprintfA(name, "Map%02d.TAB", n + 1);
    wsprintfA(dir, "%sMap%02d\\", "sakura2\\Map\\", n + 1);
    wsprintfA(path, "%s%s", dir, name);
    if (f.Open((int)path)) {
        while (!f.AtEnd()) {
            f.ReadLine(line, 0x4000);
            token[0] = 0;
            sscanf(line, " %s %s ", token, kind);
            ++number;
            if (token[0] == '#' || token[0] == 0) continue;
            int plane = SlgFindName(g_slgPlaneNames, token);
            int command = SlgFindName(g_slgMapCommands, kind);
            if (plane < 0) { DebugTrace3("%s:%d: Error: No match Plane '%s'.\n", name, number, token); break; }
            if (command < 0) { DebugTrace3("%s%d : Error: No match Command '%s'.\n", name, number, kind); break; }
            args[0] = 0;
            sscanf(line, "%*s %*s %[^\n]", args);
            switch (command) {
            case 0:
                if (g_slgPlanes[plane]) DebugTrace2("Map Plane %s is already described in '%s'.\n", token, name);
                else SlgMapFile(dir, args, plane);
                break;
            case 1: if (g_slgPlanes[plane]) SlgMapFrameInt(args, plane); break;
            case 2: if (g_slgPlanes[plane]) SlgMapScroll(args, plane); break;
            case 3: if (g_slgPlanes[plane]) SlgMapRaster(args, plane); break;
            case 4: if (g_slgPlanes[plane]) SlgMapAlpha(args, plane); break;
            case 5: if (g_slgPlanes[plane]) SlgMapAlphaMode(args, plane); break;
            /* (the last three are called with the arguments of the others, as the game's code does) */
            case 6: if (plane == 2 && g_slgPlanes[2]) ((void (__cdecl*)(const char*, const char*, int))SlgLoadPriorityFile)(dir, args, plane); break;
            case 7: if (plane == 4) ((void (__cdecl*)(const char*, int))SlgSetNightMode)(args, plane); break;
            case 8: if (plane == 4) ((void (__cdecl*)(const char*, int))SlgSetNoZakoMode)(args, plane); break;
            }
        }
    }
}

/* "File:": a plane's sprite banks, or the AllMapImage's picture. */
void SlgMapFile(const char* dir, const char* args, int plane)
{
    if (plane != 4) {
        SlgLoadPlane(dir, (char*)args, plane);
        SlgPlane* p = g_slgPlanes[plane];
        if (p) DebugTrace4("Map Plane: %-12s BankNum:%2d div(%4d,%4d)\n", SlgNameOf(g_slgPlaneNames, plane), p->numBanks, p->tileW, p->tileH);
    } else {
        if (*(int*)&g_slgAllMapImage) { DebugTrace0("AllMapImage is allready registered.\n"); return; }
        SlgLoadAllMapImage(dir, args);
    }
}

/* Makes plane n and loads its banks: the sprite files its args name (up to 64, all of one tile size). */
void SlgLoadPlane(const char* dir, char* fmt, int n)
{
    g_slgPlanes[n] = new SlgPlane(n);
    int i = 0;
    char tok[0x100], file[0x100], rest[0x4000], next[0x4000];
    strcpy(rest, fmt);
    while (rest[0]) {
        unsigned w, h;
        next[0] = 0;
        tok[0] = 0;
        sscanf(rest, "%s %[^\n]", tok, next);
        strcpy(rest, next);
        if (tok[0] == 0) break;
        /* "バンクの定義数（%d）が多すぎます" (too many banks) */
        if (i >= 0x40) { DebugTrace1("\203o\203\223\203N\202\314\222\350\213`\220\224\201i%d\201j\202\252\221\275\202\267\202\254\202\334\202\267\n", i); break; }
        ((int (__cdecl*)(char*, const char*, ...))wsprintfA)(file, "%s%s", dir, tok);
        int sprites = LoadSlgMapSet(file);
        /* "マップファイルが存在しません" (the map file doesn't exist) */
        if (!sprites) { SlgFreePlane(n); DebugTrace0("\203}\203b\203v\203t\203@\203C\203\213\202\252\221\266\215\335\202\265\202\334\202\271\202\361\n"); break; }
        g_slgPlanes[n]->banks[i].sprites = sprites;
        int sprite = GetSlgMapSprId(sprites, 0);
        GetSpriteSize(sprite, &w, &h);
        SlgPlane* p = g_slgPlanes[n];
        if (i == 0) {
            p->tileW = w;
            g_slgPlanes[n]->tileH = h;
            unsigned rows = (h + 0x7ff) / h;
            unsigned cols = (w + 0x7ff) / w;
            g_slgPlanes[n]->cols = cols;
            g_slgPlanes[n]->rows = rows;
        } else if ((unsigned)p->tileW != w || (unsigned)p->tileH != h) {
            /* "マップの同一プレーン内での分割状態が異なっています" (the banks of a plane are split differently) */
            DebugTrace0("\203}\203b\203v\202\314\223\257\210\352\203v\203\214\201[\203\223\223\340\202\305\202\314\225\252\212\204\217\363\221\324\202\252\210\331\202\310\202\301\202\304\202\242\202\334\202\267\n");
            break;
        }
        ((void (*)(int, int, unsigned, unsigned))SlgFillPlaneBank)(n, i, w, h);   /* (the game passes the size too) */
        ++i;
        g_slgPlanes[n]->numBanks = i;
    }
}

/* Fills a bank's tiles from its sprite file's placements. */
void SlgFillPlaneBank(unsigned plane, unsigned bank)
{
    unsigned x, y;
    SlgPlane* p = g_slgPlanes[plane];
    unsigned width = p->cols, total = p->rows * width, xsize = p->tileW, ysize = p->tileH;
    int** dest = &p->banks[bank].tiles;
    *dest = (int*)::operator new(total * 4);
    unsigned i;
    for (i = 0; i < total; ++i) (*dest)[i] = 0;
    bank = p->banks[bank].sprites;
    unsigned count = GetSlgMapDataCount(bank);
    for (i = 0; i < count; i++) {
        unsigned item = GetSlgMapData(bank, i);
        GetSlgMapDataPos(bank, i, &x, &y);
        unsigned value = GetSlgMapSprId(bank, item);
        (*dest)[(y / ysize) * width + x / xsize] = value;
    }
}

/* A plane's priority (g_slgPlanePriorities). */
int SlgPlanePriority(int plane)
{
    int i = 0;
    if (g_slgPlanePriorities[0][0] != -1) {
        int* p = &g_slgPlanePriorities[0][0];
        while (*p != -1) { if (*p == plane) break; p += 2; ++i; }
    }
    return g_slgPlanePriorities[i][1];
}

/* Frees plane n: its banks and itself. */
void SlgFreePlane(int n)
{
    SlgPlane* p = g_slgPlanes[n];
    if (p) {
        unsigned i;
        for (i = 0; i < (unsigned)p->numBanks; ++i) {
            ReleaseSlgMapSetVar(&p->banks[i].sprites);
            ::operator delete((void*)p->banks[i].tiles);
            p->banks[i].tiles = 0;
        }
        ::operator delete((void*)p);
        g_slgPlanes[n] = 0;
        return;
    }
    g_slgPlanes[n] = 0;
}

/* The AllMapImage: its picture loaded on surface 12 and made a sprite. */
void SlgLoadAllMapImage(const char* dir, const char* args)
{
    int LoadPicture(...);
    int GetLastPictureRect(...);
    int GetSurface(int);
    int NewSpriteFromSurface(...);
    int rect[4];
    char file[256], path[256];
    sscanf(args, " %s ", file);
    wsprintfA(path, "%s%s", dir, file);
    if (LoadPicture(path, 0, 0, 0, 12)) {
        GetLastPictureRect(rect);
        int w = rect[2] - rect[0];
        int h = rect[3] - rect[1];
        *(int*)&g_slgAllMapImage = NewSpriteFromSurface(0, 0, GetSurface(12), rect, 0);
        DebugTrace2("AllMap: %dx%d\n", w, h);
    }
}

/* "FrameInt:". */
void SlgMapFrameInt(const char* args, int plane)
{
    int frames;
    sscanf(args, " %d ", &frames);
    if (0 < frames) {
        g_slgPlanes[plane]->frameInt = frames;
        return;
    }
    DebugTrace1("Illegal Frame Int %d !\n", frames);
}

/* "Scroll: x y" (pixels a frame, the plane moving the other way). */
void SlgMapScroll(const char* args, int plane)
{
    float y;
    sscanf(args, " %f %f ", &args, &y);   /* (x read into the parameter's slot, as the game's code does) */
    g_slgPlanes[plane]->scrollX = (int)(*(float*)&args * -65536.0f);
    g_slgPlanes[plane]->scrollY = (int)(y * -65536.0f);
    DebugTrace3("SlgMap: plane%d scroll %d %d\n", plane, g_slgPlanes[plane]->scrollX, g_slgPlanes[plane]->scrollY);
}

/* "Raster:". */
void SlgMapRaster(const char* args, int plane)
{
    int w, h, time;
    sscanf(args, " Width:%d Height:%d TimeRad: %d LineRad: %d ", &w, &h, &time, &args);   /* (as SlgMapScroll) */
    g_slgPlanes[plane]->rasterW = w;
    g_slgPlanes[plane]->rasterH = h;
    g_slgPlanes[plane]->rasterTime = time;
    g_slgPlanes[plane]->rasterLine = (int)args;
    DebugTrace1("SlgMap: plane%d raster ", plane);
    DebugTrace4("%d %d %d %d\n", w, h, time, args);
}

/* "Alpha:". */
void SlgMapAlpha(const char* args, int plane)
{
    sscanf(args, " %d ", &args);   /* (as SlgMapScroll) */
    *(unsigned*)&g_slgPlanes[plane]->alpha &= 0xffff0000;
    *(unsigned*)&g_slgPlanes[plane]->alpha |= (unsigned)args;
    DebugTrace2("SlgMap: plane%d Alpha %d %d\n", plane, args);
}

/* "AlphaMode:". */
void SlgMapAlphaMode(const char* args, int plane)
{
    char buf[256];
    int mode;
    sscanf(args, " %s ", buf);
    mode = SlgFindName(g_slgAlphaModes, buf);
    if (mode < 0) {
        DebugTrace1("SlgMap: Illegal AlphaMode %s!\n", buf);
        return;
    }
    *(unsigned*)&g_slgPlanes[plane]->alpha &= 0xffff;
    *(unsigned*)&g_slgPlanes[plane]->alpha |= mode;
    DebugTrace2("SlgMap: plane%d AlphaMode %d %d\n", plane, mode);
}

/* "PrioFile:": the cells' heights (g_slgCellHeights). */
void SlgLoadPriorityFile(const char* dir, const char* args)
{
    int FileOpenReadEx(...);
    int FileRead(...);
    int FileClose(...);
    char path[256], file[256];
    int f;
    sscanf(args, " %s ", file);
    wsprintfA(path, "%s%s", dir, file);
    f = FileOpenReadEx(path, 1);
    if (f != -1) {
        FileRead(f, &g_slgCellHeights, 0x7390);
        FileClose(f);
        DebugTrace0("SlgMap: Map Priority Data Load.\n");
        return;
    }
    DebugTrace1("Can't open priority plane data (%s)!\n", path);
}

void SlgSetNightMode() { g_slgNightMode = 1; DebugTrace0("SlgMap: Set Night Mode\n"); }

void SlgSetNoZakoMode() { g_slgNoZako = 1; DebugTrace0("SlgMap: Set No Zako Mode\n"); }

/* Frees the planes and the AllMapImage. */
void SlgFreePlanes(void)
{
    int FreeSpriteVar(...);
    unsigned i = 0;
    do {
        SlgFreePlane(i);
        i = i + 1;
    } while (i < 5);
    FreeSpriteVar(&g_slgAllMapImage);
}

bool SlgIsNight(void) { return g_slgNightMode == 1; }

int SlgIsNoZako(void) { return g_slgNoZako; }

/* Draws the planes with the screen at (x, y) on the map: each plane's tiles of its bank of the frame, scrolled
   (wrapping at 2048), rastered, by priority (or by the cells' heights: SlgDrawPriorityTile). */
void SlgDrawPlanes(int x, int y)
{
    int SlgSin(...), SlgPutSprite(...), SetSprBufAlpha(...);
    unsigned frames, i;
    SlgPlane *p, **pp;
    if (!(g_slgFlags & 2)) return;
    frames = (GetGameTime() < g_slgPlaneClock ? GetGameTime() - g_slgPlaneClock : GetGameTime() - g_slgPlaneClock) * 60 / 1000;
    i = 0;
    pp = g_slgPlanes;
    do {
        p = *pp;
        if (p && p->shown) {
            int w = p->tileW, h = p->tileH, nx = p->cols, ny = p->rows;
            int priority = p->priority;
            int layer = !(i == 3);
            int alpha = p->alpha, nf = p->numBanks;
            int t;
            if (nf == 1) t = 0;
            else t = (frames / p->frameInt) % nf;
            int x0 = p->x + x;
            int y0 = p->y + y;
            if (p->scrollX) { int v = p->scrollX * frames + (x0 << 16); v >>= 16; x0 = (short)v; x0 = (x0 % 0x800 + 0x800) % 0x800; }
            if (p->scrollY) { int v = p->scrollY * frames + (y0 << 16); v >>= 16; y0 = (short)v; y0 = (y0 % 0x800 + 0x800) % 0x800; }
            int r0 = p->rasterW, r1 = p->rasterH, r2 = p->rasterTime, r3 = p->rasterLine;
            unsigned tx0 = x0 / w, tx1 = (x0 + 0x27f) / w;
            unsigned ty0 = y0 / h, ty1 = (y0 + 0x1df) / h;
            unsigned tx, ty;
            int px, py;
            for (ty = ty0; ty <= ty1; ++ty) {
                py = ty * h;
                for (tx = tx0; tx <= tx1; ++tx) {
                    px = tx * w;
                    int tile = p->banks[t].tiles[(ty % ny) * nx + tx % nx];
                    if (tile) {
                        if (priority != 0xffff) {
                            int dx = px - x0, dy = py - y0;
                            if (r0 || r1) {
                                int a = (r2 * frames + dy * r3) & 0x1ff;
                                dx += (SlgSin(a) * r0) >> 14;
                                dy += (SlgSin(a) * r1) >> 14;
                            }
                            int obj = SlgPutSprite(0, tile, dx, dy, 4, layer, priority, 0);
                            SetSprBufAlpha(obj, alpha);
                        } else SlgDrawPriorityTile(tile, tx, ty, w, h, x0, y0, layer, alpha);
                    }
                }
            }
        }
        ++i;
        ++pp;
    } while ((int)pp < (int)&D_00AEAF50);   /* (a signed comparison of the addresses, as the game's) */
}

int SetFixTasksAlpha(...);
SlgTask* SlgStartDataTask(SlgTaskProc proc, int size, const char* name);
void SlgEndDataTask(SlgTask* task);
void SlgToneChangeTask(SlgTask* task);
void SlgSetPlaneAlpha(int, int);

/* A tile of the priority plane, drawn at the priority of the cell under it (its height). */
void SlgDrawPriorityTile(int sprite, int tx, int ty, int tileW, int tileH, int x0, int y0, int layer, int alpha)
{
    int SlgDepthOfY(...);
    int SlgPutSprite(...);
    int SetSprBufAlpha(...);
    tx *= tileW;
    ty *= tileH;
    int h = g_slgCellHeights[ty / 24][tx / 24] * 24;
    h -= tileH / 2;
    h += ty;
    h -= 24;
    int priority = SlgDepthOfY(tx, h);
    priority = SlgPutSprite(0, sprite, tx - x0, ty - y0, 4, layer, priority, 0);
    SetSprBufAlpha(priority, alpha);
}

/* Draws the AllMapImage at (x, y). */
void SlgDrawAllMapImage(int x, int y)
{
    int SlgPutSprite(...);
    SlgPutSprite(0, g_slgAllMapImage, x, y, 4, 1, -1100, 0);
}

/* A plane's position: set, get. */
void SlgSetPlanePos(int plane, int x, int y)
{
    SlgPlane* p = g_slgPlanes[plane];
    if (p != 0) { p->x = x; p->y = y; }
}

void SlgGetPlanePos(int plane, int* x, int* y)
{
    SlgPlane* p = g_slgPlanes[plane];
    if (p) { *x = p->x; *y = p->y; }
}

/* A plane's alpha: set, get (0x100 without a plane). */
void SlgSetPlaneAlpha(int plane, int alpha)
{
    if (g_slgPlanes[plane] != 0) g_slgPlanes[plane]->alpha = alpha;
}

int SlgGetPlaneAlpha(int plane)
{
    int r = 0x100;
    SlgPlane* p = g_slgPlanes[plane];
    if (p) r = p->alpha;
    return r;
}

/* Shows or hides a plane (the debug menu's). */
void SlgShowPlane(int plane, int shown)
{
    if (g_slgPlanes[plane] != 0) g_slgPlanes[plane]->shown = shown;
}

/* A plane's priority (0 without one). */
int SlgGetPlanePriority(int plane)
{
    int r = 0;
    if (g_slgPlanes[plane] != 0) r = g_slgPlanes[plane]->priority;
    return r;
}

/* The tone change task's data: the planes' alpha from start to end over frames, plus offset; the task's arg 1: back
   to 0x100 at the end. */
struct SlgToneChange { int start, end, offset, frames; };

/* Tones the map down (the planes' alpha from 0x100 to 0x80) over n frames. */
void SlgToneDown(int n)
{
    if (n <= 0) n = 1;
    SlgTask* task = SlgStartDataTask(SlgToneChangeTask, 0x10, "SlgMap::ToneChangeTask");
    ((SlgToneChange*)task->data[0])->start = 0x100;
    ((SlgToneChange*)task->data[0])->end = 0x80;
    ((SlgToneChange*)task->data[0])->offset = 0x20000;
    ((SlgToneChange*)task->data[0])->frames = n;
    task->arg = 0;
}

/* The tone change task: the alpha of planes 2, 0 and 3 (and SetFixTasksAlpha's) on its way; then it ends. */
void SlgToneChangeTask(SlgTask* task)
{
    SlgToneChange* tone = (SlgToneChange*)task->data[0];
    char state = task->state;
    switch (state) {
    case 0: {
        int end = tone->end;
        int start = tone->start;
        int t = task->frames;
        int alpha = ((end - start) * t) / tone->frames + tone->offset + start;
        if (t >= tone->frames) {
            alpha = tone->offset + end;
            if (task->arg == 1) alpha = 256;
            task->state = state + 1;
        }
        SlgSetPlaneAlpha(2, alpha);
        SlgSetPlaneAlpha(0, alpha);
        SlgSetPlaneAlpha(3, alpha);
        SetFixTasksAlpha(alpha);
        break;
    }
    case 1: SlgEndDataTask(task); break;
    }
}

/* Tones the map back up (0x80 to 0x100) over n frames. */
void SlgToneUp(int n)
{
    if (n <= 0) n = 1;
    SlgTask* task = SlgStartDataTask(SlgToneChangeTask, 0x10, "SlgMap::ToneChangeTask");
    ((SlgToneChange*)task->data[0])->start = 0x80;
    ((SlgToneChange*)task->data[0])->end = 0x100;
    ((SlgToneChange*)task->data[0])->offset = 0x20000;
    ((SlgToneChange*)task->data[0])->frames = n;
    task->arg = 1;
}
