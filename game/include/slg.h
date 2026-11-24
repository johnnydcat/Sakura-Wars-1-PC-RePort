/* The strategy battles (SLG) (src/auto/text_0046D500.cpp, the game's "Slg" object: its tasks are "Slg::SlgMainTask",
 * "Slg::SlgInitTask", "Slg::_exchangeStage" ...; its .data from 0x543930, its .bss from 0xAE3400): the unit types'
 * starting values, the actors (g_slgState.actors: the units on the battle map, the Flower Division's Koubu, the enemies and
 * the map's objects) and the state the other SLG files use. Region E (the SLG core, 0x459600-0x4862C0) owns this
 * header; the other regions ask region E for changes.
 *
 * What a battle is made of:
 * - the map's data (g_slgState.mapData: SlgMapData, sakura2\Map\MapNN\MapNN.DAT): its size, where the screen starts,
 *   the units it places and their types;
 * - its cells (g_slgState.mapCells: 22 to a row; a cell's low 5 bits are its height, 0x30 pixels a step);
 * - up to 64 actors (g_slgState.actorCount of them in use); g_slgActorIndex is the one acting.
 * - the actors' and the effects' animations (SlgAnime), the SLG's tasks (SlgTask), and for the attacks (region F's
 *   files, whose own types are in slgact.h) the facings, the attacks' kinds, SlgPoint and SlgAttackAnime.
 *
 * Adopting the header in a file: delete the file's own declarations of these names (`extern char g_slgActors;`,
 * `extern int g_slgActorIndex;` ... in the old drafts; the actors, the map and the scroll are g_slgState's members now)
 * and spell its uses through the types: `g_slgState.actors[i].x` for `*(int*)(&D_00AE527C+i*212)`,
 * `&g_slgState.actors[i]` for `&g_slgActors+i*212`. Where the old declaration's type read
 * a global with another width (`extern int g_slgActorIndex` read as 32 bits, then `(short)`), the game's code did
 * the same: keep the read with a cast at the use (`*(int*)&g_slgActorIndex`, SLG_ACTOR_COUNT32), so the code stays
 * the same. An actor's fields that other files name by address (D_00AE5269 is g_slgState.actors[0].field_01,
 * D_00AE5294 ... .flags) become `g_slgState.actors[i].member`. */
#ifndef SLG_H
#define SLG_H
#include "layout.h"

/* The SLG's tasks (SlgStartTask(owner, proc, name) starts one: a CGameTask of task.h whose data is this object, run
 * by SlgRunTask, which updates the times and calls proc with the object; SlgEndTask ends it and frees what
 * data[] points to). Its procs switch on state. */
struct SlgTask;
struct SlgAnime;
typedef void (*SlgTaskProc)(SlgTask* task);
struct SlgTask {
    SlgTaskProc proc;               /* +0x00 */
    SlgTask* owner;                 /* +0x04 the CGameTask (or the function, &GeneralManeger) it was started under; an
                                     * attack's effects are started under the SLG task that starts them */
    SlgTask* child;                 /* +0x08 the task's own: a task it started (the pair attacks') */
    char* name;                     /* +0x0C its own copy (FindTask finds it by this name) */
    union {                         /* +0x10 the task's own, as each kind of task uses it: */
        int field_10;               /*       (KoumaF's hits: the waves started) */
        struct {
            short field_10s;
            short children;         /* +0x12 the tasks it started still running (Gmaria's) */
        };
        struct {
            short number;           /* +0x10 its number among those its starter started (Iris's) */
            short param;            /* +0x12 a value its starter gave it */
        };
        struct {
            short nextFrame;        /* +0x10 when the next change is due (Kohran's pair: its pictures' blinks) */
            short changes;          /* +0x12 the changes so far */
        };
        struct {
            short variant;          /* +0x10 which of two animations (Gkanna's plates and balls) */
            short field_12;
        };
    };
    char state;                     /* +0x14 the proc's step; some tasks end when another sets it to 100 */
    char arg;                       /* +0x15 a parameter (SlgStartTasks's tasks: their number) */
    char pad_16[2];
    int startTime;                  /* +0x18 when it started (GetGameTime's clock, ms; procs may reset it) */
    int now;                        /* +0x1C the time of this frame */
    int frames;                     /* +0x20 the frames (1/60 s) since startTime */
    union {
        void* data[64];             /* +0x24 what the proc allocates (freed with the task) */
        struct {
            void* pad_24;
            SlgAnime* sprite;       /* +0x28 data[1] as the attacks' effects keep it: their animation */
        };
    };
};
LAYOUT_CHECK(SlgTask, sizeof(SlgTask) == 292 && OFFSET_IS(SlgTask, state, 0x14) && OFFSET_IS(SlgTask, data, 0x24) &&
             OFFSET_IS(SlgTask, sprite, 0x28));

