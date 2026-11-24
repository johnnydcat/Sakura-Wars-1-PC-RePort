/* 32 functions from 0x004150D0 to 0x00415760: the window and the frame rate (its global object's initialiser at 0x4150D0 first). */
#include "common.h"
#include <windows.h>
#include <iostream.h>
#include <stdlib.h>
#include <string.h>


void StartTask(int,int,const char*,void*,int);



int func_00415480();
int func_00415490();

#include "gamestate.h"

/* The window's data, in the order the game has it (.bss from 0x5C6D08; its .data is its strings). */
int D_005C6D08 = 0;     /* the frame rate's counters (CheckFrameTick) */
int D_005C6D0C = 0;     /* the game's clock: the ms the application was active (GetActiveTime) */
int D_005C6D10 = 0;
int D_005C6D14 = 0;
int D_005C6D18 = 0;
int D_005C6D1C = 0;     /* the window */
int D_005C6D20 = 0;     /* the instance (SetMainInstance) */
int D_005C6D24 = 0;     /* its menu */
int D_005C6D28 = 0;     /* the application is active (WM_ACTIVATEAPP: SetAppActive) */
int D_005C6D2C = 0;     /* (func_00415480, func_00415490: nothing sets them but to 0; unclear) */
int D_005C6D30 = 0;
int D_005C6D34 = 0;     /* the cursor is shown */
int D_005C6D38 = 0;     /* 1: WinMain runs frames whenever no message waits; 0 (a movie playing): only after one */
int D_005C6D3C = 0;
int D_005C6D40 = 0;
int D_005C6D44 = 0;     /* the game is to quit (RequestQuit) */
int D_005C6D48[2] = {0};   /* (nothing refers to it by its address) */

/* The runtime calls func_004150D0 at startup: the initialiser of the window's global object (func_004150E0
   builds it, func_00415110 registers func_00415120, which does nothing, with atexit). As for the debug menu's
   (text_0040D410), the compiler's four functions are written out as functions and their entry in the
   initialisers' list too. */
void func_004150D0();
#pragma data_seg(".CRT$XCU")
void (*D_00529028)() = func_004150D0;
#pragma data_seg()

int CheckFrameTick(),IsAppActive(),DebugMenuIsOpen(),DrawScreen(),MovieGetState(),IsQuitRequested(),GetMainWindow(),GetFrameTick(),RunTasks();
void ReadInput(),SoundUpdate(int),RunPlaylist(int),MovieSuspend(),BltScreen(int,int,int),FlipScreen();
int ShowMenuBar(int,int);
void BltSurface(int,RECT,int,RECT,int);

void CheckInstalled();
int InitDisplay(int);
void ShutdownGame(int);
void DebugMenuDisable();
void SoundInit(int);
void InitInput();
void FileScanDrives();
void SeedRandom();
void InitSystem();

void FlipToGdi(int);
void ShowSystemCursor();
void HideSystemCursor();
void func_00415770();
void func_004157F0();


int DebugTrace2(...);
int DebugTrace1(...);

void func_004150E0();
void func_00415110();
void func_004150D0() { func_004150E0(); func_00415110(); }

void func_004150E0() { D_005C6D08=GetTickCount(); D_005C6D0C=0; D_005C6D38=1; D_005C6D2C=0; D_005C6D34=1; D_005C6D44=0; }

void func_00415110(void) {
    int func_00415120(...);
    atexit((void (__cdecl*)(void))(int)func_00415120);
}

void func_00415120(void) {
}


void RunFrame(int hwnd) {
 int GetGameTime(...);
 char message[256];
 RECT dest,src;
 if(!CheckFrameTick())return;
 if(!IsAppActive())return;
 ReadInput();
 /* PORT: the debug menu, which the released program never opens (nothing in it calls DebugMenuUpdate), runs
    when the port is started with -debug: Tab (or the number pad's /) opens and closes it. */
 if(Port_DebugEnabled()){void DebugMenuUpdate();DebugMenuUpdate();}
 if(!DebugMenuIsOpen())RunTasks();
 SoundUpdate(GetGameTime());
 if(!func_00415480())RunPlaylist(GetGameTime());
 GetFrameTick();
 int state=func_00415480();
 if(!state && !DrawScreen()) {
 wsprintfA(message,"CDdrawFunc::ShowWindow Failed\n");
 ((int (__stdcall*)(int,const char*,const char*,unsigned))MessageBoxA)(hwnd,message,"ERROR",0);
 ShutdownGame(hwnd);((int (__stdcall *)(int,unsigned,int,int))PostMessageA)(hwnd,16,0,0);
 }
 if(!GetSystemData()->cesaMode) {
 if(func_00415480() && MovieGetState())MovieSuspend();
 if(func_00415480() ^ func_00415490()) {
 if(func_00415480()) {
 BltScreen(1,2,0);FlipToGdi(0);
 ShowMenuBar(GetMainWindow(),func_00415480());
 ((int (__stdcall *)(RECT*,int,int,int,int))SetRect)(&dest,0,18,640,480);((int (__stdcall *)(RECT*,int,int,int,int))SetRect)(&src,0,0,640,480);
 BltSurface(1,src,2,dest,0);FlipScreen();
 }else if(MovieGetState()) {
 FlipToGdi(0);ShowMenuBar(GetMainWindow(),func_00415480());
 BltScreen(1,2,0);FlipScreen();
 }else ShowMenuBar(GetMainWindow(),func_00415480());
 }
 }
 if(IsQuitRequested()) {ShutdownGame(hwnd);((int (__stdcall *)(int,unsigned,int,int))PostMessageA)(hwnd,16,0,0);}
}

