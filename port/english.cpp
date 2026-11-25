/* English (-english): the game's text taken from the ENGLISH folder beside its data, which tools/english.py makes
   from the user's own copy of the Saturn fan translation. Nothing of it is in the program.

   - Messages. Beside each message table the game loads (Macro\SSSStbl.bin, Sakura2\Macro\MnnMES.BIN) the port
     loads ENGLISH\<the same path>, if there is one: a table of its own format (below), without the original's
     128 KB limit. The game finds a message in its own table as before, for its voice and lip timing, and then
     asks here for the English text of that number; a message the English table lacks stays Japanese.
   - An English text starts with the bytes 1, 1. The game draws a message two bytes at a time with its 24-point
     font; PutTextChar asks Port_MessageFont, which gives the English message font for such a text. What is drawn
     with that font is Windows-1252, not Shift-JIS, and is drawn here (PortEnglishOut): each character in a cell
     of its own, so that the text is monospaced whatever the font, 0x85 as an ellipsis on the base line.
   - Four lines. The box holds three lines of 24 pixels (72); the translation has up to four lines a message, as
     the Saturn's box had. The English font's line is 18 pixels, for every message: four lines fill the box, and
     the game's own stepping (it moves down by the height the text measures) and its "does it fit" check do the
     rest unchanged.

   The table ("SW1E"): 32-bit little-endian; "SW1E", the version (1), the count; then (number, offset) pairs sorted
   by number, offsets from the file's start; then the texts, each ended by a zero. */
#define PORT_NO_REDIRECT
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "../compat/port_win.h"

enum { LINE = 18, WIDTH = 10, CELL = 12 };   /* the English message font: a line's height, a letter's width, its cell */

struct Table {
    const void* game;      /* the game's table this one goes with */
    unsigned char* data;
    unsigned size;
    unsigned count;
};
static Table s_tables[4];
static int s_next;
static DWORD s_start = GetTickCount();

static unsigned Long(const unsigned char* p) { return p[0] | p[1] << 8 | p[2] << 16 | (unsigned)p[3] << 24; }

