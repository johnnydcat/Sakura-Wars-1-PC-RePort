/* The macro interpreter (src/auto/text_00424140.cpp; the game's CSakuraMacro, as its tasks' names say:
 * "CSakuraMacro::DecodeMacro"): it runs the adventure's scripts, MACRO\SSSS.BIN (SSSS the scene: 0108 is chapter 1,
 * scene 8), with their messages in MACRO\SSSStbl.bin.
 *
 * A script is big-endian 16-bit words. A word's high byte says what it is: 0x00 a command (its low byte: 0x22
 * PRINT, 0x31 WAIT, 0x2C GOTO, 0x20 GOSUB, 0x15 RETURN ...; DecodeMacro's switch), 0x10 the variable A[low byte], 0x20 the variable P[low
 * byte], 0x40 an operator, 0x80 a number (the next word). A command's arguments follow it, each one word read by
 * MacroReadValue (a variable's value or a number). A command that takes time (a fade, a message, a movie) clears
 * `decoding` and starts a task named "CSakuraMacro::DecodeXxx"; the task sets it again when it's done, and
 * DecodeMacro goes on with the next command.
 *
 * The variables: A[256] (VarA, as the debug menu calls them: the script's own, A[0] the last choice's answer) and
 * P[100] (VarP: the game's, kept across scenes; P[80..96] what the minigames' scene shows). With the two stacks
 * they are saved after the GameState (0x2210 bytes: MacroSaveState, MacroLoadState). */
#ifndef MACRO_H
#define MACRO_H
#include "layout.h"

/* The macro interpreter's global object (g_macro, 0x607428, 0x2640 bytes; its constructor and destructor are the
 * compiler's $E functions at 0x424150, 0x424290). One object, not separate globals: its constructor stores to every
 * member from the object's start, and the game's code re-reads the stack pointers after a store to the stacks. */
/* A place the player can click while the script waits (CLICKWAIT; DecodeClickArea sets them): a hit area's number
 * of a picture (MacroHitTest: the character's, the backgrounds'; 95..99 the screen's edges) leads to an address of the
 * script, with the cursor shown over it. */
struct MacroClickArea {
    unsigned short cursor;          /* +0x00 the cursor's shape (0: none, the area is off) */
    unsigned short address;         /* +0x02 where the script goes on (MacroJump) */
};

/* A message of the scene's (MacroGetMessage). */
struct MacroMessage {
    unsigned short* text;           /* +0x00 */
    int voice;                      /* +0x04 its voice's number (sakura1\\voice\\%.04d.wav); -1: none */
    unsigned short* name;           /* +0x08 the speaker's name (unclear) */
};

struct MapAreas;

