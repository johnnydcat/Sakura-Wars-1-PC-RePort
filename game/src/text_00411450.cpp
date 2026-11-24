/* 21 functions from 0x00411450 to 0x00411E80: the movie player (its global object's initialiser at 0x411450 first). */
#include "common.h"
#include <streams.h>
#include <dsound.h>
#include <strmif.h>
#include <control.h>
#include <uuids.h>
#include <stdlib.h>
#include <string.h>
extern char D_0052C148,D_0052C130,D_0052C11C;
void DebugTrace0(void*);
void SetRedraw(int,int);
void SetIdleFrames(int);
void MoviePause();
void MoviePlay();
struct C_00416940 { void MoviePause(); void MoviePlay(); };
/* text_00415AD0's MovieObject (its members as there; the renderer's type isn't needed here) */
struct MovieObject { int state; int eventHandle; double duration; IGraphBuilder* graph; IMediaControl* control;
    IMediaPosition* position; void* renderer; void MovieClose(); void MovieDestroy(); MovieObject* func_00416510(void*,int,int); MovieObject(void*,int,int); MovieObject(int*,int,int); void MovieSetRect(RECT); void MovieSetCrop(RECT); int MovieOpen(int,int,int,void*); int MovieOpen(int,int,int,int,void*); void MoviePlay(); ~MovieObject() { MovieDestroy(); } };
/* PORT: the file's own `__inline void operator delete(void* p) { ::operator delete((void*)((int)p)); }` is left out.
   It only called the runtime's; a current compiler takes it for the whole program's operator delete, which then
   calls itself for ever. */
int GetSurface(int);
int __stdcall GetDirectDraw(int);
int GetDirectDraw();
void BltScreen(int,int,int);
void ComposePlanes(int,int);


void func_00411460();
void func_004114C0();
struct C_00416510x { int f[8]; int MovieAtEnd(); void MoviePause(); };

/* The movie player's data, in the order the game has it (.data from 0x52C0AC, .bss from 0x5C5D90). The DirectShow
   base classes' list of the program's filters (dllentry.cpp's, for a DLL; the game has none) is here too. */
int g_cTemplates = 1;
int g_movieState = 0;          /* 0 stopped, 1 playing, 2 paused, 3 ended */
int g_movieFrameCallback = 0;          /* called each frame (MovieFrameNotify) */
void *D_005C5D98 = 0;
void *D_005C5D9C = 0;        /* the filter graph (IGraphBuilder), its IMediaControl, IMediaEventEx, IVideoWindow */
void *D_005C5DA0 = 0;
void *D_005C5DA4 = 0;
void *D_005C5DA8 = 0;
int g_movieMode = 0;          /* 1: DirectShow's own window, 2: the movie renderer */
RECT g_movieRect = {0};   /* where the movie goes on the screen */
RECT g_movieCrop = {0};   /* how much of each frame's edges is left out */
int D_005C5DD0[2] = {0};     /* (nothing refers to it by its address) */
int g_moviePlayer = 0;          /* the movie renderer's player (MovieObject) */
int D_005C5DDC = 0;
CFactoryTemplate g_Templates[1] = {0};

/* The runtime calls func_00411450 at startup: the initialiser of the player's global object (func_00411460 builds
   it, func_004114C0 registers func_004114D0 with atexit). As for the debug menu's (text_0040D410), the compiler's
   four functions are written out as functions and their entry in the initialisers' list too. */
void func_00411450();
#pragma data_seg(".CRT$XCU")
void (*D_0052901C)() = func_00411450;
#pragma data_seg()

void func_00411450() { func_00411460(); func_004114C0(); }

void func_00411460(){g_movieState=0;D_005C5D98=0;D_005C5D9C=0;D_005C5DA4=0;D_005C5DA8=0;g_movieMode=2;g_movieFrameCallback=0;((int (__stdcall*)(void*,int,int,int,int))SetRect)(&g_movieRect,32,16,608,336);((int (__stdcall*)(void*,int,int,int,int))SetRect)(&g_movieCrop,0,30,0,27);}

void func_004114D0(void);
void func_004114C0(void) { atexit((void (__cdecl*)(void))func_004114D0); }

unsigned char DefaultJoyConfig(unsigned int);
void MovieEnd();
#pragma optimize("y", off)
void func_004114D0(){MovieEnd();}

void SetIdleFrames(int);
int GetMainWindow(...);
int MovieCheckEnd() {
  if (g_moviePlayer && (((C_00416510x*)g_moviePlayer)->MovieAtEnd() || D_005C5DDC)) {
    D_005C5DDC = 0;
    ((C_00416510x*)g_moviePlayer)->MoviePause();
    g_movieState = 3;
    SetIdleFrames(1);
    ((int (__stdcall *)(void*,unsigned,int,int))PostMessageA)((void*)GetMainWindow(), 0x40d, 0, 0);
  }
  return 1;
}

