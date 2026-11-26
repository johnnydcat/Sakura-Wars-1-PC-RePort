/* The English patch's files (-english): the game's files replaced, and the movies' subtitles.

   - Replacement files. The game's folder may have an ENGLISH folder that mirrors it: ENGLISH\SAKURA1\TITLE\TITLE1.SPR
     stands in for SAKURA1\TITLE\TITLE1.SPR. PortEnglishPath is the one place that says which file stands in for
     which, and every way the game opens a file to read asks it (compat/port_win.h gives the game's calls to the
     functions here):
       CreateFile    the pictures, the scripts and all other data (text_00414130.cpp's FileOpenPath and
                     FileExistsPath), and a sound's first 2,048 bytes (StreamReadHeader)
       mmioOpen      a sound's data: the music, the voices and the sound effects (text_00411E80.cpp)
       LoadImage     a .BMP picture (LoadBitmapFile)
       the movies    port/movie.cpp
     The rules: only with English on; only a file opened to read; the stand-in must be there; a file of SAVE (the
     saves and the settings) and a disc's DiskN.id are never replaced; an English message table ("SW1E") is not a
     stand-in; a sound the game could not play is not used, and the log says why. Nothing is ever written under
     ENGLISH. Each stand-in is named once in port.log. tools/spr.py makes the .SPR files.
   - Subtitles. ENGLISH\MOVIE\MOVIE000.srt (SubRip, UTF-8) goes with MOVIE\MOVIE000.MPG: port/movie.cpp asks for the
     text at each frame's time and has it drawn over the frame, at the bottom of the movie's part of the screen.
     tools/saturn_film.py makes the .srt files. */
#define PORT_NO_REDIRECT
#include <windows.h>
#include <mmsystem.h>
#include <mmreg.h>
#include <msacm.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "../compat/port_win.h"

/* ------------------------------------------------------------------------------------- replacement files */