/* The battle's main task's state ("Slg::SlgMainTask"'s data, text_0046D500's g_slgMainState): the mode it runs
 * (SlgSetMode sets it); the modes' functions and the AI's steps take it. */
struct SlgMainState {
    char field_00;
    unsigned char mode;         /* +0x01 */
};
LAYOUT_CHECK(SlgMainState, OFFSET_IS(SlgMainState, mode, 1));

/* The SLG's task functions (text_0046A58C). owner is the CGameTask (or the function, GeneralManeger) the task is
 * started under, passed as the game passes it: a 32-bit value. */
SlgTask* SlgStartTask(int owner, SlgTaskProc proc, const char* name);
int SlgStartTasks(int owner, SlgTaskProc proc, int n, const char* name);  /* n tasks name0, name1 ...: how many started */
int SlgIsTaskAlive(SlgTask* task);
void SlgEndTask(SlgTask* task);

/* A unit type's starting values (g_slgUnitTypes[52]), copied into an actor's unit when the map places it
 * (SlgNewActor). Its hp and kiai are what the life and kiai gauges ("LifeGauge:", "KiaiGauge:") and the status
 * window ("%4d/%4d") show. */
struct SlgUnitData {
    short hp;                       /* +0x00 */
    short maxHp;                    /* +0x02 */
    short kiai;                     /* +0x04 the spirit ("KiaiGauge") */
    short maxKiai;                  /* +0x06 */
    unsigned char field_08[3];      /* +0x08 the status window shows these three together (unclear) */
    char pad_0B;
    unsigned char field_0C[3];      /* +0x0C three more, shown together (unclear) */
    char pad_0F;
    char field_10[3];               /* +0x10 zeroed when the unit is placed (unclear) */
    char pad_13;
    union {                         /* +0x14 the totals the status window shows: field_08 + field_0C + field_10 */
        unsigned char field_14[3];  /*       (SlgSumUnitValues) */
        struct {
            unsigned char attack;   /* +0x14 */
            unsigned char defence;  /* +0x15 */
            unsigned char move;     /* +0x16 the move's reach in cells (SlgFindThreatCells, SlgFindActorCells) */
        };
    };
    union {
        unsigned char field_17[12]; /* +0x17 */
        struct {
            unsigned char pad_17[6];
            unsigned char heals;        /* +0x1D the heals left (the heal command; the AI's units with some help
                                         * their wounded allies) */
            unsigned char healHp;       /* +0x1E the hp a heal gives back */
            unsigned char field_1F;
            unsigned char covers;       /* +0x20 Ogami's: the covers he has left (SlgKabauCommand) */
            unsigned char specialBonus; /* +0x21 the special's power bonus (Iris's: her second heal) */
            unsigned char field_22;
        };
    };
    /* +0x23.. cleared when the actor's turn starts (SlgStartTurn); the attacks' state: */
    unsigned char attackKind;       /* +0x23 (actor +0x53) the attack's kind: ATTACK_NORMAL ... (picks its animations; Ogami's
                                     * covering keeps the attacker's index there) */
    unsigned char targetIndex;      /* +0x24 (actor +0x54) the actor attacked (its index in g_slgState.actors) */
    unsigned char field_25;         /* +0x25 (5 set by the events) */
    unsigned char pair;             /* +0x26 (actor +0x56) a pair attack's partner (1 Sakura ... 6 Kanna: g_gattaiCharacters);
                                     * also the kiai a hit gives (SlgApplyDamage, SlgApplyAction's mode 9) */
    unsigned char field_27[2];
    unsigned char covered;          /* +0x29 (actor +0x59) the ally covered (Ogami's "Oogami::kabau") */
    unsigned char field_2A;
    unsigned char pad_2B;
    short damage;                   /* +0x2C the damage the attack does it (SlgApplyDamage, SlgShowDamageGauge) */
};
LAYOUT_CHECK(SlgUnitData, sizeof(SlgUnitData) == 46 && OFFSET_IS(SlgUnitData, attackKind, 0x23) && OFFSET_IS(SlgUnitData, covered, 0x29));

