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
    char path[MAX_PATH];   /* the English table's file */
    bool tried;            /* read, or found missing: not asked for again */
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

/* The game has loaded a message table from `name` (a path in its folder): the English one that goes with it is
   remembered, and read when a message is first asked for in English. So the language can be changed in the
   middle of a scene: its next message is in the other language. */
extern "C" void Port_EnglishTable(const char* name, const void* table)
{
    if (!table) return;
    Table* t = 0;
    for (int i = 0; i < 4; ++i) if (s_tables[i].game == table) t = &s_tables[i];
    if (!t) t = &s_tables[s_next++ & 3];
    free(t->data);
    t->data = 0; t->count = 0; t->game = table; t->tried = false;
    wsprintfA(t->path, "ENGLISH\\%.200s", name);
    for (char* end = t->path + lstrlenA(t->path); end > t->path && end[-1] == ' '; ) *--end = 0;
}

static void ReadTable(Table* t)
{
    t->tried = true;
    t->data = ReadFile(t->path, &t->size);
    if (!t->data) { PortLog("English: no %s\n", t->path); return; }
    if (t->size < 12 || memcmp(t->data, "SW1E", 4) || Long(t->data + 4) != 1 || Long(t->data + 8) > (t->size - 12) / 8) {
        PortLog("English: %s is not an English table\n", t->path);
        free(t->data); t->data = 0;
        return;
    }
    t->count = Long(t->data + 8);
    PortLog("English: %s, %u messages\n", t->path, t->count);
}

