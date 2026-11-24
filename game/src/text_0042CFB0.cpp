/* 28 functions from 0x0042CFB0 to 0x0042D8C0: the game's state, its saves and its fonts (its global object's initialiser at 0x42CFB0 first). */
#include "common.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "gamestate.h"
#include "macro.h"

/* The game's state's data, in the order the game has it (.bss from 0x609A68; its .data is its strings). */
SystemData* g_systemData = 0;   /* save\system.dat's 272 bytes */
GameState* g_gameState = 0;     /* save\dataN.sav's first 48 */
HFONT g_font24 = 0;             /* the three fonts, MS Gothic: 24x12, */
HFONT g_font32Bold = 0;         /* 32x15 (weight 600), */
HFONT g_font32 = 0;             /* 32x16 */
int D_00609A7C[3] = {0};        /* (nothing refers to it by its address) */

/* The runtime calls func_0042CFB0 at startup: the initialiser of the state's global object (func_0042CFC0 builds
   it, func_0042D0A0 registers func_0042D0B0, which frees it, with atexit). As for the debug menu's
   (text_0040D410), the compiler's four functions are written out as functions and their entry in the
   initialisers' list too. */
void func_0042CFB0();
#pragma data_seg(".CRT$XCU")
void (*D_0052905C)() = func_0042CFB0;
#pragma data_seg()

void func_0042CFC0();
void func_0042D0A0();
void func_0042D0B0(void);
void CreateFont24();
void CreateFont32Bold();
void CreateFont32();
void DeleteFont24();
void DeleteFont32Bold();
void DeleteFont32();

int GetMainWindow();
int InitInstallPaths();
int RequestQuit(...);
/* the file functions (text_00414130): names relative to the game's folder */
int FileOpenMode(...), FileClose(...), FileRead(...), FileWrite(...), FileExistsEx(...);
int FileGetTimeText(...), FileCopy(...), FileDelete(...);
int DebugTrace1(...);
/* the macro interpreter's state, saved after the game's (text_00424140) */


/* The state's global object's $E functions: the constructor, its atexit, the destructor. */
void func_0042CFB0() { func_0042CFC0(); func_0042D0A0(); }

void func_0042CFC0() {
    g_systemData = (SystemData*)::operator new(0x110);
    memset(g_systemData, 0, 0x110);
    g_systemData->speed = 2;
    g_gameState = (GameState*)::operator new(0x30);
    memset(g_gameState, 0, 0x30);
    g_gameState->scene = 0;
    g_gameState->bgPlane5 = 0;
    g_gameState->bgPlane6 = 0;
    g_gameState->night = 0;
    g_gameState->mapLevel = 0;
    g_gameState->fukagawa = 0;
    g_gameState->fukaLevel = 0;
    g_gameState->faceId = 0;
    g_gameState->ncId = 0;
    g_gameState->field_1C = 0;
    g_gameState->cursorX = 320;
    g_gameState->cursorY = 240;
    g_gameState->forceSkip = 0;
    g_font24 = 0; g_font32Bold = 0; g_font32 = 0;
    CreateFont24(); CreateFont32Bold(); CreateFont32();
}

void func_0042D0A0(void) { atexit((void (__cdecl*)(void))func_0042D0B0); }

void func_0042D0B0() {
    ::operator delete(g_systemData);
    ::operator delete(g_gameState);
    DeleteFont24(); DeleteFont32Bold(); DeleteFont32();
}

/* At startup: "サクラ大戦ＰＣがインストールされていません" (Sakura Wars PC isn't installed), and quit. */
void CheckInstalled() {
    if (InitInstallPaths() == 0) {
        ((int (__stdcall*)(int,const char*,const char*,unsigned int))MessageBoxA)(GetMainWindow(),
            "\203T\203N\203\211\221\345\220\355\202o\202b\202\252\203C\203\223\203X\203g\201[\203\213\202\263\202\352\202\304\202\242\202\334\202\271\202\361",
            "ERROR", 0);
        RequestQuit();
    }
}

void func_0042D110(void) {
}