/* A unit the map places (SlgMapData's units[]; SlgNewActor makes an actor of it). */
struct SlgPlacement {
    unsigned char side;             /* +0x00 the actor's side */
    unsigned char character;        /* +0x01 the actor's character */
    unsigned char unitEntry;        /* +0x02 its entry in SlgMapData's unitTable */
    unsigned char pad_03;
    short x;                        /* +0x04 where it stands, in pixels */
    short y;                        /* +0x06 */
    unsigned char field_08;         /* +0x08 the actor's field_00 */
    unsigned char pad_09;
    unsigned char group;            /* +0x0A the map objects' group (text_00484620: a factory's and its parts' shared
                                     * state; the Elebox's kind) */
    unsigned char field_0B;         /* +0x0B (region G reads it with group as 16 bits: SLG_PLACEMENT_0A) */
    short flags;                    /* +0x0C the actor's first flags */
    unsigned char atStart;          /* +0x0E 1: placed when the stage starts (unclear for the others) */
    unsigned char pad_0F;
};
LAYOUT_CHECK(SlgPlacement, sizeof(SlgPlacement) == 16 && OFFSET_IS(SlgPlacement, group, 0x0A));

/* group and field_0B read as 16 bits (region G: FindEventActorOf and EventPlaceUnitOf match its high byte, InitEventActor
 * copies it to the anime's flip; unclear). */
#define SLG_PLACEMENT_0A(p) (*(unsigned short*)&(p).group)

/* An entry of SlgMapData's unitTable: the type of the units that name it. */
struct SlgUnitEntry {
    unsigned char unitType;         /* +0x00 the index into g_slgUnitTypes */
    char field_01;                  /* +0x01 the actor's field_07 */
    short field_02;                 /* +0x02 (0, 0x80, 0x100 ... in map 1; unclear) */
};

/* A stage's map data (sakura2\Map\MapNN\MapNN.DAT, 0x514 bytes, read whole by func_00470D60; the names in quotes
 * are its debug output's: "SLW=%d SLH=%d " ...). */
struct SlgMapData {
    unsigned short width;           /* +0x00 the map's size in pixels ("SLW", "SLH") */
    unsigned short height;          /* +0x02 */
    short scrOffsetX;               /* +0x04 ("SOX", "SOY": g_slgState.scrOffsetX/Y) */
    short scrOffsetY;               /* +0x06 */
    short startX;                   /* +0x08 the point the screen starts centred on ("SSX", "SSY": g_slgState.mapX/Y) */
    short startY;                   /* +0x0A */
    unsigned char mapPri[4];        /* +0x0C ("MapPri") */
    unsigned short numUnits;        /* +0x10 how many of units[] are used ("NumUnit") */
    short pad_12;
    SlgPlacement units[64];         /* +0x14 */
    SlgUnitEntry unitTable[64];     /* +0x414 */
};
LAYOUT_CHECK(SlgMapData, sizeof(SlgMapData) == 0x514 && OFFSET_IS(SlgMapData, units, 0x14) &&
             OFFSET_IS(SlgMapData, unitTable, 0x414));

/* An animation on the battle map (0x48 bytes): what an actor's anime and effect point to (the pool at 0xAF6300,
 * SlgAllocAnime), and the attacks' parts and effects (operator new'd: SlgNewAnimes, the effect tasks' sprite).
 * The anime functions take it (SlgPlayAnime(resource, bank, anime, mode) starts its handle). */
