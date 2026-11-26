/* The English patch's files (-english): pictures redrawn, and the movies' subtitles.

   - Replacement files. The game's folder may have an ENGLISH folder that mirrors it: ENGLISH\SAKURA1\TITLE\TITLE1.SPR
     stands in for SAKURA1\TITLE\TITLE1.SPR. The pictures and the data the game reads go through CreateFile (its sounds, opened with mmioOpen, do not)
     (text_00414130.cpp's FileOpenPath and FileExistsPath; compat/port_win.h gives them Port_CreateFileA): with
     English on, a relative path is looked for under ENGLISH first. Nothing is ever written there, and with English
     off nothing is looked for. tools/spr.py makes the .SPR files.
   - Subtitles. ENGLISH\MOVIE\MOVIE000.srt (SubRip, UTF-8) goes with MOVIE\MOVIE000.MPG: port/movie.cpp asks for the
     text at each frame's time and has it drawn over the frame, at the bottom of the movie's part of the screen.
     tools/saturn_film.py makes the .srt files. */
#define PORT_NO_REDIRECT
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "../compat/port_win.h"

/* the file that stands in for `path` when English is on and there is one */
bool PortEnglishPath(const char* path, char* out, int size)
{
    if (!g_port.english || !path) return false;
    while (path[0] == '.' && (path[1] == '\\' || path[1] == '/')) path += 2;   /* (the install folder is ".\") */
    if (!path[0] || path[0] == '\\' || path[0] == '/' || path[1] == ':') return false;
    if (!_strnicmp(path, "ENGLISH\\", 8) || (int)strlen(path) + 9 > size) return false;
    sprintf_s(out, size, "ENGLISH\\%s", path);
    DWORD attributes = GetFileAttributesA(out);
    return attributes != INVALID_FILE_ATTRIBUTES && !(attributes & FILE_ATTRIBUTE_DIRECTORY);
}

extern "C" HANDLE WINAPI Port_CreateFileA(LPCSTR path, DWORD access, DWORD share, LPSECURITY_ATTRIBUTES security,
                                          DWORD creation, DWORD flags, HANDLE model)
{
    char english[MAX_PATH];
    if (creation == OPEN_EXISTING && !(access & GENERIC_WRITE) && PortEnglishPath(path, english, MAX_PATH)) {
        HANDLE file = CreateFileA(english, access, share, security, creation, flags, model);
        if (file != INVALID_HANDLE_VALUE) {
            /* An English message table ("SW1E": port/english.cpp) has the path of the game's table it goes with,
               and is not a file of the game's format: the game reads its own, and the port the English beside it. */
            char sign[4];
            DWORD got = 0;
            bool table = (access & GENERIC_READ) && !(flags & FILE_FLAG_OVERLAPPED) && ReadFile(file, sign, 4, &got, 0)
                         && got == 4 && !memcmp(sign, "SW1E", 4);
            if (!table) {
                if (access & GENERIC_READ) SetFilePointer(file, 0, 0, FILE_BEGIN);
                if (access) PortLog("english: %s\n", english);
                return file;
            }
            CloseHandle(file);
        }
    }
    return CreateFileA(path, access, share, security, creation, flags, model);
}

/* ------------------------------------------------------------------------------------------------ subtitles */

struct Cue { double start, end; wchar_t* text; };

struct PortSubtitles {
    Cue* cues = 0;
    int count = 0;
    const Cue* shown = 0;        /* the cue the picture below is of */
    HDC dc = 0;
    HBITMAP bitmap = 0, old = 0;
    HFONT font = 0;
    DWORD* pixels = 0;           /* width x height, top row first; KEY where there is no text */
    int width = 0, height = 0;
    int top = 0, bottom = 0;     /* the rows the text takes */
};

static const DWORD KEY = 0x00FF00FF;

static bool ReadTime(const char* text, double* seconds, const char** after)
{
    int h, m, s, ms, used = 0;
    if (sscanf_s(text, " %d:%d:%d%*1[,.]%d%n", &h, &m, &s, &ms, &used) != 4) return false;
    *seconds = h * 3600.0 + m * 60.0 + s + ms / 1000.0;
    *after = text + used;
    return true;
}