/* At startup, after the window: the system data from save\system.dat, the debug menu's switches off. */
void InitSystem() {
    int LoadSoundEffects(...), LoadKeyConfig(...); void StartGame();
    LoadSystemData();
    /* PORT: with -unlock, everything the game opens up as it is played is open, and saved so (save\\system.dat):
       an ending seen with each heroine (the title's "long day at the theatre", the endings' movies), every
       minigame played, every entry of the extras' galleries. */
    if (Port_UnlockEnabled()) {
        int SaveSystemData();
        SystemData* sys = GetSystemData();
        sys->endingsSeen |= 0xBF;
        sys->minigamesSeen = 0xFF;
        if (!sys->lastEnding) sys->lastEnding = 1;
        sys->field_54 |= 0x0FE0007E;
        SaveSystemData();
    }
    GetSystemData()->nextMode = 1;
    GetSystemData()->nextMode = 0;
    GetSystemData()->cesaMode = 0; GetSystemData()->skipSlg = 0;
    GetSystemData()->skipMinigame = 0; GetSystemData()->skipMovie = 0;
    LoadSoundEffects(); LoadKeyConfig(); StartGame();
}

/* Starts the game (at startup, and the debug menu's restart): the overlays off, GeneralManeger. */
void StartGame(void)
{
    int SetPlaneEnabled(...);
    int func_0040D950(...);
    int DebugMenuCloseWindows(...);
    int StartMouseCursorSeq(...);
    SetPlaneEnabled(10, 0);
    SetPlaneEnabled(11, 0);
    func_0040D950(0);
    DebugMenuCloseWindows();
    StartMouseCursorSeq();
    StartGeneral();
}

void QuitGame(void) {
    RequestQuit();
}

/* save\system.dat: the system data. 0 if there's none. */
int LoadSystemData() {
    char* name = (char*)::operator new(256);
    wsprintfA(name, "%s%s%s", "save\\", "system", ".dat");
    int h = FileOpenMode(name, 0, 2);
    if (h == -1) { ::operator delete(name); return 0; }
    FileRead(h, GetSystemData(), 272);
    DebugTrace1("SystemLoad Filename=%s\n", name);
    FileClose(h); ::operator delete(name); return 1;
}

int SaveSystemData() {
    char* name = (char*)::operator new(256);
    wsprintfA(name, "%s%s%s", "save\\", "system", ".dat");
    int h = FileOpenMode(name, 1, 2);
    if (h == -1) { ::operator delete(name); return 0; }
    FileWrite(h, GetSystemData(), 272);
    DebugTrace1("SystemSave Filename=%s\n", name);
    FileClose(h); ::operator delete(name); return 1;
}

/* save\dataN.sav: the game state, then the macro interpreter's. */
int LoadGame(int slot) {
    char* name = (char*)::operator new(256);
    wsprintfA(name, "%s%s%.01d%s", "save\\", "data", slot, ".sav");
    int h = FileOpenMode(name, 0, 2);
    if (h == -1) { ::operator delete(name); return 0; }
    FileRead(h, GetGameState(), 48);
    int* macro = (int*)::operator new(0x2210);
    FileRead(h, macro, 0x2210); MacroLoadState(macro); ::operator delete(macro);
    DebugTrace1("GameLoad Filename=%s\n", name);
    FileClose(h); ::operator delete(name);
    if (GetGameState()->scene & 0x8000) GetSystemData()->savedBeforeSlg = 1;
    else GetSystemData()->savedBeforeSlg = 0;
    GetGameState()->scene &= 0x7fff; return 1;
}

int SaveGame(int slot) {
    int GetPlaneOrder(...);
    int order = GetPlaneOrder(5); GetGameState()->orderPlane5 = order;
    order = GetPlaneOrder(6); GetGameState()->orderPlane6 = order;
    if (GetSystemData()->savedBeforeSlg == 1) GetGameState()->scene |= 0x8000;
    char* name = (char*)::operator new(256);
    wsprintfA(name, "%s%s%.01d%s", "save\\", "data", slot, ".sav");
    int h = FileOpenMode(name, 1, 2);
    if (h == -1) { ::operator delete(name); GetGameState()->scene &= 0x7fff; return 0; }
    FileWrite(h, GetGameState(), 48);
    int* macro = (int*)::operator new(0x2210);
    MacroSaveState(macro); FileWrite(h, macro, 0x2210); ::operator delete(macro);
    DebugTrace1("GameSave Filename=%s\n", name);
    FileClose(h); ::operator delete(name);
    GetGameState()->scene &= 0x7fff; return 1;
}

