/* 21 functions from 0x0041FC10 to 0x00421090: the game's sequence (CSakuraGeneral: GeneralManeger runs the parts
   one after another, include/gamestate.h's GM_ modes; the caution screen; its global object's initialiser at
   0x41FC10 first). */
#include "common.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "task.h"
#include "gamestate.h"
#include "display.h"
#include "macro.h"

/* The sequence's data (.bss 0x607364; its .data is its strings). */
int g_titleChoice = 0;     /* the title menu's answer (GetTitleResult): 1 new game, 2 the screen test, 4 the logos
                              again, 5, 6 the scenes 0x108, 0x109, 7 a minigame; 1 from the global object's
                              constructor */
int D_00607368[2] = {0};   /* (nothing refers to it by its address) */

/* The runtime calls func_0041FC10 at startup: the initialiser of the sequence's global object (func_0041FC20
   builds it, func_0041FC30 registers func_0041FC40, which does nothing, with atexit). As for the debug menu's
   (text_0040D410), the compiler's four functions are written out as functions and their entry in the
   initialisers' list too. */
void func_0041FC10();
#pragma data_seg(".CRT$XCU")
void (*D_00529048)() = func_0041FC10;
#pragma data_seg()
void func_0041FC20();
void func_0041FC30();

void func_0041FC10() { func_0041FC20(); func_0041FC30(); }

void func_0041FC20(void) {
    g_titleChoice = 1;
}

void func_0041FC30(void) {
    int func_0041FC40(...);
    atexit((void (__cdecl*)(void))(int)func_0041FC40);
}

void func_0041FC40(void) {
}

/* Sets GeneralManeger's next mode (GM_); 0 when it isn't running. */
int SetGeneralMode(char mode) {
    CGameTask* task = FindTask("CSakuraGeneral::GeneralManeger");
    if (!task) return 0;
    GeneralState* state = (GeneralState*)task->data;
    if (!state) return 0;
    state->mode = mode;
    return 1;
}

unsigned char GetGeneralMode(void) {
    CGameTask* task = FindTask("CSakuraGeneral::GeneralManeger");
    if (!task) return 0;
    GeneralState* state = (GeneralState*)task->data;
    if (!state) return 0;
    return state->mode;
}

void GeneralManeger(CGameTask* task);
void StartGeneral() {
    GeneralState* state = (GeneralState*)::operator new(sizeof(GeneralState));
    memset(state, 0, sizeof(GeneralState));
    state->mode = 0;
    StartTask(0, GeneralManeger, "CSakuraGeneral::GeneralManeger", state, 0);
    /* the macro interpreter's variables 10, 11, 20, 21 ... 60, 61 (unclear) */
    MacroSetVarP(10, 0x8010); MacroSetVarP(11, 0x8010);
    MacroSetVarP(20, 0x8010); MacroSetVarP(21, 0x8010);
    MacroSetVarP(30, 0x8010); MacroSetVarP(31, 0x8010);
    MacroSetVarP(40, 0x8010); MacroSetVarP(41, 0x8010);
    MacroSetVarP(50, 0x8010); MacroSetVarP(51, 0x8010);
    MacroSetVarP(60, 0x8010); MacroSetVarP(61, 0x8010);
}

void EndGeneral(void) {
    CGameTask* task = FindTask("CSakuraGeneral::GeneralManeger");
    if (task) task->proc = 0;
}

int GetCautionState();
int CheckChapterDisc(CGameTask* owner);
void StartCautionSeq(CGameTask* owner, int caution);
unsigned char GetStartMode();
int StartMinigameTask(int minigame, int arg);
void MarkMinigameSeen(unsigned short minigame);
void MarkEndingSeen();
void func_00420950();
int SelectSlgStage();

/* The sequence: one step a frame, by state->mode (GM_). The other parts' functions it starts are still by their
   addresses: StartScreenFadeMs/IsScreenFadeDone the screen fade and its end, BgmStop ... the sounds' ends. */
