/* The adventure's message window and what is drawn with it (src/auto/text_0041B880.cpp, the game's "SakuraFunc"):
 *
 *  - the message window (g_messageWindow, "MessageWindow already Exsist!"): a sprite window (CDdrawWindow, region
 *    A's text_0040C5B0) on plane 8 at the bottom of the screen, its frame from sakura1\system\window\window_b.spr;
 *    its text runs as one handle task (PrintMessage);
 *  - its shades: the half-transparent backgrounds under the window ("ShowShadeMes", shade_wb.spr) and under the
 *    whole picture ("ShowShadeBG", shade_wa.spr), by the window's style;
 *  - the face (LoadFace: one of kao.spr's, or kaoslg.spr's in the battles) drawn in the window's left corner, with
 *    its lips and eyes blinking at random;
 *  - the bust-up (LoadBustup: a character's portrait from its .spr's chunks 6..9: the body, its eyes blinking and
 *    its mouth talking, three handle tasks).
 *
 * Region B (the adventure front-end) owns this header. */
#ifndef MSGWINDOW_H
#define MSGWINDOW_H
#include <windows.h>
#include "layout.h"

#include "window.h"   /* CDdrawWindow (region A) */

extern CDdrawWindow* g_messageWindow;

/* The message window. */
int ShowMessageWindow(void);
int CreateMessageWindow(int style);
int DestroyMessageWindow(void);
void RedrawMessageWindow(void);
void ClearMessageWindow(void);
int DrawGothicText(int window, char* text, int x, int y);
void PrintMessage(int text, int second);
void PrintMessageText(int text, int arg);
int PrintMessageEx(const char* text, const char* second, int arg);
void EndMessageText(void);
bool IsMessageTextDone(void);

/* The shades. */
void ShowShadeBg(void);
void ShowShadeBgEx(int style);
void HideShadeBg(void);
void ShowShadeMes(void);
void ShowShadeMesEx(int style);
void MakeShadeMes(int style);
void HideShadeMes(void);
void PushShadeMes(void);
void PopShadeMes(void);
void RedrawShadeMes(void);

/* The face (in the window's corner, or drawn on a surface at 32,354); its lips' frames and its sprite. */
int LoadFace(int face);
int LoadAdvFaceOn(int face, int surface, int flags);
int LoadFaceOn(int face, int surface, int flags, int set);
int LoadFaceEx(int face, int surface, int window, int flags, int set);
int GetFaceSprites(void);
int FreeFace();
void StartFaceBlink(int a, int b, int c, int d, int e);
void StartWindowFaceBlink(int a, int b, int c, int d);
void PauseFaceBlink();
void ResumeFaceBlink(void);
int ClearFaceArea(int surface, int colorKey);
int FillFaceArea(int color);
int IsFaceClicked(void);

/* The bust-up. */
int LoadBustup(const char* name, int pose, int unit, int plane);
int LoadBustupAt(const char* name, int pose, int unit, unsigned x, unsigned y, int plane);
void PauseBustup(void);
void ResumeBustup();
int FreeBustup();

#endif
