/* The handles' table (src/auto/text_00401000.cpp; the game's CDdrawAnime, as its debug output says: "CDdrawAnime::Enum
 * Anime Playlist"): everything that runs by itself frame after frame, a timer, an animation, a bustup's eye blinks,
 * a talk animation, a cross-fade, a plane's scroll, a screen fade, is a HandleTask in one of 512 entries, found by
 * its handle. The playlist holds the handles of the running ones; RunPlaylist runs each (by its kind) once a
 * frame with the time. A task whose kind becomes 0 is over: the next RunPlaylist calls its callback
 * (SetHandleCallback; SetHandleAutoClear's clears the variable holding the handle) and frees its handle.
 *
 * Handles: the entry's index + 1, and in the high half a count of the entry's uses, so a stale handle finds
 * nothing (GetHandleTask gives 0). Region A (the engine) owns this header. The kinds' data are typed; the eye
 * blinks' and talk animations' data (EyeBlinkData, TalkAnimeData) are allocated by text_0041B880 (region B), which
 * defines their destructors. */
#ifndef ANIME_H
#define ANIME_H
#include "layout.h"

/* A class with only a virtual destructor: the base of the tasks' data (and of the sprite lists' entries,
 * text_0041B880). Its vtable is at 0x51B344. */
struct ObjectBase { virtual ~ObjectBase() {} };


/* The tasks' base (its vtable at 0x51B348): each kind's task derives from it (TimerTask ...). */
struct HandleTask {
    int kind;                   /* +0x04 HANDLE_; 0: over */
    int state;                  /* +0x08 its Run function's step */
    int paused;                 /* +0x0C 1: RunPlaylist skips it (PauseHandle) */
    ObjectBase* object;         /* +0x10 the kind's data (TimerData ...), deleted with the task */
    void* buffer;               /* +0x14 freed with the task */
    int callback;               /* +0x18 void (*)(int argument), called when the task is over */
    int argument;               /* +0x1C */
    HandleTask(int k) { kind=k; state=0; paused=0; object=0; buffer=0; callback=0; argument=0; }
    virtual ~HandleTask() { if(object) delete object; if(buffer) ::operator delete(buffer); }
};
LAYOUT_CHECK(HandleTask, sizeof(HandleTask) == 0x20 && OFFSET_IS(HandleTask, object, 0x10) &&
             OFFSET_IS(HandleTask, callback, 0x18));

/* The tasks the handles' table holds (its entries' second word): each kind's task is a class derived from
   HandleTask (32 bytes: its kind, its state, whether it is paused, its data, a buffer, a callback and its
   argument), its data one derived from ObjectBase. Their vtables (0x51B33C-0x51B3AC) each have one entry, the
   deleting destructor the compiler makes; the destructors are the classes' own (func_004016F0 ...), the inline
   ones the compiler's copies for the exception handling (func_00402F60, func_00404910). */
struct TimerTask : HandleTask { TimerTask() : HandleTask(2) {} ~TimerTask(); };
struct BustupTask : HandleTask { BustupTask() : HandleTask(3) {} ~BustupTask(); };
struct EyeBlinkTask : HandleTask { EyeBlinkTask() : HandleTask(4) {} ~EyeBlinkTask(); };
struct RandomBlinkTask : HandleTask { RandomBlinkTask() : HandleTask(5) {} ~RandomBlinkTask(); };
struct TalkAnimeTask : HandleTask { TalkAnimeTask() : HandleTask(6) {} ~TalkAnimeTask(); };
struct TextTask : HandleTask { TextTask() : HandleTask(7) {} ~TextTask(); };
struct WaveTask : HandleTask { WaveTask() : HandleTask(13) {} ~WaveTask(); };
struct CrossFadeTask : HandleTask { CrossFadeTask() : HandleTask(8) {} ~CrossFadeTask(); };
struct WindowMotionTask : HandleTask { WindowMotionTask() : HandleTask(9) {} ~WindowMotionTask(); };
struct SpriteMotionTask : HandleTask { SpriteMotionTask() : HandleTask(10) {} ~SpriteMotionTask(); };
struct PlaneScrollTask : HandleTask { PlaneScrollTask() : HandleTask(11) {} ~PlaneScrollTask(); };
struct MotionTask : HandleTask { MotionTask() : HandleTask(14) {} ~MotionTask(); };
struct ScreenFadeTask : HandleTask { ScreenFadeTask() : HandleTask(15) {} ~ScreenFadeTask(); };
struct AnimeTask : HandleTask { AnimeTask() : HandleTask(12) {} ~AnimeTask();
    static void* operator new(unsigned n) { return (void*)::operator new(n); } };