struct SlgAnime {
    int magic;                      /* +0x00 0x47455421 'GET!' while in use (SlgAllocAnime) */
    short* script;                  /* +0x04 its frames, two shorts each (SlgAnimeRunCommands) */
    int x;                          /* +0x08 the position on the map, 16.16 */
    int y;                          /* +0x0C */
    int fromX, fromY;               /* +0x10 where its move started (16.16: the steam rocket's, text_004862C0) */
    int field_18;
    short flip;                     /* +0x1C 16: drawn mirrored (facing left) */
    short field_1E;
    short field_20;                 /* +0x20 (256 set by the battle action's end) */
    char pad_22[2];
    int resource;                   /* +0x24 the anime resource it plays (GetAnimeFrameCount; freed by SlgReleaseImages) */
    int handle;                     /* +0x28 its anime handle (IsAnimeFinished; EndAnimeVar stops it) */
    short depth;                    /* +0x2C the drawing order */
    short field_2E;
    short wait;                     /* +0x30 (the map units': a wait in frames from userStartTime, or a hop's height) */
    short field_32;
    unsigned char bank;             /* +0x34 the animation in its resource (SlgSetAnimeBank sets it) */
    char pad_35;
    unsigned char frame;            /* +0x36 */
    unsigned char flags;            /* +0x37 1: shown (the attacks set it to show their parts and effects) */
    unsigned char timer;            /* +0x38 */
    unsigned char userState;        /* +0x39 its user's step (128 once its animation is over: SlgCountFxParts) */
    char pad_3A[2];
    int userStartTime;              /* +0x3C */
    int userNow;                    /* +0x40 (region G: RunEventActor's now and frames since userStartTime) */
    int userFrames;                 /* +0x44 */
};
LAYOUT_CHECK(SlgAnime, sizeof(SlgAnime) == 0x48 && OFFSET_IS(SlgAnime, handle, 0x28) && OFFSET_IS(SlgAnime, userStartTime, 0x3C) &&
             OFFSET_IS(SlgAnime, fromX, 0x10) && OFFSET_IS(SlgAnime, flip, 0x1C));

/* An actor: a unit on the battle map (212 bytes; g_slgState.actors[64]). SlgNewActor makes one of a SlgPlacement. */
struct SlgActor {
    unsigned char facing;           /* +0x00 0-3: picks the bank (2/3) and the flip of its animation (SlgMakeActorAnime);
                                     * from its placement's field_08 */
    unsigned char state;            /* +0x01 the index into its type's handler tables (SlgSetActorState(actor, state)
                                     * sets it; 15 and 0 are tested) */
    unsigned char character;        /* +0x02 who pilots it, for the Flower Division (side 0): 0 Ogami, then the girls (as
                                     * the trust is kept: SlgGetTrustLevel reads it for this number; SlgFindCharacterActor finds a
                                     * character's actor); from its placement's character */
    unsigned char unitType;         /* +0x03 its type: the index into g_slgUnitTypes and the unit sprites */
    char field_04;
    unsigned char index;            /* +0x05 its own index in g_slgState.actors */
    char side;                      /* +0x06 0: the Flower Division's (the player's; only they have a trust, wait for
                                     * OK ...); 1, 2 and 4 are tested too (unclear) */
    char field_07;                  /* +0x07 from its SlgUnitEntry's field_01 */
    char field_08;
    unsigned char kind;             /* +0x09 SlgNewActor's second parameter (the map units' own number: their effects'
                                     * names, the per-actor tables) */
    char pad_0A[2];
    struct SlgAnime* anime;         /* +0x0C its animation on the map */
    struct SlgAnime* effect;        /* +0x10 a second one, for effects (SlgStartActorEffect, SlgFreeActorAnimes) */
    int x;                          /* +0x14 the position on the map, 16.16 */
    int y;                          /* +0x18 */
    int height;                     /* +0x1C its height on the map, 16.16 (the cell's (cell & 31) * 0x30) */
    int lift;                       /* +0x20 how far it is lifted while moving (SlgWalkStep stops at 48) */
    int cell;                       /* +0x24 the value of the cell under it (g_slgState.mapCells) */
    int step;                       /* +0x28 the step of its current action (a move: 0 to 3; SlgSetActorState zeroes it); 255: not in play */
    unsigned flags;                 /* +0x2C (0x800 ...: unclear) */
    SlgUnitData unit;               /* +0x30 its values, from its type's (hp at +0x30, kiai at +0x34) */
    char pad_5E[2];
    int animes[23];                 /* +0x60 its image sets (SlgLoadUnitImages(unitType, n)): 0-3 BASE_BODY ... BASE_BODY4,
                                     * 4 its effects' */
    int field_BC;
    int moveStart;                  /* +0xC0 when its move started */
    int moveFrom[3];                /* +0xC4 where it started from: x, y, lift */
    int moveFrame;                  /* +0xD0 */
};
LAYOUT_CHECK(SlgActor, sizeof(SlgActor) == 212 && OFFSET_IS(SlgActor, x, 0x14) && OFFSET_IS(SlgActor, flags, 0x2C) &&
             OFFSET_IS(SlgActor, unit, 0x30) && OFFSET_IS(SlgActor, moveFrame, 0xD0));

