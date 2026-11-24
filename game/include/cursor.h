/* The icon and the mouse cursor (src/auto/text_00421E70.cpp; the game's CSakuraIcon, as its tasks' names say:
 * "CSakuraIcon::IconSeq", "CSakuraIcon::MouseCursorSeq").
 *
 * The icon: an animation of icon2.spr that follows the cursor in the adventure part while the script asks for one
 * (SetIcon, from the macro interpreter). Each icon has three animations: n-2 opens it, n-1 closes it, n shows it
 * (n = 3, 6 ... 21); 0 is the plain one, ICON_NONE none. IconSeq plays the openings and closings between them.
 * The mouse cursor: point.spr's animation at the cursor, moved by MouseCursorSeq. */
#ifndef CURSOR_H
#define CURSOR_H
#include "layout.h"

struct CGameTask;

enum { ICON_NONE = 99 };

/* IconSeq's task data. */
struct IconSeqState {
    unsigned char state;        /* +0x00 0 start, 1 showing, 10 opening, 20 closing to the plain one, 30 closing to
                                   another */
    unsigned char shown;        /* +0x01 the animation shown when the step started */
    unsigned char field_02;     /* +0x02 (set, not read) */
    unsigned char next;         /* +0x03 the icon to open once the shown one is closed */
    unsigned start;             /* +0x04 when the task started (GetGameTime's time) */
    unsigned pad_08;
};
LAYOUT_CHECK(IconSeqState, sizeof(IconSeqState) == 12 && OFFSET_IS(IconSeqState, start, 4));

/* MouseCursorSeq's task data (StartTaskWithBuffer's 16 bytes). */
struct CursorSeqState {
    unsigned char pad_00;
    unsigned char state;        /* +0x01 0 load, 1 play, 2 follow the mouse, 3 end */
    unsigned char pad_02[14];
};

void SetIcon(unsigned char icon);
char GetIcon(void);
int LoadIconSprites();
void FreeIconSprites(void);
int StartIconSeq();
void EndIconSeq();
void ShowWaitIcon();
void HideWaitIcon(void);
int StartMouseCursorSeq();
void EndMouseCursorSeq();
bool IsMouseCursorSeqRunning(void);
void ShowMouseCursor(void);
void HideMouseCursor();

#endif
