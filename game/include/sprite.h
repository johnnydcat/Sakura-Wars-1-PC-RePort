/* The sprites (src/auto/text_0043BA10.cpp; the game's CSakuraSpr, as its debug output says: "CsakuraSpr::Enum Unit
 * List", "CSakuraSpr::GetUnitSprID"): the sets loaded from .spr files, by name (upper case), counted references.
 *
 *  - unit sets (SprUnitSet): a unit is a picture made of parts, each part one of the set's sprites (textures,
 *    GetTexture) at an offset; DrawUnit draws one into a UnitBuffer of the sprites it put on a plane.
 *  - animation sets (SprAnimeSet): each animation a list of frames (unit, duration) over a unit set; PlayAnime
 *    starts one as a HANDLE_ANIME task (anime.h).
 *  - SLG map sets (SlgMapSet): the strategy battles' map sprites and their data.
 *
 * The .spr data is big-endian (ByteSwap16); the Add functions swap it in place once. Region A (the engine) owns
 * the sprites' and the sprite buffers' part (DdrawSprite ... CDdrawSpr, text_0040A5C0), region B the sets' (CSakuraSpr,
 * text_0043BA10); the units' and animations' drawing (PutUnit ...) is still to be typed. */
#ifndef SPRITE_H
#define SPRITE_H
#include <windows.h>
#include "layout.h"

struct IDirectDrawSurface;

/* A sprite (src/auto/text_0040A5C0.cpp; the game's CDdrawSpr keeps them: "CDdrawSpr::Enum Sprite List"): a picture
 * on a surface of its own, by its id (GetTexture). A unit set's sprites are these ids. */
struct DdrawSprite {
    int x;                      /* +0x00 ("X:%03d Y:%03d W:%4d H:%4d A:%3d") */
    int y;                      /* +0x04 */
    int width;                  /* +0x08 its surface's size */
    int height;                 /* +0x0C */
    int alpha;                  /* +0x10 0..256 */
    RECT bounds;                /* +0x14 */
    IDirectDrawSurface* surface;    /* +0x24 */
    DdrawSprite* next;          /* +0x28 the list of sprites in use (LinkSprite) */
    int uses;                   /* +0x2C */
    DdrawSprite(int x, int y, int width, int height, int alpha, RECT* bounds, int video);
    ~DdrawSprite();
};
LAYOUT_CHECK(DdrawSprite, sizeof(DdrawSprite) == 0x30 && OFFSET_IS(DdrawSprite, surface, 0x24));

DdrawSprite* GetTexture(unsigned id);

/* A unit's part (0x28 bytes, big-endian in the file: SwapUnitParts swaps them): one sprite of the set, placed
 * relative to the unit's origin, in the file's pixels (times scale). */
struct SprUnitPart {
    unsigned short flags;       /* +0x00 the draw entry's mode (the unit's own flags are xor'ed in) */
    unsigned short pad_02;      /* +0x02 (not swapped: nothing reads it) */
    unsigned short field_04[4]; /* +0x04 (swapped, not read) */
    short left;                 /* +0x0C the sprite's box around its own origin */
    short top;                  /* +0x0E */
    short mirrorX;              /* +0x10 the origin when mirrored left to right (flags 0x10) */
    short field_12;             /* +0x12 (swapped, not read) */
    short right;                /* +0x14 the bounds' (GetUnitBounds) */
    short bottom;               /* +0x16 and the origin when mirrored top to bottom (flags 0x20) */
    unsigned short field_18[2]; /* +0x18 (swapped, not read) */
    unsigned short scale;       /* +0x1C 1, or 2 for a set of half-size pictures (AddUnitSet's mode) */
    unsigned short sprite;      /* +0x1E its sprite: an index into the set's sprIds */
    short x;                    /* +0x20 where it goes */
    short y;                    /* +0x22 */
    unsigned short angle;       /* +0x24 its rotation, 0x8000 a half turn */
    unsigned short field_26;    /* +0x26 (swapped, not read) */
};
LAYOUT_CHECK(SprUnitPart, sizeof(SprUnitPart) == 0x28 && OFFSET_IS(SprUnitPart, scale, 0x1C) &&
             OFFSET_IS(SprUnitPart, x, 0x20));