void GeneralManeger(CGameTask* task)
{
    int GetInstallStyle(...);
    int FileFindCd(...);
    int StartSegaLogo(...);
    int DebugTrace1(...);
    int HideMouseCursor(...);
    int IsLogoDone(...);
    int IsCrossFadeDone(...);
    int StartTitle(...);
    int GetTitleResult(...);
    int BgmPlay(...);
    int StartOpeningMovie(...);
    int IsOpeningMovieDone(...);
    int IsScreenFadeDone(...);
    int StartScreenFadeMs(...);
    int EndingResetPlanes(...);
    int GetHeroine(...);
    int EndingOpen(...);
    int EndingIsOver(...);
    int BgmStop(...);
    int VoiceStop(...);
    int SeStop(...);
    int BupOpenCheck(...);
    int GetAdvMinigame(...);
    int DebugTrace0(...);
    int MinigameIsRunning(...);
    int LoadSoundEffects(...);
    int StartAdvMain(...);
    int MinigameResult(...);
    int ResetAdvPlanes(...);
    int SlgStartStage(...);
    int BupOpenSaveMasterCtrl(...);
    int EndAdv(...);
    int BupResumeMode(...);
    int StartStaffLogo(...);

    int r;
    unsigned char next;
    char mode;
    SystemData* sys;
    int choice;
    GeneralState* state = (GeneralState*)task->data;

    switch (state->mode) {
    case 0:
        /* the start: unless the caution screen is up, check the disc (an install style without the movies needs
           one), then the mode the system data says */
        r = GetCautionState();
        if (r == -1) {
            r = GetInstallStyle();
            if (r != 0 && ((r = FileFindCd(0)) == 0 || r == -1)) {
                StartCautionSeq(task, 3);
                return;
            }
            sys = GetSystemData();
            if (sys->field_18 != 0) {
                sys->field_18 = 0;
                sys->nextMode = 2;
            }
            /* PORT: -scene and -stage start in a script or a battle (once): as the debug menu's jumps do, but from
               here, where nothing else is running yet. */
            { int var, value; while (Port_NextVar(&var, &value)) MacroSetVarP(var, (unsigned short)value); }   /* -var */
            if ((r = Port_StartScene()) >= 0) {
                GetGameState()->scene = (unsigned short)r;
                GetGameState()->aborted = 1;   /* (the script itself, not the one after it: DecodeMacro) */
                state->mode = GM_ADV_INIT;
                return;
            }
            if ((r = Port_StartMinigame()) >= 0 && StartMinigameTask(r & 255, r >> 8)) {   /* PORT: -minigame N,MODE, as the title's card game starts */
                state->mode = GM_MINIGAME_WAIT;
                return;
            }
            if ((r = Port_StartStage()) >= 0) {
                sys->part = PART_SLG;
                sys->nextMode = 5;
                sys->field_10 = 0;
                sys->gameOver = 0;
                sys->slgStage = r;
                SlgStartStage(task);
                state->mode = GM_SLG_WAIT;
                return;
            }
            next = GetStartMode();
            state->mode = next;
            return;
        }
        break;
    case GM_SATURN_LOGO_INIT:
        ResetFullScreenPlanes();
        state->field_04 = 0x98;
        state->mode = GM_SATURN_LOGO;
        StartSegaLogo(task);
        DebugTrace1("NextMode=%s\n", "GM_SATURN_LOGO");
        HideMouseCursor();
        return;
    case GM_MSTAFF_INIT:
        if (IsCrossFadeDone() != 0) {
            ResetFullScreenPlanes();
            state->field_04 = 0x98;
            state->mode = GM_MSTAFF;
            StartStaffLogo(task);
            DebugTrace1("NextMode=%s\n", "GM_MSTAFF");
            HideMouseCursor();
            return;
        }
        break;
    case GM_SATURN_LOGO:
    case GM_MSTAFF:
        if (IsLogoDone() != 0) {
            state->mode = GM_TITLE_INIT;
            DebugTrace1("NextMode=%s\n", "GM_TITLE_INIT");
            return;
        }
        break;
    case GM_TITLE_INIT:
        if (IsCrossFadeDone() != 0) {
            if (GetSystemData()->cesaMode != 0) {
                GetGameState()->scene = 0x107;
                state->mode = GM_ADV_INIT;
                DebugTrace1("NextMode=%s\n", "GM_ADV_INIT");
                return;
            }
            StartTitle(task);
            state->mode = GM_TITLE;
            DebugTrace1("NextMode=%s\n", "GM_TITLE");
            return;
        }
        break;
    case GM_TITLE:
        if (IsCrossFadeDone() != 0) {
            GetSystemData();
            g_titleChoice = GetTitleResult();
            choice = g_titleChoice;
            DebugTrace1("Status=%s\n", choice);
            switch (choice) {
            case 1:
                GetGameState()->scene = 0;
                state->mode = GM_ADV_INIT;
                DebugTrace1("NextMode=%s\n", "GM_ADV_INIT");
                return;
            case 2:
                state->mode = GM_SCRTEST_INIT;
                return;
            case 4:
                goto logo;
            case 6:
                GetGameState()->scene = 0x109;
                GetGameState()->resume = 0;
                state->mode = GM_ADV_INIT;
                DebugTrace1("NextMode=%s\n", "GM_ADV_INIT");
                return;
            case 5:
                BgmStop();
                GetGameState()->scene = 0x108;
                state->mode = GM_ADV_INIT;
                DebugTrace1("NextMode=%s\n", "GM_ADV_INIT");
                return;
            case 7:
                BgmPlay("sakura1\\bgm\\kohran.wav");
                StartMinigameTask(4, 0);
                state->mode = GM_MINIGAME_WAIT;
                return;
            }
        }
        break;
    case GM_OPEN_INIT:
        if (IsCrossFadeDone() != 0) {
            if (GetSystemData()->skipMovie != 0) {
                SetGeneralMode(GM_TITLE_INIT);
                return;
            }
            StartOpeningMovie(task);
            state->mode = GM_OPEN_0;
            DebugTrace1("NextMode=%s\n", "GM_OPEN_0");
            return;
        }
        break;
    case GM_OPEN_0:
        IsOpeningMovieDone();
        return;
    case 7:
        state->mode = GM_OPEN_0;
        DebugTrace1("NextMode=%s\n", "GM_OPEN_0");
        return;
    case GM_SOON_INIT:
        state->mode = GM_SOON;
        DebugTrace1("NextMode=%s\n", "GM_SOON");
        return;
    case GM_ENDING_INIT:
        if (IsScreenFadeDone() != 0) {
            EndingResetPlanes();
            StartScreenFadeMs(0x100, 0, 0);
            EndingOpen(task, GetHeroine() & 0xff);
            state->mode = GM_ENDING;
            DebugTrace1("NextMode=%s\n", "GM_ENDING");
            return;
        }
        break;
    case GM_ENDING:
        if (EndingIsOver() != 0) {
            BgmStop();
            VoiceStop();
            SeStop();
            state->mode = GM_SATURN_LOGO_INIT;
            DebugTrace1("NextMode=%s\n", "GM_SATURN_LOGO_INIT");
            return;
        }
        break;
    case GM_SCRTEST_INIT:
        state->mode = GM_SCRTEST;
        DebugTrace1("NextMode=%s\n", "GM_SCRTEST");
        return;
    case GM_BUPCHK_INIT:
        if (IsCrossFadeDone() != 0) {
            BupOpenCheck(task);
            state->mode = GM_BUPCHK;
            DebugTrace1("NextMode=%s\n", "GM_BUPCHK");
            return;
        }
        break;
    case GM_MINIGAME_INIT:
        if (IsScreenFadeDone() != 0) {
            StartScreenFadeMs(0x100, 0, 0);
            sys = GetSystemData();
            sys->part = PART_MINIGAME;
            sys->nextMode = 7;
            sys->field_18 = 0;
            MarkMinigameSeen(GetAdvMinigame());
            if (GetSystemData()->skipMinigame == 1) {
                state->mode = GM_MINIGAMERET;
                return;
            }
            r = StartMinigameTask(GetAdvMinigame(), GetGameState()->minigame);
            if (r == 0) {
                state->mode = GM_MINIGAMERET;
                DebugTrace0("MiniGame is not Installed and Skip\n");
                return;
            }
            state->mode = GM_MINIGAME_WAIT;
            DebugTrace1("NextMode=%s\n", "GM_MINIGAME_WAIT");
            return;
        }
        break;
    case GM_MINIGAME_WAIT:
        if (MinigameIsRunning() == 0) {
            CGameTask* minigame = FindTask("mg_task");
            if (minigame != 0) {
                minigame->proc = 0;
            }
            state->mode = GM_MINIGAMERET;
            DebugTrace0("MiniGame Sequence is End\n");
            return;
        }
        break;
    case GM_MINIGAMERET:
        LoadSoundEffects();
stageClear:
        state->mode = GM_ADV_STAGE_CLEAR;
        DebugTrace1("NextMode=%s\n", "GM_ADV_STAGE_CLEAR");
        return;
    case GM_ADV_INIT:
        sys = GetSystemData();
        sys->part = PART_ADV;
        sys->savedBeforeSlg = 0;
        r = GetCautionState();
        if (r == -1 && (r = CheckChapterDisc(task)) != 0) {
            state->field_04 = 0;
            state->mode = state->mode + 1;
            DebugTrace1("NextMode=%s\n", "GM_ADV_WAIT");
            return;
        }
        break;
    case GM_ADV_WAIT:
        if (state->field_04 == 0) {
            DebugTrace0("ADVStart\n");
            StartAdvMain(task);
            state->field_04 = 1;
            return;
        }
        break;
    case GM_ADV_TO_MINIGAME:
        StartScreenFadeMs(0, 0x100, 2000);
        HideMouseCursor();
        state->mode = GM_MINIGAME_INIT;
        DebugTrace1("NextMode=%s\n", "GM_MINIGAME_INIT");
        return;
    case GM_ADV_TO_SLG:
        GetSystemData()->savedBeforeSlg = 1;
        state->mode = GM_ADV_SAVE_BEFORE_SLG;
        DebugTrace1("NextMode=%s\n", "GM_ADV_SAVE_BEFORE_SLG");
        return;
    case GM_ADV_STAGE_CLEAR:
        sys = GetSystemData();
        sys->field_40 = sys->field_40 + 1;
        MacroSetVarA(0, MinigameResult());
        if (GetSystemData()->cesaMode != 0) {
            BgmStop();
            ResetAdvPlanes();
            GetGameState()->scene = 0x107;
            StartTitle(task);
            state->mode = GM_TITLE;
            return;
        }
        if ((short)GetGameState()->scene == 0xa04) {
            /* the last scene: the ending */
            MarkEndingSeen();
            state->mode = GM_ENDING_INIT;
            StartScreenFadeMs(0, 0x100, 2000);
            DebugTrace1("NextMode=%s\n", "GM_ENDING_INIT");
            return;
        }
        if ((short)GetGameState()->scene == 0x109) {
            if (sys->nextMode == 7) goto fromMinigame;
            func_00420950();
            state->mode = GM_TITLE_INIT;
            DebugTrace1("NextMode=%s\n", "GM_TITLE_INIT");
            return;
        } else {
            if (sys->nextMode == 7) {
fromMinigame:
                sys->nextMode = 0x110;
                state->mode = GM_ADV_INIT;
                DebugTrace1("NextMode=%s\n", "GM_ADV_INIT");
                return;
            }
            state->mode = GM_ADV_SAVE_BEFORE_ADV;
            DebugTrace1("NextMode=%s\n", "GM_ADV_SAVE_BEFORE_ADV");
            return;
        }
    case GM_ADV_LOAD:
        if (IsCrossFadeDone() != 0) {
            BgmStop();
            sys = GetSystemData();
            sys->part = PART_ADV;
            r = GetCautionState();
            if (r == -1 && (r = CheckChapterDisc(task)) != 0) {
                mode = BupResumeMode();
                state->mode = mode;
                if (mode == GM_DSKCHG_INIT && (sys->field_4C & 2) != 0) {
                    state->mode = GM_SATURN_LOGO_INIT;
                    DebugTrace1("NextMode=%s\n", "GM_SATURN_LOGO_INIT");
                    return;
                }
            }
        }
        break;
    case GM_ADV_LOAD_RESTART:
        if (IsCrossFadeDone() != 0) {
            DebugTrace0("GM_ADV_LOAD_RESTART\n");
            BgmStop();
            GetSystemData()->part = PART_ADV;
            EndAdv();
            r = GetCautionState();
            if (r == -1 && (r = CheckChapterDisc(task)) != 0) {
                next = BupResumeMode();
                state->mode = next;
                return;
            }
        }
        break;
    case GM_ADV_SAVE_BEFORE_SLG:
    case GM_ADV_SAVE_BEFORE_ADV:
        GetSystemData()->part = PART_ADV;
        BupOpenSaveMasterCtrl(task);
        state->mode = GM_ADV_SAVE_WAIT;
        DebugTrace1("NextMode=%s\n", "GM_ADV_SAVE_WAIT");
        return;
    case GM_SLG_INIT:
        sys = GetSystemData();
        sys->part = PART_SLG;
        sys->nextMode = 5;
        sys->field_18 = 0;
        if (GetSystemData()->skipSlg == 1) {
            state->mode = GM_SLG_RET;
            return;
        }
        ((int (*)(int, int))SelectSlgStage)(0, 0);   /* (the game passes two zeros it doesn't read) */
        SlgStartStage(task);
        state->mode = GM_SLG_WAIT;
        DebugTrace1("NextMode=%s\n", "GM_SLG_WAIT");
        return;
    case GM_SLG_RET:
        sys = GetSystemData();
        sys->part = PART_ADV;
        sys->savedBeforeSlg = 0;
        LoadSoundEffects();
        if (sys->gameOver != 0) {
            state->mode = GM_SATURN_LOGO_INIT;
            DebugTrace1("NextMode=%s\n", "GM_SATURN_LOGO_INIT");
        } else {
            goto stageClear;
        }
        return;
    case 8:
logo:
        state->mode = GM_SATURN_LOGO_INIT;
        DebugTrace1("NextMode=%s\n", "GM_SATURN_LOGO_INIT");
        return;
    case GM_SLG_AGAIN_INIT:
        sys = GetSystemData();
        sys->part = PART_SLG_AGAIN;
        sys->nextMode = 2;
        sys->field_18 = 0;
        state->mode = GM_SLG_WAIT;
        DebugTrace1("NextMode=%s\n", "GM_SLG_WAIT");
        return;
    case GM_LIPCHECK_INIT:
        state->mode = GM_LIPCHECK;
        DebugTrace1("NextMode=%s\n", "GM_LIPCHECK");
        return;
    case GM_OMAKE_INIT:
        state->mode = GM_OMAKE_WAIT;
        DebugTrace1("NextMode=%s\n", "GM_OMAKE_WAIT");
        return;
    case GM_DSKCHG_INIT:
        state->mode = GM_DSKCHG_WAIT;
        DebugTrace1("NextMode=%s\n", "GM_DSKCHG_WAIT");
        break;
    }
    return;
}

