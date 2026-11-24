/* The game's state and its system data (src/auto/text_0042CFB0.cpp, with the saves and the three fonts).
 *
 * GameState: the 48 bytes save\dataN.sav begins with (the macro interpreter's stacks and variables follow it, 0x2210
 * bytes). GetGameState() gives the one the game runs on.
 * SystemData: save\system.dat, 272 bytes: the options, what the player has seen across plays, the part being played
 * (GameMain's modes, text_0041FC10, read and set it) and the debug menu's switches. GetSystemData() gives it.
 *
 * Offsets nothing reads are padding (pad_XX); fields read but not understood are field_XX. Region B (the adventure
 * front-end: GameMain, the options menu, the saves) completes them. */
#ifndef GAMESTATE_H
#define GAMESTATE_H
#include "layout.h"

struct GameState {
    unsigned short scene;        /* +0x00 the scene: its high byte the chapter (0x108: chapter 1, scene 8); bit 15
                                    set while saved: SystemData's savedBeforeSlg */
    unsigned short bgPlane5;     /* +0x02 the background on plane 5 (DecodeBg) */
    unsigned short bgPlane6;     /* +0x04 the background on plane 6 */
    unsigned short picture;      /* +0x06 */
    unsigned char orderPlane5;   /* +0x08 the planes' order (GetPlaneOrder) when saved */
    unsigned char orderPlane6;   /* +0x09 */
    unsigned char resume;        /* +0x0A 1: resume the script at scriptPos */
    unsigned char pad_0B;
    unsigned char night;         /* +0x0C 0: day, 1: night (the map's TMAP1h / TMAP1y: hiru, yoru) */
    unsigned char pad_0D[3];
    int scriptPos;               /* +0x10 the script's position, in shorts */
    unsigned char mapLevel;      /* +0x14 the theatre map's state: 0..2 (TMAP2a/b/c) */
    unsigned char fukagawa;      /* +0x15 1: the map is Fukagawa's, not the theatre's */
    unsigned char fukaLevel;     /* +0x16 Fukagawa's: 0..4 (its floors' variants) */
    unsigned char pad_17[2];
    unsigned char faceId;        /* +0x19 */
    unsigned char ncId;          /* +0x1A */
    unsigned char pad_1B;
    unsigned short field_1C;     /* +0x1C (compared with 100, 200) */
    unsigned char pad_1E[4];
    short cursorX;               /* +0x22 the mouse cursor, restored on load */
    short cursorY;               /* +0x24 */
    unsigned short waitLimit;    /* +0x26 in frames */
    unsigned char minigame;      /* +0x28 the current minigame (0: none) */
    unsigned char pad_29;
    unsigned char aborted;       /* +0x2A an adventure sequence was aborted */
    unsigned char pad_2B;
    int forceSkip;               /* +0x2C */
};
LAYOUT_CHECK(GameState, sizeof(GameState) == 0x30 && OFFSET_IS(GameState, mapLevel, 0x14) &&
             OFFSET_IS(GameState, cursorX, 0x22) && OFFSET_IS(GameState, minigame, 0x28));

/* The parts of the game (SystemData's part), as GameMain sets them. */
enum { PART_ADV = 0x110, PART_SLG = 0x210, PART_SLG_AGAIN = 0x211, PART_MINIGAME = 0x310 };

struct SystemData {
    unsigned char pad_00[8];
    int part;                    /* +0x08 the part being played: PART_ADV, PART_SLG(_AGAIN), PART_MINIGAME */
    int nextMode;                /* +0x0C the mode GameMain starts in ("NextMode="): 1 GM_SATURN_LOGO_INIT, 2
                                    GM_TITLE_INIT, 4 GM_SOON_INIT, 5 GM_SLG_RET, 6 GM_SCRTEST_INIT, 7 GM_MINIGAMERET */
    int field_10;                /* +0x10 (0 when a battle starts; 1 when the game state's minigame is set) */
    int gameOver;                /* +0x14 after a battle: nonzero sends GameMain back to the logo */
    int field_18;                /* +0x18 (nonzero at startup: nextMode becomes 2, it 0) */
    unsigned char pad_1C[0x34 - 0x1C];
    short speed;                 /* +0x34 the options' speed setting, 0..4 (2 at first); the SLG's cursor scrolls
                                    1 << speed times as fast */
    unsigned char pad_36[3];
    unsigned char voiceOff;      /* +0x39 the options' voice setting: 1 the messages' voices aren't played */
    unsigned char pad_3A[0x40 - 0x3A];
    int field_40;                /* +0x40 (counts the minigames' results) */
    int slgStage;                /* +0x44 the battle ("Slg Start MapNo=%d", "Slg::Stage Init Fail! StageNo:%d"),
                                    1..26 */
    unsigned char pad_48[4];
    unsigned short field_4C;     /* +0x4C flags: bit 0 set by the save menu's check when there are no saves (the
                                    title hides its Load); bit 1 tested after a load (GM_ADV_LOAD) */
    short savedBeforeSlg;        /* +0x4E 1: the save was made before a battle (GM_ADV_SAVE_BEFORE_SLG); saved as
                                    bit 15 of GameState's scene */
    unsigned endingsSeen;        /* +0x50 a bit per heroine whose ending was seen (MarkEndingSeen), 0x80: any;
                                    with all six (0x3F) the ending plays its general part */
    unsigned field_54;           /* +0x54 a bit per number the script's variables hold, 1..6, 21..27; the extras'
                                    galleries show the entries whose bit is set */
    unsigned char pad_58[2];
    unsigned char lastEnding;    /* +0x5A the heroine of the last ending seen (1..6) */
    unsigned char minigamesSeen; /* +0x5B a bit per minigame played (1..8) */
    unsigned char field_5C;      /* +0x5C (bits set from the script's variables) */
    unsigned char pad_5D[0x68 - 0x5D];
    unsigned char field_68;      /* +0x68 1: the messages are skipped */
    unsigned char pad_69[0x100 - 0x69];
    int cesaMode;                /* +0x100 the debug menu's switches: "CESA Mode", */
    int skipSlg;                 /* +0x104 "Skip SLG", */
    int skipMinigame;            /* +0x108 "Skip MiniGame", */
    int skipMovie;               /* +0x10C "Skip MOVIE" */
};
LAYOUT_CHECK(SystemData, sizeof(SystemData) == 0x110 && OFFSET_IS(SystemData, speed, 0x34) &&
             OFFSET_IS(SystemData, savedBeforeSlg, 0x4E) && OFFSET_IS(SystemData, cesaMode, 0x100));

