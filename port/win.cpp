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

/* A text the game draws, in UTF-16: its English if -english has one for it (port/english.cpp), else as it is.
   An English text that is to fit a width (PortEnglishFitWidth: the trust panel's) and is wider gets a narrower
   font: the one in dc with its letters' width cut down, selected into dc; *wider is then the font to put back
   (Restore), else 0. */
static const wchar_t* Drawn(HDC dc, const char* text, int count, int* length, HGDIOBJ* wider)
{
    *wider = 0;
    const wchar_t* english = PortEnglishString(text, count, length);
    if (!english) return PortWide(text, count, length);
    int fit = PortEnglishFitWidth();
    SIZE size = { 0, 0 };
    if (!fit || *length <= 0 || !GetTextExtentPoint32W(dc, english, *length, &size) || size.cx <= fit) return english;
    static struct { HGDIOBJ from; int width; HFONT font; } made[16];
    static int next;
    HGDIOBJ font = GetCurrentObject(dc, OBJ_FONT);
    LOGFONTW ask;
    TEXTMETRICW metrics;
    if (!GetObjectW(font, sizeof(ask), &ask) || !GetTextMetricsW(dc, &metrics)) return english;
    /* (the letters are of one width: a line of that many fits when each is this wide) */
    for (int width = metrics.tmAveCharWidth * fit / size.cx; width >= 4; --width) {
        HFONT narrow = 0;
        for (int i = 0; i < 16; ++i) if (made[i].from == font && made[i].width == width) narrow = made[i].font;
        if (!narrow) {
            ask.lfWidth = width;
            narrow = CreateFontIndirectW(&ask);
            if (!narrow) break;
            int at = next++ & 15;
            if (made[at].font) DeleteObject(made[at].font);
            made[at].from = font; made[at].width = width; made[at].font = narrow;
        }
        HGDIOBJ old = SelectObject(dc, narrow);
        if (!*wider) *wider = old;
        if (GetTextExtentPoint32W(dc, english, *length, &size) && size.cx <= fit) break;
    }
    return english;
}

static void Restore(HDC dc, HGDIOBJ wider) { if (wider) SelectObject(dc, wider); }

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

/* What the font measures: the part of its line it keeps for spacing above the letters (MS Gothic: none); and,
   if asked, its "average character's width" (what a font is asked for by) and a Japanese character's. */
static int Leading(HFONT font, int* average = 0, int* full = 0)
{
    HDC dc = CreateCompatibleDC(0);
    HGDIOBJ old = SelectObject(dc, font);
    TEXTMETRICW metrics;
    SIZE size = { 0, 0 };
    int leading = 0;
    if (GetTextMetricsW(dc, &metrics)) {
        leading = metrics.tmInternalLeading;
        if (average) *average = metrics.tmAveCharWidth;
    }
    if (full && GetTextExtentPoint32W(dc, L"\x3042", 1, &size)) *full = size.cx;
    SelectObject(dc, old);
    DeleteDC(dc);
    return leading;
}

static int CALLBACK FontFound(const LOGFONTW*, const TEXTMETRICW*, DWORD, LPARAM found)
{
    *(bool*)found = true;
    return 0;
}

