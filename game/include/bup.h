/* The save menu (src/auto/text_004172F0.cpp; the game's CSakuraBup, "bup" for backup, as its tasks' names say:
 * "CSakuraBup::AdvSaveMenu"): the 20 saves (save\dataNN.sav, gamestate.h), shown four at a time with their
 * chapter's title and their time; load, save, copy (from one, then to another) and delete. BkupCheck (at the start)
 * notes whether there is any save; SaveMasterCtrl is GameMain's save before a battle or the next chapter.
 *
 * The menu's modes (BupMenuState's mode): 2 load, 3 save, 4 copy (the save to copy), 5 the copy's destination,
 * 6 delete (BupShowTitle's titles say so: "the data to copy", "copy to which data", "the data to delete"). */
#ifndef BUP_H
#define BUP_H
#include "layout.h"

/* The save menu's global object (0x606D98; its constructor, the compiler's $E function at 0x417300, clears it,
 * its destructor at 0x4173B0 frees the saves' times). The windows are the display's message windows, the fades and
 * icons handles (anime.h). */
struct CSakuraBup {
    unsigned char pad_00[12];
    int sprites;                /* +0x0C sistem.spr: the windows' backgrounds, the cursors */
    int icons;                  /* +0x10 sis_icon.spr: the chapters' icons */
    int timer;                  /* +0x14 (CreateTimer) */
    int fade;                   /* +0x18 the list's window fading in or out */
    int titleFade;              /* +0x1C */
    int askFade;                /* +0x20 */
    int messageFade;            /* +0x24 */
    int buttonsFade;            /* +0x28 */
    int cursor;                 /* +0x2C the list's cursor (anime handles) */
    int cursor2;                /* +0x30 */
    int yesNoCursor;            /* +0x34 */
    int buttonCursor;           /* +0x38 Copy / Delete's */
    int slotIcons[4];           /* +0x3C the four lines' chapter icons */
    int preview;                /* +0x4C */
    int listWindow;             /* +0x50 the saves, four at a time */
    int titleWindow;            /* +0x54 "the data to load" ... */
    int askWindow;              /* +0x58 "load it?" ... */
    int messageWindow;          /* +0x5C "no save file", "insert CD-2", "saved" ... */
    int buttonsWindow;          /* +0x60 Copy, Delete; Yes, No */
    unsigned char saveChapters[21]; /* +0x64 each save's chapter (1..10), 0 none (saves 1..20; the 21st unused) */
    int saveTimes[21];          /* +0x7C each save's time as text (GetSaveTime), or 0 */
    int loaded;                 /* +0xD0 1: a save was loaded (the option menu then closes) */
    int pad_D4[2];
};
LAYOUT_CHECK(CSakuraBup, sizeof(CSakuraBup) == 0xDC && OFFSET_IS(CSakuraBup, listWindow, 0x50) &&
             OFFSET_IS(CSakuraBup, saveTimes, 0x7C) && OFFSET_IS(CSakuraBup, loaded, 0xD0));

/* BkupCheck's and SaveMasterCtrl's task data (16 bytes). */
struct BupCheckState {
    unsigned char pad_00;
    unsigned char step;          /* +0x01 */
    unsigned char pad_02[2];
    unsigned count;              /* +0x04 the frames waited in step 63 (to 120) */
    unsigned char pad_08[8];
};
LAYOUT_CHECK(BupCheckState, sizeof(BupCheckState) == 0x10 && OFFSET_IS(BupCheckState, count, 4));

/* The save menu task's data (AdvSaveMenu's task->data, 16 bytes). */
struct BupMenuStep {
    unsigned char closed;        /* +0x00 1 once the menu has closed */
    unsigned char step;          /* +0x01 BupMenu's step (BupRunMode sets it to end a mode) */
    unsigned char pad_02[14];
};
LAYOUT_CHECK(BupMenuStep, sizeof(BupMenuStep) == 0x10 && OFFSET_IS(BupMenuStep, step, 1));

/* The menu's buttons (BupMenuState's button): 1 Copy, 2 Delete, 4 none (no save to copy or delete). */
enum { BUP_BUTTON_NONE = 0, BUP_BUTTON_COPY = 1, BUP_BUTTON_DELETE = 2, BUP_BUTTON_OFF = 4 };
/* What a mode runs with (BupRunMode's flags): bit 0 only a save that exists can be chosen; bit 1 no Copy/Delete. */
enum { BUP_MUST_EXIST = 1, BUP_NO_BUTTONS = 2 };

/* The save menu's state (AdvSaveMenu's task->data2, 120 bytes; BupInitMenuState sets it up). Its windows' positions
 * are 16.16 numbers from the menu's origin; nothing else reads them (nor most of the shorts after them). */