/* The first mode, from the system data's nextMode; GM_SATURN_LOGO_INIT after a battle lost. */
unsigned char GetStartMode() {
    int DebugTrace1(...);
    SystemData* sys = GetSystemData();
    unsigned char mode;
    switch (sys->nextMode) {
    case 1: mode = GM_SATURN_LOGO_INIT; DebugTrace1("NextMode=%s\n", "GM_SATURN_LOGO_INIT"); break;
    case 2: mode = GM_TITLE_INIT; DebugTrace1("NextMode=%s\n", "GM_TITLE_INIT"); break;
    case 4: mode = GM_SOON_INIT; DebugTrace1("NextMode=%s\n", "GM_SOON_INIT"); break;
    case 5: mode = GM_SLG_RET; DebugTrace1("NextMode=%s\n", "GM_SLG_RET"); break;
    case 7: mode = GM_MINIGAMERET; DebugTrace1("NextMode=%s\n", "GM_MINIGAMERET"); break;
    case 6: mode = GM_SCRTEST_INIT; DebugTrace1("NextMode=%s\n", "GM_SCRTEST_INIT"); break;
    default: mode = GM_BUPCHK_INIT; DebugTrace1("NextMode=%s\n", "DEFAULT"); break;
    }
    if ((sys->part == PART_SLG || sys->part == PART_SLG_AGAIN) && sys->gameOver) return GM_SATURN_LOGO_INIT;
    return mode;
}

