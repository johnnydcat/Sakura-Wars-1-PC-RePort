/* 34 functions from 0x0040C5B0 to 0x0040D410: the sprite windows (its global object's initialiser at 0x40C5B0 first). */
#include "common.h"
#include <ddraw.h>
#include <windows.h>
#include <stdlib.h>
#include "trace.h"
#include "display.h"
#include "sprite.h"
#include "window.h"

/* (the sprites', text_0040A5C0) */
int NewSpriteFromSurface(int x, int y, IDirectDrawSurface* surface, RECT* src, int video);
int FreeSpriteVar(int* id);
IDirectDrawSurface* GetSpriteSurface(int id);
int BltToSprite(int id, RECT srcRect, RECT dstRect, int src, int colorKey);
int PutSpriteOnSurface(const char* name, int sprite, int x, int y, IDirectDrawSurface* surface, int colorKey,
                       int priority, int flags);
int MoveSpriteBounds(int id, int x, int y);
int ShrinkSpriteBounds(int id, int x, int y);
int TiltSpriteBounds(int id, unsigned angleX, unsigned angleY);
int ResetSpriteBounds(int id);
void GetSpriteSize(int id, int* width, int* height);
int DrawSpriteSprBuffer(int id);
/* (the display's, text_00405390: a window's base, drawn by its style; unclear) */
int FillSurfaceRect(IDirectDrawSurface* surface, RECT r, int flag);
void PaintRect(int plane, int color, RECT r, unsigned style);
int PaintRectEx(int plane, int color, RECT r, unsigned style, int arg);

/* The sprite windows' data (.bss 0x5C5B8C; its .data is its strings): the list of windows. */
CDdrawWindow* g_windows = 0;
int D_005C5B90[2] = {0};   /* (nothing refers to it by its address) */

/* The runtime calls func_0040C5B0 at startup: the initialiser of the windows' global object (func_0040C5C0 builds
   it, func_0040C5D0 registers func_0040C5E0, which frees the windows, with atexit). As for the debug menu's
   (text_0040D410), the compiler's four functions are written out as functions and their entry in the
   initialisers' list too. */
void func_0040C5B0();
#pragma data_seg(".CRT$XCU")
void (*D_00529010)() = func_0040C5B0;
#pragma data_seg()

void func_0040C5C0();
void func_0040C5D0();
void func_0040C5B0(){func_0040C5C0();func_0040C5D0();}

void func_0040C5C0(void) {
    g_windows = 0;
}

void func_0040C5D0(void) {
    int func_0040C5E0(...);
    atexit((void (__cdecl*)(void))(int)func_0040C5E0);
}

void func_0040C5E0(void) {
    WindowDestroyAll();
}

/* a window: its contents' sprite (empty) and its base's (the base colour drawn by its style) made from surface 12 */
CDdrawWindow* WindowNew(int plane, RECT* frame, RECT* inner, RECT* text, int baseColor, unsigned style) {
CDdrawWindow* w=(CDdrawWindow*)::operator new(sizeof(CDdrawWindow));w->plane=plane;w->frame=*frame;w->inner=*inner;w->text=*text;
w->scaleX=100;w->scaleY=100;w->baseColor=baseColor;w->style=style;w->windowSprites=0;
ClearSurface(12,1);
int y=frame->top,x=frame->left;
w->sprites[0]=NewSpriteFromSurface(x,y,GetSurface(12),frame,0);
ClearSurface(12,1);
if(w->style<6||w->style>9)PaintRect(12,w->baseColor,w->inner,w->style);
y=frame->top;x=frame->left;
w->sprites[1]=NewSpriteFromSurface(x,y,GetSurface(12),frame,0);return w;
}

void WindowFree(CDdrawWindow* w)
{
  if (w != 0) {
    if (w->windowSprites != 0) {
      WindowRemoveAllSpr(w);
    }
    FreeSpriteVar(&w->sprites[1]);
    FreeSpriteVar(&w->sprites[0]);
    ::operator delete(w);
  }
}

/* adds a window at the list's end */
void WindowLink(CDdrawWindow* w){CDdrawWindow** q=&g_windows;for(CDdrawWindow* r=*q;r;r=r->next)q=&r->next;*q=w;w->next=0;}

int WindowUnlink(CDdrawWindow* w){CDdrawWindow** q=&g_windows;CDdrawWindow* r=*q;while(r){if(r==w){*q=r->next;return 1;}q=&r->next;r=*q;}return 0;}

int WindowDestroy(CDdrawWindow* w)
{
  if (WindowUnlink(w)) {
    WindowFree(w);
    return 1;
  }
  return 0;
}

int WindowDestroyAll(void)
{
  while (g_windows != 0) {
    WindowDestroy(g_windows);
  }
  return 1;
}

int WindowEnumList(){DebugTrace0("CDdrawWindow::Enum Windowite List\n");int i=0;for(CDdrawWindow* w=g_windows;w;w=w->next){DebugTrace2("\tNo:%03d Surface:%.02d Y:%.03d ",i,w->plane);DebugTrace2("BaseColer:%.08x Style:%1x\n",w->baseColor,w->style);int j=0;for(WindowSpr* s=w->windowSprites;s;s=s->next){DebugTrace2("\t\tWindowSpr: No%3d SprBuffer:%08x\n",j,s->sprBuffer);++j;}++i;}DebugTrace0("CDdrawWindow::Enum Windowite List End.\n");return 1;}