static unsigned char* ReadFile(const char* name, unsigned* size)
{
    HANDLE file = CreateFileA(name, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (file == INVALID_HANDLE_VALUE) return 0;
    DWORD length = GetFileSize(file, 0), got = 0;
    unsigned char* data = (unsigned char*)malloc(length + 1);
    if (data && (!::ReadFile(file, data, length, &got, 0) || got != length)) { free(data); data = 0; }
    CloseHandle(file);
    if (data) { data[length] = 0; *size = length; }
    return data;
}

extern "C" int Port_English(void) { return g_port.english; }

/* The game has loaded a message table from `name` (a path in its folder): the English one that goes with it. */
extern "C" void Port_EnglishTable(const char* name, const void* table)
{
    if (!g_port.english || !table) return;
    Table* t = 0;
    for (int i = 0; i < 4; ++i) if (s_tables[i].game == table) t = &s_tables[i];
    if (!t) t = &s_tables[s_next++ & 3];
    free(t->data);
    t->data = 0; t->count = 0; t->game = table;
    char path[MAX_PATH];
    wsprintfA(path, "ENGLISH\\%.200s", name);
    for (char* end = path + lstrlenA(path); end > path && end[-1] == ' '; ) *--end = 0;
    t->data = ReadFile(path, &t->size);
    if (!t->data) { PortLog("English: no %s\n", path); return; }
    if (t->size < 12 || memcmp(t->data, "SW1E", 4) || Long(t->data + 4) != 1 || Long(t->data + 8) > (t->size - 12) / 8) {
        PortLog("English: %s is not an English table\n", path);
        free(t->data); t->data = 0;
        return;
    }
    t->count = Long(t->data + 8);
    PortLog("English: %s, %u messages\n", path, t->count);
}

/* The English text of message `id` of the game's table, or 0. */
extern "C" const char* Port_EnglishMessage(const void* table, int id)
{
    if (!g_port.english) return 0;
    for (int i = 0; i < 4; ++i) {
        const Table* t = &s_tables[i];
        if (t->game != table || !t->data) continue;
        unsigned low = 0, high = t->count;
        while (low < high) {
            unsigned middle = (low + high) / 2, number = Long(t->data + 12 + middle * 8);
            if (number == (unsigned)id) {
                unsigned at = Long(t->data + 16 + middle * 8);
                PortLog("English: message %d at %u ms\n", id, GetTickCount() - s_start);   /* (for tests: which message a picture shows) */
                return at < t->size ? (const char*)t->data + at : 0;
            }
            if (number < (unsigned)id) low = middle + 1; else high = middle;
        }
        return 0;
    }
    return 0;
}

/* The English fonts: the message box's, and the choices' (the game's own size: a choice is a line of the game's
   24, its place reckoned from 12 pixels a character). Asked for as the game asks for its own: MS Gothic, or what
   stands in for it (port/win.cpp). */
static HFONT s_fonts[2];
static const int s_lines[2] = { LINE, 24 }, s_widths[2] = { WIDTH, 12 };

static HFONT Font(int which)
{
    if (!s_fonts[which]) {
        LOGFONTA f;
        memset(&f, 0, sizeof(f));
        f.lfHeight = s_lines[which]; f.lfWidth = s_widths[which]; f.lfWeight = 500; f.lfCharSet = SHIFTJIS_CHARSET;
        f.lfPitchAndFamily = FIXED_PITCH | FF_MODERN;
        lstrcpyA(f.lfFaceName, "\x82\x6c\x82\x72 \x83\x53\x83\x56\x83\x62\x83\x4e");   /* "MS Gothic", as the game names it */
        s_fonts[which] = Port_CreateFontIndirectA(&f);
    }
    return s_fonts[which];
}

/* The font a message's text is drawn with: the game's, or for an English text (1, 1 first) the English one. */
extern "C" int Port_MessageFont(int font, const char* text)
{
    if (!g_port.english || !text || text[0] != 1 || text[1] != 1) return font;
    return Font(0) ? (int)(INT_PTR)Font(0) : font;
}

/* A choice (SELECT, LIPS): the game cuts the message's text into its lines and draws each, two bytes at a time,
   with a font it makes then. The text without its sign; Port_ChoiceFont then gives the font for its lines. */
static bool s_choice;

extern "C" const char* Port_EnglishChoice(const char* text)
{
    s_choice = g_port.english && text && text[0] == 1 && text[1] == 1;
    return s_choice ? text + 2 : text;
}

extern "C" int Port_ChoiceFont(int font) { return s_choice && Font(1) ? (int)(INT_PTR)Font(1) : font; }

/* Whether dc has an English font: its line's height, or 0. */
int PortEnglishFont(HDC dc)
{
    HGDIOBJ font = GetCurrentObject(dc, OBJ_FONT);
    for (int i = 0; i < 2; ++i) if (s_fonts[i] && font == (HGDIOBJ)s_fonts[i]) return s_lines[i];
    return 0;
}

static int Cells(const char* text, int count)
{
    if (count < 0) count = lstrlenA(text);
    int cells = 0;
    for (int i = 0; i < count; ++i) if ((unsigned char)text[i] >= 32) ++cells;
    return cells;
}

/* What an English text measures: its cells, and a line's height. (The sign, 1 1, measures nothing: the game
   takes a text without width for a new line of no height, and goes on.) */
DWORD PortEnglishExtent(const char* text, int count, int line)
{
    int cells = Cells(text, count);
    return cells ? MAKELONG(cells * CELL, line) : 0;
}

/* Draws it: each character in the middle of its cell. `rise` is how much higher the font's letters are to be set
   (a stand-in for MS Gothic: port/win.cpp). With a background (the game draws a text's shadow so, in the surface's
   see-through colour, to wipe the place), the cells are filled first. */
void PortEnglishOut(HDC dc, int x, int y, const char* text, int count, int line, int rise)
{
    if (count < 0) count = lstrlenA(text);
    int cells = Cells(text, count);
    if (!cells) return;
    int mode = GetBkMode(dc);
    COLORREF back = GetBkColor(dc), colour = GetTextColor(dc);
    if (mode == OPAQUE) {
        RECT place = { x, y, x + cells * CELL, y + line };
        ExtTextOutW(dc, x, y, ETO_OPAQUE, &place, L"", 0, 0);
        SetBkMode(dc, TRANSPARENT);
    }
    TEXTMETRICW metrics;
    int base = GetTextMetricsW(dc, &metrics) ? metrics.tmAscent - rise : line - 3;
    for (int i = 0; i < count; ++i) {
        unsigned char c = (unsigned char)text[i];
        if (c < 32) continue;
        if (c == 0x85) {   /* an ellipsis: three dots on the base line, in one cell */
            SetBkColor(dc, colour);
            for (int dot = 0; dot < 3; ++dot) {
                RECT r = { x + 1 + dot * 4, y + base - 2, x + 3 + dot * 4, y + base };
                ExtTextOutW(dc, 0, 0, ETO_OPAQUE, &r, L"", 0, 0);
            }
            SetBkColor(dc, back);
        } else if (c != ' ') {
            wchar_t wide[2] = { c, 0 };
            if (c >= 0x80 && c < 0xA0) MultiByteToWideChar(1252, 0, (const char*)&c, 1, wide, 1);
            SIZE size = { CELL, line };
            GetTextExtentPoint32W(dc, wide, 1, &size);
            TextOutW(dc, x + (CELL - size.cx) / 2, y - rise, wide, 1);
        }
        x += CELL;
    }
    if (mode == OPAQUE) SetBkMode(dc, OPAQUE);
}