/* The game's sequence (src/auto/text_0041FC10.cpp; the game's CSakuraGeneral, "CSakuraGeneral::GeneralManeger"):
 * one task that runs the parts one after another, by its mode. The GM_ names are the game's ("NextMode=%s"); the
 * ones marked (ours) have no string and are named for what GeneralManeger does in them. Other parts end by setting
 * the next mode (SetGeneralMode). */
enum {
    GM_SATURN_LOGO_INIT = 1, GM_SATURN_LOGO = 2,
    GM_TITLE_INIT = 3, GM_TITLE = 4,
    GM_OPEN_INIT = 5,               /* (ours) the opening movie, unless the debug menu's "Skip MOVIE" */
    GM_OPEN_0 = 6,
    GM_SCRTEST_INIT = 9, GM_SCRTEST = 10,
    GM_BUPCHK_INIT = 11,            /* (ours; "DEFAULT") the save menu */
    GM_BUPCHK = 12,
    GM_LIPCHECK_INIT = 13,          /* (ours) */
    GM_LIPCHECK = 14,
    GM_MSTAFF_INIT = 15,            /* (ours) */
    GM_MSTAFF = 16,
    GM_SOON_INIT = 17, GM_SOON = 18,
    GM_MINIGAME_INIT = 21, GM_MINIGAME_WAIT = 22, GM_MINIGAMERET = 23,
    GM_SLG_AGAIN_INIT = 25,         /* (ours) a battle again (PART_SLG_AGAIN) */
    GM_SLG_INIT = 26,               /* (ours) */
    GM_SLG_WAIT = 27, GM_SLG_RET = 28,
    GM_ADV_INIT = 29, GM_ADV_WAIT = 30,
    GM_ADV_TO_SLG = 31,             /* (ours) the adventure's script asks for the battle */
    GM_ADV_STAGE_CLEAR = 32,
    GM_ADV_TO_MINIGAME = 33,        /* (ours) */
    GM_ADV_SAVE_BEFORE_SLG = 34, GM_ADV_SAVE_BEFORE_ADV = 35, GM_ADV_SAVE_WAIT = 36,
    GM_ADV_LOAD_RESTART = 37,
    GM_ADV_LOAD = 38,               /* (ours) a game loaded from the save menu */
    GM_OMAKE_INIT = 40,             /* (ours) */
    GM_OMAKE_WAIT = 41,
    GM_DSKCHG_INIT = 42,            /* (ours) */
    GM_DSKCHG_WAIT = 43,
    GM_ENDING_INIT = 46, GM_ENDING = 47
};

/* GeneralManeger's task data (16 bytes). */
struct GeneralState {
    unsigned char pad_00;
    unsigned char mode;          /* +0x01 GM_ */
    unsigned char pad_02[2];
    int field_04;                /* +0x04 0x98 before the logos and the staff roll; in GM_ADV_WAIT 1 once the
                                    adventure's task is started */
    unsigned char pad_08[8];
};
LAYOUT_CHECK(GeneralState, sizeof(GeneralState) == 0x10 && OFFSET_IS(GeneralState, field_04, 4));

/* The caution screen's (CautionSeq: "insert disc N") task data. */
struct CautionState {
    unsigned char pad_00;
    unsigned char state;         /* +0x01 its step */
    unsigned char pad_02[14];
};
LAYOUT_CHECK(CautionState, sizeof(CautionState) == 0x10);

int SetGeneralMode(char mode);
unsigned char GetGeneralMode(void);
void StartGeneral();
void EndGeneral(void);
void ResetFullScreenPlanes();

SystemData* GetSystemData(void);
GameState* GetGameState(void);
int LoadSystemData();
int SaveSystemData();
int LoadGame(int slot);
int SaveGame(int slot);
int GetSaveScene(int slot);
int GetSaveTime(int slot, char* out);
int CopySave(int from, int to);
int DeleteSave(int slot);

#endif
