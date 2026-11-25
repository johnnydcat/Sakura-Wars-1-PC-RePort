/* The port's settings: kept in SAVE\port.ini, changed on the options' page (port/menu.cpp) or by a key.

   The file is text, a setting a line, `name = value`; `;` or `#` starts a comment. A line that isn't there or
   can't be read leaves its setting as it was (the default); a number out of range is brought into it.

       language = japanese         japanese, english: the port's own texts
       fullscreen = 0              1: the borderless full-screen window (Alt+Enter)
       scale = auto                the window's size: auto (the largest that fits), or 1 to 8 times 640x480
       smooth = 0                  1: smooth scaling rather than sharp pixels
       stretch = 0                 1: the picture fills the window; 0: it keeps 4:3, with black bars
       integer = 0                 1: the picture is a whole number of times 640x480
       remember_window = 1         the window comes back where, and as large as, it was left
       window = LEFT TOP WIDTH HEIGHT    (written by the port: where it was left)
       run_in_background = 0       1: the game goes on while another program is the active one
       volume = 100                0 to 100
       pad = 1                     0: no game pad is read
       pad_dead_zone = 50          10 to 90: how far the stick must be pushed, in percent

   The command line (port/main.cpp) is read after the file and changes g_port for the run only: what is written
   back is what the file held (s_saved), but for the settings changed on the page or by Alt+Enter.
   A test's run (-background) takes no full screen from the file. */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"

namespace {

const char* const FILE_NAME = "SAVE\\port.ini";

struct Setting {
    const char* name;
    int PortOptions::*field;
    int low, high, standard;
    int step;          /* what left and right change it by */
    bool around;       /* past the last value comes the first */
    bool inverted;     /* the field is the opposite (pad: nopad) */
};

const Setting s_settings[SETTING_COUNT] = {
    /* SETTING_FULLSCREEN   */ { "fullscreen", &PortOptions::fullscreen, 0, 1, 0, 1, true, false },
    /* SETTING_SCALE        */ { "scale", &PortOptions::scale, 0, 8, 0, 1, true, false },
    /* SETTING_SMOOTH       */ { "smooth", &PortOptions::smooth, 0, 1, 0, 1, true, false },
    /* SETTING_STRETCH      */ { "stretch", &PortOptions::stretch, 0, 1, 0, 1, true, false },
    /* SETTING_INTEGER      */ { "integer", &PortOptions::integer, 0, 1, 0, 1, true, false },
    /* SETTING_REMEMBER     */ { "remember_window", &PortOptions::remember, 0, 1, 1, 1, true, false },
    /* SETTING_KEEP_RUNNING */ { "run_in_background", &PortOptions::keepRunning, 0, 1, 0, 1, true, false },
    /* SETTING_VOLUME       */ { "volume", &PortOptions::volume, 0, 100, 100, 10, false, false },
    /* SETTING_PAD          */ { "pad", &PortOptions::nopad, 0, 1, 1, 1, true, true },
    /* SETTING_DEAD_ZONE    */ { "pad_dead_zone", &PortOptions::deadZone, 10, 90, 50, 10, false, false },
    /* SETTING_LANGUAGE     */ { "language", &PortOptions::english, 0, 1, 0, 1, true, false },
};

int s_saved[SETTING_COUNT];   /* what the file holds, or is to hold */
RECT s_window;                /* the window's remembered place (left, top, right, bottom) */
bool s_hasWindow;

int Clamp(const Setting& s, int value) { return value < s.low ? s.low : value > s.high ? s.high : value; }

void Put(int setting, int value)
{
    const Setting& s = s_settings[setting];
    g_port.*s.field = s.inverted ? !value : value;
}

/* a value's text -> its number; false if it is neither a number nor a word that is known */
bool Value(const char* text, int* value)
{
    static const struct { const char* word; int value; } words[] = {
        { "on", 1 }, { "yes", 1 }, { "true", 1 }, { "off", 0 }, { "no", 0 }, { "false", 0 }, { "auto", 0 },
        { "japanese", 0 }, { "ja", 0 }, { "jp", 0 }, { "english", 1 }, { "en", 1 },
    };
    for (size_t i = 0; i < sizeof(words) / sizeof(words[0]); ++i)
        if (!_stricmp(text, words[i].word)) { *value = words[i].value; return true; }
    char* end;
    long n = strtol(text, &end, 10);
    if (end == text) return false;
    while (*end == ' ' || *end == '\t' || *end == '%') ++end;
    if (*end) return false;
    *value = (int)n;
    return true;
}

void Write()
{
    CreateDirectoryA("SAVE", 0);
    char temporary[MAX_PATH];
    sprintf_s(temporary, "%s.tmp", FILE_NAME);
    FILE* f = fopen(temporary, "w");
    if (!f) return;
    fprintf(f, "; Sakura Wars: the port's settings. The options' page writes this file; it can be edited too.\n"
               "; The command line's options count for one run and are not written here.\n\n");
    for (int i = 0; i < SETTING_COUNT; ++i) {
        const Setting& s = s_settings[i];
        if (i == SETTING_LANGUAGE) fprintf(f, "%s = %s\n", s.name, s_saved[i] ? "english" : "japanese");
        else if (i == SETTING_SCALE && !s_saved[i]) fprintf(f, "%s = auto\n", s.name);
        else fprintf(f, "%s = %d\n", s.name, s_saved[i]);
    }
    if (s_hasWindow)
        fprintf(f, "window = %ld %ld %ld %ld\n", s_window.left, s_window.top, s_window.right - s_window.left, s_window.bottom - s_window.top);
    fclose(f);
    MoveFileExA(temporary, FILE_NAME, MOVEFILE_REPLACE_EXISTING);   /* (whole, or as it was) */
}

/* what a change needs done for it to show at once */
void Apply(int setting, int value)
{
    switch (setting) {
    case SETTING_FULLSCREEN: PortSetFullscreen(value != 0); break;
    case SETTING_SCALE: PortSetScale(value); break;
    case SETTING_SMOOTH: case SETTING_STRETCH: case SETTING_INTEGER: PortDisplayChanged(); break;
    case SETTING_VOLUME: PortVolumeChanged(); break;
    case SETTING_PAD: PortPadChanged(); break;
    }
}

} // namespace