/* A bustup (a character's portrait on a plane, "SetBustup"): its face, and the eye blink and talk animation over it. */
struct BustupData : ObjectBase {
    int field_04;               /* +0x04 */
    int width;                  /* +0x08 */
    int height;                 /* +0x0C */
    int sprite;                 /* +0x10 the face */
    int eyeBlink;               /* +0x14 its HANDLE_EYE_BLINK task */
    int talkAnime;              /* +0x18 its HANDLE_TALK_ANIME task */
    int sprBuf;                 /* +0x1C the face's sprite buffer entry */
    ~BustupData();
};
/* A random blink (StartRandomBlinkEx: now and then a run of cells, the task's buffer a list of them ending in 0). */
struct RandomBlinkData : ObjectBase {
    int plane;                  /* +0x04 */
    int* target;                /* +0x08 0, or an object whose int [18] is a sprite: drawn into that sprite's
                                   surface instead (unclear) */
    int x;                      /* +0x0C */
    int y;                      /* +0x10 */
    unsigned wait;              /* +0x14 ms between cells */
    unsigned start;             /* +0x18 */
    unsigned step;              /* +0x1C the cell list's index */
    int* sprites;               /* +0x20 the cells' sprites */
    int sprBuf;                 /* +0x24 */
    ~RandomBlinkData();
};
/* A text typed out (kind 7, StartText): the task's buffer is the text, then (after its 0 and one more byte) its
   lip timing, a letter per mouth shape ("aiueon", lower case 6 frames, upper case 3, '.' a pause). */
struct TextData : ObjectBase {
    int x0;                     /* +0x04 where it starts */
    int y0;                     /* +0x08 */
    int x;                      /* +0x0C where the next character goes */
    int y;                      /* +0x10 */
    unsigned pos;               /* +0x14 the next character's offset in the text */
    unsigned timingPos;         /* +0x18 in the lip timing */
    unsigned wait;              /* +0x1C ms to the next character; -1: all at once (a button held) */
    unsigned start;             /* +0x20 */
    int surface;                /* +0x24 drawn on */
    ~TextData();
};
/* A window's motion (kind 9, StartWindowMotion). */
struct WindowMotionData : ObjectBase {
    int x0;                     /* +0x04 */
    int x1;                     /* +0x08 */
    int dx;                     /* +0x0C the distance */
    int y0;                     /* +0x10 */
    int y1;                     /* +0x14 */
    int dy;                     /* +0x18 */
    int mode;                   /* +0x1C 0 WindowMove, 1 WindowScale, 2 WindowTilt */
    int duration;               /* +0x20 ms */
    int start;                  /* +0x24 */
    int window;                 /* +0x28 a CDdrawWindow* */
    ~WindowMotionData();
};
/* A cross-fade (kind 8, StartCrossFadeTask). (It is defined between the window's and the sprite's motions, not in
   its vtable's order, and these classes come right after HandleTask, before anything else of this header: VC6
   numbers every name in the file, and files the address of the vtable StartCrossFadeTask's `new` stores in one of
   64 lists by that number mod 64 (C2's per-function table at 0x1079D750, walked in list order when the registers'
   candidates are numbered); the game's code needs its list walked before the constant 0x20's (list 32): elsewhere
   the compiler reloads two of StartCrossFadeTask's registers in the other order at the end of its case 0. The wave
   after it, or anywhere before the window's motion, breaks it.) */
struct CrossFadeData : ObjectBase {
    unsigned phase;             /* +0x04 mode 0: the cells laid back (16) */
    unsigned duration;          /* +0x08 ms a step */
    unsigned start;             /* +0x0C */
    RECT rect;                  /* +0x10 */
    unsigned mode;              /* +0x20 */
    ~CrossFadeData();
};
/* A sprite's motion (kind 10, StartSpriteMotion). */
struct SpriteMotionData : ObjectBase {
    int sprite;                 /* +0x04 */
    int x;                      /* +0x08 */
    int xTo;                    /* +0x0C */
    int xStep;                  /* +0x10 */
    int y;                      /* +0x14 */
    int yTo;                    /* +0x18 */
    int yStep;                  /* +0x1C */
    int mode;                   /* +0x20 0 MoveSpriteBounds, 1 ShrinkSpriteBounds, 2 TiltSpriteBounds */
    int interval;               /* +0x24 ms */
    unsigned start;             /* +0x28 */
    ~SpriteMotionData();
};
/* A wave (kind 13, StartWave). */
struct WaveData : ObjectBase {
    RECT rect;                  /* +0x04 */
    unsigned phase;             /* +0x14 0 .. period * 4 */
    int step;                   /* +0x18 the rows moved together */
    int amplitude;              /* +0x1C */
    unsigned period;            /* +0x20 */
    int plane;                  /* +0x24 */
    unsigned interval;          /* +0x28 ms */
    unsigned start;             /* +0x2C */
    ~WaveData();
};
/* A plane's scroll (StartPlaneScroll): by (dx, dy) each interval ms (4 times as fast with button 4 held), for
   steps steps; the position is kept scale times finer and wraps at wrap (0: doesn't). */