#pragma optimize("", on)
void MovieFrameNotify(int arg){if(arg==3 && g_movieState==1 && g_movieFrameCallback)((void(*)())g_movieFrameCallback)();}

int MovieGetState(void) {
    return g_movieState;
}



#pragma inline_depth(0)
int MovieStart(void* hwnd, const char* path)
{
    wchar_t buf[260];
    int res;
    if (g_movieState) return 0;
    g_movieState = 1;
    SetIdleFrames(0);
    BltScreen(1, 2, 0);
    ComposePlanes(8, 13);
    ComposePlanes(8, 9);
    SetRedraw(0, 1);
    if (g_movieMode == 1) {
        int hr, p;
        ((int (__stdcall *)(unsigned,unsigned,const char*,int,wchar_t*,int))MultiByteToWideChar)(0, 0, path, -1, buf, 260);
        if (CoCreateInstance(CLSID_FilterGraph, 0, CLSCTX_INPROC_SERVER, IID_IGraphBuilder, (void**)&D_005C5D9C) >= 0) {
            ((IGraphBuilder*)D_005C5D9C)->QueryInterface(IID_IMediaControl,(LPVOID*)&D_005C5DA0);
            ((IGraphBuilder*)D_005C5D9C)->QueryInterface(IID_IMediaEventEx,(LPVOID*)&D_005C5DA4);
            ((IGraphBuilder*)D_005C5D9C)->QueryInterface(IID_IVideoWindow,(LPVOID*)&D_005C5DA8);
            hr = ((IGraphBuilder*)D_005C5D9C)->RenderFile((LPCWSTR)buf,(LPCWSTR)0);
            ((IVideoWindow*)D_005C5DA8)->put_Owner((OAHWND)hwnd);
            ((IVideoWindow*)D_005C5DA8)->put_WindowStyle(0x46000000);
            ((IMediaEventEx*)D_005C5DA4)->SetNotifyWindow((OAHWND)hwnd,0x40d,0);
            ((IVideoWindow*)D_005C5DA8)->SetWindowPosition(0x20,0x10,0x240,0x140);
            if (hr >= 0) {
                ((IMediaControl*)D_005C5DA0)->Pause();
                p = 0;
                do { ((IMediaControl*)D_005C5DA0)->GetState(0,(OAFilterState*)&p); } while (!p);
                {
                    int ok = ((IMediaControl*)D_005C5DA0)->Run() >= 0;
                    ((void* (__stdcall *)(void*))SetActiveWindow)(hwnd);
                    return ok;
                }
            }
        }
        return 0;
    }
    if (g_moviePlayer == 0) {
        g_moviePlayer = (int)new MovieObject(&res, GetDirectDraw(), GetSurface(1));
        DebugTrace0((void*)"making movie object\n");
    } else {
        MovieObject* old = (MovieObject*)g_moviePlayer;
        if (old) {
            old->MovieDestroy();
            ::operator delete((void*)((int)old));
        }
        g_moviePlayer = (int)new MovieObject(&res, GetDirectDraw(), GetSurface(1));
        DebugTrace0((void*)"remake movie object\n");
    }
    if (res < 0) {
        DebugTrace0((void*)"DS error LoadObject failed.\n");
        return 0;
    }
    ((MovieObject*)g_moviePlayer)->MovieSetRect(g_movieRect);
    ((MovieObject*)g_moviePlayer)->MovieSetCrop(g_movieCrop);
    if (((MovieObject*)g_moviePlayer)->MovieOpen((int)path, GetDirectDraw(), GetSurface(1), 1, &MovieCheckEnd) < 0) {
        DebugTrace0((void*)"DS error MovieOpen failed.\n");
        return 0;
    }
    ((MovieObject*)g_moviePlayer)->MoviePlay();
    return 1;
}
#pragma inline_depth(255)
void func_00411910() { if(g_movieState) {
if(D_005C5DA0) ((IMediaControl*)D_005C5DA0)->Stop();
if(D_005C5DA8) { ((IVideoWindow*)D_005C5DA8)->Release(); D_005C5DA8=0; }
if(D_005C5D98) { ((IUnknown*)D_005C5D98)->Release(); D_005C5D98=0; }
if(D_005C5D9C) { ((IGraphBuilder*)D_005C5D9C)->Release(); D_005C5D9C=0; }
if(D_005C5DA0) { ((IMediaControl*)D_005C5DA0)->Release(); D_005C5DA0=0; }
if(D_005C5DA4) { ((IMediaEventEx*)D_005C5DA4)->Release(); D_005C5DA4=0; }
SetRedraw(0,0); g_movieState=0; SetIdleFrames(1);
} }