/* The unit types (SlgActor::unitType, the index into g_slgUnitTypes; their names are g_slgUnitTypeNames's, text_0046A58C):
 * the Flower Division's Koubu (0 Ogami ... 6 Kanna), their pair attacks' (G...), the Black Demon Society's units and
 * bosses, and the map's objects. */
enum {
    UNIT_OOGAMI, UNIT_SAKURA, UNIT_SUMIRE, UNIT_MARIA, UNIT_IRIS, UNIT_KORAN, UNIT_KANNA,
    UNIT_GOOGAMI, UNIT_GSAKURA, UNIT_GSUMIRE, UNIT_GMARIA, UNIT_GIRIS, UNIT_GKORAN, UNIT_GKANNA,
    UNIT_ASHIGARU, UNIT_HINAWA, UNIT_OOZUTU, UNIT_KAGIZUME, UNIT_EKISYA, UNIT_SANDAN,
    UNIT_KAMUI, UNIT_KAGE, UNIT_SAMURAI, UNIT_SOUKAKU, UNIT_GINKAKU, UNIT_KUJYAKU, UNIT_AMATERAS, UNIT_AMATERAS2,
    UNIT_KARIN, UNIT_HYOJIN, UNIT_SHIDEN, UNIT_KAMUI_A, UNIT_KAMUI2, UNIT_SATAN, UNIT_BENIBACHI, UNIT_KONOE,
    UNIT_BOMB_KOUMA, UNIT_N_KOUMA, UNIT_JOKIDAMA, UNIT_DRUMCAN, UNIT_BOX, UNIT_JOKI_3RIN, UNIT_FAKE_WAKIJI,
    UNIT_WAKIJI_FACTORY, UNIT_KOUMA_GEN, UNIT_DENGEKI_BAKO, UNIT_CAR2, UNIT_ROCK,
    UNIT_SEIMAJO_KAGIZUME, UNIT_SEIMAJO_EKISYA, UNIT_SEIMAJO_SANDAN, UNIT_JOKI_STAND
};

/* The facings of an actor (SlgActor::facing): the diagonal it looks along. Facing down (1, 2) shows its front;
 * facing left (2, 3) draws it mirrored. */
enum { FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_UP_LEFT };

/* The attacks' kinds (SlgUnitData::attackKind; the debug commands' "Battle Noraml/Critical/Special/Gattai Action"). */
enum { ATTACK_NORMAL = 0, ATTACK_SPECIAL = 1, ATTACK_CRITICAL = 2, ATTACK_GATTAI = 5 };

/* A point on the map (16.16): the attacks' target. */
struct SlgPoint { int x, y; };

/* A map cell (column, row), or a point in pixels, as two shorts (SlgPixelToCell and SlgSnapToCell write one): four
 * bytes, kept in a 32-bit parameter or local and passed like an int. */
struct SlgCell { short x, y; };

/* An attack's animation (0xA0 bytes, SlgNewAttackFx(actor) makes it, SlgFreeAttackFx frees it): the attack's two image
 * sets and its parts, the animations SlgNewAnimes makes and SlgStartFxParts starts (the attacks: slgact.h). */
