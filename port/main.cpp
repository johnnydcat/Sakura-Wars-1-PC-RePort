/* Where the program starts: the port's options, the folder the game runs in, then the game's own WinMain.

       ADVcore.exe [-dir FOLDER] [-scale N] [-fullscreen] [-smooth] [-debug] [-unlock] [-scene CCPP] [-stage N] [-var N=V] [-mute]
                   [-background] [-nopad] [-log] [-english]

   -dir         the game's folder (the one with SAKURA1, SAKURA2, SAKURA3, MACRO, MOVIE and SAVE); by default the
                folder this program is in
   -scale N     the window is N times 640x480 (by default the largest that fits the desktop)
   -fullscreen  start full screen (Alt+Enter switches at any time)
   -smooth      smooth scaling rather than sharp pixels
   -debug       the game's debug menu: Tab (or the number pad's /) opens and closes it
   -unlock      opens what the game unlocks as it is played (the title's "long day at the theatre" with its
                minigames, the extras), and saves that in SAVE\\system.dat: once is enough
   -scene CCPP  starts in a script: chapter CC, part PP, as the files of MACRO are named (-scene 0102)
   -stage N     starts in battle N (0 to 26)
   -var N=V     with -scene or -stage: sets the story's variable N to V first (any number of them)
   -mute        no sound
   -background  the game goes on while another window is the active one (for tests)
   -multi       starts though a copy of the game is running already (tests side by side; gamerun.py gives it)
   -nopad       no game pad is read (for a device that Windows takes for one and that pushes the cursor)
   -log         writes port.log in the game's folder
   -english     the English patch: the files of the game folder's ENGLISH folder stand in for the game's own
                (ENGLISH\SAKURA1\TITLE\TITLE1.SPR for SAKURA1\TITLE\TITLE1.SPR), and the movies are subtitled from
                ENGLISH\MOVIE\<name>.srt */
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <stdlib.h>
#include <wchar.h>
#include "port.h"

PortOptions g_port = { 0, 0, 0, 0, 0, 0, -1, -1, 0 };

extern "C" int Port_DebugEnabled(void) { return g_port.debug; }
extern "C" int Port_UnlockEnabled(void) { return g_port.unlock; }
/* the scene or the battle to start in, once (-1: none) */
extern "C" int Port_StartScene(void) { int scene = g_port.scene; g_port.scene = -1; return scene; }
extern "C" int Port_StartStage(void) { int stage = g_port.stage; g_port.stage = -1; return stage; }
extern "C" int Port_NextVar(int* var, int* value)
{
    if (g_port.varCount <= 0) return 0;
    --g_port.varCount;
    *var = g_port.vars[g_port.varCount][0];
    *value = g_port.vars[g_port.varCount][1];
    return 1;
}

/* the game's WinMain (0x43FC00) */
extern "C" int __stdcall func_0043FC00(HINSTANCE instance, HINSTANCE previous, LPSTR commandLine, int show);

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE previous, LPWSTR, int show)
{
    wchar_t folder[MAX_PATH];
    GetModuleFileNameW(0, folder, MAX_PATH);
    if (wchar_t* slash = wcsrchr(folder, L'\\')) *slash = 0;
    int count = 0;
    LPWSTR* args = CommandLineToArgvW(GetCommandLineW(), &count);
    for (int i = 1; args && i < count; ++i) {
        if (!wcscmp(args[i], L"-dir") && i + 1 < count) wcsncpy_s(folder, args[++i], _TRUNCATE);
        else if (!wcscmp(args[i], L"-scale") && i + 1 < count) g_port.scale = _wtoi(args[++i]);
        else if (!wcscmp(args[i], L"-fullscreen")) g_port.fullscreen = 1;
        else if (!wcscmp(args[i], L"-smooth")) g_port.smooth = 1;
        else if (!wcscmp(args[i], L"-debug")) g_port.debug = 1;
        else if (!wcscmp(args[i], L"-background")) g_port.background = 1;
        else if (!wcscmp(args[i], L"-unlock")) g_port.unlock = 1;
        else if (!wcscmp(args[i], L"-mute")) g_port.mute = 1;
        else if (!wcscmp(args[i], L"-nopad")) g_port.nopad = 1;
        else if (!wcscmp(args[i], L"-multi")) g_port.multi = 1;
        else if (!wcscmp(args[i], L"-english")) g_port.english = 1;
        else if (!wcscmp(args[i], L"-scene") && i + 1 < count) { int n = _wtoi(args[++i]); g_port.scene = (n / 100) << 8 | n % 100; }
        else if (!wcscmp(args[i], L"-stage") && i + 1 < count) g_port.stage = _wtoi(args[++i]);
        else if (!wcscmp(args[i], L"-var") && i + 1 < count) {
            const wchar_t* text = args[++i];
            const wchar_t* equals = wcschr(text, L'=');
            if (equals && g_port.varCount < 64) {
                g_port.vars[g_port.varCount][0] = _wtoi(text);
                g_port.vars[g_port.varCount][1] = _wtoi(equals + 1);
                ++g_port.varCount;
            }
        }
    }
    if (!SetCurrentDirectoryW(folder)) {
        MessageBoxW(0, folder, L"Sakura Wars: no such folder", MB_ICONERROR);
        return 1;
    }
    SetProcessDPIAware();   /* the window's pixels are the screen's */
    timeBeginPeriod(1);     /* Sleep(1) and the game's clock in milliseconds */
    PortLog("started in %ls\n", folder);
    char none[1] = "";
    if (g_port.background) show = SW_SHOWNOACTIVATE;   /* (a test's window doesn't take the keyboard) */
    int result = func_0043FC00(instance, previous, none, show);
    timeEndPeriod(1);
    return result;
}