/* Starts minigame number `minigame` (region D's MinigameStart) under an "mg_task" task; 0 if it isn't installed. */
int StartMinigameTask(int minigame, int arg) {
    int DebugTrace1(...);
    int MinigameStart(...);
    void MinigameTask(...);
    DebugTrace1("MiniGame No:%.02d Start\n", minigame);
    GetSystemData()->gameOver = 0;
    StartTaskWithBuffer(0, (TaskProc)&MinigameTask, "mg_task");
    if (!MinigameStart(minigame, arg)) {
        FindTask("mg_task")->proc = 0;
        return 0;
    }
    return 1;
}

/* Sets the minigame's bit in minigamesSeen (1..8) and saves the system data. */
void MarkMinigameSeen(unsigned short minigame) {
    SystemData* sys = GetSystemData();
    unsigned char bit;
    switch (minigame) {
    case 1: bit = 1; break;
    case 2: bit = 2; break;
    case 3: bit = 4; break;
    case 4: bit = 8; break;
    case 5: bit = 16; break;
    case 6: bit = 32; break;
    case 7: bit = 64; break;
    case 8: bit = 128; break;
    default: return;
    }
    sys->minigamesSeen |= bit;
    SaveSystemData();
}

/* After the last scene: the ending's heroine (GetHeroine, 1..6) gets her bit in endingsSeen, 0x80 says one was
   seen, lastEnding says whose; saves the system data. */