namespace {

/* GetLongPathName for a path whose last parts may not be there: the part that is there in its long form */
void LongForm(char* path)
{
    char head[MAX_PATH], tail[MAX_PATH] = "", longer[MAX_PATH], joined[MAX_PATH];
    strcpy_s(head, path);
    for (;;) {
        DWORD length = GetLongPathNameA(head, longer, MAX_PATH);
        if (length && length < MAX_PATH) break;
        char* cut = strrchr(head, '\\');
        if (!cut || cut < head + 3 || strlen(cut) + strlen(tail) >= MAX_PATH) return;
        sprintf_s(joined, "%s%s", cut, tail);
        strcpy_s(tail, joined);
        *cut = 0;
    }
    if (strlen(longer) + strlen(tail) < MAX_PATH) sprintf_s(path, MAX_PATH, "%s%s", longer, tail);
}

/* whether a drive is a CD drive: the game looks for its files on every one ("X:\" and the file's path) */
bool IsDisc(char letter)
{
    static char known[26];   /* 0 not asked yet, 1 a disc, 2 not */
    int n = (letter | 0x20) - 'a';
    if (n < 0 || n > 25) return false;
    if (!known[n]) {
        char root[4] = { letter, ':', '\\', 0 };
        known[n] = GetDriveTypeA(root) == DRIVE_CDROM ? 1 : 2;
    }
    return known[n] == 1;
}

/* A path the game opens -> the file's path in the game's folder ("SAKURA1\TITLE\TITLE1.SPR"), if it is a file
   that can be replaced. The game names a file by that path as it is, after the install folder (".\"), or after a
   CD drive's root ("D:\"); the path is brought to one form first (the case, "/", ".\", "..", a short "NAME~1",
   spaces at the end), so a full path of a file under the game's folder counts as well. */
bool GamePath(const char* path, char* relative)
{
    char full[MAX_PATH], root[MAX_PATH];
    const char* rest = 0;
    DWORD length = GetFullPathNameA(path, MAX_PATH, full, 0);
    DWORD rootLength = GetCurrentDirectoryA(MAX_PATH, root);
    if (length && length < MAX_PATH && rootLength && rootLength < MAX_PATH) {
        if (strchr(full, '~')) LongForm(full);
        if (strchr(root, '~')) LongForm(root);
        rootLength = (DWORD)strlen(root);
        if (rootLength && root[rootLength - 1] == '\\') root[--rootLength] = 0;   /* (a drive's root) */
        if (!_strnicmp(full, root, rootLength) && full[rootLength] == '\\') rest = full + rootLength + 1;
        else if (full[1] == ':' && full[2] == '\\' && IsDisc(full[0])) rest = full + 3;
        else return false;
    } else {
        /* (the folder's path is too long for these functions: a plain relative path is taken as it is) */
        rest = path;
        while (rest[0] == '.' && (rest[1] == '\\' || rest[1] == '/')) rest += 2;
        if (rest[0] == '\\' || rest[0] == '/' || (rest[0] && rest[1] == ':') || strstr(rest, "..")) return false;
    }
    if (!rest[0] || strlen(rest) >= MAX_PATH - 8) return false;
    /* not the game's data: the ENGLISH folder itself, the saves and the settings, a disc's number */
    if (!_strnicmp(rest, "ENGLISH", 7) && (!rest[7] || rest[7] == '\\' || rest[7] == '/')) return false;
    if (!_strnicmp(rest, "SAVE", 4) && (!rest[4] || rest[4] == '\\' || rest[4] == '/')) return false;
    if (!_strnicmp(rest, "Disk", 4) && rest[4] && !_stricmp(rest + 5, ".id")) return false;
    strcpy_s(relative, MAX_PATH, rest);
    return true;
}

/* What a sound must be for the game to play it (text_00411E80.cpp), or 0 when `head`, the file's first `got`
   bytes of `size`, is that:
   - StreamReadHeader reads 2,048 bytes and looks through them, and on past them, for "WAVEfmt " and then for
     "data": both must be there, and "data" must be the data chunk's own name, not four bytes of another chunk;
   - the format goes to DirectSound as it is when it is PCM, and through the ACM when it is not; the game does
     not check that a buffer could be made, and times the sound by the format's bytes a second. */
const char* WaveFault(const BYTE* head, DWORD got, DWORD size, const char* path)
{
    if (strlen(path) >= 128) return "its path is longer than the 127 letters mmioOpen takes";
    if (got < 44 || memcmp(head, "RIFF", 4) || memcmp(head + 8, "WAVEfmt ", 8)) return "it does not start as a RIFF WAVE file with its \"fmt \" chunk first";
    DWORD formatSize = *(const DWORD*)(head + 16);
    if (formatSize < 16 || formatSize > 1024 || 20 + formatSize + 8 > got) return "its \"fmt \" chunk is too short or too long";
    /* the chunks from "fmt " on, to the data's */
    DWORD at = 12, data = 0;
    while (at + 8 <= got) {
        DWORD chunkSize = *(const DWORD*)(head + at + 4);
        if (!memcmp(head + at, "data", 4)) { data = at; break; }
        if (chunkSize > size) break;
        at += 8 + chunkSize + (chunkSize & 1);
    }
    if (!data || data + 16 > got) return "its \"data\" chunk does not start in the first 2,048 bytes";
    for (DWORD i = 20; i < data; ++i)
        if (!memcmp(head + i, "data", 4)) return "the letters \"data\" come before its data chunk (the game would take them for it)";
    DWORD dataLength = *(const DWORD*)(head + data + 4);
    if (!dataLength || data + 8 + dataLength > size) return "its \"data\" chunk is empty or longer than the file";

    WAVEFORMATEX format;
    memset(&format, 0, sizeof(format));
    memcpy(&format, head + 20, min(formatSize, (DWORD)sizeof(format)));
    const WAVEFORMATEX* played = &format;
    WAVEFORMATEX suggested;
    if (format.wFormatTag != WAVE_FORMAT_PCM) {
        /* as the game asks the ACM (StreamOpenAcm): what it would be converted to, and whether it can be */
        if (!format.nAvgBytesPerSec || !format.nBlockAlign) return "its format has no bytes a second or no block size";
        BYTE source[1024 + sizeof(WAVEFORMATEX)];
        memset(source, 0, sizeof(source));
        memcpy(source, head + 20, formatSize);
        memset(&suggested, 0, sizeof(suggested));
        static char text[96];   /* (one caller at a time: Find's lock) */
        BYTE target[1024 + sizeof(WAVEFORMATEX)];
        DWORD room = 0;
        if (acmMetrics(0, ACM_METRIC_MAX_SIZE_FORMAT, &room) || room < sizeof(WAVEFORMATEX) || room > sizeof(target)) room = sizeof(target);
        memset(target, 0, sizeof(target));
        MMRESULT error = acmFormatSuggest(0, (WAVEFORMATEX*)source, (WAVEFORMATEX*)target, room, 0);
        memcpy(&suggested, target, sizeof(suggested));
        if (error) { sprintf_s(text, "Windows' converters (ACM) do not know its format (tag %u, error %u)", format.wFormatTag, error); return text; }
        error = acmStreamOpen(0, 0, (WAVEFORMATEX*)source, &suggested, 0, 0, 0, ACM_STREAMOPENF_QUERY | ACM_STREAMOPENF_NONREALTIME);
        if (error) { sprintf_s(text, "Windows' converters (ACM) can not convert its format (tag %u, error %u)", format.wFormatTag, error); return text; }
        if (suggested.wFormatTag != WAVE_FORMAT_PCM) return "its format is not converted to PCM";
        played = &suggested;
    }
    if (played->nChannels < 1 || played->nChannels > 2) return "it is not mono or stereo";
    if (played->wBitsPerSample != 8 && played->wBitsPerSample != 16) return "it is not of 8 or 16 bits";
    if (played->nSamplesPerSec < 8000 || played->nSamplesPerSec > 48000) return "its rate is not from 8,000 to 48,000 Hz";
    if (played->nBlockAlign != played->nChannels * played->wBitsPerSample / 8
        || played->nAvgBytesPerSec != played->nSamplesPerSec * played->nBlockAlign) return "its block size or its bytes a second do not fit its format";
    return 0;
}

/* The stand-ins looked at so far, by the game's path of each (lower case): whether it can be used, and whether
   the log has named it. A file is looked into once. */
struct Seen {
    Seen* next;
    bool good, logged;
    char path[1];
};
Seen* s_seen[512];
CRITICAL_SECTION s_lock;   /* (the movies and the sound open files on threads of their own) */
bool s_lockMade;

Seen* Look(const char* relative, const char* english)
{
    char key[MAX_PATH];
    unsigned hash = 2166136261u;
    int length = 0;
    for (; relative[length]; ++length) {
        char c = relative[length];
        key[length] = c >= 'A' && c <= 'Z' ? (char)(c + 32) : c == '/' ? '\\' : c;
        hash = (hash ^ (BYTE)key[length]) * 16777619u;
    }
    key[length] = 0;
    Seen** list = &s_seen[hash % 512];
    for (Seen* seen = *list; seen; seen = seen->next) if (!strcmp(seen->path, key)) return seen;

    BYTE head[2048];
    DWORD got = 0;
    HANDLE file = CreateFileA(english, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (file == INVALID_HANDLE_VALUE) return 0;
    DWORD size = GetFileSize(file, 0);
    BOOL read = ReadFile(file, head, sizeof(head), &got, 0);
    CloseHandle(file);
    if (!read) return 0;
    Seen* seen = (Seen*)malloc(sizeof(Seen) + length);
    if (!seen) return 0;
    seen->good = true;
    seen->logged = false;
    memcpy(seen->path, key, length + 1);
    seen->next = *list;
    *list = seen;
    /* An English message table ("SW1E": port/english.cpp) has the path of the game's table it goes with, and is
       not a file of the game's format: the game reads its own, and the port the English beside it. */
    if (got >= 4 && !memcmp(head, "SW1E", 4)) seen->good = false;
    else if ((got >= 12 && !memcmp(head, "RIFF", 4) && !memcmp(head + 8, "WAVE", 4)) || (length > 4 && !strcmp(key + length - 4, ".wav"))) {
        const char* fault = WaveFault(head, got, size, english);
        if (fault) {
            seen->good = false;
            PortLog("english: %s is not used, the game's own sound is played: %s\n", english, fault);
        }
    }
    return seen;
}

/* The stand-in for `path`, if English is on and it has one; `opened`: it is about to be read (the log names it,
   once), not only asked for. */
bool Find(const char* path, char* out, int size, bool opened)
{
    char relative[MAX_PATH];
    if (!g_port.english || !path || !GamePath(path, relative) || (int)strlen(relative) + 9 > size) return false;
    sprintf_s(out, size, "ENGLISH\\%s", relative);
    DWORD attributes = GetFileAttributesA(out);
    if (attributes == INVALID_FILE_ATTRIBUTES || (attributes & FILE_ATTRIBUTE_DIRECTORY)) return false;
    if (!s_lockMade) { InitializeCriticalSection(&s_lock); s_lockMade = true; }
    EnterCriticalSection(&s_lock);
    Seen* seen = Look(relative, out);
    bool good = seen && seen->good;
    if (good && opened && !seen->logged) {
        seen->logged = true;
        PortLog("english: %s\n", out);
    }
    LeaveCriticalSection(&s_lock);
    return good;
}

}

/* the file that stands in for `path`, which is about to be read, when English is on and there is one */
bool PortEnglishPath(const char* path, char* out, int size) { return Find(path, out, size, true); }

extern "C" HANDLE WINAPI Port_CreateFileA(LPCSTR path, DWORD access, DWORD share, LPSECURITY_ATTRIBUTES security,
                                          DWORD creation, DWORD flags, HANDLE model)
{
    char english[MAX_PATH];
    /* (no access asked for: the game only wants to know whether the file is there) */
    if (creation == OPEN_EXISTING && !(access & GENERIC_WRITE) && Find(path, english, MAX_PATH, access != 0)) {
        HANDLE file = CreateFileA(english, access, share, security, creation, flags, model);
        if (file != INVALID_HANDLE_VALUE) return file;
    }
    return CreateFileA(path, access, share, security, creation, flags, model);
}

/* a sound's data (its first bytes were read through CreateFile: both must be of the same file) */
extern "C" HMMIO WINAPI Port_mmioOpenA(LPSTR path, LPMMIOINFO info, DWORD flags)
{
    char english[MAX_PATH];
    const DWORD other = MMIO_WRITE | MMIO_READWRITE | MMIO_CREATE | MMIO_DELETE | MMIO_PARSE | MMIO_EXIST | MMIO_GETTEMP;
    if (!info && !(flags & other) && Find(path, english, MAX_PATH, true)) {
        HMMIO file = mmioOpenA(english, 0, flags);
        if (file) return file;
        PortLog("english: can't open %s: the game's own sound is played\n", english);
    }
    return mmioOpenA(path, info, flags);
}

/* a picture read from a .BMP file */
extern "C" HANDLE WINAPI Port_LoadImageA(HINSTANCE instance, LPCSTR name, UINT type, int width, int height, UINT flags)
{
    char english[MAX_PATH];
    if ((flags & LR_LOADFROMFILE) && !IS_INTRESOURCE(name) && Find(name, english, MAX_PATH, true)) {
        HANDLE image = LoadImageA(instance, english, type, width, height, flags);
        if (image) return image;
        PortLog("english: can't read %s: the game's own picture is shown\n", english);
    }
    return LoadImageA(instance, name, type, width, height, flags);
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
