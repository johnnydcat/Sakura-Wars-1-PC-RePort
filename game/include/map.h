/* The map (src/auto/text_0042D8C0.cpp; the game's CSakuraMap, as its tasks' names say: "CSakuraMap::MapSeq"): the
 * screen where Ogami walks from place to place, in the theatre (TMAP, three floors) or in Fukagawa (FUKA, two).
 * The macro interpreter opens it (MapOpen), waits for the player's choice (MapGetSeqState) or sends Ogami to a place
 * (MapGetSeqData()->destPlace, then MapSetSeqState(16)). */
#ifndef MAP_H
#define MAP_H
#include "layout.h"

struct CGameTask;   /* (task.h: a file that includes this one needn't take task.h's declarations too) */

/* A place on a map: its number (the hundreds its floor) and where it is, in 2-pixel units. */
struct MapPlace { unsigned short id, x, y; };

/* A hit area of the theatre map: the unit drawn to highlight it and the place it leads to. */
struct MapSpot { unsigned char unit, place; };

/* Fukagawa's: also the fukaLevel from which it's open. */
struct MapFukaSpot { unsigned char unit, place, level; };

/* The hit areas of a floor (LoadHitAreas: chunk 12 of its .spr): big-endian corners, in 2-pixel units. */
#pragma pack(push, 1)
struct MapArea { unsigned char spot; short x1, y1, x2, y2; };
struct MapAreas { unsigned char count; MapArea area[1]; };
#pragma pack(pop)

/* One floor change on the way to a place on another floor (the stairs: from a floor's spot to another's). */
enum { STAIRS_FLOOR, STAIRS_SPOT, STAIRS_TO_FLOOR, STAIRS_TO_SPOT };

/* The map's global object (g_map, 0x609A88; its constructor and destructor are the compiler's $E functions at
 * 0x42D8D0, 0x42D970). One object, not separate globals: the game's code re-reads stairsCount after every store to
 * stairs[] (they may alias: one object), and the object is 8-aligned where the fields aren't. */
struct CSakuraMap {
    MapAreas* areas[3];             /* +0x00 each floor's hit areas */
    int surface;                    /* +0x0C the pool surface the floors are drawn on (640x1440, one above the other) */
    unsigned short place;           /* +0x10 where Ogami is */
    unsigned short floor;           /* +0x12 */
    unsigned short destPlace;       /* +0x14 where he's going */
    unsigned short destMode;        /* +0x16 */
    unsigned short placeX;          /* +0x18 MapLocatePlace's answer, in pixels */
    unsigned short placeY;          /* +0x1A */
    int loaded;                     /* +0x1C the map whose floors are loaded: 1 the theatre, 2 Fukagawa */
    unsigned char drawnLevel;       /* +0x20 the GameState the surface was drawn for */
    unsigned char drawnNight;       /* +0x21 */
    unsigned char drawnFukagawa;    /* +0x22 */
    unsigned char drawnFukaLevel;   /* +0x23 */
    unsigned short stairs[3][4];    /* +0x24 the floor changes on the way (STAIRS_FLOOR ...), the next first */
    unsigned short stairsCount;     /* +0x3C ("MapStackPointer") */
    unsigned short pad_3E;
    char* papetName;                /* +0x40 the walking Ogami's sprite ("OogamiPapet") */
    unsigned short cursorX;         /* +0x44 */
    unsigned short cursorY;         /* +0x46 */
    unsigned papetTimer;            /* +0x48 */
    int scroll;                     /* +0x4C the plane scroll of a floor change (0 when it's over) */
    int sprites;                    /* +0x50 tmap2.spr / fukagawa.spr */
    int papetAnime;                 /* +0x54 Ogami */
    int floorAnime;                 /* +0x58 the theatre's second floor's */
    int pad_5C[5];
};
LAYOUT_CHECK(CSakuraMap, sizeof(CSakuraMap) == 0x70 && OFFSET_IS(CSakuraMap, loaded, 0x1C) &&
             OFFSET_IS(CSakuraMap, stairsCount, 0x3C) && OFFSET_IS(CSakuraMap, floorAnime, 0x58));

/* MapSeq's task data. */
struct MapSeqState {
    unsigned char state;        /* +0x00 the step: 4 waiting for a choice, 9 chosen, 21 over ... */
    unsigned char night;        /* +0x01 GameState's, when opened */
    unsigned char level;        /* +0x02 GameState's mapLevel, when opened */
    unsigned char pad_03;
    unsigned short floor;       /* +0x04 the floor shown */
    unsigned short place;       /* +0x06 where Ogami is */
    unsigned short spot;        /* +0x08 the hit area under the cursor (0: none); once chosen, the place */
    unsigned short lastSpot;    /* +0x0A */
    unsigned short spotX;       /* +0x0C the cursor when the spot changed */
    unsigned short spotY;       /* +0x0E */
    unsigned char pad_10[4];
    unsigned short destPlace;   /* +0x14 where the script sends Ogami ("DecodeGo MapTargetNo") */
    unsigned short destMode;    /* +0x16 ("MapFlag"): 0 walk there and stop */
    unsigned char ticks;        /* +0x18 frames on the choice */
    unsigned char pad_19[3];
};
LAYOUT_CHECK(MapSeqState, sizeof(MapSeqState) == 0x1C && OFFSET_IS(MapSeqState, destPlace, 0x14));

int MapOpen(CGameTask* owner, short place, short floor);
void MapClose(void);
unsigned int MapGetSeqState();
void MapSetSeqState(unsigned char state);
MapSeqState* MapGetSeqData(void);
unsigned int MapLoadSprites();
void MapFreeSprites(void);
void MapEndPapet();
unsigned short MapFindPathTeito(unsigned short from, unsigned short to);

#endif