/* the subtitles that go with a movie file (0: none, or English is off) */
PortSubtitles* PortSubtitlesOpen(const char* moviePath)
{
    if (!g_port.english || !moviePath) return 0;
    const char* name = moviePath;
    for (const char* p = moviePath; *p; ++p) if (*p == '\\' || *p == '/' || *p == ':') name = p + 1;
    char path[MAX_PATH];
    sprintf_s(path, "ENGLISH\\MOVIE\\%.200s", name);
    char* dot = strrchr(path, '.');
    if (!dot || dot < strrchr(path, '\\')) dot = path + strlen(path);
    strcpy_s(dot, path + MAX_PATH - dot, ".srt");
    FILE* file = 0;
    if (fopen_s(&file, path, "rb") || !file) return 0;
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, 0, SEEK_SET);
    char* text = size >= 0 && size < 16 * 1024 * 1024 ? (char*)malloc(size + 2) : 0;
    size = text ? (long)fread(text, 1, size, file) : 0;
    fclose(file);
    if (!text) return 0;
    text[size] = '\n'; text[size + 1] = 0;
    /* (a zero inside would end the text before its last line's end: a file saved as UTF-16 has them) */
    for (long i = 0; i < size; ++i) if (!text[i]) text[i] = ' ';

    PortSubtitles* subs = new PortSubtitles;
    int room = 0;
    char* line = text;
    if (size >= 3 && !memcmp(line, "\xEF\xBB\xBF", 3)) line += 3;
    while (*line) {
        /* a cue: (its number,) "start --> end", its lines, an empty line */
        char* end = strchr(line, '\n');
        *end = 0;
        const char* arrow = strstr(line, "-->");
        double from, to;
        const char* rest;
        if (!arrow || !ReadTime(line, &from, &rest) || !ReadTime(arrow + 3, &to, &rest)) { line = end + 1; continue; }
        line = end + 1;
        char* body = line;
        char* stop = body;
        while (*line) {
            end = strchr(line, '\n');
            char* last = end;
            while (last > line && (last[-1] == '\r' || last[-1] == ' ')) --last;
            if (last == line) { line = end + 1; break; }
            stop = last;
            line = end + 1;
        }
        *stop = 0;
        /* "\r\n" -> "\n", and <i> and the like left out */
        char* out = body;
        for (char* in = body; *in; ++in) {
            if (*in == '\r') continue;
            if (*in == '<') { char* close = strchr(in, '>'); if (close && close - in < 12) { in = close; continue; } }
            *out++ = *in;
        }
        *out = 0;
        if (subs->count == room) {
            room = room ? room * 2 : 64;
            Cue* more = (Cue*)realloc(subs->cues, room * sizeof(Cue));
            if (!more) break;
            subs->cues = more;
        }
        int length = MultiByteToWideChar(CP_UTF8, 0, body, -1, 0, 0);
        wchar_t* wide = (wchar_t*)malloc((length + 1) * sizeof(wchar_t));
        if (!wide) break;
        MultiByteToWideChar(CP_UTF8, 0, body, -1, wide, length + 1);
        Cue cue = { from, to, wide };
        subs->cues[subs->count++] = cue;
    }
    free(text);
    PortLog("english: %s, %d subtitles\n", path, subs->count);
    if (!subs->count) { PortSubtitlesClose(subs); return 0; }
    return subs;
}

void PortSubtitlesClose(PortSubtitles* subs)
{
    if (!subs) return;
    for (int i = 0; i < subs->count; ++i) free(subs->cues[i].text);
    free(subs->cues);
    if (subs->dc) { SelectObject(subs->dc, subs->old); DeleteDC(subs->dc); }
    if (subs->bitmap) DeleteObject(subs->bitmap);
    if (subs->font) DeleteObject(subs->font);
    delete subs;
}