struct CSakuraMacro {
    unsigned short* script;         /* +0x00 the scene's script (MACRO\SSSS.BIN), big-endian words */
    unsigned short* pc;             /* +0x04 the next word to decode */
    unsigned short* text;           /* +0x08 its messages (MACRO\SSSStbl.bin) */
    unsigned short* textPos;        /* +0x0C */
    unsigned short* message;        /* +0x10 the message being printed (DecodePrint) */
    MapAreas* charaAreas;           /* +0x14 the hit areas of the character shown (nc%02d.spr) */
    MapAreas* bgAreas;              /* +0x18 the background's on plane 5 (bg%02d.spr) */
    MapAreas* fgAreas;              /* +0x1C the background's on plane 6 */
    unsigned short charaAreasId;    /* +0x20 the pictures they were loaded for */
    unsigned short bgAreasId;       /* +0x22 */
    unsigned short fgAreasId;       /* +0x24 */
    unsigned short pad_26;
    int fadedOut;                   /* +0x28 1 after FADEOUT/WHITEOUT: the BG commands show the planes without a fade */
    int decoding;                   /* +0x2C 1: DecodeMacro goes on decoding; 0: a command's task is running */
    int condition;                  /* +0x30 the last IF's result (pushed by a call, ENDIF pops it) */
    int bgOn;                       /* +0x34 the backgrounds are shown (BGON, BGOFF) */
    int faceOn;                     /* +0x38 a face is shown (FACE) */
    int charaOn;                    /* +0x3C a character is shown (CHARA) */
    int windowOn;                   /* +0x40 the message window is shown */
    int itemShown;                  /* +0x44 an item is shown (ITEM) */
    unsigned short clickX;          /* +0x48 where the player clicked (CLICKWAIT), +24 */
    unsigned short clickY;          /* +0x4A */
    short face;                     /* +0x4C the face shown (0: none) */
    unsigned short chara;           /* +0x4E the character shown (nc%d.spr; 99: none) */
    unsigned short charaFace;       /* +0x50 its expression */
    unsigned short field_52;        /* +0x52 (99 after a click) */
    int cancelLock;                 /* +0x54 SPECIAL 99 ("SPECIAL CancelLock ON"): no fades */
    unsigned wall;                  /* +0x58 the extras' wallpaper (OM_WallChange: KABE0100.SPR, OMAKE01..03.SPR) */
    int stack[1000];                /* +0x5C the value stack ("MPush", "MPop"): a call pushes the condition */
    int sp;                         /* +0xFFC */
    int callStack[1000];            /* +0x1000 the calls' return addresses and stack pointers */
    int callSp;                     /* +0x1FA0 */
    unsigned short varA[256];       /* +0x1FA4 VarA: the script's variables (A[0]: a choice's or a click's answer) */
    unsigned short varP[100];       /* +0x21A4 VarP: the game's, kept across scenes */
    short savedVarA[256];           /* +0x226C SPECIAL 90 saves varA here, 91 restores it */
    MacroClickArea clickAreas[100]; /* +0x246C by hit area (95..99: the edges) */
    int itemSprite;                 /* +0x25FC the item's picture (DecodeItem, DecodePrint) */
    int itemEntry;                  /* +0x2600 its draw entry */
    int waitTimer;                  /* +0x2604 WAIT's */
    int timer;                      /* +0x2608 TITLE's, BGTONE's */
    int bgScroll;                   /* +0x260C SCROLL's handles (plane 5, 6) */
    int fgScroll;                   /* +0x2610 */
    int itemSlide;                  /* +0x2614 the item's slide in or out */
    int fade;                       /* +0x2618 FADEOUT ... WHITEIN's screen fade */
    int sceneTimer;                 /* +0x261C scene 108's: it ends after 7.2 s */
    int bgAnimeSprites;             /* +0x2620 bg2093.spr, bg2238.spr (scenes 900, 902) */
    int bgAnime;                    /* +0x2624 */
    int pad_2628[2];
    int trace;                      /* +0x2630 the debug menu's "macro step display": DecodeMacro traces each command */
    int stepMode;                   /* +0x2634 "macro step setting": one command at a time */
    int stepDone;                   /* +0x2638 a command was decoded in step mode ("macro step run" clears it) */
    int pad_263C;
};
LAYOUT_CHECK(CSakuraMacro, sizeof(CSakuraMacro) == 0x2640 && OFFSET_IS(CSakuraMacro, sp, 0xFFC) &&
             OFFSET_IS(CSakuraMacro, varA, 0x1FA4) && OFFSET_IS(CSakuraMacro, itemSprite, 0x25FC) &&
             OFFSET_IS(CSakuraMacro, trace, 0x2630));

/* The state of a command's task (StartMacroTask: 16 bytes, zeroed). Each command uses it its own way. */
struct MacroTaskState {
    unsigned char item;             /* +0x00 DecodeItem's, DecodePrint's item; the slides' distance;
                                       1: LineScrollStop, FadeControlStop ask the task to end */
    unsigned char step;             /* +0x01 */
    unsigned char item2;            /* +0x02 */
    unsigned char pad_03[5];
    unsigned short value;           /* +0x08 the command's argument (WAIT's frames, MUSIC's number ...) */
    unsigned short value2;          /* +0x0A */
    unsigned char count;            /* +0x0C */
    unsigned char flag;             /* +0x0D */
    unsigned char frames;           /* +0x0E a fade's length */
    unsigned char count2;           /* +0x0F */
};
LAYOUT_CHECK(MacroTaskState, sizeof(MacroTaskState) == 0x10 && OFFSET_IS(MacroTaskState, value, 8));

extern CSakuraMacro g_macro;

struct CGameTask;

int StartMacroTask(CGameTask* owner, void (*proc)(CGameTask*), const char* name, MacroTaskState* state);
void EndMacroTask(CGameTask* task);
unsigned short MacroGetVarA(int i);
void MacroSetVarA(int i, unsigned short value);
unsigned short MacroGetVarP(int i);
void MacroSetVarP(int i, unsigned short value);
void MacroSaveState(int* out);
void MacroLoadState(int* in);
void MacroSetTrace(int on);
void MacroSetStepMode(int on);
void MacroSetStepDone(int done);
void MacroReturn();
#ifndef MACRO_OWN_FILE   /* (the interpreter's own file declares these as the game's did: the order its names come in
                            decides some of DecodeMacro's code) */
void DecodeMacro(CGameTask* task);
void MacroResume(void);
int MacroLoad(unsigned scene);
unsigned short GetNextScene(unsigned short id);
int MacroFindMessage(MacroMessage* out, int id);
int MacroGetMessage(MacroMessage* out, int id);
int MacroLoadCharaAreas(void);
unsigned char MacroHitTest(unsigned short x, unsigned short y);
void MacroLoadWall();
int MacroLoadMinigameText(int minigame);
unsigned short MacroCountItems(void);
unsigned short MacroGetItem(unsigned short i);
#endif

#endif