void MovieEnd() {
void MovieSetFrameCallback(int);
if(g_movieState) { if(g_movieMode==1){
if(D_005C5DA0) ((IMediaControl*)D_005C5DA0)->Stop();
if(D_005C5DA8) { ((IVideoWindow*)D_005C5DA8)->Release(); D_005C5DA8=0; }
if(D_005C5D98) { ((IUnknown*)D_005C5D98)->Release(); D_005C5D98=0; }
if(D_005C5D9C) { ((IGraphBuilder*)D_005C5D9C)->Release(); D_005C5D9C=0; }
if(D_005C5DA0) { ((IMediaControl*)D_005C5DA0)->Release(); D_005C5DA0=0; }
if(D_005C5DA4) { ((IMediaEventEx*)D_005C5DA4)->Release(); D_005C5DA4=0; }
g_movieState=0; SetIdleFrames(1);
}else{MovieSetFrameCallback(0);if(g_moviePlayer)D_005C5DDC=1;}
}}

void MovieSuspend() { if(g_movieState==1) { g_movieState=2; if(g_movieMode==1) { if(D_005C5DA0) ((IMediaControl*)D_005C5DA0)->Pause(); } else if(g_moviePlayer) ((C_00416940*)g_moviePlayer)->MoviePause(); } }

void MovieResume() { if(g_movieState==2) { g_movieState=1; if(g_movieMode==1) { if(D_005C5DA0) ((IMediaControl*)D_005C5DA0)->Run(); } else if(g_moviePlayer) ((C_00416940*)g_moviePlayer)->MoviePlay(); } }

void BltSurface(int,RECT,int,RECT,int);
void MovieOnEvent(void)
{
  int SetRedraw(...);
  int ClearSurface(...);
  switch (g_movieState) {
  case 1:
    if (g_movieMode == 1) {
      int a, b, c;
      while (((IMediaEventEx*)D_005C5DA4)->GetEvent((long*)&a,(long*)&b,(long*)&c,0) >= 0) {
        ((IMediaEventEx*)D_005C5DA4)->FreeEventParams((long)a,(long)b,(long)c);
        if (a == 1) {
          MovieEnd();
          return;
        }
      }
    }
    break;
  case 3:
    if (g_moviePlayer) {
      ((MovieObject *)g_moviePlayer)->MovieClose();
      MovieObject *p = (MovieObject *)g_moviePlayer;
      if (p) {
        p->MovieDestroy();
        ::operator delete((void*)((int)p));
      }
      g_moviePlayer = 0;
    }
    SetRedraw(0, 0);
    ClearSurface(13, 1);
    RECT r;
    r.left = g_movieRect.left;
    r.top = g_movieRect.top;
    r.right = g_movieRect.right;
    r.bottom = g_movieRect.bottom;
    BltSurface(1, r, 13, r, 0);
    g_movieState = 0;
    break;
  }
}

int MovieSetMode(int a) { if(g_movieState==0) { if(a==1) { g_movieMode=a; return 1; } if(a==2) { g_movieMode=a; return 1; } } return 0; }

int MovieGetMode(void) {
    return g_movieMode;
}

double MovieGetPosition() { double value; if(g_moviePlayer && ((MovieObject*)g_moviePlayer)->control) { IMediaPosition* p=((MovieObject*)g_moviePlayer)->position; p->get_CurrentPosition((REFTIME*)&value); return value; } return -1.0; }

void MovieSetFrameCallback(int a0) {
    g_movieFrameCallback = a0;
}

int MovieSetScreenRect(int a,int b,int c,int d) {
 if(!g_movieState && b<d && a<c && b>=0 && b<480 && d>0 && d<=480 && a>=0 && a<640 && c>0 && c<=640) {
 g_movieRect.left=a;g_movieRect.bottom=d;g_movieRect.top=b;g_movieRect.right=c;return 1; }return 0;
}

int MovieSetCropRect(int a,int b,int c,int d) {
 if(!g_movieState && b>=0 && b<480 && d>=0 && d<480 && a>=0 && a<640 && c>=0 && c<640) {
 g_movieCrop.top=b;g_movieCrop.right=c;g_movieCrop.left=a;g_movieCrop.bottom=d;return 1; }return 0;
}

#pragma optimize("a",off)
int MovieGetScreenRect(RECT* p) {
 if(g_movieState)return 0;
 p->left=g_movieRect.left;p->top=g_movieRect.top;p->right=g_movieRect.right;p->bottom=g_movieRect.bottom;return 1;
}

int MovieGetCropRect(RECT* p) {
 if(g_movieState)return 0;
 p->left=g_movieCrop.left;p->top=g_movieCrop.top;p->right=g_movieCrop.right;p->bottom=g_movieCrop.bottom;return 1;
}
