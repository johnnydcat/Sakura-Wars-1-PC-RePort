/* Where the program starts: the port's options, the folder the game runs in, then the game's own WinMain.

       ADVcore.exe [-dir FOLDER] [-scale N] [-fullscreen] [-smooth] [-debug] [-unlock] [-background] [-log]

   -dir         the game's folder (the one with SAKURA1, SAKURA2, SAKURA3, MACRO, MOVIE and SAVE); by default the
                folder this program is in
   -scale N     the window is N times 640x480 (by default the largest that fits the desktop)
   -fullscreen  start full screen (Alt+Enter switches at any time)
   -smooth      smooth scaling rather than sharp pixels
   -debug       the game's debug menu: Tab (or the number pad's /) opens and closes it
   -unlock      opens what the game unlocks as it is played (the title's "long day at the theatre" with its
                minigames, the extras), and saves that in SAVE\\system.dat: once is enough
   -background  the game goes on while another window is the active one (for tests)
   -log         writes port.log in the game's folder */
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <stdlib.h>
#include <wchar.h>
#include "port.h"

PortOptions g_port;

extern "C" int Port_DebugEnabled(void) { return g_port.debug; }
extern "C" int Port_UnlockEnabled(void) { return g_port.unlock; }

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
    }
    if (!SetCurrentDirectoryW(folder)) {
        MessageBoxW(0, folder, L"Sakura Wars: no such folder", MB_ICONERROR);
        return 1;
    }
    SetProcessDPIAware();   /* the window's pixels are the screen's */
    timeBeginPeriod(1);     /* Sleep(1) and the game's clock in milliseconds */
    PortLog("started in %ls\n", folder);
    char none[1] = "";
    int result = func_0043FC00(instance, previous, none, show);
    timeEndPeriod(1);
    return result;
}