struct PlaneScrollData : ObjectBase {
    int plane;                  /* +0x04 */
    int dx;                     /* +0x08 */
    int dy;                     /* +0x0C */
    int scaleX;                 /* +0x10 1 (SetPlaneScrollScale) */
    int scaleY;                 /* +0x14 */
    int wrapX;                  /* +0x18 0 (SetPlaneScrollWrap) */
    int wrapY;                  /* +0x1C */
    int x;                      /* +0x20 the scroll times scaleX */
    int y;                      /* +0x24 */
    int done;                   /* +0x28 the steps done */
    int steps;                  /* +0x2C */
    int interval;               /* +0x30 */
    int wait;                   /* +0x34 what is left of the step's interval */
    int start;                  /* +0x38 */
    ~PlaneScrollData();
};
/* A motion (kind 14, StartMotion): a point moved by its velocity every frame (60 a second), the velocity by an
   acceleration, each within limits if there are (SetMotionPosLimits, SetMotionVelLimits), for frames frames (0: for
   ever); written to the caller's pos and vel. */
struct MotionVec { int x, y; };
struct MotionData : ObjectBase {
    MotionVec* pos;             /* +0x04 the caller's */
    MotionVec* vel;             /* +0x08 the caller's */
    MotionVec* acc;             /* +0x0C 0: none */
    MotionVec p;                /* +0x10 where it started */
    MotionVec v;                /* +0x18 */
    MotionVec* pmin;            /* +0x20 */
    MotionVec* vmin;            /* +0x24 */
    MotionVec* pmax;            /* +0x28 */
    MotionVec* vmax;            /* +0x2C */
    unsigned frames;            /* +0x30 */
    int start;                  /* +0x34 */
    ~MotionData();
};
struct ScreenFadeData : ObjectBase {
    int mode;                   /* +0x04 SetScreenFadeMode's: 0 to black, 1 to white */
    int from;                   /* +0x08 the level */
    int to;                     /* +0x0C */
    int frames;                 /* +0x10 how long (60 a second) */
    int start;                  /* +0x14 */
    ~ScreenFadeData();
};

/* An eye blink's step: a cell and how long it shows (ms; with the high bit, it waits longer at random). */
struct BlinkStep {
    unsigned cell;
    unsigned wait;
};

/* An eye blink's data (StartEyeBlink; its caller, text_0041B880, allocates it: Class_0051B5DC there): the cells
   of the task's buffer (BlinkSteps) shown in turn. */
struct EyeBlinkData : ObjectBase {
    int plane;                  /* +0x04 */
    int x;                      /* +0x08 */
    int y;                      /* +0x0C */
    unsigned wait;              /* +0x10 the cell's */
    unsigned start;             /* +0x14 */
    unsigned step;              /* +0x18 the step shown, from firstStep */
    unsigned firstStep;         /* +0x1C */
    unsigned lastStep;          /* +0x20 the steps' count - 1 */
    int* sprites;               /* +0x24 the cells' */
    int sprBuf;                 /* +0x28 */
    ~EyeBlinkData();            /* (text_0041B880's) */
};
LAYOUT_CHECK(EyeBlinkData, sizeof(EyeBlinkData) == 0x2C);

/* A talk animation's data (StartTalkAnime; its caller allocates it: Class_0051B5D8 in text_0041B880): the mouth's
   cells, closed (mode 0), at random (1) or after a lip timing text (2, the task's buffer), timed by the clock or
   by the voice (VoiceGetPosition). */
struct TalkAnimeData : ObjectBase {
    int plane;                  /* +0x04 */
    int x;                      /* +0x08 */
    int y;                      /* +0x0C */
    unsigned cell;              /* +0x10 shown */
    unsigned baseCell;          /* +0x14 the closed mouth; the shapes a, i, u, e, o follow */
    unsigned textPos;           /* +0x18 in the lip timing; -1 none */
    unsigned interval;          /* +0x1C ms per shape */
    unsigned last;              /* +0x20 when the shape was shown */
    unsigned mode;              /* +0x24 0, 1, 2 (SetTalkAnimeMode), */
    unsigned clock;             /* +0x28 0: the time, 1: the voice's (VoiceGetPosition) */
    int* sprites;               /* +0x2C the cells' */
    int sprBuf;                 /* +0x30 */
    ~TalkAnimeData();           /* (text_0041B880's) */
};
LAYOUT_CHECK(TalkAnimeData, sizeof(TalkAnimeData) == 0x34);