/* a new window, added to the list */
CDdrawWindow* WindowOpen(int plane,RECT frame,RECT inner,RECT text,int baseColor,unsigned style){CDdrawWindow* w=WindowNew(plane,&frame,&inner,&text,baseColor,style);if(w)WindowLink(w);return w;}

int WindowClose(CDdrawWindow** window)
{
  CDdrawWindow* w = *window;
  *window = 0;
  if (w != 0) {
    return WindowDestroy(w);
  }
  return 0;
}

/* draws the windows of a plane: the base (scaled, for the styles that have no base sprite), then the contents */
int WindowDrawPlane(int plane) {
IDirectDrawSurface* dst=GetSurface(2);
for(CDdrawWindow* w=g_windows;w;w=w->next) {
if(w->plane==plane) {
if(w->style>=6 && w->style<=9) {
int x=(w->inner.right-w->inner.left)/2+w->inner.left, y=(w->frame.bottom-w->frame.top)/2+w->frame.top;
RECT r;
r.left=x-((x-w->inner.left)*w->scaleX)/100;
r.top=y-((y-w->inner.top)*w->scaleY)/100;
r.right=x+((w->inner.right-x)*w->scaleX)/100;
r.bottom=y+((w->inner.bottom-y)*w->scaleY)/100;
if(r.left!=r.right && r.top!=r.bottom) {PaintRectEx(12,w->baseColor,r,w->style,2);BltFromSurfaceId(12,r,dst,r,0);}
DrawSprite(w->sprites[1],0,0,dst,1);
} else DrawSprite(w->sprites[1],0,0,dst,1);
DrawSpriteSprBuffer(w->sprites[0]);DrawSprite(w->sprites[0],0,0,dst,1);
}}return 1;
}

int WindowClearText(CDdrawWindow* w){if(!w)return 0;ClearSurfaceRect(w->plane,w->text,1);return 1;}

/* clears the text's place in one of the window's sprites */
int WindowClearSpriteText(CDdrawWindow* w,int i){RECT r;if(!w)return 0;IDirectDrawSurface* surface=GetSpriteSurface(w->sprites[i]);SetRect(&r,w->text.left-w->frame.left,w->text.top-w->frame.top,w->text.right-w->frame.left,w->text.bottom-w->frame.top);FillSurfaceRect(surface,r,1);return 1;}

int WindowBltToSprite(CDdrawWindow* w,int i,RECT srcRect,RECT dstRect,int src,int colorKey){if(!w)return 0;BltToSprite(w->sprites[i],srcRect,dstRect,src,colorKey);return 1;}

void WindowAddSprNode(CDdrawWindow* w, int sprBuffer)
{
  WindowSpr* old = w->windowSprites;
  WindowSpr* s = (WindowSpr*)::operator new(sizeof(WindowSpr));
  s->sprBuffer = sprBuffer;
  w->windowSprites = s;
  s->next = old;
}

void WindowRemoveSprNode(CDdrawWindow* w,int sprBuffer){WindowSpr** q=&w->windowSprites;WindowSpr* s=*q;while(s){if(sprBuffer==s->sprBuffer){*q=s->next;RemoveSprBufVar(&s->sprBuffer);::operator delete(s);return;}q=&s->next;s=*q;}}

#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void WindowPutSpr(CDdrawWindow* w, int sprite, int x, int y, int i, int colorKey) {
    WindowPutSprEx(w, sprite, x, y, i, colorKey, 0, 0);
}
#pragma optimize("", on)

/* puts a sprite on one of the window's sprites ("PutSprWindow"), kept in its list */
int WindowPutSprEx(CDdrawWindow* w,int sprite,int x,int y,int i,int colorKey,int priority,int flags){if(!w)return 0;int s=PutSpriteOnSurface("PutSprWindow",sprite,x,y,GetSpriteSurface(w->sprites[i]),colorKey,priority,flags);WindowAddSprNode(w,s);return s;}

void WindowRemoveSpr(CDdrawWindow* w, int sprBuffer) {
    WindowRemoveSprNode(w, sprBuffer);
}

void WindowRemoveAllSpr(CDdrawWindow* w){WindowSpr* s=w->windowSprites;while(s){WindowRemoveSprNode(w,s->sprBuffer);s=w->windowSprites;}}

int WindowMove(CDdrawWindow* w,int x,int y){if(!w)return 0;int dx=x-w->frame.left,dy=y-w->frame.top;w->frame.right+=dx;w->frame.left=x;w->frame.bottom+=dy;w->frame.top=y;w->inner.left+=dx;w->inner.top+=dy;w->inner.right+=dx;w->inner.bottom+=dy;w->text.left+=dx;w->text.top+=dy;w->text.right+=dx;w->text.bottom+=dy;if(!MoveSpriteBounds(w->sprites[0],x,y))return 0;return MoveSpriteBounds(w->sprites[1],x,y)!=0;}

