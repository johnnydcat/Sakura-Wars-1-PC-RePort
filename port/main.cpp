/* Where the program starts: the port's options, the folder the game runs in, then the game's own WinMain.

       ADVcore.exe [-dir FOLDER] [-scale N] [-fullscreen] [-window] [-smooth] [-english] [-japanese] [-debug] [-unlock]
                   [-scene CCPP] [-stage N] [-var N=V] [-mute] [-background] [-nopad] [-log]

   The settings of SAVE\port.ini (port/settings.cpp) are read first; an option here counts for this run and is not
   written to the file.

   -dir         the game's folder (the one with SAKURA1, SAKURA2, SAKURA3, MACRO, MOVIE and SAVE); by default the
                folder this program is in
   -scale N     the window is N times 640x480 (by default the largest that fits the desktop)
   -fullscreen  start full screen (Alt+Enter switches at any time)
   -window      start in a window, whatever the settings say
   -smooth      smooth scaling rather than sharp pixels
   -english     English (-japanese: Japanese), whatever the language setting says: the port's own texts, and
                the game's from the ENGLISH folder in the game's folder (tools/english.py makes it from
                your own copy of the Saturn fan translation), with its pictures and the movies' subtitles
                (ENGLISH\SAKURA1\TITLE\TITLE1.SPR for SAKURA1\TITLE\TITLE1.SPR, ENGLISH\MOVIE\<name>.srt)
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
   -log         writes port.log in the game's folder */
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <stdlib.h>
#include <wchar.h>
#include "port.h"

PortOptions g_port = { 0, 0, 0, 0, 0, 0, -1, -1, -1 };   /* (the rest 0; PortSettingsLoad sets the settings) */

extern "C" int Port_DebugEnabled(void) { return g_port.debug; }
extern "C" int Port_UnlockEnabled(void) { return g_port.unlock; }
/* the scene or the battle to start in, once (-1: none) */
extern "C" int Port_StartScene(void) { int scene = g_port.scene; g_port.scene = -1; return scene; }
extern "C" int Port_StartStage(void) { int stage = g_port.stage; g_port.stage = -1; return stage; }
extern "C" int Port_StartMinigame(void) { int minigame = g_port.minigame; g_port.minigame = -1; return minigame; }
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
    for (int i = 1; args && i + 1 < count; ++i)
        if (!wcscmp(args[i], L"-dir")) wcsncpy_s(folder, args[++i], _TRUNCATE);
    if (!SetCurrentDirectoryW(folder)) {
        MessageBoxW(0, folder, L"Sakura Wars: no such folder", MB_ICONERROR);
        return 1;
    }
    PortSettingsLoad();   /* SAVE\port.ini; then the command line, for this run */
    bool fullscreen = false;
    for (int i = 1; args && i < count; ++i) {
        if (!wcscmp(args[i], L"-dir") && i + 1 < count) ++i;
        else if (!wcscmp(args[i], L"-scale") && i + 1 < count) { g_port.scale = _wtoi(args[++i]); g_port.remember = 0; }
        else if (!wcscmp(args[i], L"-fullscreen")) fullscreen = true, g_port.fullscreen = 1;
        else if (!wcscmp(args[i], L"-window")) g_port.fullscreen = 0;
        else if (!wcscmp(args[i], L"-smooth")) g_port.smooth = 1;
        else if (!wcscmp(args[i], L"-english")) g_port.english = 1;
        else if (!wcscmp(args[i], L"-japanese")) g_port.english = 0;
        else if (!wcscmp(args[i], L"-debug")) g_port.debug = 1;
        else if (!wcscmp(args[i], L"-background")) g_port.background = 1;
        else if (!wcscmp(args[i], L"-unlock")) g_port.unlock = 1;
        else if (!wcscmp(args[i], L"-mute")) g_port.mute = 1;
        else if (!wcscmp(args[i], L"-nopad")) g_port.nopad = 1;
        else if (!wcscmp(args[i], L"-multi")) g_port.multi = 1;
        else if (!wcscmp(args[i], L"-scene") && i + 1 < count) { int n = _wtoi(args[++i]); g_port.scene = (n / 100) << 8 | n % 100; }
        else if (!wcscmp(args[i], L"-stage") && i + 1 < count) g_port.stage = _wtoi(args[++i]);
        else if (!wcscmp(args[i], L"-minigame") && i + 1 < count) {   /* N, or N,MODE (the mode in the bits above 8) */
            const wchar_t* mode = wcschr(args[++i], L',');
            g_port.minigame = (_wtoi(args[i]) & 255) | (mode ? _wtoi(mode + 1) << 8 : 0);
        }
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
    if (g_port.background && !fullscreen) g_port.fullscreen = 0;   /* (a test's window takes the screen only if told to) */
    SetProcessDPIAware();   /* the window's pixels are the screen's */
    timeBeginPeriod(1);     /* Sleep(1) and the game's clock in milliseconds */
    PortLog("started in %ls\n", folder);
    char none[1] = "";
    if (g_port.background) show = SW_SHOWNOACTIVATE;   /* (a test's window doesn't take the keyboard) */
    int result = func_0043FC00(instance, previous, none, show);
    timeEndPeriod(1);
    return result;
}