/* A unit: its parts' count, then the parts. */
struct SprUnit {
    unsigned short count;
    SprUnitPart parts[1];       /* +0x02 */
};

/* An animation's frame: the unit it shows and for how long. */
struct SprAnimeFrame { unsigned short unit, duration; };

/* An animation: its frames' count, then the frames. */
struct SprAnime {
    unsigned short count;
    SprAnimeFrame frames[1];    /* +0x02 */
};

/* A .spr picture's record (16 bytes after the file's 16-byte header; big-endian: GetSprPicture swaps it). */
struct SprPicture {
    unsigned short width;       /* +0x00 */
    unsigned short height;      /* +0x02 */
    unsigned short format;      /* +0x04 low 4 bits the pixels' depth (0, 1: 4 bits, 2..4: 8, 5: 16, 6: 24);
                                   bits 4..7 1: packed */
    unsigned short palette;     /* +0x06 its first colour in the palette */
    int offset;                 /* +0x08 its pixels, from the end of the records */
    int packedSize;             /* +0x0C */
};
LAYOUT_CHECK(SprPicture, sizeof(SprPicture) == 0x10 && OFFSET_IS(SprPicture, offset, 8));

/* The sprite buffers (src/auto/text_0040A5C0.cpp; "CDdrawSpr::Enum Sprite Buffer"): what is drawn on a plane (or on
 * a surface) each time it is composed. Each entry (SprBuf, by its id: PutSprite, PutPoly) shows a sprite, or draws
 * a polygon, at a priority: DrawSprBuffer draws the highest first, so priority 0 is on top. An entry with a name
 * stays until it is removed (RemoveSprBufVar); one without is drawn once and freed. */
struct _DDBLTFX;

/* A node of a sprite buffer's lists: each priority has two sentinels, the entries' ids between them. */
struct SprBufNode {
    SprBufNode* next;
    SprBufNode* prev;
    int id;
    SprBufNode() { prev=0; next=0; id=0; }
};

/* The entries drawn on one plane (or surface). Its vtable (0x51B438) has one entry, its deleting destructor
 * (func_0040A960), which FreeSprBuffers calls. */
struct SprBuffer {
    SprBuffer* next;            /* +0x04 g_ddrawSpr.buffers' list */
    int plane;                  /* +0x08 the surface's number (GetSurface), or 0: */
    IDirectDrawSurface* surface;    /* +0x0C the surface (a sprite's: DrawSpriteSprBuffer) */
    int count;                  /* +0x10 its entries */
    SprBufNode* ends[4096];     /* +0x14 per priority, its list's sentinels: ends[i] before the first,
                                   ends[2048 + i] after the last */
    SprBuffer(int plane, IDirectDrawSurface* surface);
    virtual ~SprBuffer();
    void AddEntry(int id, int priority);
    int RemoveEntry(int id);
    void FreeEntries();
};

/* A sprite entry's own part (type 0): DrawSpriteEx's parameters. */
struct SprBufSprite {
    int sprite;                 /* +0x14 its id (GetTexture) */
    int colorKey;               /* +0x18 1: blitted with the colour key */
    int x;                      /* +0x1C (SetSprBufPos) */
    int y;                      /* +0x20 */
    int rotation;               /* +0x24 256 a radian (SetSprBufRotation; "RotZ") */
    int scaleX;                 /* +0x28 16.16 (SetSprBufScale; "Zoom") */
    int scaleY;                 /* +0x2C */
    int originX;                /* +0x30 the point it is scaled and turned about (SetSprBufOrigin) */
    int originY;                /* +0x34 */
    int* zoom4;                 /* +0x38 4 16.16 scales, the top, right, bottom and left edges' (SetSprBufZoom4;
                                   "Now Zoom4"), or 0 */
    int alpha;                  /* +0x3C 256: opaque (SetSprBufAlpha) */
    int bltFlags;               /* +0x40 DDBLT_DDFX when it is mirrored ("Rev") */
    _DDBLTFX* bltFx;            /* +0x44 its mirroring, from g_ddrawSpr's pool */
};

