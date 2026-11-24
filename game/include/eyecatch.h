/* The eye-catch (src/auto/text_00421090.cpp; the game's CSakuraIcat, as its task's name says:
 * "CSakuraIcat::Icat_SvCnt"): between two chapters' halves, the eye-catch picture (icatch\ic01.spr) with its menu of
 * three lines: save (the save menu, text_004172F0), the members' state (the trust panel, text_0043E090) and resume
 * the game. The menu is a window (text_0040A5C0's) that opens and closes by a scale animation. */
#ifndef EYECATCH_H
#define EYECATCH_H
#include "layout.h"

/* The menu's state (the task's data2). */
struct EyecatchMenu {
    int field_00;               /* +0x00 (set, not read) */
    int field_04;               /* +0x04 (0x500000: 80 in 16.16; set, not read) */
    int field_08;               /* +0x08 (-32 in 16.16; set, not read) */
    int pad_0C;
    short field_10;             /* +0x10 (0x100; set, not read) */
    short field_12;             /* +0x12 (0x100; set, not read) */
    short field_14;             /* +0x14 (0 or 90 around the window's animations; set, not read) */
    unsigned char choice;       /* +0x16 the line chosen: 0 save, 1 the members' state, 2 resume */
    unsigned char open;         /* +0x17 1: the window is open (its picture and its lines drawn) */
    unsigned char step;         /* +0x18 EnterEyecatchSub's and ReturnFromEyecatchSub's */
    unsigned char noSave;       /* +0x19 1: saving isn't allowed (SystemData's field_4C bit 1): no line 0 */
    unsigned char pad_1A[3];
    unsigned char inTrust;      /* +0x1D 1: in the members' state */
    unsigned char pad_1E[2];
};
LAYOUT_CHECK(EyecatchMenu, sizeof(EyecatchMenu) == 0x20 && OFFSET_IS(EyecatchMenu, choice, 0x16) &&
             OFFSET_IS(EyecatchMenu, inTrust, 0x1D));

void StartEyecatchMenu();
bool IsEyecatchMenuRunning(void);

#endif
