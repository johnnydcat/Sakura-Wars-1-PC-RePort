/* The Windows functions the port answers itself (compat/port_win.h names them to the game's files).

   - Text. The game's strings are Shift-JIS, given to the "A" functions, which read them in the system's code
     page: on a system that isn't Japanese the title, the message boxes and the font's name came out as noise
     (hence the "locale emulator"). Here each goes to its "W" function, converted from code page 932.
   - The mouse. The game reads and sets the cursor in screen pixels and takes the screen for 640x480; these map to
     the game's screen inside the window, whatever its size.
   - The registry. The original looked its install folder up in HKEY_LOCAL_MACHINE\Software\SEGA\SAKURA and
     refused to start without it. The port's install folder is the current folder (port/main.cpp sets it), and
     the "Install Style" is 0: every file on disk, no disc asked for.
   - Time. GetTickCount moves in steps of 15.6 ms, which makes the game's 60 frames a second uneven; the game gets
     the multimedia timer's milliseconds instead. And the game's loop spins while it waits for the next frame:
     PeekMessage sleeps a millisecond when no message waits. */
#define PORT_NO_REDIRECT
#include <windows.h>
#include <mmsystem.h>
#include <string.h>
#include "port.h"
#include "../compat/port_win.h"

static const HKEY FAKE_KEY = (HKEY)(ULONG_PTR)0x53414B55;   /* stands for Software\SEGA\SAKURA */
static const UINT SHIFT_JIS = 932;

const wchar_t* PortWide(const char* text, int count, int* length)
{
    static wchar_t buffers[4][2048];
    static int next;
    wchar_t* out = buffers[next++ & 3];
    int n = 0;
    if (text && count) {
        n = MultiByteToWideChar(SHIFT_JIS, 0, text, count, out, 2047);
        if (n > 0 && count < 0) --n;   /* (the zero was counted) */
        if (n < 0) n = 0;
    }
    out[n] = 0;
    if (length) *length = n;
    return text ? out : 0;
}