/* A polygon entry's own part (type 1): DrawPoly's description. */
struct SprBufPoly {
    int x;                      /* +0x14 ("XY") */
    int y;                      /* +0x18 */
    POINT points[4];            /* +0x1C A, B, C, D (SetPolyPoint) */
    int angles[3];              /* +0x3C turned about x, y and z, 256 a radian (SetPolyAngle) */
    int scaleX;                 /* +0x48 16.16 (SetSprBufScale) */
    int scaleY;                 /* +0x4C */
    int color;                  /* +0x50 a pixel (SetPolyColor) */
    int depth;                  /* +0x54 the perspective's distance (SetPolyDepth) */
};

/* A sprite buffer's entry (g_sprBufSlots, 0x5AEB80: after its in-use word, 92 bytes each). */
struct SprBuf {
    const char* name;           /* +0x00 who put it ("SetBustup"); 0: drawn once, then freed */
    int plane;                  /* +0x04 the buffer it is in: a plane, */
    IDirectDrawSurface* surface;    /* +0x08 or a surface */
    int priority;               /* +0x0C 0..2047 */
    int type;                   /* +0x10 0: a sprite, 1: a polygon */
    union {
        SprBufSprite spr;       /* +0x14 */
        SprBufPoly poly;
    };
};
LAYOUT_CHECK(SprBuf, sizeof(SprBuf) == 0x58 && OFFSET_IS(SprBuf, spr.bltFx, 0x44) &&
             OFFSET_IS(SprBuf, poly.color, 0x50));

/* The sprites' global object (g_ddrawSpr, 0x573B70; its constructor is the compiler's $E function at 0x40A5D0). */
struct CDdrawSpr {
    DdrawSprite* sprites;       /* +0x00 the sprites in use (LinkSprite), the last linked first */
    SprBuffer* buffers;         /* +0x04 the sprite buffers, the last made first */
    char bltFx[1024][100];      /* +0x08 a pool of DDBLTFX (100 bytes each) for the entries' mirroring */
    void* freeBltFx[1024];      /* +0x19008 a stack of the free ones */
    void** freeBltFxTop;        /* +0x1A008 its top (freeBltFx + 1024: all free) */
};
LAYOUT_CHECK(CDdrawSpr, sizeof(CDdrawSpr) == 0x1A00C && OFFSET_IS(CDdrawSpr, freeBltFxTop, 0x1A008));

SprBuf* GetSprBuf(unsigned id);
int NewSprite(int x, int y, int width, int height, int alpha, RECT* bounds, int video);
int LinkSprite(DdrawSprite* sprite);
int FreeSprite(DdrawSprite* sprite);
void DrawSprite(int id, int x, int y, IDirectDrawSurface* dst, int colorKey);
void DrawSpriteScaled(int id, int x, int y, IDirectDrawSurface* dst, int colorKey, int scaleX, int scaleY);
int DrawSpriteEx(int id, int x, int y, IDirectDrawSurface* dst, int colorKey, int bltFlags, _DDBLTFX* bltFx,
                 int scaleX, int scaleY, int rotation, int* zoom4, int originX, int originY, int alpha);
void DrawSprBuffer(SprBuffer* buffer, int x, int y, IDirectDrawSurface* dst);
int DrawPlaneSprites(int plane, IDirectDrawSurface* dst);
int RemoveFromSprBuffer(int id);
int RemoveSprBufVar(int* id);
int RemoveSprBufVarChecked(int* id);
int RaiseSprBuf(int id);
int PutSprite(const char* name, int sprite, int x, int y, int plane, int colorKey, int priority, int flags);
int PutSpriteEx(const char* name, int sprite, int x, int y, int plane, IDirectDrawSurface* surface, int colorKey,
                int priority, int flags);

struct SprUnitSet {
    char* name;                 /* +0x00 */
    int refs;                   /* +0x04 FindUnitSet adds one, ReleaseUnitSet takes one (0: freed) */
    SprUnitSet* next;           /* +0x08 */
    unsigned sprCount;          /* +0x0C */
    int* sprIds;                /* +0x10 its sprites' textures */
    unsigned unitCount;         /* +0x14 */
    SprUnit** units;            /* +0x18 */
    RECT* rects;                /* +0x1C each unit's bounds */
};
LAYOUT_CHECK(SprUnitSet, sizeof(SprUnitSet) == 0x20 && OFFSET_IS(SprUnitSet, units, 0x18));

