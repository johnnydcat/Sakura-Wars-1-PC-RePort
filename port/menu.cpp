/* The port's settings in the game's own option menu.

   The game's option menu (game/src/text_00437650.cpp: Load, Exit, Quit, the cursor's speed, the voices, the keys,
   the pad, the items) opens from the title's menu, while a message waits (the menu button, or a click on the
   speaker's face) and in a battle. Its last row has one box, the items', with room beside it: the port puts a
   second box there, "settings", which opens a page of the port's settings as the keys' and the pad's boxes open
   theirs. So the settings are wherever the game's options are, and look and work as they do: the game's windows,
   its 24-dot font, its sounds, the keys, the pad and the mouse.

   The page: a setting a row, its value beside it. Up and down choose the row; left and right change the value
   (OK changes it too, to the next); it is changed at once and written to SAVE\port.ini (port/settings.cpp).
   Cancel, the menu button, or OK on the last row go back.

   The pictures are the game's: the main menu's (option.spr's first) has no box for the settings, so one is copied
   from its top row's; the page's is the same picture with one large box made of the cursor speed's (its top, its
   bottom, and a line of its middle drawn out between them).

   This file is written against the game, as port/debug.cpp: it names the game's functions as the decompilation
   does, and tools/canon.py links them by those names. The game calls the Port_Option functions (declared in
   compat/port_pre.h) at the places marked PORT: in text_00437650.cpp. */
#include <windows.h>
#include <ddraw.h>
#include <stdio.h>
#include <string.h>
#include "port.h"
#include "text.h"

/* the game's (include/task.h, window.h, input.h; text_0040C5B0, text_00401000, text_0041B880 ...) */
struct CDdrawWindow;
struct CGameTask {
    CGameTask* prev; CGameTask* next; CGameTask* owner;
    void (*proc)(CGameTask*);   /* run every frame; 0: the task is over */
    char* name;
    void* data; void* data2;    /* (freed with the task) */
};
void StartTask(CGameTask* owner, void (*proc)(CGameTask*), const char* name, void* data, void* data2);
CGameTask* FindTask(const char* name);
CDdrawWindow* WindowOpen(int plane, RECT frame, RECT inner, RECT text, int baseColor, unsigned style);
int WindowClose(CDdrawWindow** window);
int WindowClearSpriteText(CDdrawWindow* w, int i);
int WindowBltToSprite(CDdrawWindow* w, int i, RECT srcRect, RECT dstRect, int src, int colorKey);
unsigned WindowDrawSpriteText(CDdrawWindow* w, int i, char* str, int x, int y, int font, unsigned color, unsigned shadow);
int StartWindowMotion(int window, int x0, int x1, int dx, int y0, int y1, int dy, int mode, int duration);
void SetHandleAutoClear(int* handle);
int GetFont24(void);
int PlaySoundEffect(unsigned n);       /* 1 a window opens, 2 it closes, 3 the cursor moves, 4 a choice is made */
unsigned IsButtonPressed(int button);
int GetCursorX(void);
int GetCursorY(void);
int GetLastCursorX(void);
int GetLastCursorY(void);
void ClearSurface(int surface, int colorKey);
void DrawSpriteOn(int id, int x, int y, int surface, int colorKey);
int GetAnimeUnitSet(int anime);
int GetUnitSetSprId(int set, unsigned i);
IDirectDrawSurface* GetSurface(int surface);

