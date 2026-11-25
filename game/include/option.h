/* The option menu (src/auto/text_00437650.cpp; the game's CSakuraOption, as its tasks' names say:
 * "CSakuraOption::OptionMenu"): Load, Exit, Quit the game, the cursor speed (SystemData's speed), the voice on or
 * off (voiceOff), the key and pad configurations (KeyMenu, PadMenu) and the items (ItemMenu); and the "quit the
 * game?" box (ExitSeq) that GameMain opens too.
 *
 * The key and pad menus show the 16 commands (input.h) in this order: OK (kettei) x3, Cancel (torikeshi) x3, Menu
 * x2 (commands 8, 9: INPUT_MENU), Fast-forward (hayaokuri) x2 (commands 6, 7: INPUT_FAST), then the battles':
 * Move (idou), Attack (tsuujou kougeki), Defend (bougyo), Charge (tame), the whole map (zenzu), Consult (soudan),
 * commands 10..15. */
#ifndef OPTION_H
#define OPTION_H
#include "layout.h"

/* g_option.flags (SetOptionFlags): what the option menu leaves out. */
enum {
    OPTION_DISABLED = 0x1,      /* StartOptionMenu does nothing */
    OPTION_NO_ITEMS = 0x10,     /* no Items row */
    OPTION_NO_LOAD = 0x100,     /* Load greyed (the title, the battles) */
    OPTION_NO_QUIT = 0x1000     /* Quit the game greyed */
};

/* The option menu's global object (g_option, 0x60A178; its constructor, the compiler's $E function at 0x437660,
 * zeroes all of it). The windows are the display's message windows (WindowOpen), the fades handles that end
 * by themselves (SetHandleAutoClear). */
struct CSakuraOption {
    unsigned flags;             /* +0x00 OPTION_ */
    int sprites;                /* +0x04 option.spr: the four menus' backgrounds */
    int itemIcons;              /* +0x08 itemicon.spr: 0 the cursor, then an icon per item */
    int fade;                   /* +0x0C the open menu's window fading in or out (0: done) */
    int mainWindow;             /* +0x10 */
    int keyWindow;              /* +0x14 */
    int padWindow;              /* +0x18 */
    int itemWindow;             /* +0x1C */
    int itemSlots[10];          /* +0x20 the item icons drawn on the item window */
    int itemCursor;             /* +0x48 */
    int itemFade;               /* +0x4C the item's picture fading in or out */
    int exitSprites;            /* +0x50 exit_w.spr */
    int exitWindow;             /* +0x54 */
    int exitFade;               /* +0x58 */
};
LAYOUT_CHECK(CSakuraOption, sizeof(CSakuraOption) == 0x5C && OFFSET_IS(CSakuraOption, mainWindow, 0x10) &&
             OFFSET_IS(CSakuraOption, itemCursor, 0x48) && OFFSET_IS(CSakuraOption, exitFade, 0x58));

struct CGameTask;

/* A menu task's data (task->data): its step. */
struct MenuStep {
    unsigned char pad_00;
    unsigned char step;         /* +0x01 */
    unsigned char pad_02[14];
};
LAYOUT_CHECK(MenuStep, sizeof(MenuStep) == 0x10 && OFFSET_IS(MenuStep, step, 1));

/* The main menu's rows, and the choices it ends with (OptionMainState's choice). */
enum { OPTION_ROW_TOP, OPTION_ROW_SPEED, OPTION_ROW_VOICE, OPTION_ROW_CONFIG, OPTION_ROW_ITEMS };
enum { OPTION_LOAD = 1, OPTION_EXIT = 2, OPTION_QUIT = 3, OPTION_KEYS = 4, OPTION_PAD = 5, OPTION_ITEMS = 6 };
enum { OPTION_PORT = 7 };   /* PORT: the port's settings (port/menu.cpp), on the items' row */

/* The main menu's state (OptionMenu's task->data2). */
struct OptionMainState {
    unsigned char pad_00[4];
    unsigned char field_04;     /* +0x04 (cleared, never read) */
    unsigned char pad_05;
    unsigned char choice;       /* +0x06 OPTION_LOAD ..., 0 while choosing */
    unsigned char pad_07;
    int dirty;                  /* +0x08 1: draw the labels again */
    unsigned char row;          /* +0x0C OPTION_ROW_ */
    unsigned char column[5];    /* +0x0D each row's: Load/Exit/Quit, the speed 0..4, the voice on/off,
                                   keyboard/pad, the items */
    unsigned char pad_12[2];
};
LAYOUT_CHECK(OptionMainState, sizeof(OptionMainState) == 0x14 && OFFSET_IS(OptionMainState, column, 0x0D));

/* The key and pad configurations' state (KeyMenu's, PadMenu's task->data2). The cursor: 0..15 the commands (in
   g_keyMenuOrder's order), 16 Defaults, 17 Back, 18 OK. */
struct OptionConfigState {
    unsigned char result;       /* +0x00 255: done */
    unsigned char pad_01[3];
    int dirty;                  /* +0x04 */
    unsigned char cursor;       /* +0x08 */
    unsigned char pad_09;
    unsigned char keys[16];     /* +0x0A each line's DirectInput key (or pad button); 0 none */
    unsigned char pad_1A[2];
};
LAYOUT_CHECK(OptionConfigState, sizeof(OptionConfigState) == 0x1C && OFFSET_IS(OptionConfigState, keys, 0x0A));

/* The items' state (ItemMenu's task->data2). */
struct OptionItemState {
    unsigned char choice;       /* +0x00 1 an item chosen, 255 Back or cancel, 0 none */
    unsigned char pad_01[3];
    int dirty;                  /* +0x04 */
    unsigned char cursor;       /* +0x08 0..9 the icons, 10 Back */
    unsigned char pad_09;
    unsigned short items[11];   /* +0x0A the items' numbers (OptionGetItems: 10 of them); 0 none */
    int pictureEntry;           /* +0x20 the chosen item's picture's draw entry ("Buffered") */
    int picture;                /* +0x24 its sprite */
};
LAYOUT_CHECK(OptionItemState, sizeof(OptionItemState) == 0x28 && OFFSET_IS(OptionItemState, pictureEntry, 0x20));

/* The quit box's state (ExitSeq's task->data2). */
enum { EXIT_YES = 1, EXIT_NO = 2 };
struct OptionExitState {
    char choice;                /* +0x00 EXIT_YES, EXIT_NO (0: the mouse on neither) */
    unsigned char pad_01[3];
    int dirty;                  /* +0x04 */
};
LAYOUT_CHECK(OptionExitState, sizeof(OptionExitState) == 8);

void OptionOpen(CGameTask* owner);
void OptionMenu(CGameTask* task);
int OptionIsClosed();
void OptionSetFlags(int flags);
void OptionLoadSprites(void);
void OptionFreeSprites(void);
void OptionOpenExit(void);
int OptionIsExitClosed();

#endif