struct SprAnimeSet {
    char* name;                 /* +0x00 */
    int refs;                   /* +0x04 */
    SprAnimeSet* next;          /* +0x08 */
    unsigned count;             /* +0x0C */
    SprAnime** animes;          /* +0x10 */
    SprUnitSet* unitSet;        /* +0x14 the units its frames show */
};
LAYOUT_CHECK(SprAnimeSet, sizeof(SprAnimeSet) == 0x18 && OFFSET_IS(SprAnimeSet, unitSet, 0x14));

/* An SLG map set's record (big-endian in the file: SwapSlgMapData). */
struct SlgMapRecord {
    unsigned short sprite;      /* +0x00 an index into the set's sprIds */
    unsigned short pad_02;
    unsigned short x;           /* +0x04 a position (times the set's scale) */
    unsigned short y;           /* +0x06 */
    unsigned short pad_08[4];   /* +0x08 (nothing reads them) */
};
LAYOUT_CHECK(SlgMapRecord, sizeof(SlgMapRecord) == 0x10 && OFFSET_IS(SlgMapRecord, x, 4));

struct SlgMapSet {
    char* name;                 /* +0x00 */
    int refs;                   /* +0x04 */
    SlgMapSet* next;            /* +0x08 */
    unsigned sprCount;          /* +0x0C */
    int* sprIds;                /* +0x10 */
    unsigned dataCount;         /* +0x14 */
    SlgMapRecord* data;         /* +0x18 dataCount records */
};
LAYOUT_CHECK(SlgMapSet, sizeof(SlgMapSet) == 0x1C && OFFSET_IS(SlgMapSet, data, 0x18));

/* The sprites a drawn unit put on a plane ("Unit Buffer is too small!", "Unit Spr Num is too small!(300)"). */
struct UnitBuffer {
    unsigned count;
    unsigned spr[300];
};
LAYOUT_CHECK(UnitBuffer, sizeof(UnitBuffer) == 0x4B4);

/* The sprites' global object (g_sakuraSpr, 0x60A200; its constructor and destructor are the compiler's $E functions
 * at 0x43BA20 and 0x43BA70). */
struct CSakuraSpr {
    SprUnitSet* units;          /* +0x00 the lists, the last added first */
    SprAnimeSet* animes;        /* +0x04 */
    SlgMapSet* slgMaps;         /* +0x08 */
    UnitBuffer buffers[256];    /* +0x0C */
    UnitBuffer* freeBuffers[256];   /* +0x4B40C a stack of the free ones */
    UnitBuffer** freeTop;       /* +0x4B80C its top (freeBuffers + 256: all free) */
    RECT lastRect;              /* +0x4B810 the last sprite decoded (GetLastSpriteRect) */
};
LAYOUT_CHECK(CSakuraSpr, sizeof(CSakuraSpr) == 0x4B820 && OFFSET_IS(CSakuraSpr, freeBuffers, 0x4B40C));

struct AnimeDesc;

/* .spr pictures */
int GetSprPicture(unsigned short* spr, unsigned index, SprPicture* pic, unsigned short* count,
                  unsigned short* sizeMode, unsigned short* kind);
void DrawSprPictureOn(unsigned char* palette, unsigned short* spr, unsigned index, int transparent, int surfaceId);
void DrawSprPictureOnAt(unsigned char* palette, unsigned short* spr, unsigned index, int x, int y, int transparent,
                        int surfaceId);
void DrawSprPictureTo(unsigned char* palette, unsigned short* spr, unsigned index, int transparent, int surface);
int DrawSprPictureAt(unsigned char* palette, unsigned short* spr, unsigned index, int x, int y, unsigned bright,
                     int transparent, int surface);
int DrawSprPictureData(unsigned char* palette, unsigned char* pixels, SprPicture* pic, int sizeMode, int kind, int x,
                       int y, unsigned bright, int transparent, int surface);