struct BupMenuState {
    unsigned char pad_00[3];
    unsigned char canSave;       /* +0x03 0: the option menu's Load (load only) */
    int x;                       /* +0x04 the origin (0; -4.0) */
    int y;                       /* +0x08 */
    short field_0C;              /* +0x0C (0) */
    short field_0E;              /* +0x0E (0) */
    unsigned char mode;          /* +0x10 bup.h's modes */
    unsigned char field_11;      /* +0x11 cleared as a mode starts */
    unsigned char returnMode;    /* +0x12 the mode to go back to after a copy or a delete (0: close) */
    unsigned char pad_13;
    int redraw;                  /* +0x14 1: BupDrawList draws the list again */
    unsigned char step;          /* +0x18 BupRunMode's step */
    unsigned char field_19;      /* +0x19 cleared as a mode ends; 10 as the list hands over to the buttons (unclear) */
    unsigned char selected;      /* +0x1A the save the cursor is on (1..20) */
    unsigned char cursorLine;    /* +0x1B its line (1..4) */
    unsigned char firstLine;     /* +0x1C the saves above the first line shown (0..16) */
    unsigned char arrow;         /* +0x1D the scroll arrow under the mouse (1 up, 2 page up, 3 page down, 4 down) */
    unsigned char arrowClicked;  /* +0x1E 1: an arrow was clicked (BupShowArrow shows it pressed) */
    unsigned char field_1F;      /* +0x1F (0: never set) */
    unsigned char field_20;      /* +0x20 field_1F as the copy's save is chosen */
    unsigned char copyFrom;      /* +0x21 the save to copy */
    unsigned char field_22;      /* +0x22 field_1F as the destination is chosen */
    unsigned char copyTo;        /* +0x23 the copy's destination */
    unsigned char choice;        /* +0x24 BupListInput's 4 or 5: the button chosen (4 Copy, 5 Delete) */
    unsigned char flags;         /* +0x25 1 when the menu loads only (BUP_MUST_EXIST) */
    unsigned char pad_26[2];
    int field_28;                /* +0x28 x - 3.5 (unclear) */
    int field_2C;                /* +0x2C y - 4.5 */
    short field_30;              /* +0x30 (0) */
    short field_32;              /* +0x32 (256) */
    short field_34;              /* +0x34 (0) */
    unsigned char pad_36[2];
    int buttonsX;                /* +0x38 the Copy/Delete window */
    int buttonsY;                /* +0x3C */
    short field_40;              /* +0x40 0; less 32 as a copy or delete starts (unclear) */
    short field_42;              /* +0x42 (256) */
    unsigned char button;        /* +0x44 the button the cursor is on: BUP_BUTTON_ */
    unsigned char field_45;      /* +0x45 1 when the menu can save; 1: three buttons (BupButtonsInput) */
    unsigned char pad_46[2];
    int messageX;                /* +0x48 the message window */
    int messageY;                /* +0x4C */
    short field_50;              /* +0x50 0; step 90 adds 32 up to 256 (unclear: nothing reaches it) */
    short field_52;              /* +0x52 (256) */
    short message;               /* +0x54 the message (BupOpenMessageWindow's texts: 7 saved, 8 deleted, 9 copied) */
    unsigned char messageStep;   /* +0x56 BupShowMessageSeq's step */
    unsigned char pad_57;
    int askX;                    /* +0x58 the question's window */
    int askY;                    /* +0x5C */
    short field_60;              /* +0x60 (0) */
    short field_62;              /* +0x62 (256) */
    unsigned char field_64;      /* +0x64 2 as the question is asked (unclear) */
    unsigned char askStep;       /* +0x65 BupAsk's step */
    unsigned char pad_66[2];
    int yesNoX;                  /* +0x68 the Yes/No buttons */
    int yesNoY;                  /* +0x6C */
    short field_70;              /* +0x70 (0) */
    short field_72;              /* +0x72 (256) */
    unsigned char yesNo;         /* +0x74 the button the cursor is on: 1 Yes, 2 No, 0 none */
    unsigned char pad_75[3];
};
LAYOUT_CHECK(BupMenuState, sizeof(BupMenuState) == 0x78 && OFFSET_IS(BupMenuState, mode, 0x10) &&
             OFFSET_IS(BupMenuState, choice, 0x24) && OFFSET_IS(BupMenuState, button, 0x44) &&
             OFFSET_IS(BupMenuState, message, 0x54) && OFFSET_IS(BupMenuState, yesNo, 0x74));

#endif