void MarkEndingSeen() {
    unsigned char GetHeroine();
    SystemData* sys = GetSystemData();
    unsigned short heroine = GetHeroine() & 7;
    unsigned bit;
    switch (heroine) {
    case 1: bit = 1; break;
    case 2: bit = 2; break;
    case 3: bit = 32; break;
    case 4: bit = 16; break;
    case 5: bit = 8; break;
    case 6: bit = 4; break;
    default: bit = 0; break;
    }
    bit |= 128;
    sys->endingsSeen |= bit;
    sys->lastEnding = (unsigned char)heroine;
    SaveSystemData();
}

void func_00420950() { GetSystemData(); SaveSystemData(); }

/* The battle the scene leads to (1..18), into slgStage; scenes 0xA02 and 0xA03 both lead to 18, and set the macro
   interpreter's variable 0x49 to tell which. */
int SelectSlgStage() {
    int DebugTrace1(...);
    unsigned short stage;
    switch (GetGameState()->scene) {
    case 0x204: stage = 1; break;
    case 0x303: stage = 3; break;
    case 0x304: stage = 4; break;
    case 0x308: stage = 2; break;
    case 0x402: stage = 5; break;
    case 0x502: stage = 6; break;
    case 0x606: stage = 7; break;
    case 0x700: stage = 8; break;
    case 0x701: stage = 9; break;
    case 0x802: stage = 11; break;
    case 0x806: stage = 13; break;
    case 0x902: stage = 14; break;
    case 0x904: stage = 16; break;
    case 0xa01: stage = 17; break;
    case 0xa02: stage = 18; MacroSetVarP(0x49, 0); break;
    case 0xa03: stage = 18; MacroSetVarP(0x49, 1); break;
    default: stage = 0;
    }
    SystemData* sys = GetSystemData();
    sys->field_10 = 0;
    sys->gameOver = 0;
    sys->slgStage = stage;
    DebugTrace1("Slg Start MapNo=%d\n", stage);
    return 1;
}

