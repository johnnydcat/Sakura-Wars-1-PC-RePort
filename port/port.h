/* What the port's own files share. */
#ifndef PORT_H
#define PORT_H
#include <windows.h>

#define GAME_WIDTH 640
#define GAME_HEIGHT 480

/* options (port/main.cpp reads them from the command line) */
struct PortOptions {
    int scale;        /* the window's size in game screens; 0: the largest whole number that fits the desktop */
    int fullscreen;   /* start in the borderless full-screen window */
    int smooth;       /* smooth scaling rather than sharp pixels */
    int debug;        /* the game's debug menu (Tab opens it) */
    int unlock;       /* everything the game unlocks as it is played is unlocked (and saved so) */
    int mute;         /* every sound at no volume */
    int scene;        /* -1, or the script (chapter << 8 | part) to start in */
    int stage;        /* -1, or the battle to start in */
    int vars[64][2];  /* -var N=V: the story's variables to set before -scene or -stage starts */
    int varCount;
    int background;   /* the game goes on when its window isn't the active one */
    int nopad;        /* no game pad is read */
    int multi;        /* a second copy of the game may run (tests side by side) */
    int english;      /* the English patch: files of the game folder's ENGLISH folder stand in for the game's own,
                         and the movies get subtitles (port/english_assets.cpp) */
};
extern PortOptions g_port;

/* the display (port/ddraw.cpp) */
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

/* the English patch (port/english_assets.cpp) */
bool PortEnglishPath(const char* path, char* out, int size);   /* the ENGLISH folder's file for a file of the game's, if there is one */
struct PortSubtitles;
PortSubtitles* PortSubtitlesOpen(const char* moviePath);        /* ENGLISH\MOVIE\<name>.srt; 0: none */
void PortSubtitlesClose(PortSubtitles* subtitles);
void PortSubtitlesDraw(PortSubtitles* subtitles, double seconds, void* pixels, int pitch, const RECT* area);

/* code page 932 -> UTF-16 (count: bytes, -1 to the zero); the result is a static buffer good until the next call */
const wchar_t* PortWide(const char* text, int count = -1, int* length = 0);

#endif