int WindowScale(CDdrawWindow* w,int x,int y){if(!w)return 0;w->scaleX=x;w->scaleY=y;if(!ShrinkSpriteBounds(w->sprites[0],x,y))return 0;return ShrinkSpriteBounds(w->sprites[1],x,y)!=0;}

int WindowTilt(CDdrawWindow* w,int x,int y){if(!w)return 0;if(!TiltSpriteBounds(w->sprites[0],x,y))return 0;return TiltSpriteBounds(w->sprites[1],x,y)!=0;}

int WindowResetBounds(CDdrawWindow* w)
{
  if (w == 0) return 0;
  if (!ResetSpriteBounds(w->sprites[0])) return 0;
  return ResetSpriteBounds(w->sprites[1]) != 0;
}

/* clears one of the window's sprites */
int WindowClearSprite(CDdrawWindow* w,int i){RECT r;int width,height;if(!w)return 0;GetSpriteSize(w->sprites[i],&width,&height);SetRect(&r,0,0,width,height);FillSurfaceRect(GetSpriteSurface(w->sprites[i]),r,1);return 1;}

void WindowDrawText(CDdrawWindow* w, char* str, int x, int y, int font) {
    WindowDrawTextEx(w, str, x, y, font, 0xFFFFFF, 0x0F0F0F);
}

/* draws a text (with its shadow) on the window's plane at (x, y) in its text place; returns its extent ("$$": only
   its height) */
unsigned WindowDrawTextEx(CDdrawWindow* w,char *str,int x,int y,int font,unsigned color,unsigned shadow) {
HDC dc; IDirectDrawSurface* surface;
if(!w)return 0;
x+=w->text.left;y+=w->text.top;
do{surface=GetSurface(w->plane);}while(surface->GetDC(&dc));
if(font)SelectObject(dc,(HGDIOBJ)font);
font=GetTabbedTextExtent(dc,str,lstrlen(str),0,0);
if(!lstrcmp(str,"$$")){surface->ReleaseDC(dc);return font&0xffff0000;}
if(!lstrcmp(str,"\201\254"))lstrcpy(str,"!?");
if(!lstrcmp(str,"\201\270"))lstrcpy(str,"!!");
SetTextColor(dc,shadow);
SetBkColor(dc,0xffff00);
TabbedTextOut(dc,x+1,y+1,str,lstrlen(str),0,0,0);
SetTextColor(dc,color);
SetBkMode(dc,TRANSPARENT);
TabbedTextOut(dc,x,y,str,lstrlen(str),0,0,0);
surface->ReleaseDC(dc);
SetRedraw(w->plane,1);return font;
}

/* the same into one of the window's sprites; -1 when it doesn't fit in the text place */
unsigned WindowDrawSpriteText(CDdrawWindow* w,int index,char *str,int x,int y,int font,unsigned color,unsigned shadow) {
int SetRedraw(...);
IDirectDrawSurface* surface;HDC dc;
if(!w)return 0;
x+=w->text.left-w->frame.left;y+=w->text.top-w->frame.top;
surface=GetSpriteSurface(w->sprites[index]);
if(surface->GetDC(&dc))return -1;
if(font)SelectObject(dc,(HGDIOBJ)font);
unsigned measured=GetTabbedTextExtent(dc,str,lstrlen(str),0,0);
int width=measured&65535;int height=measured>>16;
if(0)SetRedraw(&measured); /* never runs: the game keeps measured in memory, as a local whose address is taken */
if(!lstrcmp(str,"$$")){surface->ReleaseDC(dc);return measured&0xffff0000;}
if(!lstrcmp(str,"\201\254"))lstrcpy(str,"!?");
if(!lstrcmp(str,"\201\270"))lstrcpy(str,"!!");
if(width+x>w->text.right-w->frame.left||height+y>w->text.bottom-w->frame.top){surface->ReleaseDC(dc);return -1;}
SetTextColor(dc,shadow);
SetBkColor(dc,0xffff00);
TabbedTextOut(dc,x+1,y+1,str,lstrlen(str),0,0,0);
SetTextColor(dc,color);
SetBkMode(dc,TRANSPARENT);
TabbedTextOut(dc,x,y,str,lstrlen(str),0,0,0);
surface->ReleaseDC(dc);
SetRedraw(14,1);return measured;
}

RECT WindowGetTextRect(CDdrawWindow* w)
{
  return w->text;
}

int WindowExists(CDdrawWindow* w) { CDdrawWindow* q=g_windows; while(q) { if(q==w) return 1; q=q->next; } return 0; }

/* a new base colour: the base's sprite made again */
int WindowSetBaseColor(CDdrawWindow* w,int color) { if(!w) return 0; w->baseColor=color; unsigned style=w->style; if(style<6 || style>9) {ClearSurface(12,1); FreeSpriteVar(&w->sprites[1]); PaintRect(12,color,w->inner,w->style); int top=w->frame.top,left=w->frame.left; w->sprites[1]=NewSpriteFromSurface(left,top,GetSurface(12),&w->frame,0); } return 1; }