struct SlgAttackAnime {
    union {
        int field_00;           /* +0x00 */
        void (*frame)(SlgActor*, SlgPoint*); /* +0x00 the attack's own: called every frame (Kamui's special) */
    };
    int images;                 /* +0x04 the first part's image set */
    int images2;                /* +0x08 the other parts' */
    SlgActor* actor;        /* +0x0C */
    SlgPoint target;            /* +0x10 the target (Iris's: kept up to date every frame) */
    int field_18, field_1C;     /* +0x18 */
    int field_20[10];           /* +0x20 */
    SlgAnime* parts[16];       /* +0x48 */
    short field_88, field_8A;   /* +0x88 (-1 at the start) */
    char field_8C, field_8D;    /* +0x8C */
    short partCount;            /* +0x8E */
    int start;                  /* +0x90 a time (ms) the attack's own steps count from (Iris's critical, Kamui's) */
    short wait;                 /* +0x94 frames to wait after the parts end, before the attack ends */
    short field_96;             /* +0x96 */
    short field_98;             /* +0x98 */
    short pattern;              /* +0x9A the attack's own (WakijiF's second attack: 0 normal, 1 critical, 2 the others) */
    short field_9C, field_9E;   /* +0x9C the attack's own (Iris's: the arc's notes shown; the special's target) */
};
LAYOUT_CHECK(SlgAttackAnime, sizeof(SlgAttackAnime) == 0xA0 && OFFSET_IS(SlgAttackAnime, partCount, 0x8E) &&
             OFFSET_IS(SlgAttackAnime, wait, 0x94));

/* The battle's state (text_0046D500's .bss from 0xAE3410 up to g_slgFlags): one object, as the game's code has it. The
 * stage setup (SlgInitTask) clears it as one block of ints (SLG_STATE_INTS); the scroll's functions take it whole
 * (SlgScrollStep(&g_slgState)); SlgApplyDamage and SlgMainTaskProc reach felledBy and actorCount from the actors'
 * array, as only members of one object can be reached. */
struct SlgState {
    SlgMapData* mapData;            /* +0x00 */
    void (*actorHandlers[5])(SlgActor*, void*); /* +0x04 the actors' handlers, by kind (SlgRunActor) */
    int mapCells[88][22];           /* +0x18 */
    SlgActor actors[64];            /* +0x1E58 */
    short round;                    /* +0x5358 */
    short orderPlace;               /* +0x535A */
    short field_535C;               /* +0x535C */
    short field_535E;               /* +0x535E */
    short actorCount;               /* +0x5360 */
    unsigned short field_5362;      /* +0x5362 */
    short field_5364;               /* +0x5364 */
    char cursorCell;                /* +0x5366 */
    char field_5367;                /* +0x5367 */
    short field_5368;               /* +0x5368 */
    short cursorPoint;              /* +0x536A */
    union {
        int field_536C;             /* +0x536C */
        struct { short pad_536C; short cursorMapX; }; /* +0x536E the cursor's cell's middle, pixels, as drawn (its height off) */
    };
    short cursorMapY;               /* +0x5370 */
    short mapX;                     /* +0x5372 */
    short mapY;                     /* +0x5374 */
    short scrollX;                  /* +0x5376 */
    short scrollY;                  /* +0x5378 */
    short field_537A;               /* +0x537A */
    int scrollFxX;                  /* +0x537C */
    int scrollFxY;                  /* +0x5380 */
    int cursorX;                    /* +0x5384 */
    int cursorY;                    /* +0x5388 */
    int scrOffsetX;                 /* +0x538C */
    int scrOffsetY;                 /* +0x5390 */
    int field_5394[16];             /* +0x5394 */
    unsigned short field_53D4;      /* +0x53D4 */
    unsigned short eventRound;      /* +0x53D6 g_slgState.round's copy made when a round starts (the events' "T") */
    unsigned short field_53D8;      /* +0x53D8 */
    short field_53DA;               /* +0x53DA */
    short field_53DC;               /* +0x53DC */
    unsigned short field_53DE;      /* +0x53DE the actor before the one acting (unclear) */
    union {
        unsigned felledBy32;        /* +0x53E0 felledBy read 32 bits wide, masked, as some of the game's code does */
        struct {
            unsigned short felledBy; /* +0x53E0 the actor whose attack made the last one fall (65535: none) */
            unsigned short covered;  /* +0x53E2 the actor Ogami covered */
        };
    };
    unsigned char* faces;           /* +0x53E4 the faces the status window shows: by character, 6 each (0x180 bytes) */
};
LAYOUT_CHECK(SlgState, sizeof(SlgState) == 0x53E8 && sizeof(SlgState) == 0x14FA * 4 && OFFSET_IS(SlgState, actors, 0x1E58) &&
             OFFSET_IS(SlgState, actorCount, 0x5360) && OFFSET_IS(SlgState, faces, 0x53E4));