void PortSettingsLoad()
{
    for (int i = 0; i < SETTING_COUNT; ++i) s_saved[i] = s_settings[i].standard;
    if (FILE* f = fopen(FILE_NAME, "r")) {
        char line[512];
        while (fgets(line, sizeof(line), f)) {
            line[strcspn(line, ";#\r\n")] = 0;
            char* equals = strchr(line, '=');
            if (!equals) continue;
            *equals = 0;
            char* name = line + strspn(line, " \t");
            char* value = equals + 1 + strspn(equals + 1, " \t");
            for (char* end = name + strlen(name); end > name && (end[-1] == ' ' || end[-1] == '\t'); ) *--end = 0;
            for (char* end = value + strlen(value); end > value && (end[-1] == ' ' || end[-1] == '\t'); ) *--end = 0;
            if (!_stricmp(name, "window")) {
                long x, y, w, h;
                if (sscanf(value, "%ld %ld %ld %ld", &x, &y, &w, &h) == 4 && w >= 160 && h >= 120 && w <= 32000 && h <= 32000) {
                    SetRect(&s_window, x, y, x + w, y + h);
                    s_hasWindow = true;
                }
                continue;
            }
            int number;
            for (int i = 0; i < SETTING_COUNT; ++i)
                if (!_stricmp(name, s_settings[i].name) && Value(value, &number)) s_saved[i] = Clamp(s_settings[i], number);
        }
        fclose(f);
    }
    for (int i = 0; i < SETTING_COUNT; ++i) Put(i, s_saved[i]);
}

int PortSettingGet(int setting)
{
    if (setting < 0 || setting >= SETTING_COUNT) return 0;
    const Setting& s = s_settings[setting];
    int value = g_port.*s.field;
    return s.inverted ? !value : value;
}

void PortSettingKept(int setting, int value)
{
    if (setting < 0 || setting >= SETTING_COUNT) return;
    value = Clamp(s_settings[setting], value);
    if (s_saved[setting] == value) return;
    s_saved[setting] = value;
    Write();
}

void PortSettingSet(int setting, int value)
{
    if (setting < 0 || setting >= SETTING_COUNT) return;
    value = Clamp(s_settings[setting], value);
    Put(setting, value);
    Apply(setting, value);
    PortLog("Setting: %s = %d\n", s_settings[setting].name, value);
    PortSettingKept(setting, value);
}

void PortSettingStep(int setting, int by)
{
    if (setting < 0 || setting >= SETTING_COUNT) return;
    const Setting& s = s_settings[setting];
    int high = setting == SETTING_SCALE ? max(PortMaxScale(), 1) : s.high;
    int value = PortSettingGet(setting);
    if (value > high) value = high;
    value = (value - s.low) / s.step * s.step + s.low + by * s.step;
    if (value > high) value = s.around ? s.low : high;
    if (value < s.low) value = s.around ? high : s.low;
    PortSettingSet(setting, value);
}

bool PortSavedWindow(RECT* window)
{
    if (!s_hasWindow || !g_port.remember) return false;
    *window = s_window;
    return true;
}

void PortSaveWindow(const RECT& window)
{
    if (!g_port.remember || g_port.background) return;   /* (a test's window, placed by the test, isn't the player's) */
    if (s_hasWindow && EqualRect(&s_window, &window)) return;
    s_window = window;
    s_hasWindow = true;
    Write();
}