void GetLastSpriteRect(RECT* r);

/* units */
SprUnitSet* AddUnitSet(char* name, int sprCount, int* sprIds, unsigned int count, int mode, int* units);
RECT GetUnitRect(SprUnitSet* set, int i, short x, short y);
void SetUnitAlpha(SprUnitSet* set, int i, int alpha);
UnitBuffer* PutUnit(SprUnitSet* set, int unitIndex, AnimeDesc* desc, const char* name);
void RemoveUnit(UnitBuffer* buffer);
void DrawUnit(SprUnitSet* set, int unit, int x, int y, int surface, int field_10);
void DrawUnitFlags(SprUnitSet* set, int unit, int x, int y, int surface, int field_10, int flags);
void DrawUnitPriority(SprUnitSet* set, int unit, int x, int y, int surface, int field_10, int flags, int priority);
void DrawUnitScaled(SprUnitSet* set, int unit, int x, int y, int surface, int field_10, int flags, int priority,
                    int scaleX, int scaleY);
UnitBuffer* AddUnit(SprUnitSet* set, int unit, int x, int y, int surface, int field_10);
UnitBuffer* AddUnitDesc(SprUnitSet* set, int unit, AnimeDesc* desc);
void RemoveUnitVar(UnitBuffer** var);
void MoveUnit(UnitBuffer* buffer, int dx, int dy);
void SetUnitPriority(UnitBuffer* buffer, int priority);

/* animations */
SprAnimeSet* AddAnimeSet(const char* name, SprUnitSet* unitSet, unsigned int n, SprAnime** animes);
int GetAnimeCount(SprAnimeSet* set);
SprAnimeFrame* GetAnimeFrame(SprAnimeSet* set, int anime, unsigned frame);
unsigned int GetAnimeFrameCount(SprAnimeSet* set, int anime);
unsigned int GetAnimeFrameDuration(SprAnimeSet* set, int anime, unsigned frame);
unsigned int GetAnimeFrameUnit(SprAnimeSet* set, int anime, unsigned frame);
int GetUnitSprId(SprAnimeSet* set, unsigned int i);
unsigned int GetAnimeFrameSprites(SprAnimeSet* set, int anime, unsigned frame, int** out);
int PlayAnime(SprAnimeSet* set, unsigned anime, int x, int y, int loop, int surface, int field_10);   /* its handle */
int PlayAnimeFlags(SprAnimeSet* set, unsigned anime, int x, int y, int loop, int surface, int field_10, int flags);
int PlayAnimeEx(SprAnimeSet* set, unsigned int anime, int x, int y, int priority, int loop, int surface, int field_10,
                int flags);
int StopAnime(int* handle);
void StopSetAnimes(SprAnimeSet* set);
UnitBuffer* AddAnimeFrameUnit(AnimeDesc* desc);
int GetAnimeHandleFrame(int handle);
void SetAnimeAlpha(SprAnimeSet* set, int anime, int alpha);
void BakeAnimeAlpha(SprAnimeSet* set, int anime, int alpha);

/* SLG map sets */
SlgMapSet* AddSlgMapSet(char* name, int sprCount, int* sprIds, int dataCount, int mode, void* data);
unsigned GetSlgMapDataCount(SlgMapSet* set);
unsigned int GetSlgMapData(SlgMapSet* set, unsigned int i);
void GetSlgMapDataPos(SlgMapSet* set, unsigned i, unsigned* x, unsigned* y);

SprUnitSet* FindUnitSet(const char* name);
int ReleaseUnitSet(SprUnitSet* set);
int GetUnitSetSprId(SprUnitSet* set, unsigned int i);
SprAnimeSet* FindAnimeSet(const char* name);
int ReleaseAnimeSet(SprAnimeSet* set);
SprUnitSet* GetAnimeUnitSet(SprAnimeSet* set);
SlgMapSet* FindSlgMapSet(const char* name);
int ReleaseSlgMapSet(SlgMapSet* set);
int GetSlgMapSprId(SlgMapSet* set, unsigned int i);

#endif
