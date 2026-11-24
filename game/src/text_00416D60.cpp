/* 14 functions from 0x00416D60 to 0x00417140: the adventure part's task (CSakuraAdv::AdvMain: it runs the macro
   interpreter's script and, when the script asks, hands over to GeneralManeger's next part; its global object's
   initialiser at 0x416D60 first). */
#include "common.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "task.h"
#include "gamestate.h"
#include "display.h"
#include "macro.h"

#pragma intrinsic(memset)

/* The task's data, in the order the game has it (.bss from 0x5C6D80; its .data is its strings). */
int g_advRequest = 0;    /* what the script asks AdvMain for (SetAdvRequest): 2 a minigame, 5 the stage is
                            cleared, 6 the battle; 0 nothing */
int g_advMinigame = 0;   /* the minigame it asks for (GeneralManeger's GM_MINIGAME_INIT plays it) */
int D_005C6D88[2] = {0};    /* (nothing refers to it by its address) */

/* The runtime calls func_00416D60 at startup: the initialiser of the file's global object (func_00416D70 builds
   it, which does nothing; func_00416D80 registers func_00416D90, which does nothing either, with atexit). As for
   the debug menu's (text_0040D410), the compiler's four functions are written out as functions and their entry in
   the initialisers' list too. */
void func_00416D60();
#pragma data_seg(".CRT$XCU")
void (*D_00529030)() = func_00416D60;
#pragma data_seg()

void func_00416D70();
void func_00416D80();
void func_00416D60() {func_00416D70();func_00416D80();}

void func_00416D70(void) {
}

void func_00416D80(void) {
    int func_00416D90(...);
    atexit((void (__cdecl*)(void))(int)func_00416D90);
}

void func_00416D90(void) {
}

/* The planes for the adventure: 5..7 show 576x320 at 32,16 (the picture above the message window). */
void ResetAdvPlanes() {
    int FreeFace(...); int FreeBustup(...); int DestroyMessageWindow(...);
    SetPlaneEnabled(5, 1); SetPlaneEnabled(6, 1); SetPlaneEnabled(7, 1); SetPlaneEnabled(8, 1);
    Plane* p = GetPlane(5);
    p->scrollX = 0; p->scrollY = 0; p->x = 32; p->y = 16; p->viewWidth = 576; p->viewHeight = 320;
    p = GetPlane(6);
    p->scrollX = 0; p->scrollY = 0; p->x = 32; p->y = 16; p->viewWidth = 576; p->viewHeight = 320;
    p = GetPlane(7);
    p->scrollX = 0; p->scrollY = 0; p->x = 32; p->y = 16; p->viewWidth = 576; p->viewHeight = 320;
    FreeFace(); FreeBustup(1); DestroyMessageWindow();
    ClearSurface(5, 1); ClearSurface(6, 1); ClearSurface(7, 1); ClearSurface(8, 1);
    unsigned a = GetPlaneOrder(6);
    unsigned b = GetPlaneOrder(5);
    if (b < a) SwapPlaneOrder(5, 6);
}

void AdvMain(CGameTask* task);
void StartAdvMain(CGameTask* owner) {
    int func_0040D950(...);
    func_0040D950(0);
    StartTaskWithBuffer(owner, AdvMain, "CSakuraAdv::AdvMain");
}

/* Starts the adventure again at GameState's scene (the debug menu's scene jump): ends the script; GeneralManeger
   (started if it isn't) goes to GM_ADV_INIT, or to GM_ADV_LOAD_RESTART if the adventure is running. */
void RestartAdv(void)
{
    int DestroyMessageWindow(...);
    GetGameState()->aborted = 1;
    CGameTask* macro = FindTask("CSakuraMacro::DecodeMacro");
    if (macro != 0) {
        macro->proc = 0;
        DestroyMessageWindow();
    }
    if (FindTask("CSakuraAdv::AdvMain") == 0) {
        if (FindTask("CSakuraGeneral::GeneralManeger") == 0) {
            StartGeneral();
        }
        SetGeneralMode(GM_ADV_INIT);
        return;
    }
    SetGeneralMode(GM_ADV_LOAD_RESTART);
}

/* Ends the macro interpreter's script (its task) and the message window. */
void EndAdvScript(void)
{
    int HideMouseCursor(...);
    int DestroyMessageWindow(...);
    CGameTask* macro = FindTask("CSakuraMacro::DecodeMacro");
    if (macro != 0) {
        macro->proc = 0;
        HideMouseCursor();
        DestroyMessageWindow();
    }
}

/* Ends the adventure: its sounds and handles, the script, AdvMain. */
void EndAdv() {
    int BgmStop(...); int VoiceStop(...); int SeStop(...); int EndAllHandles(...);
    int HideMouseCursor(...);
    CGameTask* adv = FindTask("CSakuraAdv::AdvMain");
    if (adv) {
        BgmStop(); VoiceStop(); SeStop(); EndAllHandles();
        EndAdvScript();
        adv->proc = 0;
        HideMouseCursor();
    }
}

int GetAdvRequest(void) {
    return g_advRequest;
}

void SetAdvRequest(int request) {
    g_advRequest = request;
}

int GetAdvMinigame(void) {
    return g_advMinigame;
}

void SetAdvMinigame(int minigame) {
    g_advMinigame = minigame;
}

/* AdvMain's task data (StartTaskWithBuffer's 16 bytes). */
struct AdvState {
    unsigned char pad_00;
    unsigned char state;        /* +0x01 its step: 3 starts the script, 5 waits for a request */
};
LAYOUT_CHECK(AdvState, OFFSET_IS(AdvState, state, 1));

/* The adventure: starts the macro interpreter's script, then waits for g_advRequest. */
void AdvMain(CGameTask* task) {
    int StartMouseCursorSeq(...), ShowMouseCursor(...),
        HideMouseCursor(...);
    AdvState* state = (AdvState*)task->data;
    if (task->owner && !IsTaskAlive(task->owner)) { task->proc = 0; return; }
    switch (state->state) {
    case 0: if (!StartMouseCursorSeq()) ShowMouseCursor(); state->state++; return;
    case 1: case 2: state->state++; return;
    case 3:
        g_advRequest = 0;
        ResetAdvPlanes();
        StartMacroTask(0, DecodeMacro, "CSakuraMacro::DecodeMacro", 0);
        MacroResume();
        state->state = 5;
        return;
    case 5:
        if (g_advRequest == 1) { state->state = 6; return; }
        if (g_advRequest == 2) { state->state = 7; return; }
        if (g_advRequest == 3) { state->state = 8; return; }
        if (g_advRequest == 4) { state->state = 9; return; }
        if (g_advRequest == 5) { state->state = 10; return; }
        if (g_advRequest == 6) { state->state = 11; return; }
        break;
    case 7: SetGeneralMode(GM_ADV_TO_MINIGAME); HideMouseCursor(); task->proc = 0; break;
    case 10: SetGeneralMode(GM_ADV_STAGE_CLEAR); HideMouseCursor(); task->proc = 0; break;
    case 11: SetGeneralMode(GM_ADV_TO_SLG); HideMouseCursor(); g_advRequest = 0;
    case 6: state->state = 5; break;
    }
}