/* The kinds of task (HandleTask's kind). 0: over (RunPlaylist ends it). */
enum {
    HANDLE_OVER = 0,
    HANDLE_TIMER = 2,           /* CreateTimer */
    HANDLE_BUSTUP = 3,          /* StartBustup ("SetBustup") */
    HANDLE_EYE_BLINK = 4,       /* StartEyeBlink ("SetEyeBlink", "ExeEyeBlink") */
    HANDLE_RANDOM_BLINK = 5,    /* StartRandomBlink ("ExeRndBlink") */
    HANDLE_TALK_ANIME = 6,      /* StartTalkAnime ("SetTalkAnm", "ExeTalkAnm1", "ExeTalkAnm2") */
    HANDLE_TEXT = 7,            /* StartText */
    HANDLE_CROSS_FADE = 8,      /* StartCrossFadeTask */
    HANDLE_PLANE_SCROLL = 11,   /* StartPlaneScroll */
    HANDLE_MOTION = 14,         /* StartMotion */
    HANDLE_ANIME = 12,          /* StartAnime: a sprite animation (AnimeDesc) */
    HANDLE_SCREEN_FADE = 15     /* StartScreenFade */
    /* 9, 10, 13: not named yet */
};

/* An entry of the table (g_handles, 0x551268). */
struct HandleEntry {
    union {
        unsigned handle;            /* +0x00 */
        struct {
            unsigned short index;   /* +0x00 the entry's index + 1 */
            unsigned short uses;    /* +0x02 counts the entry's uses */
        };
    };
    HandleTask* task;               /* +0x04 0: free */
};
LAYOUT_CHECK(HandleEntry, sizeof(HandleEntry) == 8);

/* The playlist: the running tasks' handles, the last started first. */
struct PlayNode {
    PlayNode* next;
    unsigned handle;
};

/* A timer's data: when it started (GetTickCount's milliseconds). */
struct TimerData : ObjectBase { unsigned start; ~TimerData(); };

/* An animation's description (0x70 bytes; its vtable at 0x51B3A4): where and how a unit of a sprite set is drawn
 * (the sprite code draws one from it: PutUnit, AddAnimeFrameUnit; the debug menu and the scenes make one on the
 * stack for that) and, for an animation (StartAnime, a HANDLE_ANIME task's data), its frames' progress. */
struct AnimeDesc : ObjectBase {
    int x;                      /* +0x04 */
    int y;                      /* +0x08 */
    int flags;                  /* +0x0C PutSprite's (16, 32: mirrored) */
    int plane;                  /* +0x10 */
    int colorKey;               /* +0x14 */
    int loop;                   /* +0x18 1: it starts over after its last frame */
    int field_1C;               /* +0x1C */
    int hold;                   /* +0x20 when it ends: 1, its last frame stays shown (state 2); 0, it ends */
    int ended;                  /* +0x24 1: it has passed its last frame (IsAnimeFinished) */
    unsigned frame;             /* +0x28 */
    unsigned count;             /* +0x2C its frames */
    unsigned duration;          /* +0x30 what is left of the frame, in ms << 8 */
    int start;                  /* +0x34 when the frame (or what is left of it) started */
    int anime;                  /* +0x38 its number in the set */
    int overrideDuration;       /* +0x3C (frames) */
    int speed;                  /* +0x40 8.8: 256 the set's own */
    int priority;               /* +0x44 the sprite buffers' */
    int scaleX;                 /* +0x48 16.16 */
    int scaleY;                 /* +0x4C */
    int rotation;               /* +0x50 256 a radian */
    int cycles;                 /* +0x54 the times it started over */
    int blinkPeriod;            /* +0x58 n: it shows one frame in n (BlinkAnime); 0: always */
    int blinkCount;             /* +0x5C */
    int* zoom4;                 /* +0x60 (SprBufSprite's), 0: none */
    int alpha;                  /* +0x64 256: opaque */
    int set;                    /* +0x68 its SprAnimeSet */
    int drawn;                  /* +0x6C the UnitBuffer of the sprites it put (AddAnimeFrameUnit), 0: none */
    AnimeDesc() {
        scaleX=0x10000;scaleY=0x10000;
        x=0;y=0;flags=0;plane=0;colorKey=0;loop=0;hold=0;ended=0;frame=0;count=0;
        anime=0;overrideDuration=0;
        priority=0;rotation=0;zoom4=0;cycles=0;speed=0x100;blinkPeriod=0;blinkCount=0;alpha=0x100;set=0;drawn=0;
    }
    /* (the same, its stores in another order: the debug menu's, DebugMenuHandleInput; steering) */
    AnimeDesc(int) {
        x=0;y=0;flags=0;plane=0;colorKey=0;loop=0;hold=0;ended=0;frame=0;count=0;
        anime=0;overrideDuration=0;
        priority=0;
        scaleX=0x10000;scaleY=0x10000;
        rotation=0;zoom4=0;cycles=0;speed=0x100;blinkPeriod=0;blinkCount=0;alpha=0x100;set=0;drawn=0;
    }
    ~AnimeDesc() { if(zoom4) ::operator delete(zoom4); }
};
LAYOUT_CHECK(AnimeDesc, sizeof(AnimeDesc) == 0x70 && OFFSET_IS(AnimeDesc, priority, 0x44) &&
             OFFSET_IS(AnimeDesc, drawn, 0x6C));

