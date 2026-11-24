/* The SLG's events (src/auto/text_004CE3E0.cpp, 0x4CE3E0-0x4D1E20; region G owns this header, region H's scenes
 * use it): the commands the battle scenes' events call, frame after frame, while the battle stops for a story scene
 * (the Flower Division talking on the map, enemies appearing, the background pictures and movies).
 *
 * A scene (one per stage) is a setup function in the table of scenes (EventSceneProc, g_sceneStarts, 27 of them, in
 * text_004E1350): it plays the stage's music, gives the SLG core its table of events (EventEntry[], SlgStartEvents)
 * and the NPCs' procs (SetEventActorProcs). The core picks the first event whose conditions hold and runs its play
 * function every frame until it ends the event (SlgEventDone).
 *
 * An event's play function is a state machine on g_eventStep (0xAF2474, the SLG core's): each case starts or polls
 * a command and moves on when it returns 1 (EventWait(n): 1 once n frames have passed; EventMessages(list): 1 once
 * the last message of the list was read). Each polling command keeps its own step in a global of its own (the
 * walks keep theirs in their EventWalk), so one of a kind runs at a time.
 *
 * The actors the events move are SlgActor's (slg.h): the Flower Division's units, found by side and unit number
 * (FindUnitActor(0, n)), and the event's NPCs, found by their unit type (FindEventActor(type): the types from 80 on
 * are the events' own, each with its proc in the scene's table, run while the actor's event state is 2). */
#ifndef EVENT_ENTRY_H
#define EVENT_ENTRY_H
#include "layout.h"

/* One event of a scene's table (32 bytes; the tables are the scenes' data, g_map27Events ..., given to the SLG's
 * event check by SlgStartEvents). The conditions are strings the condition parser (yyparse, text_004D1E20)
 * evaluates; "" always holds. The event check (text_00474EF0, region E) plays the first entry whose phase bit is
 * on, whose conditions hold, whose "unless" doesn't, and none of whose doneFlags is set. A flag is one of 2,048 bits
 * (SlgGetEventFlag reads one, SlgSetEventFlag sets it); 0 is none. */
struct EventEntry {
    unsigned short number;      /* +0x00 the event's number: mm * 1000 + nnn for EVSmmnnn.BIN */
    unsigned short phases;      /* +0x02 the phases it can run in: bits, tested against g_slgState.field_53D4 (0x8000, 0x8,
                                         0x4, 0x2, 0x10, 0x1: unclear which phase is which) */
    const char* cond;           /* +0x04 a condition that must hold ("" none) */
    const char* cond2;          /* +0x08 another */
    short doneFlags[2];         /* +0x0C it doesn't run if one of these flags is set */
    const char* unless;         /* +0x10 a condition that must not hold ("" none) */
    short setFlags[2];          /* +0x14 set when it has played (SlgEndEvent) */
    short clearFlags[2];        /* +0x18 cleared then */
    void (*play)();             /* +0x1C the event (a state machine on g_eventStep); 0 ends the table */
};
LAYOUT_CHECK(EventEntry, sizeof(EventEntry) == 0x20 && OFFSET_IS(EventEntry, doneFlags, 0x0C) && OFFSET_IS(EventEntry, play, 0x1C));

/* A walk over the map (NewEventWalk: 0x108 bytes, one per walking actor, kept by the scene): FindPath's path, then
 * the step. The map is isometric: a step is to one of the four diagonal neighbours (48, 24 pixels away). */
struct EventWalk {
    char path[256];         /* +0x000 the directions, the last first (0: +48,-24; 1: +48,+24; 2: -48,+24; 3: -48,-24;
                               the way back from the target, so the actor walks (dir - 2) & 3) */
    char step;              /* +0x100 0: start (find the path); 1: walking */
    char pad_101;
    short length;           /* +0x102 the directions left */
    short targetX;          /* +0x104 the target cell (StartTeleport's too) */
    short targetY;          /* +0x106 */
};
LAYOUT_CHECK(EventWalk, sizeof(EventWalk) == 0x108 && OFFSET_IS(EventWalk, step, 0x100) && OFFSET_IS(EventWalk, targetX, 0x104));

/* One line an event shows (EventMessage(face, message)). A list of them (EventMessages) ends with a face of -1; a
 * choice (PlayUnitOutRemark, PlayUnitRemark, PlayMostTrustedRemark: 3, 5 or more lines, no end) is one line picked by a value
 * of the character's (SlgGetTrust: 10 or more the first, more than 5 the second, else the third). */
struct EventLine {
    short face;                 /* +0x00 the speaker's face (unclear which file numbers them) */
    unsigned short message;     /* +0x02 the message's number (the debug display prints it) */
};
LAYOUT_CHECK(EventLine, sizeof(EventLine) == 4);

struct SlgAnime;

/* A fix task's data (36 bytes, StartFixTask): a sprite on the map that the events put up (AddFixTask) and the
 * scenes' tasks move. */