/* The English text of message `id` of the game's table, or 0. */
extern "C" const char* Port_EnglishMessage(const void* table, int id)
{
    if (!g_port.english) return 0;
    for (int i = 0; i < 4; ++i) {
        Table* t = &s_tables[i];
        if (t->game != table) continue;
        if (!t->tried) ReadTable(t);
        if (!t->data) continue;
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

/* The program's own strings (menus, the save screens, the minigames' talk): ENGLISH\STRINGS.TXT gives an English
   text for a Japanese one, and whatever the game draws that is exactly such a string is drawn as its English
   (port/win.cpp asks here before it converts a text). The file is UTF-8, a pair of lines for a string:

       [the Japanese string]
       =[the English one]

   The text is what stands between the first [ and the last ] (so that spaces at its ends show: the game centres
   with them), \n in it a new line (\r and \t likewise) and \\ a backslash. Other lines, and a pair with nothing in its English, are
   passed over. The game reckons a string's place from its Japanese text, 12 pixels a byte: an English text of as
   many letters as the Japanese has bytes stands where it stood. */
struct String {
    char* japanese;      /* code page 932, as the game has it */
    int bytes;
    wchar_t* english;
    int length;
    char* narrow;        /* the English in Windows-1252, for a minigame's text (made when first asked for) */
};
static String* s_strings;
static int s_stringCount;
static bool s_stringsRead;

static wchar_t* Bracketed(const char* line, const char* end, int* length)
{
    const char* open = (const char*)memchr(line, '[', end - line);
    const char* close = end;
    while (close > line && close[-1] != ']') --close;
    if (!open || close - 1 <= open) return 0;
    ++open; --close;
    wchar_t* wide = (wchar_t*)malloc((close - open + 1) * sizeof(wchar_t));
    int n = MultiByteToWideChar(CP_UTF8, 0, open, (int)(close - open), wide, (int)(close - open));
    int out = 0;
    for (int i = 0; i < n; ++i) {
        if (wide[i] == L'\\' && i + 1 < n) { ++i; wide[out++] = wide[i] == L'n' ? L'\n' : wide[i] == L'r' ? L'\r' : wide[i] == L't' ? L'\t' : wide[i]; }
        else wide[out++] = wide[i];
    }
    wide[out] = 0;
    *length = out;
    return wide;
}

static int __cdecl CompareStrings(const void* a, const void* b)
{
    const String* x = (const String*)a; const String* y = (const String*)b;
    int r = memcmp(x->japanese, y->japanese, x->bytes < y->bytes ? x->bytes : y->bytes);
    return r ? r : x->bytes - y->bytes;
}

static void ReadStrings()
{
    s_stringsRead = true;
    unsigned size = 0;
    char* data = (char*)ReadFile("ENGLISH\\STRINGS.TXT", &size);
    if (!data) { PortLog("English: no ENGLISH\\STRINGS.TXT\n"); return; }
    int lines = 1;
    for (unsigned i = 0; i < size; ++i) if (data[i] == '\n') ++lines;
    s_strings = (String*)calloc(lines / 2 + 1, sizeof(String));
    wchar_t* japanese = 0;
    int japaneseLength = 0;
    for (char* line = data; line < data + size; ) {
        char* end = (char*)memchr(line, '\n', data + size - line);
        if (!end) end = data + size;
        char* stop = end;
        if (stop > line && stop[-1] == '\r') --stop;
        if (*line == '[') { free(japanese); japanese = Bracketed(line, stop, &japaneseLength); }
        else if (*line == '=' && japanese) {
            int length = 0;
            wchar_t* english = Bracketed(line, stop, &length);
            if (english && length) {
                String* s = &s_strings[s_stringCount++];
                s->japanese = (char*)malloc(japaneseLength * 2 + 1);
                s->bytes = WideCharToMultiByte(932, 0, japanese, japaneseLength, s->japanese, japaneseLength * 2, 0, 0);
                s->english = english; s->length = length;
            } else free(english);
            free(japanese); japanese = 0;
        }
        line = end + 1;
    }
    free(japanese);
    free(data);
    qsort(s_strings, s_stringCount, sizeof(String), CompareStrings);
    PortLog("English: ENGLISH\\STRINGS.TXT, %d strings\n", s_stringCount);
}

static String* FindString(const char* text, int count)
{
    if (!g_port.english || !text) return 0;
    if (!s_stringsRead) ReadStrings();
    if (!s_stringCount) return 0;
    String key;
    key.japanese = (char*)text; key.bytes = count < 0 ? lstrlenA(text) : count;
    return (String*)bsearch(&key, s_strings, s_stringCount, sizeof(String), CompareStrings);
}

/* Lines the game builds from pieces (wsprintf: the trust panel's numbers). The built line is in no list, but its
   format and its pieces are strings of the program, so they are in STRINGS.TXT: the game tells here what it built
   and of what, the English line is built the same way (each %s of the format's English is the next piece's
   English; a format or a piece without English is taken as it is), and is then the built line's English as if
   it had been listed. Nothing is remembered if neither the format nor a piece has English. */
struct Built {
    char* japanese;
    int bytes;
    wchar_t* english;
    int length;
};
static Built* s_built;
static int s_builtCount;
enum { BUILT_MOST = 1024 };

static Built* FindBuilt(const char* text, int count)
{
    if (count < 0) count = lstrlenA(text);
    for (int i = 0; i < s_builtCount; ++i)
        if (s_built[i].bytes == count && !memcmp(s_built[i].japanese, text, count)) return &s_built[i];
    return 0;
}

extern "C" void Port_EnglishBuilt(const char* built, const char* format, const char* a, const char* b, const char* c)
{
    if (!g_port.english || !built || !format || !*built || FindBuilt(built, -1) || s_builtCount >= BUILT_MOST) return;
    const char* pieces[3] = { a, b, c };
    const String* english[3];
    const String* whole = FindString(format, -1);
    bool any = whole != 0;
    for (int i = 0; i < 3; ++i) { english[i] = pieces[i] ? FindString(pieces[i], -1) : 0; any = any || english[i]; }
    if (!any) return;
    wchar_t pattern[256], line[512];
    int patternLength = 0, length = 0, next = 0;
    const wchar_t* from = whole ? whole->english : PortWide(format, -1, &patternLength);
    if (whole) patternLength = whole->length;
    if (patternLength > 255) patternLength = 255;
    memcpy(pattern, from, patternLength * sizeof(wchar_t));
    for (int i = 0; i < patternLength && length < 500; ++i) {
        if (pattern[i] != L'%' || i + 1 >= patternLength) { line[length++] = pattern[i]; continue; }
        ++i;
        if (pattern[i] != L's') { line[length++] = pattern[i]; continue; }   /* (%%: a percent sign) */
        if (next >= 3 || !pieces[next]) { ++next; continue; }
        int pieceLength = 0;
        const wchar_t* piece = english[next] ? english[next]->english : PortWide(pieces[next], -1, &pieceLength);
        if (english[next]) pieceLength = english[next]->length;
        for (int k = 0; k < pieceLength && length < 500; ++k) line[length++] = piece[k];
        ++next;
    }
    line[length] = 0;
    if (!s_built) s_built = (Built*)calloc(BUILT_MOST, sizeof(Built));
    if (!s_built) return;
    Built* entry = &s_built[s_builtCount];
    entry->bytes = lstrlenA(built);
    entry->japanese = (char*)malloc(entry->bytes + 1);
    entry->english = (wchar_t*)malloc((length + 1) * sizeof(wchar_t));
    if (!entry->japanese || !entry->english) return;
    memcpy(entry->japanese, built, entry->bytes + 1);
    memcpy(entry->english, line, (length + 1) * sizeof(wchar_t));
    entry->length = length;
    ++s_builtCount;
}

/* The English for a text the game draws (count bytes, -1: to its zero), or 0. */
const wchar_t* PortEnglishString(const char* text, int count, int* length)
{
    /* A single character is not looked up: the game draws its messages a character a call, and one of a message
       still in Japanese would be taken for a program string of that one character. (Such a string's English is
       still a piece of a built line: above.) */
    if (text && (count < 0 ? lstrlenA(text) : count) <= 2) return 0;
    const String* found = FindString(text, count);
    if (found) {
        if (length) *length = found->length;
        return found->english;
    }
    const Built* built = g_port.english && text && s_builtCount ? FindBuilt(text, count) : 0;
    if (!built) return 0;
    if (length) *length = built->length;
    return built->english;
}

/* A place too narrow for its English: the game says how wide the place is that the texts drawn from now on stand
   in (0: no more), and an English text wider than that is drawn with narrower letters (port/win.cpp). The
   Japanese text is never touched. */
static int s_fit;

extern "C" void Port_EnglishFit(int width) { s_fit = width; }
int PortEnglishFitWidth() { return g_port.english ? s_fit : 0; }

/* The minigames' talk. A minigame draws its text itself, a character a step (MgUpdateText), each in a place of 28
   pixels, a line 32 below the last: the port's strings never see the whole. So the game asks here for the English
   of a text before it prints it (MgPrintf's format, and the pieces the lost children minigame builds its lines of),
   and gets it in Windows-1252 with the sign 1, 1 after its leading \r or \t (a piece without those, a name or a
   colour, has no sign: it goes into a text that has one). MgUpdateText then tells the sign (English from here on)
   and a \r (the box is cleared: the game's own text again), and has an English character drawn here: the
   choices' font, 12 pixels a letter, a line 24 below the last, so that four English lines take what three
   Japanese ones took. */
static bool s_minigameEnglish;

extern "C" const char* Port_MinigameText(const char* text)
{
    String* found = FindString(text, -1);
    if (!found) return text;
    if (!found->narrow) {
        char* narrow = (char*)malloc(found->length + 3);
        int lead = 0, at = 0;
        while (lead < found->length && (found->english[lead] == L'\r' || found->english[lead] == L'\t')) narrow[at++] = (char)found->english[lead++];
        if (lead) { narrow[at++] = 1; narrow[at++] = 1; }
        for (int i = lead; i < found->length; ++i) {
            wchar_t c = found->english[i];
            char one = '?';
            if (c == 0x2026) one = (char)0x85;
            else if (c < 0x80) one = (char)c;
            else if (WideCharToMultiByte(1252, 0, &c, 1, &one, 1, 0, 0) != 1) one = '?';
            narrow[at++] = one;
        }
        narrow[at] = 0;
        found->narrow = narrow;
    }
    return found->narrow;
}

extern "C" void Port_MinigameMark(int english) { s_minigameEnglish = english != 0; }
extern "C" int Port_MinigameLine(int line) { return s_minigameEnglish ? 24 : line; }

/* Draws a character of a minigame's text if the text is English there: 1, and the place is 12 pixels on. */
extern "C" int Port_MinigameChar(int dc, int x, int y, int c)
{
    if (!s_minigameEnglish || !Font(1)) return 0;
    HDC hdc = (HDC)(INT_PTR)dc;
    HGDIOBJ old = SelectObject(hdc, Font(1));
    char one = (char)c;
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, 0xc0c0c0);
    PortEnglishOut(hdc, x + 1, y + 1, &one, 1, 24, 0);
    SetTextColor(hdc, 0x0f0f0f);
    PortEnglishOut(hdc, x, y, &one, 1, 24, 0);
    SelectObject(hdc, old);
    return 1;
}
