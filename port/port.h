/* What the port's own files share. */
#ifndef PORT_H
#define PORT_H
#include <windows.h>

#define GAME_WIDTH 640
#define GAME_HEIGHT 480

/* options: the settings (port/settings.cpp reads them from SAVE\port.ini, and the options' page changes them),
   then what the command line says (port/main.cpp), which counts for this run only */
struct PortOptions {
    int scale;        /* the window's size in game screens; 0: the largest whole number that fits the desktop */
    int fullscreen;   /* the borderless full-screen window */
    int smooth;       /* smooth scaling rather than sharp pixels */
    int debug;        /* the game's debug menu (Tab opens it) */
    int unlock;       /* everything the game unlocks as it is played is unlocked (and saved so) */
    int mute;         /* every sound at no volume */
    int scene;        /* -1, or the script (chapter << 8 | part) to start in */
    int stage;        /* -1, or the battle to start in */
    int minigame;     /* -1, or the minigame to start in and its mode << 8 (-minigame N,MODE: for tests) */
    int vars[64][2];  /* -var N=V: the story's variables to set before -scene or -stage starts */
    int varCount;
    int background;   /* the game goes on when its window isn't the active one */
    int nopad;        /* no game pad is read */
    int multi;        /* a second copy of the game may run (tests side by side) */
    int english;      /* English rather than Japanese (the language setting, -english): the port's own texts, and
                         the game's texts, pictures and subtitles from the ENGLISH folder (port/english.cpp,
                         port/english_assets.cpp) */
    int integer;      /* the picture is a whole number of times the game's screen, where the window has room */
    int remember;     /* the window's place and size are kept for the next run */
    int keepRunning;  /* the game goes on while another program is the active one (the setting; `background` is the tests') */
    int volume;       /* 0..100: every sound's volume, in percent */
    int deadZone;     /* 10..90: how far, in percent, the pad's stick must be pushed to count as a direction */
};
extern PortOptions g_port;

/* the settings (port/settings.cpp) */
enum PortSetting {
    SETTING_FULLSCREEN, SETTING_SCALE, SETTING_SMOOTH, SETTING_INTEGER, SETTING_REMEMBER,
    SETTING_KEEP_RUNNING, SETTING_VOLUME, SETTING_PAD, SETTING_DEAD_ZONE, SETTING_LANGUAGE, SETTING_COUNT
};
/* The settings the option menu's page shows: those before this one. All of them here: with the ENGLISH folder
   the language is a choice (on main, where the game's own text is Japanese only, the language is left out). */
enum { SETTING_PAGE = SETTING_COUNT };
void PortSettingsLoad();                        /* SAVE\port.ini into g_port (before the command line is read) */
int PortSettingGet(int setting);                /* as it is now */
void PortSettingSet(int setting, int value);    /* changes it at once, and writes the file */
void PortSettingStep(int setting, int by);      /* the next (1) or the previous (-1) of its values, around */
void PortSettingKept(int setting, int value);   /* g_port already has it (Alt+Enter): only writes the file */
bool PortSavedWindow(RECT* window);             /* the window's remembered place, if any */
void PortSaveWindow(const RECT& window);

/* the port's own texts, in Japanese and English (port/text.cpp) */
const char* PortText(int text);                 /* in the language set, in code page 932 as the game's strings */

/* the display (port/ddraw.cpp) */
void PortSetFullscreen(bool on);
void PortSetScale(int scale);                   /* the window becomes that many game screens (0: the largest that fits) */
int PortMaxScale();                             /* the largest that fits the window's monitor */
void PortDisplayChanged();                      /* how the picture is put in the window has changed: draw it again */
void PortVolumeChanged();                       /* (port/dsound.cpp) g_port.volume or mute has changed */
void PortSoundFocus(bool active);               /* (port/dsound.cpp) the game's window is the active one or not */
int PortVolume();                               /* 0..100, 0 when muted */
HWND PortWindow();
void PortScreenToGame(POINT* point);      /* a point of the desktop -> the game's 640x480 screen (clamped) */
void PortGameToScreen(POINT* point);
void PortSetCursorHidden(bool hidden);
void PortLog(const char* format, ...);    /* to port.log beside the program, when it was started with -log */

/* input (port/dinput.cpp): keys by scan code (DirectInput's DIK_ numbers: the extended keys from 0x80), mouse
   buttons 0..2; `test`: from a test's messages, kept apart from the user's */
#define PORT_INPUT_MESSAGE L"SW1PortInput"   /* wParam 1: key, lParam scan | down << 16; 2: button, lParam n | down << 16;
                                                3: the cursor, lParam x | y << 16 (the game's 640x480 screen);
                                                4: writes the game's screen to port_shot.bmp in the game's folder;
                                                5: a game pad's button, lParam n | down << 16 (0..9 the buttons,
                                                PORT_PAD_UP.. up, down, left, right) */
void PortKey(int scan, bool down, bool test);
void PortMouseButton(int button, bool down, bool test);
#define PORT_PAD_UP 10
#define PORT_PAD_COUNT 14
void PortPadButton(int button, bool down);   /* a test's pad, beside the real one */
void PortPadChanged();                       /* a device was plugged in or taken out: look for pads again */
void PortInputFocusLost();
void PortSetTestCursor(int x, int y);
bool PortTestCursor(POINT* at);

/* English (port/english.cpp): whether dc has an English font (its line's height, or 0); what a text measures and
   draws as in it */
int PortEnglishFont(HDC dc);
DWORD PortEnglishExtent(const char* text, int count, int line);
void PortEnglishOut(HDC dc, int x, int y, const char* text, int count, int line, int rise);
const wchar_t* PortEnglishString(const char* text, int count, int* length);   /* the English for one of the program's strings, or 0 */
int PortEnglishFitWidth();   /* the width an English text is to fit in now (0: any) */
/* the English patch (port/english_assets.cpp) */
bool PortEnglishPath(const char* path, char* out, int size);   /* the ENGLISH folder's file that stands in for a file the game is about to read, if there is one */
struct PortSubtitles;
PortSubtitles* PortSubtitlesOpen(const char* moviePath);        /* ENGLISH\MOVIE\<name>.srt; 0: none */
void PortSubtitlesClose(PortSubtitles* subtitles);
void PortSubtitlesDraw(PortSubtitles* subtitles, double seconds, void* pixels, int pitch, const RECT* area);

/* code page 932 -> UTF-16 (count: bytes, -1 to the zero); the result is a static buffer good until the next call */
const wchar_t* PortWide(const char* text, int count = -1, int* length = 0);

#endif