/* A task proc nothing in the C starts (unclear): it ends when its owner or GeneralManeger does; at its first step
   it waits (10) if GeneralManeger is in GM_ADV_WAIT, else it ends (250). */
void func_00420AC0(CGameTask* task) {
    unsigned char* data = (unsigned char*)task->data;
    int result;
    if (task->owner) {
        result = IsTaskAlive(task->owner);
        if (!result) { task->proc = (TaskProc)result; return; }
    }
    result = (int)FindTask("CSakuraGeneral::GeneralManeger");
    if (!result) { task->proc = (TaskProc)result; return; }
    unsigned char step = data[1];
    if (step) {
        if (step == 250) { task->proc = 0; return; }
    } else {
        unsigned char c = (unsigned char)GetGeneralMode() - GM_ADV_WAIT;
        data[1] = c ? 250 : 10;
    }
}

/* Before a chapter: the disc it is on (chapters 1-3 disc 1, 4-8 disc 2, 9-10 disc 3) must be in a drive; if it
   isn't, the caution screen asks for it and this gives 0. With the full install (FileGetInstallStyle: 2) or for the
   scene 0x109 any disc will do. */
int CheckChapterDisc(CGameTask* owner) {
    int FileGetInstallStyle();
    unsigned short GetNextScene(unsigned short);
    int DebugTrace1(...);
    int FileFindCd(int);
    int install = FileGetInstallStyle();
    if (install) {
        unsigned char chapter = (unsigned char)(GetNextScene(GetGameState()->scene) >> 8);
        DebugTrace1("NEXT CHAPTER = %d\n", chapter);
        int disc;
        switch (chapter) {
        case 1: case 2: case 3: disc = 1; break;
        case 4: case 5: case 6: case 7: case 8: disc = 2; break;
        case 9: case 10: disc = 3; break;
        default: disc = 0;
        }
        if (install == 2) disc = 0;
        if (GetNextScene(GetGameState()->scene) == 0x109) disc = 0;
        int found = FileFindCd(disc);
        if (!disc) {
            if (!found || found == -1) { StartCautionSeq(owner, 3); return 0; }
        } else if (found != disc) { StartCautionSeq(owner, disc - 1); return 0; }
    }
    return 1;
}

