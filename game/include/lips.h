/* The LIPS (src/auto/text_00422800.cpp; the game's CSakuraLips, as its task's name says: "CSakuraLips::Lips"): the
 * dialogue choices, two or three lines in a window, chosen with the mouse or up and down, usually against the clock
 * (the "Live & Interactive Picture System": a time bar round the window, steam and a clock face when time runs
 * out). The scripts start one (StartLips: the lines separated by "$$", the time limit in frames, 0 none), wait for
 * IsLipsDone and read GetLipsResult (the line, from 1; 0: none, the time ran out or cancel). Region B (the
 * adventure front-end) owns this header. */
#ifndef LIPS_H
#define LIPS_H
#include "layout.h"

/* The Lips task's data (16 bytes). */
struct LipsState {
    unsigned char pad_00;
    unsigned char step;          /* +0x01 */
    unsigned char pad_02[10];
    unsigned char ticks;         /* +0x0C frames since the choice (the blinking's) */
    unsigned char steamLeftDone; /* +0x0D the time-out's left steam is over */
    unsigned char lastPhase;     /* +0x0E the blink's phase drawn last; the time-out's right steam is over */
    unsigned char phase;         /* +0x0F ticks / 6 (the chosen line blinks: on at odd phases), 9 the end */
};
LAYOUT_CHECK(LipsState, sizeof(LipsState) == 0x10 && OFFSET_IS(LipsState, ticks, 0x0C));

/* Its second buffer (24 bytes): the choice. */
struct LipsChoice {
    unsigned char pad_00[4];
    unsigned short choice;       /* +0x04 the line highlighted, from 1 (0: none) */
    unsigned short elapsed;      /* +0x06 frames since the lines were shown */
    unsigned char pad_08[3];
    unsigned char untimed;       /* +0x0B 1: no time limit (the small window, window_c.spr) */
    unsigned short timeLimit;    /* +0x0C frames */
    unsigned char pad_0E[2];
    int bgmVolume;               /* +0x10 the music's volume before (SeGetVolume), set back after */
    char* se;                    /* +0x14 the sound effect playing when the LIPS began, played again after */
};
LAYOUT_CHECK(LipsChoice, sizeof(LipsChoice) == 0x18 && OFFSET_IS(LipsChoice, timeLimit, 0x0C) &&
             OFFSET_IS(LipsChoice, se, 0x14));

void StartLips(char* text, int timeLimit);
int GetLipsResult(void);
int IsLipsDone();

#endif
