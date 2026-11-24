/* The ending (src/auto/text_0041A920.cpp; the game's CSakuraEnding, as its task's name says:
 * "CSakuraEnding::EndingMain"): after the last battle, the heroine's ending (Sakura, Sumire, Maria, Kanna, Iris or
 * Kohran: ending\end_xx.spr and staff_xx.spr) played by a script of timed commands over the song (bgm\otome.wav),
 * then, once all six have been seen (SystemData's flags), the general one (end_ge.spr, voice 6003). */
#ifndef ENDING_H
#define ENDING_H
#include "layout.h"

struct CGameTask;

/* An ending script's commands (EndingEntry's command), as their debug messages name them. */
enum {
    ENDING_CLEAR = 0, ENDING_DRAW_CG = 1, ENDING_CROSSFADE_IN = 2, ENDING_CROSSFADE_OUT = 3, ENDING_OPEN_X = 4,
    ENDING_OPEN_Y = 5, ENDING_LOAD_CG = 6, ENDING_SNAP_SCREEN = 7, ENDING_CROSSFADE = 8, ENDING_DECODE_END = 9,
    ENDING_FADE_IN = 10, ENDING_FADE_OUT = 11, ENDING_FADE_IN_CG = 12
};

/* A step of an ending's script (g_endingScripts: the six heroines', then the general one). */
struct EndingEntry {
    int time;           /* +0x00 when, in 1/60 s from the song's start */
    int command;        /* +0x04 ENDING_ */
    int picture;        /* +0x08 0..99 the heroine's end_xx.spr's, 100.. her staff_xx.spr's, 200.. end_ge.spr's */
    int x;              /* +0x0C */
    int y;              /* +0x10 */
    int speed;          /* +0x14 a fade's length in frames, an opening's pixels per frame */
    int plane;          /* +0x18 */
};
LAYOUT_CHECK(EndingEntry, sizeof(EndingEntry) == 0x1C && OFFSET_IS(EndingEntry, plane, 0x18));

/* What EndingStep is doing (EndingState's mode). */
enum {
    ENDING_NEXT = 0, ENDING_CROSSFADING = 1, ENDING_FADE_IN_START = 2, ENDING_FADING_IN = 3, ENDING_FADING_OUT = 4,
    ENDING_OPENING_X = 5, ENDING_OPENING_Y = 6, ENDING_DONE = 7
};

/* EndingMain's task->data2. */
struct EndingState {
    int script;         /* +0x00 the heroine (0..5), 6 the general ending */
    int step;           /* +0x04 the next entry */
    unsigned char mode; /* +0x08 ENDING_NEXT ... */
    unsigned char pad_09[3];
    EndingEntry entry;  /* +0x0C the entry being played */
    int openSize;       /* +0x28 an opening's half size so far */
    int openSpeed;      /* +0x2C */
    int openStart;      /* +0x30 when it started */
    int openElapsed;    /* +0x34 */
    int ended;          /* +0x38 the script is over */
    int allSeen;        /* +0x3C all six endings seen: the general one follows */
};
LAYOUT_CHECK(EndingState, sizeof(EndingState) == 0x40 && OFFSET_IS(EndingState, entry, 0x0C) &&
             OFFSET_IS(EndingState, ended, 0x38));

void EndingOpen(CGameTask* owner, int heroine);
int EndingIsOver();
void EndingResetPlanes(void);

#endif