extern "C" {

LSTATUS WINAPI Port_RegOpenKeyExA(HKEY root, LPCSTR path, DWORD options, REGSAM access, PHKEY out)
{
    if (root == HKEY_LOCAL_MACHINE && path && !lstrcmpiA(path, "Software\\SEGA\\SAKURA")) { *out = FAKE_KEY; return ERROR_SUCCESS; }
    return RegOpenKeyExA(root, path, options, access, out);
}

LSTATUS WINAPI Port_RegQueryValueExA(HKEY key, LPCSTR name, LPDWORD reserved, LPDWORD type, LPBYTE data, LPDWORD size)
{
    if (key != FAKE_KEY) return RegQueryValueExA(key, name, reserved, type, data, size);
    if (name && !lstrcmpiA(name, "Install Directory")) {
        if (type) *type = REG_SZ;
        if (data && size && *size >= 2) memcpy(data, ".", 2);   /* (the game adds the backslash) */
        if (size) *size = 2;
        return ERROR_SUCCESS;
    }
    if (name && !lstrcmpiA(name, "Install Style")) {
        DWORD style = 0;
        if (type) *type = REG_DWORD;
        if (data && size && *size >= 4) memcpy(data, &style, 4);
        if (size) *size = 4;
        return ERROR_SUCCESS;
    }
    return ERROR_FILE_NOT_FOUND;
}

LSTATUS WINAPI Port_RegCloseKey(HKEY key) { return key == FAKE_KEY ? ERROR_SUCCESS : RegCloseKey(key); }

static POINT s_given = { -1, -1 };   /* what the game was last told the cursor is at */

BOOL WINAPI Port_GetCursorPos(LPPOINT point)
{
    if (PortTestCursor(point)) { s_given = *point; return TRUE; }
    if (!GetCursorPos(point)) return FALSE;
    PortScreenToGame(point);
    s_given = *point;
    return TRUE;
}

/* The game sets the cursor every frame to where it read it (plus what the arrow keys moved it). Setting it to
   where it already is must do nothing: the game's pixel is several of the screen's in a large window, and
   putting the cursor back in the pixel's middle every frame would hold the mouse still. */
BOOL WINAPI Port_SetCursorPos(int x, int y)
{
    POINT test;
    if (PortTestCursor(&test)) { PortSetTestCursor(min(max(x, 0), GAME_WIDTH - 1), min(max(y, 0), GAME_HEIGHT - 1)); return TRUE; }
    if (x == s_given.x && y == s_given.y) return TRUE;
    if (!PortWindow() || GetForegroundWindow() != PortWindow()) return TRUE;
    POINT point = { min(max(x, 0), GAME_WIDTH - 1), min(max(y, 0), GAME_HEIGHT - 1) };
    PortGameToScreen(&point);
    return SetCursorPos(point.x, point.y);
}

/* (to the game, its window's client area is the screen) */
BOOL WINAPI Port_ClientToScreen(HWND, LPPOINT) { return TRUE; }

int WINAPI Port_ShowCursor(BOOL show)
{
    static int count;   /* as ShowCursor's: shown while it isn't negative */
    count += show ? 1 : -1;
    PortSetCursorHidden(count < 0);
    return count;
}

DWORD WINAPI Port_GetTickCount(void) { return timeGetTime(); }

BOOL WINAPI Port_PeekMessageA(LPMSG message, HWND window, UINT first, UINT last, UINT remove)
{
    BOOL found = PeekMessageA(message, window, first, last, remove);
    if (!found) Sleep(1);
    return found;
}

HFONT WINAPI Port_CreateFontIndirectA(const LOGFONTA* font)
{
    LOGFONTW wide;
    memcpy(&wide, font, offsetof(LOGFONTA, lfFaceName));
    MultiByteToWideChar(SHIFT_JIS, 0, font->lfFaceName, -1, wide.lfFaceName, LF_FACESIZE);
    wide.lfFaceName[LF_FACESIZE - 1] = 0;
    /* The game's text is drawn on a colour-keyed surface in 16-bit colour: as in 2003, no smoothing (ClearType's
       coloured edges would show against the key). */
    if (wide.lfQuality == DEFAULT_QUALITY) wide.lfQuality = NONANTIALIASED_QUALITY;
    return CreateFontIndirectW(&wide);
}

LONG WINAPI Port_TabbedTextOutA(HDC dc, int x, int y, LPCSTR text, int count, int tabs, const INT* stops, int origin)
{
    int length;
    const wchar_t* wide = PortWide(text, count, &length);
    return TabbedTextOutW(dc, x, y, wide, length, tabs, stops, origin);
}

DWORD WINAPI Port_GetTabbedTextExtentA(HDC dc, LPCSTR text, int count, int tabs, const INT* stops)
{
    int length;
    const wchar_t* wide = PortWide(text, count, &length);
    return GetTabbedTextExtentW(dc, wide, length, tabs, stops);
}

BOOL WINAPI Port_TextOutA(HDC dc, int x, int y, LPCSTR text, int count)
{
    int length;
    const wchar_t* wide = PortWide(text, count, &length);
    return TextOutW(dc, x, y, wide, length);
}

int WINAPI Port_MessageBoxA(HWND owner, LPCSTR text, LPCSTR caption, UINT type)
{
    PortSetCursorHidden(false);
    return MessageBoxW(owner, PortWide(text), PortWide(caption), type);
}

/* The window is a Unicode one, so its Japanese title shows on any system. */
ATOM WINAPI Port_RegisterClassA(const WNDCLASSA* c)
{
    WNDCLASSW wide;
    wide.style = c->style; wide.lpfnWndProc = c->lpfnWndProc; wide.cbClsExtra = c->cbClsExtra; wide.cbWndExtra = c->cbWndExtra;
    wide.hInstance = c->hInstance; wide.hIcon = c->hIcon; wide.hCursor = c->hCursor; wide.hbrBackground = c->hbrBackground;
    wide.lpszMenuName = 0;
    wide.lpszClassName = PortWide(c->lpszClassName);
    return RegisterClassW(&wide);
}

HWND WINAPI Port_CreateWindowExA(DWORD exStyle, LPCSTR className, LPCSTR title, DWORD style, int x, int y, int width, int height,
                                 HWND parent, HMENU menu, HINSTANCE instance, LPVOID param)
{
    return CreateWindowExW(exStyle, PortWide(className), PortWide(title), style, x, y, width, height, parent, menu, instance, param);
}

HWND WINAPI Port_FindWindowA(LPCSTR className, LPCSTR title) { return FindWindowW(PortWide(className), PortWide(title)); }

LRESULT WINAPI Port_DefWindowProcA(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
{
    return DefWindowProcW(window, message, wparam, lparam);
}

} // extern "C"