/* A save's scene (for the load and save menus); 0 if the slot is empty. */
int GetSaveScene(int slot) {
    char* name = (char*)::operator new(256);
    wsprintfA(name, "%s%s%.01d%s", "save\\", "data", slot, ".sav");
    if (!FileExistsEx(name, 2)) { ::operator delete(name); return 0; }
    int h = FileOpenMode(name, 0, 2);
    if (h == -1) { ::operator delete(name); return 0; }
    GameState* state = (GameState*)::operator new(48); memset(state, 0, 48);
    FileRead(h, state, 48); FileClose(h); ::operator delete(name);
    int scene = state->scene & 0x7fff; ::operator delete(state); return scene;
}

/* A save's time, as text (FileGetTimeText: the file's time). */
int GetSaveTime(int slot, char* out) {
    char* name = (char*)::operator new(256);
    wsprintfA(name, "%s%s%.01d%s", "save\\", "data", slot, ".sav");
    int h = FileOpenMode(name, 0, 2);
    if (h == -1) { ::operator delete(name); return 0; }
    int result = FileGetTimeText(h, out); FileClose(h); ::operator delete(name); return result;
}

int CopySave(int from, int to) {
    char* src = (char*)::operator new(256); char* dst = (char*)::operator new(256);
    int (__cdecl *format)(char*,const char*,...) = wsprintfA;
    format(src, "%s%s%.01d%s", "save\\", "data", from, ".sav");
    format(dst, "%s%s%.01d%s", "save\\", "data", to, ".sav");
    int result = FileCopy(src, dst, 1); ::operator delete(src); ::operator delete(dst); return result;
}

int DeleteSave(int slot) {
    char* name = (char*)::operator new(256);
    wsprintfA(name, "%s%s%.01d%s", "save\\", "data", slot, ".sav");
    int result = FileDelete(name); ::operator delete(name); return result;
}

SystemData* GetSystemData(void) {
    return g_systemData;
}

GameState* GetGameState(void) {
    return g_gameState;
}

/* The fonts: each Create deletes the one before. "ＭＳ ゴシック" (MS Gothic), Shift-JIS. */
void CreateFont24() {
    LOGFONTA f; DeleteFont24();
    f.lfEscapement = 0; f.lfOrientation = 0; f.lfItalic = 0; f.lfUnderline = 0; f.lfStrikeOut = 0;
    f.lfOutPrecision = 0; f.lfClipPrecision = 0; f.lfQuality = 0;
    f.lfHeight = 24; f.lfWidth = 12; f.lfWeight = 500; f.lfCharSet = SHIFTJIS_CHARSET; f.lfPitchAndFamily = 49;
    lstrcpy(f.lfFaceName, "\202l\202r \203S\203V\203b\203N"); g_font24 = CreateFontIndirectA(&f);
}

void DeleteFont24(void) { if (g_font24) { DeleteObject(g_font24); g_font24 = 0; } }

HFONT GetFont24(void) {
    return g_font24;
}

void CreateFont32Bold() {
    LOGFONTA f; DeleteFont32Bold();
    f.lfEscapement = 0; f.lfOrientation = 0; f.lfItalic = 0; f.lfUnderline = 0; f.lfStrikeOut = 0;
    f.lfOutPrecision = 0; f.lfClipPrecision = 0; f.lfQuality = 0;
    f.lfHeight = 32; f.lfWidth = 15; f.lfWeight = 600; f.lfCharSet = SHIFTJIS_CHARSET; f.lfPitchAndFamily = 82;
    lstrcpy(f.lfFaceName, "\202l\202r \203S\203V\203b\203N"); g_font32Bold = CreateFontIndirectA(&f);
}

void DeleteFont32Bold(void) { if (g_font32Bold) { DeleteObject(g_font32Bold); g_font32Bold = 0; } }

HFONT GetFont32Bold(void) {
    return g_font32Bold;
}

void CreateFont32() {
    LOGFONTA f; DeleteFont32();
    f.lfEscapement = 0; f.lfOrientation = 0; f.lfItalic = 0; f.lfUnderline = 0; f.lfStrikeOut = 0;
    f.lfOutPrecision = 0; f.lfClipPrecision = 0; f.lfQuality = 0;
    f.lfHeight = 32; f.lfWidth = 16; f.lfWeight = 500; f.lfCharSet = SHIFTJIS_CHARSET; f.lfPitchAndFamily = 49;
    lstrcpy(f.lfFaceName, "\202l\202r \203S\203V\203b\203N"); g_font32 = CreateFontIndirectA(&f);
}

void DeleteFont32(void) { if (g_font32) { DeleteObject(g_font32); g_font24 = 0; /* sic: the game clears the other font */ } }

HFONT __stdcall GetFont32(void) { return g_font32; }