void InitHandles(void);
void FreeHandle(unsigned int handle);
HandleTask* GetHandleTask(unsigned int handle);
int AddToPlaylist(int handle);
int RemoveFromPlaylist(unsigned int handle);
int EndHandle(unsigned int handle);
int EndHandleVar(int* handle);
int EndAllHandles(void);
int RunPlaylist(int now);
void PauseHandle(unsigned int handle, int paused);
int IsHandlePlaying(unsigned int handle);
void SetHandleCallback(unsigned int handle, int callback, int argument);
void SetHandleAutoClear(int* handle);

/* The bustups (HANDLE_BUSTUP) and their eye blinks and talk animations. */
int StartBustup(int plane, int field_04, int width, int height, int sprite, int eyeBlink, int talkAnime);
BustupData* GetBustupData(int id);
int GetBustupEyeBlink(int id);
int GetBustupTalkAnime(int id);
int StartEyeBlink(int plane, EyeBlinkData* data, BlinkStep* steps, int x, int y, int firstStep, int* sprites);
int StartRandomBlinkEx(int plane, int* target, int* steps, int x, int y, unsigned wait, int* sprites);
int StartTalkAnime(int plane, TalkAnimeData* data, int x, int y, int baseCell, int* sprites);
int SetTalkAnimeMode(int id, int mode, int clock);

/* The animations (HANDLE_ANIME): by their handle. The Ex ones draw it again on its plane with update 1. */
int StartAnime(int set, int anime, int count, int x, int y, int flags, int loop, int plane, int colorKey,
               int priority);
void PauseAnime(int id, int paused);
int IsAnimeFinished(int id);
int IsAnimeEnded(int id);
int ShowAnime(int id);
int HideAnime(int id);
int EndAnimeVar(int* id);
void EndAnimesOfSet(int set);
void MoveAnime(int id, int x, int y);
int MoveAnimeEx(int id, int x, int y, int update);
int GetAnimePos(int id, int* x, int* y);
void SetAnimeScale(int id, int scaleX, int scaleY);
int SetAnimeScaleEx(int id, int scaleX, int scaleY, int update);
void SetAnimeZoom4(int id, int top, int right, int bottom, int left);
int SetAnimeZoom4Ex(int id, int top, int right, int bottom, int left, int update);
void SetAnimeRotation(int id, int rotation);
int SetAnimeRotationEx(int id, int rotation, int update);
void TurnAnime(int id, int angle, int width, int distance);
void SetAnimeObjectAlpha(int id, int alpha);
int GetAnimeAlpha(int id);
void SetAnimeHold(int id, int hold);
void SetAnimeLoop(int id, int loop);
void SetAnimeColorKey(int id, int colorKey);
void SetAnimeOverrideDuration(int id, int duration);
void SetAnimePriority(int id, int priority);
void SetAnimeFlags(int id, int flags);
void SetAnimeSpeed(int id, int speed);
void SetAnimeBlink(int id, int period);
void SetAnimeFrame(int id, int frame);
int GetAnimeCurrentFrame(int id);
void SetAnimeCommandHook(void (*hook)(short));
int GetAnimeNumber(int id);
int GetAnimeFlags(int id);
int GetAnimeCycles(int id);

int CreateTimer();
unsigned int GetTimerElapsed(int timer, int unit, int end);   /* unit 0: frames (60 a second), 1: ms */
void RestartTimer(int timer);

#endif