namespace {

enum { BUTTON_OK = 0, BUTTON_CANCEL = 1, BUTTON_MENU = 4, BUTTON_UP = 5, BUTTON_DOWN = 6, BUTTON_LEFT = 7, BUTTON_RIGHT = 8 };
enum { OPTION_NO_ITEMS = 0x10, OPTION_PORT = 7 };   /* (include/option.h) */
const unsigned BLACK = 0x0F0F0F, RED = 0x4040F0, GREY = 0xC0C0C0;   /* the option menu's colours (blue, green, red) */
const int SCRATCH = 12;       /* the surface the game builds its windows' pictures on */

/* The option menu's window on the screen and its picture's parts, in the picture's own dots. */
const RECT FRAME = { 64, 16, 576, 402 }, INNER = { 77, 27, 563, 364 }, PICTURE = { 0, 0, 512, 386 };
const RECT TOP_RIGHT_BOX = { 340, 23, 490, 82 };       /* "quit the game"'s box */
const RECT SETTINGS_BOX = { 340, 283, 490, 342 };      /* the same on the items' row */
const RECT SETTINGS_HIT = { 415, 310, 543, 346 };      /* its inside, on the screen (as the game's own boxes') */
const int SETTINGS_X = 342, SETTINGS_Y = 288, SETTINGS_WIDTH = 120;   /* its label's place, as "quit the game"'s */
const RECT WIDE_TOP = { 22, 88, 490, 117 }, WIDE_LINE = { 22, 116, 490, 117 }, WIDE_BOTTOM = { 22, 117, 490, 147 };   /* the cursor speed's box */
/* the page's one box: as high as the option menu's boxes it covers, whatever the number of rows */
const RECT PAGE_TOP = { 22, 23, 490, 52 }, PAGE_MIDDLE = { 22, 52, 490, 312 }, PAGE_BOTTOM = { 22, 312, 490, 342 };

/* The page's rows: the settings it shows, in their order (SETTING_PAGE of them), then "back". A row's text is
   at ROW_Y + 24 * row in the window's text; on the screen that is 27 + 27 further down. */
const int ROWS = SETTING_PAGE + 1, BACK = SETTING_PAGE;
const int LABEL_X = 28, VALUE_X = 268, ROW_Y = 27, ROW_HEIGHT = 24;
const int s_labels[SETTING_COUNT] = {   /* (by setting) */
    TEXT_DISPLAY, TEXT_WINDOW_SIZE, TEXT_SMOOTH, TEXT_INTEGER, TEXT_REMEMBER, TEXT_BACKGROUND,
    TEXT_VOLUME, TEXT_PAD, TEXT_DEAD_ZONE, TEXT_LANGUAGE
};

CDdrawWindow* s_window;
int s_fade;                   /* the window fading in or out (a handle the game clears when it is done) */
int s_cursor;
bool s_dirty, s_done;
int s_fullscreen;             /* as the page shows it (Alt+Enter changes it under the page) */

void Copy(int surface, const RECT& to, const RECT& from)
{
    IDirectDrawSurface* s = GetSurface(surface);
    RECT d = to, f = from;
    if (s) s->Blt(&d, s, &f, DDBLT_WAIT, 0);
}

/* a setting's value as the page shows it */
const char* ValueText(int setting, char* buffer, size_t size)
{
    int value = PortSettingGet(setting);
    switch (setting) {
    case SETTING_FULLSCREEN: return PortText(value ? TEXT_FULLSCREEN : TEXT_WINDOW);
    case SETTING_SCALE:
        if (!value) return PortText(TEXT_AUTO);
        sprintf_s(buffer, size, PortText(TEXT_TIMES), value);
        return buffer;
    case SETTING_KEEP_RUNNING: return PortText(value ? TEXT_RUN : TEXT_PAUSE);
    case SETTING_VOLUME: case SETTING_DEAD_ZONE:
        sprintf_s(buffer, size, "%d%%", value);
        return buffer;
    case SETTING_LANGUAGE: return PortText(value ? TEXT_ENGLISH : TEXT_JAPANESE);
    }
    return PortText(value ? TEXT_ON : TEXT_OFF);
}

void PutText(CDdrawWindow* window, const char* text, int x, int y, unsigned colour)
{
    char copy[128];   /* (the game's function takes a string it may write to) */
    lstrcpynA(copy, text, sizeof(copy));
    WindowDrawSpriteText(window, 0, copy, x, y, GetFont24(), colour, GREY);
}

void OpenWindow(int sprites)
{
    if (!s_window) s_window = WindowOpen(8, FRAME, INNER, INNER, 0xF0F0F0, 0);
    ClearSurface(SCRATCH, 1);
    DrawSpriteOn(GetUnitSetSprId(GetAnimeUnitSet(sprites), 0), 0, 0, SCRATCH, 1);
    Copy(SCRATCH, PAGE_TOP, WIDE_TOP);
    Copy(SCRATCH, PAGE_BOTTOM, WIDE_BOTTOM);
    Copy(SCRATCH, PAGE_MIDDLE, WIDE_LINE);
    WindowBltToSprite(s_window, 1, PICTURE, PICTURE, SCRATCH, 1);
}

void Draw()
{
    if (s_fullscreen != PortSettingGet(SETTING_FULLSCREEN)) s_dirty = true;
    if (!s_dirty) return;
    s_dirty = false;
    s_fullscreen = PortSettingGet(SETTING_FULLSCREEN);
    WindowClearSpriteText(s_window, 0);   /* (the values aren't all as wide) */
    for (int row = 0; row < ROWS; ++row) {
        unsigned colour = row == s_cursor ? RED : BLACK;
        int y = ROW_Y + ROW_HEIGHT * row;
        char buffer[64];
        PutText(s_window, PortText(row == BACK ? TEXT_BACK : s_labels[row]), LABEL_X, y, colour);
        if (row != BACK) PutText(s_window, ValueText(row, buffer, sizeof(buffer)), VALUE_X, y, colour);
    }
}

/* the mouse, when it has moved: the row under it */
void HitTest()
{
    int x = GetCursorX(), y = GetCursorY();
    if (x == GetLastCursorX() && y == GetLastCursorY()) return;
    int left = FRAME.left + 13 + LABEL_X - 8, top = FRAME.top + 11 + ROW_Y;
    if (x < left || x > left + 446 || y < top || y >= top + ROW_HEIGHT * ROWS) return;
    int row = (y - top) / ROW_HEIGHT;
    if (row != s_cursor) { s_cursor = row; s_dirty = true; PlaySoundEffect(3); }
}

void Input()
{
    if (IsButtonPressed(BUTTON_CANCEL) || IsButtonPressed(BUTTON_MENU)) { s_done = true; return; }
    HitTest();
    if (IsButtonPressed(BUTTON_UP)) { PlaySoundEffect(3); s_cursor = (s_cursor + ROWS - 1) % ROWS; s_dirty = true; }
    else if (IsButtonPressed(BUTTON_DOWN)) { PlaySoundEffect(3); s_cursor = (s_cursor + 1) % ROWS; s_dirty = true; }
    else if (s_cursor == BACK) { if (IsButtonPressed(BUTTON_OK)) { PlaySoundEffect(4); s_done = true; } }
    else {
        int by = IsButtonPressed(BUTTON_LEFT) ? -1 : IsButtonPressed(BUTTON_RIGHT) || IsButtonPressed(BUTTON_OK) ? 1 : 0;
        if (by) {
            PlaySoundEffect(IsButtonPressed(BUTTON_OK) ? 4 : 3);
            PortSettingStep(s_cursor, by);
            s_dirty = true;
        }
    }
}

/* The page's task (the task's data: its step, as the game's menus'). */
struct Step { unsigned char unused, step, more[14]; };

void Page(CGameTask* task)
{
    Step* at = (Step*)task->data;
    switch (at->step) {
    case 0:
        s_cursor = 0; s_dirty = true; s_done = false;
        OpenWindow(*(int*)task->data2);
        s_fade = StartWindowMotion((int)s_window, 0, 100, 12, 0, 100, 12, 1, 33);
        SetHandleAutoClear(&s_fade);
        PlaySoundEffect(1);
        ++at->step;
        return;
    case 1:
        if (!s_fade) { Draw(); ++at->step; }
        return;
    case 2:
        Input();
        Draw();
        if (s_done) at->step = 90;
        return;
    case 90:
        s_fade = StartWindowMotion((int)s_window, 100, 0, 12, 100, 0, 12, 1, 33);
        SetHandleAutoClear(&s_fade);
        PlaySoundEffect(2);
        ++at->step;
        return;
    case 91:
        if (!s_fade) ++at->step;
        return;
    default:
        WindowClose(&s_window);
        task->proc = 0;
    }
}

const char* const TASK = "Port::SettingsMenu";

} // namespace

