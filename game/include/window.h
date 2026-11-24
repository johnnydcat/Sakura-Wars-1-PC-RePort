/* The sprite windows (src/auto/text_0040C5B0.cpp; the game's CDdrawWindow: "CDdrawWindow::Enum Windowite List"):
 * a window is a rectangle on a plane with a base colour (drawn by its style), two sprites the size of its frame
 * (its contents, drawn over its base) and a list of sprites put on it (PutSprWindow). The windows are drawn with
 * their plane (WindowDrawPlane). Region A (the engine) owns this header. */
#ifndef WINDOW_H
#define WINDOW_H
#include <windows.h>
#include "layout.h"

/* A sprite put on a window (WindowPutSpr): its sprite buffer's entry. */
struct WindowSpr {
    WindowSpr* next;        /* +0x00 */
    int sprBuffer;          /* +0x04 */
};

/* A window (84 bytes, made by WindowOpen). */
struct CDdrawWindow {
    CDdrawWindow* next;     /* +0x00 the list of windows */
    int plane;              /* +0x04 */
    RECT frame;             /* +0x08 the window on the screen */
    RECT inner;             /* +0x18 inside its frame: where the base colour is drawn */
    RECT text;              /* +0x28 where its text goes */
    unsigned scaleX;        /* +0x38 the base's size in percent (100; WindowScale) */
    unsigned scaleY;        /* +0x3C */
    int baseColor;          /* +0x40 ("BaseColer:%.08x") */
    unsigned style;         /* +0x44 ("Style:%1x"): 6..9 have no base colour drawn; the shades follow it */
    int sprites[2];         /* +0x48 its two sprites: the contents', and the base's */
    WindowSpr* windowSprites; /* +0x50 ("WindowSpr") */
};
LAYOUT_CHECK(CDdrawWindow, sizeof(CDdrawWindow) == 0x54 && OFFSET_IS(CDdrawWindow, style, 0x44));

extern CDdrawWindow* g_windows;

CDdrawWindow* WindowNew(int plane, RECT* frame, RECT* inner, RECT* text, int baseColor, unsigned style);
void WindowFree(CDdrawWindow* w);
void WindowLink(CDdrawWindow* w);
int WindowUnlink(CDdrawWindow* w);
int WindowDestroy(CDdrawWindow* w);
int WindowDestroyAll(void);
int WindowEnumList();
CDdrawWindow* WindowOpen(int plane, RECT frame, RECT inner, RECT text, int baseColor, unsigned style);
int WindowClose(CDdrawWindow** window);   /* (and sets *window to 0) */
int WindowDrawPlane(int plane);
int WindowExists(CDdrawWindow* w);
int WindowMove(CDdrawWindow* w, int x, int y);
int WindowScale(CDdrawWindow* w, int x, int y);
int WindowTilt(CDdrawWindow* w, int x, int y);
int WindowResetBounds(CDdrawWindow* w);
int WindowSetBaseColor(CDdrawWindow* w, int color);
RECT WindowGetTextRect(CDdrawWindow* w);
/* drawing into it: i is one of its sprites (0 the contents, 1 the base) */
int WindowClearText(CDdrawWindow* w);
int WindowClearSprite(CDdrawWindow* w, int i);
int WindowClearSpriteText(CDdrawWindow* w, int i);
int WindowBltToSprite(CDdrawWindow* w, int i, RECT srcRect, RECT dstRect, int src, int colorKey);
void WindowDrawText(CDdrawWindow* w, char* str, int x, int y, int font);
unsigned WindowDrawTextEx(CDdrawWindow* w, char* str, int x, int y, int font, unsigned color, unsigned shadow);
unsigned WindowDrawSpriteText(CDdrawWindow* w, int i, char* str, int x, int y, int font, unsigned color,
                              unsigned shadow);
void WindowAddSprNode(CDdrawWindow* w, int sprBuffer);
void WindowRemoveSprNode(CDdrawWindow* w, int sprBuffer);
void WindowPutSpr(CDdrawWindow* w, int sprite, int x, int y, int i, int colorKey);
int WindowPutSprEx(CDdrawWindow* w, int sprite, int x, int y, int i, int colorKey, int priority, int flags);
void WindowRemoveSpr(CDdrawWindow* w, int sprBuffer);
void WindowRemoveAllSpr(CDdrawWindow* w);

#endif