static bool Installed(const wchar_t* face)
{
    LOGFONTW ask;
    memset(&ask, 0, sizeof(ask));
    ask.lfCharSet = DEFAULT_CHARSET;
    lstrcpynW(ask.lfFaceName, face, LF_FACESIZE);
    bool found = false;
    HDC dc = CreateCompatibleDC(0);
    EnumFontFamiliesExW(dc, &ask, FontFound, (LPARAM)&found, 0);
    DeleteDC(dc);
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
    HFONT made = CreateFontIndirectW(&wide);
    /* The game names its font, MS Gothic, by the height of a line (24) and half a character's width (12). In MS
       Gothic the letters fill the line, so they are 24 high, and every half-width character (a space, a digit) is
       half a Japanese one: the game centres its menus with spaces. Where MS Gothic isn't (Wine), the font that
       stands in may keep part of its line for spacing (Noto Sans CJK: a third), so that the letters come out that
       much smaller, and may give each character a width of its own. A font that keeps none of its line (IPA
       Gothic, standing in) is taken as it is. Otherwise:
       - a font of fixed width is looked for by name, in the order of how like MS Gothic they are;
       - it, or failing one the stand-in, is asked for by the height of its letters. Its lines are then taller
         than the game reckons with: StandIn (below) has the text functions answer for that;
       - and by the width that makes a Japanese character twice the width the game names (fonts differ in what
         they call their average width: for some it is the Japanese character's, for some half of it).
       With MS Gothic there, nothing of this happens. */
    if (made && wide.lfHeight > 0 && Leading(made) > 0) {
        static const wchar_t* const like[] = {
            L"IPAGothic", L"IPA\x30b4\x30b7\x30c3\x30af", L"TakaoGothic", L"VL Gothic", L"VL \x30b4\x30b7\x30c3\x30af",
            L"Sazanami Gothic", L"Kochi Gothic", L"Noto Sans Mono CJK JP", L"Source Han Code JP", L"Source Han Mono",
        };
        DeleteObject(made);
        LOGFONTW ask = wide;
        ask.lfWidth = 0;
        for (int i = 0; i < (int)(sizeof(like) / sizeof(like[0])); ++i) {
            if (!Installed(like[i])) continue;
            lstrcpynW(ask.lfFaceName, like[i], LF_FACESIZE);
            ask.lfPitchAndFamily = FIXED_PITCH | FF_MODERN;
            PortLog("Font: %ls stands in for MS Gothic\n", like[i]);
            break;
        }
        made = CreateFontIndirectW(&ask);
        if (made && Leading(made) > 0) {
            DeleteObject(made);
            ask.lfHeight = -ask.lfHeight;
            made = CreateFontIndirectW(&ask);
        }
        int average = 0, full = 0;
        if (made && wide.lfWidth > 0) Leading(made, &average, &full);
        if (average > 0 && full > 0 && full != wide.lfWidth * 2) {
            DeleteObject(made);
            ask.lfWidth = (average * wide.lfWidth * 2 + full / 2) / full;
            made = CreateFontIndirectW(&ask);
        }
    }
    return made;
}

/* Whether the font in dc is one Port_CreateFontIndirectA asked for again by its letters' height (a stand-in for
   MS Gothic; the game's own requests are all by the line's height, which is positive): the line's height the
   game wanted, or 0. *shift is how much lower the stand-in sets its letters in its line than MS Gothic, whose
   line is 220/256 above the base line: the game's places for text are MS Gothic's. */
static int StandIn(HDC dc, int* shift)
{
    LOGFONTW font;
    TEXTMETRICW metrics;
    *shift = 0;
    if (!GetObjectW(GetCurrentObject(dc, OBJ_FONT), sizeof(font), &font) || font.lfHeight >= 0) return 0;
    if (GetTextMetricsW(dc, &metrics)) *shift = metrics.tmAscent - (-font.lfHeight * 220 + 128) / 256;
    return -font.lfHeight;
}

/* Text drawn with a background (the game draws each character's shadow so, in the surface's see-through colour,
   which wipes the character's place first): a stand-in's line is taller than the game's, and its background
   would wipe into the lines above and below. The place MS Gothic would have covered is filled instead, and
   the text then drawn without a background. Returns the mode to put back, or 0. */
static int OwnBackground(HDC dc, int x, int y, int width, int height)
{
    if (GetBkMode(dc) != OPAQUE) return 0;
    RECT place = { x, y, x + width, y + height };
    ExtTextOutW(dc, x, y, ETO_OPAQUE, &place, L"", 0, 0);   /* (fills the place with the background colour) */
    SetBkMode(dc, TRANSPARENT);
    return OPAQUE;
}

/* A stand-in's characters are as wide as its own design has them (a third narrower, for some), and a line of them
   would end short of where the game, which places and centres its text by MS Gothic's widths, expects: its menus
   came out left of their middle. So a stand-in's text is drawn a character at a time, each in the middle of the
   place MS Gothic gives it: half the line's height for a byte, the line's height for a Japanese character (two
   bytes). Its width is answered so too. Text with a tab in it is drawn as it is (the game has none). */
static int Cells(const char* text, int count)
{
    if (count < 0) count = lstrlenA(text);
    return count;   /* (a byte a half-width cell: a Japanese character is two of each) */
}

static bool HasTab(const char* text, int count)
{
    if (count < 0) count = lstrlenA(text);
    return memchr(text, '\t', count) != 0;
}

static BOOL DrawInCells(HDC dc, int x, int y, const char* text, int count, int half)
{
    if (count < 0) count = lstrlenA(text);
    BOOL drawn = TRUE;
    for (int i = 0; i < count; ) {
        int bytes = IsDBCSLeadByteEx(932, (BYTE)text[i]) && i + 1 < count ? 2 : 1;
        wchar_t wide[2];
        int n = MultiByteToWideChar(932, 0, text + i, bytes, wide, 2);
        if (n > 0 && wide[0] != L' ') {
            SIZE size = { 0, 0 };
            GetTextExtentPoint32W(dc, wide, n, &size);
            drawn &= TextOutW(dc, x + (half * bytes - size.cx) / 2, y, wide, n);
        }
        x += half * bytes;
        i += bytes;
    }
    return drawn;
}