int InitGame(int hwnd) { CheckInstalled(); if(!InitDisplay(hwnd)) { ShutdownGame(hwnd); ((int (__stdcall*)(int,unsigned,int,int))PostMessageA)(hwnd,16,0,0); return 0; } DebugMenuDisable();
 /* PORT: with -debug, the debug menu's pages are built (the released program never calls DebugMenuBuildPages) */
 if(Port_DebugEnabled()){void DebugMenuBuildPages();DebugMenuBuildPages();}
 SoundInit(hwnd);InitInput();FileScanDrives();SeedRandom();InitSystem();return 1; }

void SetAppActive(int);
void ShutdownGame(){int ReleaseDisplay(...);int SoundShutdown(...);SetAppActive(0);ReleaseDisplay();SoundShutdown();}

int ShowMenuBar(int h,int show){ if(func_00415480()^func_00415490()){
   if(!show){if(!D_005C6D34)ShowCursor(0);return ((int (__stdcall*)(int,int))SetMenu)(h,0);}
   if(!D_005C6D34)ShowCursor(1);
   int r=((int (__stdcall*)(int,int))SetMenu)(h,D_005C6D24);
   if(!r)return r;
 }
 return ((int (__stdcall*)(int))DrawMenuBar)(h);
}

void SetAppActive(int a0) {
    D_005C6D28 = a0;
}

int IsAppActive(void) {
    return D_005C6D28;
}

void func_00415470(void) {
}

int func_00415480(void) {
    return D_005C6D2C;
}

int func_00415490(void) {
    return D_005C6D30;
}

int IsSystemCursorShown(void) {
    return D_005C6D34;
}

void ShowSystemCursor(){if(!D_005C6D34){D_005C6D34=1;ShowCursor(1);}}

void HideSystemCursor(){if(D_005C6D34){D_005C6D34=0;ShowCursor(0);}}

void SetMainWindow(int a0) {
    D_005C6D1C = a0;
}

int GetMainWindow(void) {
    return D_005C6D1C;
}

void SetMainInstance(int a0) {
    D_005C6D20 = a0;
}

int GetMainInstance(void) {
    return D_005C6D20;
}

void SetMainMenu(int a0) {
    D_005C6D24 = a0;
}

int GetMainMenu(void) {
    return D_005C6D24;
}

RECT GetMainMenuItemRect(){RECT r;((int (__stdcall*)(int,int,unsigned,void*))GetMenuItemRect)(GetMainWindow(),GetMainMenu(),0,&r);return r;}

void SetIdleFrames(int a0) {
    D_005C6D38 = a0;
}

int GetIdleFrames(void) {
    return D_005C6D38;
}

int CheckFrameTick() {
int DebugWindowTrace1(...);
unsigned t=GetTickCount();
if(D_005C6D28)D_005C6D0C=t+(D_005C6D0C-D_005C6D08);
unsigned now=t;
t = t>= (unsigned)D_005C6D10 ? t-D_005C6D10 : t-D_005C6D10;
int old=D_005C6D14;
D_005C6D18=old;
D_005C6D08=now;
unsigned frames=t*60/1000;
int delta=frames-old;
if(delta>D_005C6D40)D_005C6D40=delta;
if(t>=1000) {
D_005C6D10=now;D_005C6D14=0;
DebugWindowTrace1("DB_FlameWindow",0,0,"Flame = %.02dFPS      ",D_005C6D3C);
D_005C6D3C=0;
DebugWindowTrace1("DB_FlameWindow",0,16,"Max = %.03dFlame      ",D_005C6D40);
D_005C6D40=0;
}else D_005C6D14=frames;
if(D_005C6D14==D_005C6D18)return 0; ++D_005C6D3C;return 1;
}

/* the frames (of 60) counted in the current second (CheckFrameTick); RunFrame calls it and drops the value */
int GetFrameTick(void) {
    return D_005C6D14;
}

#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void GetGameTime(void) {
    int GetActiveTime(...);
    GetActiveTime();
}
#pragma optimize("", on)

int GetActiveTime(void) {
    return D_005C6D0C;
}

void RequestQuit();
void RequestQuit(void) {
    D_005C6D44 = 1;
}

int IsQuitRequested(void) {
    return D_005C6D44;
}

/* the memory: 0 physical in all, 1 physical free, 2 virtual in all, else virtual free */
unsigned GetMemoryStatus(int which){MEMORYSTATUS m;m.dwLength=sizeof(m);GlobalMemoryStatus(&m);switch(which){case 0:return m.dwTotalPhys;case 1:return m.dwAvailPhys;case 2:return m.dwTotalVirtual;default:return m.dwAvailVirtual;}}