struct FixData {
    int x, y;                   /* +0x00 on the map, 16.16 (005020F0's: on the screen) */
    int startX, startY;         /* +0x08 where a move started (the scenes' drift and fall tasks) */
    int height;                 /* +0x10 how high above x, y, 16.16 (map 07's falls) */
    int startHeight;            /* +0x14 */
    SlgAnime* sprite;           /* +0x18 */
    int shown;                  /* +0x1C */
    int sprites;                /* +0x20 the NPC type's sprite set (SlgLoadNpcImages) */
};
LAYOUT_CHECK(FixData, sizeof(FixData) == 36 && OFFSET_IS(FixData, sprite, 0x18) && OFFSET_IS(FixData, sprites, 0x20));

/* One of the fix sprites AddFixSprites puts up (12 bytes; a type of 32 ends the list). */
struct FixSpriteEntry {
    int type;                   /* +0x00 (read as a short) */
    int sprites;                /* +0x04 the sprite set */
    short x, y;                 /* +0x08 in pixels */
};
LAYOUT_CHECK(FixSpriteEntry, sizeof(FixSpriteEntry) == 12 && OFFSET_IS(FixSpriteEntry, x, 8));
#endif

/* (EVENT_ENTRY_ONLY: scene.h's way to take the types above, EventEntry, EventWalk, EventLine, FixData and
   FixSpriteEntry, alone) */
#if !defined(EVENT_H) && !defined(EVENT_ENTRY_ONLY)
#define EVENT_H

struct SlgActor;

/* A scene's setup function: the table of scenes (g_sceneStarts) has one per stage. */
typedef void (*EventSceneProc)();

/* An event NPC's proc (the scene's table of them, by unit type - 80), run every frame while it's on the map. */
typedef void (*EventActorProc)(SlgActor* actor, int arg);

/* SlgActor's field_08 for an event's actors. */
enum { EVENT_ACTOR_NONE, EVENT_ACTOR_ADDED, EVENT_ACTOR_RUNNING, EVENT_ACTOR_REMOVED };

/* A map cell's attributes by its index (x + y * 22), as the game's code reads them: unsigned. */
#define SLG_CELL(i) (((unsigned*)g_slgState.mapCells)[i])

/* ---- the commands ---- */

extern unsigned int g_eventStep;   /* (some files declare it int: they adopt this one as they include the header) */

int EventWait(int frames);
int EventLoadAll(const char* name);                /* "SEBE08.ALL": a stub on the PC, 1 */
int EventLoadBin(const char* name, int address);   /* "EVS27150.BIN": a stub on the PC, 1 */

/* Messages: a face (the event's face number, SlgGetInternalFace maps it) and a message number. */
int EventMessage(short face, unsigned short message);
int EventMessageNoWait(int face, int message);   /* (done once it's shown, without waiting for the button) */
int EventMessages(const EventLine* list);     /* a face of -1 last */

/* The actors. */
SlgActor* FindEventActor(unsigned short type);
SlgActor* FindUnitActor(unsigned short side, unsigned short unit);
void EventAddActors(unsigned short type);       /* the map's placements of this type: on the map */
void EventAddActorsOf(unsigned short type, unsigned short b);
void EventRemoveActors(unsigned short type);
void EventRemoveActorsOf(unsigned short type, unsigned short b);
void EventPlaceActor(SlgActor* actor);          /* after moving it: its sprite, cell, height, draw mode */
void SetEventActorFlags(int type, unsigned bits);
void ClearEventActorFlags(int type, unsigned bits);
void EventDeleteActor(SlgActor* actor);
void SetEventActorProcs(EventActorProc* procs);

/* Walks (an EventWalk each). */
EventWalk* NewEventWalk(void);
int DeleteEventWalk(EventWalk* walk);
int EventWalkUnit(EventWalk* walk, int side, int unit, int x, int y, int speed);

/* The view. */
int EventScrollTo(int x, int y, int speed);     /* 16.16 */
int EventFocusUnit(int side, int unit);

/* Music and sound. */
void EventPlayMusic(int track);
void EventStopMusic(void);
void EventFadeOutMusic(void);

/* The background pictures ("sakura2\BG\BBG%03d.SPR") and the movies ("Movie\Movie%03d.mpg"). */
void EventLoadBg(int number);
void EventLoadBgAt(int number, int x, int y);
void EventFreeBg(void);
void EventSetBgAlpha(int alpha);
int EventPlayMovie(int a, int b, int c);

/* The conditions (text_004D1E20, byacc 1.9): yyparse evaluates g_conditionInput, an EventEntry's string. */
extern char* g_conditionInput;
int yyparse();

/* The map searches (text_004D2520). */
void FindDistances(void* cell, int limit);
int FindPath(EventWalk* walk, SlgActor* actor, short x, short y);
int StepPath(EventWalk* walk, SlgActor* actor, char fast);

/* The fix tasks ("Slg::FixTask:Count%d"): sprites on the map that the events put up and take down. */
void ResetFixTasks(void);
void RemoveAllFixTasks(void);
struct SlgTask;
SlgTask* AddFixTask(int type, int sprites, void (*proc)(SlgTask*), int x, int y);   /* x, y 16.16; negative: flipped */
void AddFixSprites(const FixSpriteEntry* list);

#endif