/* Whether a stand-in's text is to be drawn in MS Gothic's cells: the game's own text, without a tab. (An English
   string of STRINGS.TXT is drawn as it is: its letters are not the bytes the cells are counted by.) */
static bool InCells(int height, const char* text, int count)
{
    return height && !HasTab(text, count) && !PortEnglishString(text, count, 0);
}

LONG WINAPI Port_TabbedTextOutA(HDC dc, int x, int y, LPCSTR text, int count, int tabs, const INT* stops, int origin)
{
    int length, shift;
    if (int line = PortEnglishFont(dc)) { StandIn(dc, &shift); PortEnglishOut(dc, x, y, text, count, line, shift); return PortEnglishExtent(text, count, line); }
    HGDIOBJ wider;
    const wchar_t* wide = Drawn(dc, text, count, &length, &wider);
    int height = StandIn(dc, &shift);
    if (!height) { LONG drawn = TabbedTextOutW(dc, x, y, wide, length, tabs, stops, origin); Restore(dc, wider); return drawn; }
    if (InCells(height, text, count)) {
        int width = Cells(text, count) * (height / 2);
        int mode = OwnBackground(dc, x, y, width, height);
        DrawInCells(dc, x, y - shift, text, count, height / 2);
        if (mode) SetBkMode(dc, mode);
        Restore(dc, wider);
        return MAKELONG(width, height);
    }
    int mode = OwnBackground(dc, x, y, LOWORD(GetTabbedTextExtentW(dc, wide, length, tabs, stops)), height);
    LONG size = TabbedTextOutW(dc, x, y - shift, wide, length, tabs, stops, origin);
    if (mode) SetBkMode(dc, mode);
    Restore(dc, wider);
    return MAKELONG(LOWORD(size), height);
}

DWORD WINAPI Port_GetTabbedTextExtentA(HDC dc, LPCSTR text, int count, int tabs, const INT* stops)
{
    int length, shift;
    if (int line = PortEnglishFont(dc)) return PortEnglishExtent(text, count, line);
    HGDIOBJ wider;
    const wchar_t* wide = Drawn(dc, text, count, &length, &wider);
    int height = StandIn(dc, &shift);
    if (InCells(height, text, count)) { Restore(dc, wider); return MAKELONG(Cells(text, count) * (height / 2), height); }
    DWORD size = GetTabbedTextExtentW(dc, wide, length, tabs, stops);
    Restore(dc, wider);
    return height ? MAKELONG(LOWORD(size), height) : size;   /* (the game steps down a line by this height) */
}

BOOL WINAPI Port_TextOutA(HDC dc, int x, int y, LPCSTR text, int count)
{
    int length, shift;
    if (int line = PortEnglishFont(dc)) { StandIn(dc, &shift); PortEnglishOut(dc, x, y, text, count, line, shift); return TRUE; }
    HGDIOBJ wider;
    const wchar_t* wide = Drawn(dc, text, count, &length, &wider);
    int height = StandIn(dc, &shift);
    if (!height) { BOOL plain = TextOutW(dc, x, y, wide, length); Restore(dc, wider); return plain; }
    int mode;
    BOOL drawn;
    if (InCells(height, text, count)) {
        mode = OwnBackground(dc, x, y, Cells(text, count) * (height / 2), height);
        drawn = DrawInCells(dc, x, y - shift, text, count, height / 2);
    } else {
        SIZE size = { 0, 0 };
        GetTextExtentPoint32W(dc, wide, length, &size);
        mode = OwnBackground(dc, x, y, size.cx, height);
        drawn = TextOutW(dc, x, y - shift, wide, length);
    }
    if (mode) SetBkMode(dc, mode);
    Restore(dc, wider);
    return drawn;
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

HWND WINAPI Port_FindWindowA(LPCSTR className, LPCSTR title)
{
    if (g_port.multi) return 0;   /* (the game's only use: is a copy of it running already?) */
    return FindWindowW(PortWide(className), PortWide(title));
}

LRESULT WINAPI Port_DefWindowProcA(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
{
    return DefWindowProcW(window, message, wparam, lparam);
}

} // extern "C"