void CautionSeq(CGameTask* task);
/* The caution screen: caution.spr's picture `caution` (0..2: insert disc 1..3; 3: any disc). */
void StartCautionSeq(CGameTask* owner, int caution) {
    int DebugTrace0(...);
    CautionState* state = (CautionState*)::operator new(sizeof(CautionState));
    memset(state, 0, sizeof(CautionState));
    int* data2 = (int*)::operator new(8);
    memset(data2, 0, 8);
    *data2 = caution;
    DebugTrace0("SetTask CSakuraGeneral::CautionSeq\n");
    StartTask(owner, CautionSeq, "CSakuraGeneral::CautionSeq", state, data2);
}

void func_00421120(void);
void func_004210A0();
void func_00421110();
/* Shows the caution until the disc asked for is in (OK checks again), or the player cancels into the debug
   menu (OptionOpenExit ...). */
void CautionSeq(CGameTask* task) {
    int StartScreenFadeMs(...), IsScreenFadeDone(...), LoadSpxAt(...), IsButtonPressed(...), OptionOpenExit(...),
        FileScanDrives(...), FileFindCd(...), OptionIsExitClosed(...);

    CautionState* state = (CautionState*)task->data;
    unsigned* caution = (unsigned*)task->data2;
    if (task->owner) {
        int r = IsTaskAlive(task->owner);
        if (!r) { task->proc = (TaskProc)r; return; }
    }
    switch (state->state) {
    case 0: StartScreenFadeMs(0, 256, 1000); ++state->state; return;
    case 1:
        if (IsScreenFadeDone()) {
            SetPlaneEnabled(5, 0); SetPlaneEnabled(6, 0); SetPlaneEnabled(7, 0); SetPlaneEnabled(8, 0);
            LoadSpxAt("sakura1\\system\\caution.spr", *caution, 0, 0, 4, 0);
            StartScreenFadeMs(256, 0, 1000); ++state->state; return;
        }
        break;
    case 2: case 31: if (IsScreenFadeDone()) { ++state->state; return; } break;
    case 3:
        if (IsButtonPressed(0)) { StartScreenFadeMs(0, 256, 1000); state->state = 10; }
        if (IsButtonPressed(1)) { SetPlaneEnabled(8, 1); OptionOpenExit(); state->state = 90; return; }
        break;
    case 10:
        if (IsScreenFadeDone()) {
            switch (*caution) {
            case 0: FileScanDrives(); state->state = FileFindCd(1) == 1 ? 30 : 20; return;
            case 1: FileScanDrives(); state->state = FileFindCd(2) == 2 ? 30 : 20; return;
            case 2: FileScanDrives(); state->state = FileFindCd(3) == 3 ? 30 : 20; return;
            case 3: FileScanDrives(); state->state = FileFindCd(0) == 0 ? 20 : 30; return;
            default: state->state = 20; return;
            }
        }
        break;
    case 20: StartScreenFadeMs(256, 0, 1000); state->state = 2; return;
    case 30: ClearSurface(4, 0); StartScreenFadeMs(256, 0, 0); ++state->state; return;
    case 32: task->proc = 0; ++state->state; return;
    case 90: if (OptionIsExitClosed()) { SetPlaneEnabled(8, 0); state->state = 3; } break;
    }
}