extern "C" void Port_OptionMainArt(int surface)
{
    Copy(surface, SETTINGS_BOX, TOP_RIGHT_BOX);
}

/* The settings' label on the main menu, red when the cursor is on it. The game has drawn the items' label red by
   then, for the row: it is drawn again as it is without the cursor (`items`, at itemsX, itemsY). */
extern "C" void Port_OptionDrawMain(int window, unsigned flags, int selected, char* items, int itemsX, int itemsY)
{
    CDdrawWindow* w = (CDdrawWindow*)window;
    if (selected) PutText(w, items, itemsX, itemsY, flags & OPTION_NO_ITEMS ? GREY : BLACK);
    const char* label = PortText(TEXT_SETTINGS);
    PutText(w, label, SETTINGS_X + (SETTINGS_WIDTH - 12 * (int)strlen(label)) / 2, SETTINGS_Y, selected ? RED : BLACK);
}

/* The items' row's input. Its columns: 0 the items, 1 the settings. 1 when the cursor is on the settings, and the
   press, if any, was taken.
   Where the menu leaves the items out (the title's), the keys reach the settings only: up or down onto the row puts
   the cursor there, and left and right don't move it. The mouse over the greyed items' box still puts the cursor on
   the items, as the game's own hit test does (OptionMainHitTest): that is left to the game, and nothing of the
   settings is lit for it. Left or right goes from there to the settings. */
extern "C" int Port_OptionItemsRow(unsigned flags, unsigned char* column, unsigned char* choice, int* dirty)
{
    unsigned char old = *column;
    if (flags & OPTION_NO_ITEMS) {
        /* (up or down pressed here: the keys have just brought the cursor to the row) */
        if (IsButtonPressed(BUTTON_UP) || IsButtonPressed(BUTTON_DOWN)) *column = 1;
        else if (!*column && (IsButtonPressed(BUTTON_LEFT) || IsButtonPressed(BUTTON_RIGHT))) { PlaySoundEffect(3); *column = 1; }
    }
    else if (IsButtonPressed(BUTTON_LEFT) || IsButtonPressed(BUTTON_RIGHT)) { PlaySoundEffect(3); *column = !*column; }
    if (*column != old) *dirty = 1;
    if (!*column) return 0;
    if (IsButtonPressed(BUTTON_OK)) { PlaySoundEffect(4); *choice = OPTION_PORT; }
    return 1;
}

extern "C" int Port_OptionHit(int x, int y)
{
    return x >= SETTINGS_HIT.left && x <= SETTINGS_HIT.right && y >= SETTINGS_HIT.top && y <= SETTINGS_HIT.bottom;
}

extern "C" void Port_OptionOpenPage(void* owner, int sprites)
{
    Step* step = (Step*)::operator new(sizeof(Step));
    memset(step, 0, sizeof(Step));
    int* data = (int*)::operator new(sizeof(int));
    *data = sprites;
    StartTask((CGameTask*)owner, Page, TASK, step, data);
}

extern "C" int Port_OptionPageClosed(void) { return FindTask(TASK) == 0; }