/* the cue's text as a picture `width` wide: white, edged in black, its lines centred */
static void Render(PortSubtitles* subs, const Cue* cue, int width)
{
    if (!subs->dc || subs->width != width) {
        if (subs->dc) { SelectObject(subs->dc, subs->old); DeleteDC(subs->dc); DeleteObject(subs->bitmap); }
        subs->width = width;
        subs->height = 120;
        BITMAPINFO info;
        memset(&info, 0, sizeof(info));
        info.bmiHeader.biSize = sizeof(info.bmiHeader);
        info.bmiHeader.biWidth = width;
        info.bmiHeader.biHeight = -subs->height;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        subs->dc = CreateCompatibleDC(0);
        subs->bitmap = CreateDIBSection(subs->dc, &info, DIB_RGB_COLORS, (void**)&subs->pixels, 0, 0);
        subs->old = (HBITMAP)SelectObject(subs->dc, subs->bitmap);
        if (!subs->font)
            subs->font = CreateFontW(-20, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, NONANTIALIASED_QUALITY,
                                     VARIABLE_PITCH | FF_SWISS, L"Tahoma");
        SelectObject(subs->dc, subs->font);
        SetBkMode(subs->dc, TRANSPARENT);
    }
    subs->shown = cue;
    subs->top = subs->bottom = 0;
    if (!subs->pixels) return;
    for (int i = 0; i < subs->width * subs->height; ++i) subs->pixels[i] = KEY;
    if (!cue) return;
    const int edge = 2;
    RECT box = { edge + 2, 0, subs->width - edge - 2, subs->height };
    RECT need = box;
    DrawTextW(subs->dc, cue->text, -1, &need, DT_CENTER | DT_WORDBREAK | DT_NOPREFIX | DT_CALCRECT);
    int tall = min((int)(need.bottom - need.top), subs->height - 2 * edge);
    box.top = edge;
    box.bottom = edge + tall;
    SetTextColor(subs->dc, RGB(8, 8, 8));
    for (int dy = -edge; dy <= edge; ++dy)
        for (int dx = -edge; dx <= edge; ++dx) {
            if (!dx && !dy || dx * dx + dy * dy > edge * edge + 1) continue;
            RECT at = { box.left + dx, box.top + dy, box.right + dx, box.bottom + dy };
            DrawTextW(subs->dc, cue->text, -1, &at, DT_CENTER | DT_WORDBREAK | DT_NOPREFIX);
        }
    SetTextColor(subs->dc, RGB(255, 255, 255));
    DrawTextW(subs->dc, cue->text, -1, &box, DT_CENTER | DT_WORDBREAK | DT_NOPREFIX);
    GdiFlush();
    subs->top = 0;
    subs->bottom = min(subs->height, tall + 2 * edge);
}

/* The subtitle at `seconds` drawn on 16-bit (5-6-5) pixels: at the bottom of the rectangle `area` of a picture
   whose first row is `pixels`, its rows `pitch` bytes apart. */
void PortSubtitlesDraw(PortSubtitles* subs, double seconds, void* pixels, int pitch, const RECT* area)
{
    if (!subs) return;
    const Cue* cue = 0;
    for (int i = 0; i < subs->count; ++i)
        if (seconds >= subs->cues[i].start && seconds < subs->cues[i].end) { cue = &subs->cues[i]; break; }
    int width = area->right - area->left;
    if (width < 64) return;
    if (cue != subs->shown || (cue && subs->width != width)) Render(subs, cue, width);
    if (!cue || !subs->pixels) return;
    int tall = subs->bottom - subs->top;
    int y0 = area->bottom - 10 - tall;
    if (y0 < area->top) y0 = area->top;
    for (int y = 0; y < tall && y0 + y < area->bottom; ++y) {
        const DWORD* in = subs->pixels + (size_t)(subs->top + y) * subs->width;
        WORD* out = (WORD*)((BYTE*)pixels + (size_t)(y0 + y) * pitch) + area->left;
        for (int x = 0; x < width; ++x) {
            DWORD c = in[x] & 0xFFFFFF;
            if (c != KEY) out[x] = (WORD)(((c >> 19) & 31) << 11 | ((c >> 10) & 63) << 5 | ((c >> 3) & 31));
        }
    }
}