/* CautionSeq's step; -1 when it isn't running. */
int GetCautionState() {
    CGameTask* task = FindTask("CSakuraGeneral::CautionSeq");
    if (!task) return -1;
    return ((CautionState*)task->data)->state;
}

/* The planes for the full screen (the logos, the title): 5..7 at 0,0, 640x480; as ResetAdvPlanes. */
void ResetFullScreenPlanes() {
    int FreeFace(...); int FreeBustup(...); int DestroyMessageWindow(...);
    SetPlaneEnabled(4, 1); SetPlaneEnabled(5, 0); SetPlaneEnabled(6, 0); SetPlaneEnabled(7, 0); SetPlaneEnabled(8, 1);
    Plane* p = GetPlane(5);
    p->scrollX = 0; p->scrollY = 0; p->x = 0; p->y = 0; p->viewWidth = 640; p->viewHeight = 480;
    p = GetPlane(6);
    p->scrollX = 0; p->scrollY = 0; p->x = 0; p->y = 0; p->viewWidth = 640; p->viewHeight = 480;
    p = GetPlane(7);
    p->scrollX = 0; p->scrollY = 0; p->x = 0; p->y = 0; p->viewWidth = 640; p->viewHeight = 480;
    FreeFace(); FreeBustup(1); DestroyMessageWindow();
    ClearSurface(5, 1); ClearSurface(6, 1); ClearSurface(7, 1); ClearSurface(8, 1);
    unsigned a = GetPlaneOrder(6);
    unsigned b = GetPlaneOrder(5);
    if (b < a) SwapPlaneOrder(5, 6);
}
