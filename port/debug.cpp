/* The game's debug output, which the released program compiled to nothing.

   The game's code is full of traces (DebugTrace: "FileIO::FileOpenInst Hit %s", "NEXT CHAPTER = %d" ...) and has a
   whole debug menu that writes its lines with DebugWindowOutput; in the release both end in an empty function.
   The port's versions of those two functions (game/src/text_0040FD60.cpp calls them):

   - the traces go to the debugger (OutputDebugString; tools/gamerun.py prints them) and, with -log, to port.log,
     when the port was started with -debug or -log;
   - the debug menu's lines are drawn on its window with the game's own window text function.

   This file is written against the game: it names the game's functions and globals as the decompilation does,
   and tools/canon.py links them by those names. */
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "port.h"

/* the game's (include/window.h, text_0040D410.cpp) */
struct CDdrawWindow;
extern CDdrawWindow* g_debugWindow;
int DebugMenuIsOpen(void);
unsigned WindowDrawTextEx(CDdrawWindow* w, char* str, int x, int y, int font, unsigned color, unsigned shadow);

static bool Tracing()
{
    static int on = -1;
    if (on < 0) on = g_port.debug || wcsstr(GetCommandLineW(), L"-log") != 0;
    return on != 0;
}

/* The text of a trace (the game's formats are wsprintf's). Some of the game's traces give a format the wrong
   values (a number for a %s): nobody saw, the release printed nothing. Such a trace is its format as it is. */
static void Format(char* text, const char* format, int a, int b, int c, int d)
{
    __try {
        wsprintfA(text, format, a, b, c, d);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        lstrcpynA(text, format, 1000);
        lstrcatA(text, " [bad values]\n");
    }
}

extern "C" void Port_DebugOutput(const char* format, int a, int b, int c, int d)
{
    if (!format || !Tracing()) return;
    char text[1024];
    Format(text, format, a, b, c, d);
    OutputDebugStringA(text);
    PortLog("%s", text);
}

/* a line of a debug window: only the debug menu's has a window to go on */
extern "C" void Port_DebugWindowOutput(const char* window, int x, int y, const char* format, int a, int b, int c, int d)
{
    if (!g_port.debug || !window || !format || strcmp(window, "DB_MenuWindow") || !g_debugWindow || !DebugMenuIsOpen()) return;
    static HFONT font;
    if (!font) {
        LOGFONTW f = { 0 };
        f.lfHeight = 14;
        f.lfWeight = FW_NORMAL;
        f.lfCharSet = SHIFTJIS_CHARSET;
        f.lfQuality = NONANTIALIASED_QUALITY;
        f.lfPitchAndFamily = FIXED_PITCH | FF_MODERN;
        wcscpy_s(f.lfFaceName, L"\xFF2D\xFF33 \x30B4\x30B7\x30C3\x30AF");   /* MS Gothic, by its Japanese name */
        font = CreateFontIndirectW(&f);
    }
    char text[1024];
    Format(text, format, a, b, c, d);
    WindowDrawTextEx(g_debugWindow, text, x, y, (int)font, 0xFFFFFF, 0x202020);
}

/* lstrcmp and lstrcmpi compare by the system's language; the game's strings are Japanese (code page 932). */
extern "C" int WINAPI Port_lstrcmpA(LPCSTR a, LPCSTR b)
{
    const LCID japanese = MAKELCID(MAKELANGID(LANG_JAPANESE, SUBLANG_DEFAULT), SORT_DEFAULT);
    int r = CompareStringA(japanese, 0, a ? a : "", -1, b ? b : "", -1);
    return r ? r - 2 : lstrcmpA(a, b);
}

extern "C" int WINAPI Port_lstrcmpiA(LPCSTR a, LPCSTR b)
{
    const LCID japanese = MAKELCID(MAKELANGID(LANG_JAPANESE, SUBLANG_DEFAULT), SORT_DEFAULT);
    int r = CompareStringA(japanese, NORM_IGNORECASE, a ? a : "", -1, b ? b : "", -1);
    return r ? r - 2 : lstrcmpiA(a, b);
}