extern SlgState g_slgState;

extern SlgUnitData g_slgUnitTypes[52];
       /* the map's cells, 22 to a row (see above) */
       /* (several files read it as 32 bits and mask it: SLG_ACTOR_COUNT32) */
extern short g_slgActorIndex;       /* (text_00471330's) */
              /* the point the screen is centred on, in pixels ("fxMapX"; the map's startX first) */
           /* the screen's top left on the map, in pixels ("fxScrX": g_slgState.mapX - 320) */
           /* the same in 16.16 */
          /* the map data's scrOffsetX ("ScrOffsetX") */
extern unsigned short g_slgFlags;   /* a set of bits (32: the stage is being changed) */

/* The turn's state: g_slgFlags and the bytes after it (0xAE87F8, 8 bytes, cleared together by the stage setup), which
 * the modes' functions take as one object (SLG_TURN; text_0046D500 defines them as separate globals). */
struct SlgTurnState {
    unsigned short flags;       /* +0x00 g_slgFlags (1: an action's window is up, 8 ...: unclear) */
    unsigned char step;         /* +0x02 g_slgModeStep the step within the battle's mode (SlgSetMode zeroes it) */
    char actionsLeft;           /* +0x03 g_slgActionsLeft the acting actor's actions left (2 at the stage's start) */
    unsigned char actionsDone;  /* +0x04 g_slgActionsDone its actions this turn: 2 moved, 4 attacked, 8 another action */
    char field_05;
    unsigned char attackKind;   /* +0x06 g_slgAttackKind the attack chosen (ATTACK_NORMAL, ATTACK_SPECIAL) */
    unsigned char comboPartner; /* +0x07 g_slgComboPartner the pair attack's partner (255: none) */
};
LAYOUT_CHECK(SlgTurnState, sizeof(SlgTurnState) == 8 && OFFSET_IS(SlgTurnState, comboPartner, 7));
#define SLG_TURN ((SlgTurnState*)&g_slgFlags)

/* g_slgState in ints: the stage setup (SlgInitTask) clears it as one block of ints. */
#define SLG_STATE_INTS 0x14FA

/* An attack's actors (text_004725C0: SlgFindDamageMembers). */
extern SlgActor* g_slgAttacker;             /* the actor attacking */
extern signed char g_slgDamageCount;        /* how many actors the attack hits */
extern signed char g_slgDamageMembers[72];  /* the actors it hits (indices in g_slgState.actors), the nearest first */

/* The cells the acting actor can reach (SlgFindThreatCells fills them; text_004788F0 defines them, with the actors' cells,
 * g_slgCellActors[88][22]: the files read that one with their own declarations, 1-D, of either sign). */
extern short D_00AF5040[512];               /* the reachable cells: (x, y) pairs */
extern int D_00AF5850;                      /* how many */

/* The enemies' AI (text_004BF210; its steps in the AI task files text_004C3340 ... text_004CE190). */
extern char* g_aiCommand;     /* the command it follows: [0] its kind, [1] what it aims at, [2] whom ... */
extern short g_aiStep;        /* the step of its table it runs next */
extern short g_aiReturnStep;  /* the step to go back to */

/* The count read as the game's code reads it in many places: 32 bits, masked. */
#define SLG_ACTOR_COUNT32 (*(unsigned*)&g_slgState.actorCount & 0xFFFF)


#endif
