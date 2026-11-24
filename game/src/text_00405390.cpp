/* 111 functions from 0x00405390 to 0x0040A5C0: the display (CDdrawFunc: DirectDraw, its surfaces, the blits, the fade, the bitmaps; its global object's initialiser at 0x405390 first). */
#include "common.h"
#include <windows.h>
#include <ddraw.h>
#include <stdlib.h>
#include "string.h"
#include "math.h"
#include <string.h>
#include "display.h"
#include "sprite.h"
#include "trace.h"

/* The display's data (CDdrawFunc), in the order the game has it (.bss from 0x552A98; its .data is its strings, its
   .rdata the numbers of DimColor). */
int g_fadeScale = 0;
int g_windowed = 0;
int D_00552AA0 = 0; /* (nothing refers to it by its address) */
int D_00552AA4 = 0; /* (only func_004053A0's loop over g_ddraw.planes names it, as its base) */
CDdrawFunc g_ddraw = {0};
void func_00405390();
void func_004053A0();
void func_004054D0();
int DirectXFailed(int a);
void func_004054E0();
int FlipToGdi(int a);
void BackIsFlipOn(void);
int RestoreSurfaces();
int ComposePlane(int p,int b,int c);
void SetClearBack(int a0);
int GetClearBack(void);
int GetFadePlane(void);
int BlendPixels(int a1,int a2,int a3,int a4,int a5,int a6,int a7,int a8,int a9,int a10,int a11,int a12,int a13,unsigned a14,int a15,int a16);
int FadeScreen(int level, int mode);
void DimColor(int scale,int r,int rm,int g,int gm,int b,int bm,int* ro,int* go,int* bo);
int GetColorMask(int channel);

/* The runtime calls func_00405390 at startup: the initialiser of the display's global object (func_004053A0 builds
   it, func_004054D0 registers its destructor, func_004054E0, with atexit). As for the debug menu's (text_0040D410),
   the compiler's functions are written out as functions and their entry in the initialisers' list too. */

#pragma data_seg(".CRT$XCU")
void (*D_00529008)() = func_00405390;
#pragma data_seg()



void func_00405390() { func_004053A0(); func_004054D0(); }







/* The display's global object's constructor: every plane enabled and shown, in the order 4..8, each 640x480. */
void func_004053A0(){
g_ddraw.clearBack=1;
g_ddraw.backIsFlip=0;
g_ddraw.field_1058=0;
g_ddraw.planesEnabled=-1;
g_ddraw.planesShown=-1;
g_ddraw.redraw=0;
g_ddraw.fadePlane=-1;
g_ddraw.fadeAlpha=256;
g_ddraw.fadeRect.left=0;
g_ddraw.fadeRect.top=0;
g_ddraw.fadeRect.right=640;
g_ddraw.fadeRect.bottom=480;
g_ddraw.planeOrder[0]=4;
g_ddraw.planeOrder[1]=5;
g_ddraw.planeOrder[2]=6;
g_ddraw.planeOrder[3]=7;
g_ddraw.planeOrder[4]=8;
/* (The loops over the planes count the object's bytes, as the game's code does, which addresses them from the
 * object's start: most likely CDdrawFunc's own constructor, inlined. Steering.) */
for(int i=OFFSET_OF(CDdrawFunc,planes);i<(int)(OFFSET_OF(CDdrawFunc,planes)+sizeof(g_ddraw.planes));i+=4){
Plane*& plane=*(Plane**)((char*)&g_ddraw+i);
plane=(Plane*)::operator new(sizeof(Plane));
plane->scrollX=0;
plane->scrollY=0;
plane->width=640;
plane->height=480;
plane->x=0;
plane->y=0;
plane->viewWidth=640;
plane->viewHeight=480;
plane->poolSurface=-1;
plane->field_24=100;
}
memset(g_ddraw.pool,0,4096);
g_ddraw.screenFade=0;g_ddraw.screenFadeMode=0;
}
void func_004054D0() { atexit((void (__cdecl*)(void))func_004054E0); }

/* Back to the desktop: every surface released, the display mode restored. */
void ReleaseDisplay(){
void FreeAllSprites();
if(g_ddraw.ddraw){
FlipToGdi(0);FreeAllSprites();
if(g_ddraw.back){g_ddraw.back->Release();g_ddraw.back=0;}
if(g_ddraw.primary){g_ddraw.primary->Release();g_ddraw.primary=0;}
if(g_ddraw.plane[0]){g_ddraw.plane[0]->Release();g_ddraw.plane[0]=0;}
if(g_ddraw.plane[1]){g_ddraw.plane[1]->Release();g_ddraw.plane[1]=0;}
if(g_ddraw.plane[2]){g_ddraw.plane[2]->Release();g_ddraw.plane[2]=0;}
if(g_ddraw.plane[3]){g_ddraw.plane[3]->Release();g_ddraw.plane[3]=0;}
if(g_ddraw.plane[4]){g_ddraw.plane[4]->Release();g_ddraw.plane[4]=0;}
if(g_ddraw.snapshot){g_ddraw.snapshot->Release();g_ddraw.snapshot=0;}
if(g_ddraw.overlay[0]){g_ddraw.overlay[0]->Release();g_ddraw.overlay[0]=0;}
if(g_ddraw.overlay[1]){g_ddraw.overlay[1]->Release();g_ddraw.overlay[1]=0;}
if(g_ddraw.work[0]){g_ddraw.work[0]->Release();g_ddraw.work[0]=0;}
if(g_ddraw.work[1]){g_ddraw.work[1]->Release();g_ddraw.work[1]=0;}
/* (a signed comparison of the addresses, as the game's) */
for(IDirectDrawSurface** p=g_ddraw.pool;(int)p<(int)&g_ddraw.clipper;++p){if(*p){(*p)->Release();*p=0;}}
g_ddraw.ddraw->RestoreDisplayMode();g_ddraw.ddraw->Release();g_ddraw.ddraw=0;
}
}

/* DirectDraw, full screen at 640x480 in 16 bits; the surfaces (system memory) and the back buffer's clipper; the
 * colour key and the pixel masks. */
int InitDisplay(int hwnd) {
DDSURFACEDESC desc;DDSCAPS caps;struct { RGNDATAHEADER rdh; RECT rect[16]; } region;
int r,w,h;
g_windowed=0;g_ddraw.field_00=1;
r=DirectDrawCreate(0,&g_ddraw.ddraw,0);
if(r)return ((int(*)(int,int))DirectXFailed)(hwnd,r);
if(!g_windowed) r=g_ddraw.ddraw->SetCooperativeLevel((HWND)hwnd,DDSCL_ALLOWMODEX|DDSCL_EXCLUSIVE|DDSCL_ALLOWREBOOT|DDSCL_FULLSCREEN);
else r=g_ddraw.ddraw->SetCooperativeLevel((HWND)hwnd,DDSCL_ALLOWMODEX|DDSCL_NORMAL|DDSCL_ALLOWREBOOT|DDSCL_FULLSCREEN);
if(r)return ((int(*)(int,int))DirectXFailed)(hwnd,r);
r=g_ddraw.ddraw->SetDisplayMode(640,480,16);
if(r)return ((int(*)(int,int))DirectXFailed)(hwnd,r);
if(!g_windowed){desc.dwSize=sizeof(desc);desc.dwFlags=DDSD_CAPS|DDSD_BACKBUFFERCOUNT;desc.ddsCaps.dwCaps=DDSCAPS_PRIMARYSURFACE|DDSCAPS_FLIP|DDSCAPS_COMPLEX;desc.dwBackBufferCount=1;
r=g_ddraw.ddraw->CreateSurface(&desc,&g_ddraw.primary,0);
}
else {desc.dwSize=sizeof(desc);desc.dwFlags=DDSD_CAPS;desc.ddsCaps.dwCaps=DDSCAPS_PRIMARYSURFACE;
r=g_ddraw.ddraw->CreateSurface(&desc,&g_ddraw.primary,0);
}
if(r)return ((int(*)(int,int))DirectXFailed)(hwnd,r);
if(!g_windowed){caps.dwCaps=DDSCAPS_BACKBUFFER;r=g_ddraw.primary->GetAttachedSurface(&caps,&g_ddraw.flipBack);
if(r)return ((int(*)(int,int))DirectXFailed)(hwnd,r);}
#define OFFSCREEN(w_,h_) desc.dwSize=sizeof(desc);desc.dwFlags=DDSD_CAPS|DDSD_HEIGHT|DDSD_WIDTH;desc.ddsCaps.dwCaps=DDSCAPS_SYSTEMMEMORY|DDSCAPS_OFFSCREENPLAIN;desc.dwWidth=w_;desc.dwHeight=h_
OFFSCREEN(640,480);
r=g_ddraw.ddraw->CreateSurface(&desc,&g_ddraw.back,0);
if(r)return ((int(*)(int,int))DirectXFailed)(hwnd,r);
OFFSCREEN(640,480);
r=g_ddraw.ddraw->CreateSurface(&desc,&g_ddraw.work[0],0);
if(r)return ((int(*)(int,int))DirectXFailed)(hwnd,r);
OFFSCREEN(640,480);
r=g_ddraw.ddraw->CreateSurface(&desc,&g_ddraw.work[1],0);
if(r)return ((int(*)(int,int))DirectXFailed)(hwnd,r);
OFFSCREEN(640,480);
r=g_ddraw.ddraw->CreateSurface(&desc,&g_ddraw.snapshot,0);
if(r)return ((int(*)(int,int))DirectXFailed)(hwnd,r);
w=g_ddraw.planes[GetPlaneOrder(4)]->width;h=g_ddraw.planes[GetPlaneOrder(4)]->height;
OFFSCREEN(w,h);
r=g_ddraw.ddraw->CreateSurface(&desc,&g_ddraw.plane[0],0);
if(r)return ((int(*)(int,int))DirectXFailed)(hwnd,r);
w=g_ddraw.planes[GetPlaneOrder(5)]->width;h=g_ddraw.planes[GetPlaneOrder(5)]->height;
OFFSCREEN(w,h);
r=g_ddraw.ddraw->CreateSurface(&desc,&g_ddraw.plane[1],0);
if(r)return ((int(*)(int,int))DirectXFailed)(hwnd,r);
w=g_ddraw.planes[GetPlaneOrder(6)]->width;h=g_ddraw.planes[GetPlaneOrder(6)]->height;
OFFSCREEN(w,h);
r=g_ddraw.ddraw->CreateSurface(&desc,&g_ddraw.plane[2],0);
if(r)return ((int(*)(int,int))DirectXFailed)(hwnd,r);
w=g_ddraw.planes[GetPlaneOrder(7)]->width;h=g_ddraw.planes[GetPlaneOrder(7)]->height;
OFFSCREEN(w,h);
r=g_ddraw.ddraw->CreateSurface(&desc,&g_ddraw.plane[3],0);
if(r)return ((int(*)(int,int))DirectXFailed)(hwnd,r);
w=g_ddraw.planes[GetPlaneOrder(8)]->width;h=g_ddraw.planes[GetPlaneOrder(8)]->height;
OFFSCREEN(w,h);
r=g_ddraw.ddraw->CreateSurface(&desc,&g_ddraw.plane[4],0);
if(r)return ((int(*)(int,int))DirectXFailed)(hwnd,r);
OFFSCREEN(640,480);
r=g_ddraw.ddraw->CreateSurface(&desc,&g_ddraw.overlay[0],0);
if(r)return ((int(*)(int,int))DirectXFailed)(hwnd,r);
OFFSCREEN(640,480);
r=g_ddraw.ddraw->CreateSurface(&desc,&g_ddraw.overlay[1],0);
if(r)return ((int(*)(int,int))DirectXFailed)(hwnd,r);
#undef OFFSCREEN
g_ddraw.ddraw->CreateClipper(0,&g_ddraw.clipper,0);
region.rdh.dwSize=sizeof(RGNDATAHEADER);region.rdh.iType=RDH_RECTANGLES;region.rdh.nCount=1;region.rdh.nRgnSize=sizeof(RECT);
region.rdh.rcBound.left=0;region.rdh.rcBound.top=0;region.rdh.rcBound.right=640;region.rdh.rcBound.bottom=480;
region.rect[0].left=0;region.rect[0].top=0;region.rect[0].right=640;region.rect[0].bottom=480;
g_ddraw.clipper->SetClipList((LPRGNDATA)&region,0);
g_ddraw.back->SetClipper(g_ddraw.clipper);
FlipToGdi(0);ClearSurface(SURFACE_PRIMARY,0);FlipToGdi(1);ClearSurface(SURFACE_BACK,0);
g_ddraw.colorKey=ColorToPixel(SURFACE_BACK,0xffff00);g_ddraw.redMask=ColorToPixel(SURFACE_BACK,0x0000ff);
g_ddraw.greenMask=ColorToPixel(SURFACE_BACK,0x00ff00);g_ddraw.blueMask=ColorToPixel(SURFACE_BACK,0xff0000);
ClearSurface(4,0);
ClearSurface(5,1);ClearSurface(6,1);ClearSurface(7,1);ClearSurface(8,1);ClearSurface(9,1);ClearSurface(10,1);ClearSurface(11,1);ClearSurface(12,0);ClearSurface(13,0);
DebugTrace1("dwColorKey = %x\n",g_ddraw.colorKey);return 1;}

/* "DirectXの初期化に失敗しました。プログラムを終了します。" (DirectX couldn't be set up; the program ends.) */
int DirectXFailed(int hwnd){((int (__stdcall*)(int,const char*,const char*,unsigned))MessageBoxA)(hwnd,"DirectX\202\314\217\211\212\372\211\273\202\311\216\270\224s\202\265\202\334\202\265\202\275\201B\n\203v\203\215\203O\203\211\203\200\202\360\217I\227\271\202\265\202\334\202\267\201B","ERROR",0);return 0;}

IDirectDraw* GetDirectDraw(void) {
    return g_ddraw.ddraw;
}

/* A surface by its number (display.h). */
IDirectDrawSurface* GetSurface(unsigned id) { switch(id) {case 1: return g_ddraw.primary; case 2: if (!g_ddraw.backIsFlip) return g_ddraw.back; case 3: return g_ddraw.flipBack; case 4: return g_ddraw.plane[0]; case 5: return g_ddraw.plane[1]; case 6: return g_ddraw.plane[2]; case 7: return g_ddraw.plane[3]; case 8: return g_ddraw.plane[4]; case 9: return g_ddraw.snapshot; case 10: return g_ddraw.overlay[0]; case 11: return g_ddraw.overlay[1]; case 12: return g_ddraw.work[0]; case 13: return g_ddraw.work[1]; default:return 0;}}

int GetSurfaceId(IDirectDrawSurface* s) {if (s==g_ddraw.primary) return 1;if (s==g_ddraw.back) return 2;if (s==g_ddraw.flipBack) return 3;if (s==g_ddraw.plane[0]) return 4;if (s==g_ddraw.plane[1]) return 5;if (s==g_ddraw.plane[2]) return 6;if (s==g_ddraw.plane[3]) return 7;if (s==g_ddraw.plane[4]) return 8;if (s==g_ddraw.snapshot) return 9;if (s==g_ddraw.overlay[0]) return 10;if (s==g_ddraw.overlay[1]) return 11;if (s==g_ddraw.work[0]) return 12;if (s==g_ddraw.work[1]) return 13;return 0;}






/* The destructor: the planes' geometry. */
void func_004054E0() {  for(int i=OFFSET_OF(CDdrawFunc,planes);i<(int)(OFFSET_OF(CDdrawFunc,planes)+sizeof(g_ddraw.planes));i+=4) ::operator delete(*(Plane**)((char*)&g_ddraw+i)); }


















int FlipScreen() { int r;
 if(!g_windowed) {
  if(!g_ddraw.backIsFlip) BltScreen(2,3,0);
  r=0x8876021c;
  while(r==0x8876021c) {
   r=g_ddraw.primary->Flip((LPDIRECTDRAWSURFACE)0,1);
   if(!r) return 1;
   if(r==0x887601c2){r=g_ddraw.primary->Restore();if(r)break;}
  }
  return 0;
 }
 BltScreen(2,1,0);
 return 1;
}

int FlipToGdi(int a) {  int r;
 if(!g_windowed) {
  if(!g_ddraw.backIsFlip) BltScreen(2,3,0);
  if(a==1) return g_ddraw.ddraw->FlipToGDISurface()==0;
  if(g_ddraw.ddraw->FlipToGDISurface()) return 0;
  r=0x8876021c;
  while(r==0x8876021c) {
   r=g_ddraw.primary->Flip((LPDIRECTDRAWSURFACE)0,0);
   if(!r) return 1;
   if(r==0x887601c2){r=g_ddraw.primary->Restore();if(r)break;}
  }
  return 0;
 }
 return 1;
}
void BackIsFlipOff(void) {
    
    g_ddraw.backIsFlip = 0;
}

void BackIsFlipOn(void) {
    
    g_ddraw.backIsFlip = 1;
}

void SetBackIsFlip(int a0) {
    
    g_ddraw.backIsFlip = a0;
}

int GetBackIsFlip(void) {
    
    return g_ddraw.backIsFlip;
}

int GetVramDirectUse(void) {
    
    return g_ddraw.field_1058;
}

void SetVramDirectUse(int a0) {
    
    g_ddraw.field_1058 = a0;
}

int ResetDisplayMode(int a,int b) {  int r; if(b) r=g_ddraw.ddraw->SetDisplayMode(640,480,16); else r=g_ddraw.ddraw->SetDisplayMode(640,480,24); if(r) return ((int (*)(int,int))DirectXFailed)(a,r);return 1;}

int IsDisplayReady(void) {
    
    return g_ddraw.field_00;
}

int SetFullscreen(int a,int b) {int r; if(b) r=g_ddraw.ddraw->SetCooperativeLevel((HWND)a,0x53);else r=g_ddraw.ddraw->SetCooperativeLevel((HWND)a,0x4b);if(r)return 0;if(b) {if(g_ddraw.ddraw->SetDisplayMode(640,480,16))return 0;}return 1;}

int RestoreSurfaces() {int PlaylistAfterRestore();if(g_ddraw.primary->IsLost()==0x887601c2){if(g_ddraw.primary->Restore())return 0;((int (*)(int,int))ClearSurface)(2,0);}if(g_ddraw.overlay[0]->IsLost()==0x887601c2){if(g_ddraw.overlay[0]->Restore())return 0;((int (*)(int,int))ClearSurface)(10,1);}if(g_ddraw.overlay[1]->IsLost()==0x887601c2){if(g_ddraw.overlay[1]->Restore())return 0;((int (*)(int,int))ClearSurface)(11,1);}if(g_ddraw.work[0]->IsLost()==0x887601c2){if(g_ddraw.work[0]->Restore())return 0;((int (*)(int,int))ClearSurface)(12,0);}if(g_ddraw.work[1]->IsLost()==0x887601c2){if(g_ddraw.work[1]->Restore())return 0;((int (*)(int,int))ClearSurface)(13,0);}PlaylistAfterRestore();return 1;}







int GetPlaneOrder(...);






int DrawScreen(){


int  WindowDrawPlane(int),DrawPlaneSpritesOnBack(int),DebugTrace0(...);
if(g_ddraw.redraw==0)return 1;
if(NeedsRedraw(0))return 1;
if((!IsPlaneEnabled(g_ddraw.planeOrder[0]) || !IsPlaneShown(g_ddraw.planeOrder[0])) && g_ddraw.clearBack)ClearSurface(2,0);
int i=0;int *p=g_ddraw.planeOrder;
do{
if(IsPlaneEnabled(*p)){
if(!WindowDrawPlane(*p))return 0;
if(IsPlaneShown(*p)&& !BltPlaneView(*p,2,i!=0,0))return 0;
if(!DrawPlaneSpritesOnBack(*p))return 0;
}
if(g_ddraw.fadePlane==i){if(!BlendSurfaces(GetSurface(9),g_ddraw.fadeRect,GetSurface(2),g_ddraw.fadeRect,1,g_ddraw.fadeAlpha))return 0;}
++p;++i;
}while((int)p<(int)g_ddraw.planes);
if(!DrawPlaneSpritesOnBack(2))return 0;
if(g_ddraw.screenFade && !FadeScreen(g_ddraw.screenFade,g_ddraw.screenFadeMode))return 0;
if(IsPlaneEnabled(10)){if(!WindowDrawPlane(10))return 0;if(!BltScreen(10,2,1))return 0;if(!DrawPlaneSpritesOnBack(10))return 0;}
if(IsPlaneEnabled(11)){if(!WindowDrawPlane(11))return 0;if(!BltScreen(11,2,1))return 0;if(!DrawPlaneSpritesOnBack(11))return 0;}
if(!FlipScreen()){DebugTrace0("Flip Fail\n");return 0;}
g_ddraw.redraw=0;return 1;
}

int ComposePlanes(int p,int b) {
 
 unsigned n;
 if(GetFadePlane()!=-1)return 0;
 if(p==14)n=4;else {n=GetPlaneOrder(p);if(n>=5)return 0;}
 for(int i=0;(unsigned)i<=n;++i) { int f=i!=0; if(!ComposePlane(g_ddraw.planeOrder[(i==0?i:i)],b,f))return 0; }
 return 1;
}
void func_00406540(int a0, int a1) {
    int ComposePlane(...);
    ComposePlane(a0, a1, 0);
}

int ComposePlane(int p,int b,int c) {
 int ClearSurface(...);int WindowDrawPlane(...);int DrawPlaneSpritesOnBack(...);
 unsigned int n=GetPlaneOrder(p);
 if(n>=5)return 0;
 int flag=n!=0;
 if(!c)ClearSurface(2,1);
 if(IsPlaneEnabled(p)) {
 if(!WindowDrawPlane(p))return 0;
 if(IsPlaneShown(p) && !BltPlaneView(p,2,flag,0))return 0;
 if(!DrawPlaneSpritesOnBack(p))return 0;
 }
 BltScreen(2,b,c);return 1;
}

void SavePlaneFlags(int *p) {
 p[4]=IsPlaneEnabled(4);p[5]=IsPlaneEnabled(5);p[6]=IsPlaneEnabled(6);p[7]=IsPlaneEnabled(7);p[8]=IsPlaneEnabled(8);
 p[19]=IsPlaneShown(4);p[20]=IsPlaneShown(5);p[21]=IsPlaneShown(6);p[22]=IsPlaneShown(7);p[23]=IsPlaneShown(8);p[30]=GetClearBack();
}

void RestorePlaneFlags(int *p){int SetPlaneShown(...);int SetRedraw(...);SetPlaneEnabled(4,p[4]);SetPlaneEnabled(5,p[5]);SetPlaneEnabled(6,p[6]);SetPlaneEnabled(7,p[7]);SetPlaneEnabled(8,p[8]);SetPlaneShown(4,p[19]);SetPlaneShown(5,p[20]);SetPlaneShown(6,p[21]);SetPlaneShown(7,p[22]);SetPlaneShown(8,p[23]);SetClearBack(p[30]);SetRedraw(14,1);}

void SetClearBack(int a0) {
    
    g_ddraw.clearBack = a0;
}

int GetClearBack(void) {
    
    return g_ddraw.clearBack;
}

void SetPlaneEnabled(int bit,int value){if(value)g_ddraw.planesEnabled|=1<<bit;else g_ddraw.planesEnabled&=~(1<<bit);}

int IsPlaneEnabled(int bit) {return (1<<bit)&g_ddraw.planesEnabled;}

void SetPlaneShown(int bit,int value){if(value)g_ddraw.planesShown|=1<<bit;else g_ddraw.planesShown&=~(1<<bit);}

int IsPlaneShown(int bit) {return (1<<bit)&g_ddraw.planesShown;}

void SetRedraw(int bit,int value){if(value)g_ddraw.redraw|=1<<bit;else g_ddraw.redraw&=~(1<<bit);}


int NeedsRedraw(int bit) {return (1<<bit)&g_ddraw.redraw;}

void SetFadePlane(int a0) {
    
    g_ddraw.fadePlane = a0;
}

int GetFadePlane(void) {
    
    return g_ddraw.fadePlane;
}

void SetFadeAlpha(int a0) {
    
    g_ddraw.fadeAlpha = a0;
}

int GetFadeAlpha(void) {
    
    return g_ddraw.fadeAlpha;
}

void SetFadeRect(RECT* rect)
{
  g_ddraw.fadeRect.left = rect->left;
  g_ddraw.fadeRect.top = rect->top;
  g_ddraw.fadeRect.right = rect->right;
  g_ddraw.fadeRect.bottom = rect->bottom;
}

RECT GetFadeRect(){return g_ddraw.fadeRect;}

/* Where a plane is in the order (0: the bottom); -1 if it isn't one. */
unsigned GetPlaneOrder(int plane){int i;for(i=0;i<5;++i)if(g_ddraw.planeOrder[i]==plane)return i;return -1;}

int SwapPlaneOrder(int a,int b){int i=GetPlaneOrder(a),j=GetPlaneOrder(b);if(i==-1||j==-1)return 0;{Plane* x=GetPlane(a);Plane* y=GetPlane(b);g_ddraw.planeOrder[i]=b;g_ddraw.planeOrder[j]=a;g_ddraw.planes[i]=y;g_ddraw.planes[j]=x;}return 1;}

/* A new w x h surface in system memory (in video memory, if it can be, for NewVideoSurface). The surface comes back
 * in w's place on the stack, as the game's code has it. */
IDirectDrawSurface* NewSystemSurface(int w,int h){DDSURFACEDESC desc;desc.dwWidth=w;desc.dwHeight=h;desc.dwSize=sizeof(desc);desc.dwFlags=DDSD_CAPS|DDSD_HEIGHT|DDSD_WIDTH;desc.ddsCaps.dwCaps=DDSCAPS_SYSTEMMEMORY|DDSCAPS_OFFSCREENPLAIN;if(g_ddraw.ddraw->CreateSurface(&desc,(IDirectDrawSurface**)&w,0)){DebugTrace0("CDdrawFunc::CreateSurface Failed\n");return 0;}return (IDirectDrawSurface*)w;}

IDirectDrawSurface* NewVideoSurface(int w,int h){DDSURFACEDESC desc;desc.dwWidth=w;desc.dwHeight=h;desc.dwSize=sizeof(desc);desc.dwFlags=DDSD_CAPS|DDSD_HEIGHT|DDSD_WIDTH;desc.ddsCaps.dwCaps=DDSCAPS_VIDEOMEMORY|DDSCAPS_OFFSCREENPLAIN;if(g_ddraw.ddraw->CreateSurface(&desc,(IDirectDrawSurface**)&w,0)){desc.ddsCaps.dwCaps=DDSCAPS_SYSTEMMEMORY|DDSCAPS_OFFSCREENPLAIN;if(g_ddraw.ddraw->CreateSurface(&desc,(IDirectDrawSurface**)&w,0)){DebugTrace0("CDdrawFunc::CreateSurface Failed\n");return 0;}}return (IDirectDrawSurface*)w;}

int IsVideoSurface(IDirectDrawSurface* surface) { DDSURFACEDESC desc; desc.dwSize=sizeof(desc); desc.dwFlags=DDSD_CAPS; surface->GetCaps(&desc.ddsCaps); return desc.ddsCaps.dwCaps&DDSCAPS_VIDEOMEMORY; }

/* (its height times its pitch) */
int GetSurfaceBytes(IDirectDrawSurface* surface) { DDSURFACEDESC desc; desc.dwSize=sizeof(desc); desc.dwFlags=DDSD_HEIGHT|DDSD_PITCH; surface->GetSurfaceDesc(&desc); return desc.dwHeight*desc.lPitch; }

void FreeSurface(IDirectDrawSurface* p) {  if(g_ddraw.ddraw && p) p->Release(); }

int CopySurfacePixels(int* p) {
  DDSURFACEDESC desc;
  int obj=(int)p;
  desc.dwSize=sizeof(desc);
  int err=((IDirectDrawSurface*)obj)->Lock((LPRECT)0,&desc,0,(HANDLE)0);
  for(;err==0x8876021c;)err=((IDirectDrawSurface*)obj)->Lock((LPRECT)0,&desc,0,(HANDLE)0);
  unsigned pitch=desc.lPitch;
  unsigned width=desc.dwWidth;
  unsigned height=desc.dwHeight;
  unsigned bpp=desc.ddpfPixelFormat.dwRGBBitCount;
  char* buf=(char*)::operator new(bpp*height*width>>3);
  unsigned rowbytes=bpp*width>>3;
  for(unsigned y=0;y<height;++y){char* src=(char*)desc.lpSurface+y*pitch; char* dst=buf+y*rowbytes; memcpy(dst,src,rowbytes);}
  ((IDirectDrawSurface*)obj)->Unlock((LPVOID)0);
  return (int)buf;
}

int RestoreSurfacePixels(int* p, char* src) {
  DDSURFACEDESC desc;
  unsigned y, off, pitch, height, rowbytes;
  char* s;
  int err;
  int obj=(int)p;
  if(((IDirectDrawSurface*)obj)->IsLost()){
    if(((IDirectDrawSurface*)obj)->Restore())return 0;
    if(!src)return 0;
    desc.dwSize=sizeof(desc);
    err=((IDirectDrawSurface*)obj)->Lock((LPRECT)0,&desc,0,(HANDLE)0);
    for(;err==0x8876021c;)err=((IDirectDrawSurface*)obj)->Lock((LPRECT)0,&desc,0,(HANDLE)0);
    rowbytes=desc.dwWidth*desc.ddpfPixelFormat.dwRGBBitCount>>3;
    height=desc.dwHeight;
    if(height>0){
      pitch=desc.lPitch;
      off=0;
      s=src;
      y=height;
      do{memcpy((char*)desc.lpSurface+off,s,rowbytes);s+=rowbytes;off+=pitch;}while(--y);
    }
    ((IDirectDrawSurface*)obj)->Unlock((LPVOID)0);
  }
  return 1;
}

/* A plane's geometry; 0 if it isn't a plane. */
Plane* GetPlane(unsigned plane)
{
  int order = GetPlaneOrder(plane);
  if (order == -1) {
    return 0;
  }
  return g_ddraw.planes[order];
}

int SetPlaneView(unsigned plane, unsigned width, unsigned height)
{
  Plane* p = GetPlane(plane);
  if (p == 0) {
    return 0;
  }
  p->viewWidth = width;
  p->viewHeight = height;
  return 1;
}

int GetPlaneView(unsigned plane, unsigned* width, unsigned* height)
{
  Plane* p = GetPlane(plane);
  if (p == 0) {
    return 0;
  }
  *width = p->viewWidth;
  *height = p->viewHeight;
  return 1;
}

/* Scrolls a plane, kept inside its surface. */
int SetPlaneScroll(unsigned plane,int x,int y) { Plane* p=GetPlane(plane); if(!p)return 0; p->scrollX=x;p->scrollY=y;if(y<0)p->scrollY=0;else if(y+p->viewHeight>p->height)p->scrollY=p->height-p->viewHeight; if(x<0)p->scrollX=0;else if(p->viewWidth+x>p->width)p->scrollX=p->width-p->viewWidth;return 1;}
int GetPlaneScroll(unsigned plane, unsigned* x, unsigned* y)
{
  Plane* p = GetPlane(plane);
  if (p == 0) {
    *x = 0;
    *y = 0;
    return 0;
  }
  *x = p->scrollX;
  *y = p->scrollY;
  return 1;
}

/* A plane shows the screen's left..right, top..bottom from the same place of its surface. */
int SetPlaneRect(unsigned plane,int left,int top,int right,int bottom) {Plane* p=GetPlane(plane);if(p&&left>=0&&left<=640&&right>=0&&right<=640&&top>=0&&top<=480&&bottom>=0&&bottom<=480&&left<right&&top<bottom){p->x=left;p->scrollX=left;p->y=top;p->scrollY=top;p->viewWidth=right-left;p->viewHeight=bottom-top;return 1;}return 0;}

/* The blits. Surfaces by number (GetSurface) or by pointer; colorKey 1: the source's colour key is transparent;
   flags and fx: more of IDirectDrawSurface::Blt's (DDBLT_DDFX with a DDBLTFX that mirrors). */

/* All of surface src on dst, 640x480 at 0, 0. */
int BltScreen(int src, int dst, int colorKey) {
    return BltScreenEx(src, dst, colorKey, 0, 0);
}

int BltPlaneView(int src, int dst, int colorKey, int mode) {
    return BltPlaneViewEx(src, dst, colorKey, 0, 0, mode);
}

int BltScreenEx(int src,int dst,int colorKey,int flags,_DDBLTFX* fx) { RECT r,s;if(src==dst)return 0;SetRect(&r,0,0,640,480);SetRect(&s,0,0,640,480);return BltSurfaceEx(src,r,dst,s,colorKey,flags,fx);}

/* Surface src (a plane's) on dst by mode: 0, the part src's plane shows, where it shows it; 1, that part to the
   same part of dst's plane's scroll; 2, the part of src under dst's plane's view, to dst's 0, 0. */
int BltPlaneViewEx(int src,int dst,int colorKey,int flags,_DDBLTFX* fx,int mode) {
RECT r,s;
if(src==dst)return 0;
SetRect(&r,0,0,640,480);SetRect(&s,0,0,640,480);
int x,y,ox,oy,w,h; int n=GetPlaneOrder(src);
if(n!=-1){Plane*p=g_ddraw.planes[n];x=p->scrollX;y=p->scrollY;ox=p->x;oy=p->y;w=p->viewWidth;h=p->viewHeight;}
else{y=0;x=0;oy=0;ox=0;w=640;h=480;}
switch(mode){
case 0:SetRect(&r,x,y,x+w,y+h);SetRect(&s,ox,oy,ox+w,oy+h);break;
case 1:SetRect(&r,x,y,x+w,y+h);n=GetPlaneOrder(dst);if(n!=-1){Plane*p=g_ddraw.planes[n];x=p->scrollX;y=p->scrollY;}else{x=y=0;}SetRect(&s,x,y,x+w,y+h);break;
case 2:n=GetPlaneOrder(dst);if(n!=-1){Plane*p=g_ddraw.planes[n];x=p->x;y=p->y;w=p->viewWidth;h=p->viewHeight;}else{x=y=0;w=640;h=480;}SetRect(&r,x,y,x+w,y+h);SetRect(&s,0,0,w,h);break;
default:SetRect(&r,0,0,640,480);SetRect(&s,0,0,640,480);
}return BltSurfaceEx(src,r,dst,s,colorKey,flags,fx);
}

void BltSurface(int src,RECT srcRect,int dst,RECT dstRect,int colorKey){BltSurfaceEx(src,srcRect,dst,dstRect,colorKey,0,0);}

int BltToSurfaceId(IDirectDrawSurface* src,RECT srcRect,int dst,RECT dstRect,int colorKey){return BltToSurfaceIdEx(src,srcRect,dst,dstRect,colorKey,0,0);}

struct Args_00407780 { int a, b; RECT r; int g; RECT t; int l; unsigned m; };

int BltFromSurfaceId(int src,RECT srcRect,IDirectDrawSurface* dst,RECT dstRect,int colorKey){return BltFromSurfaceIdEx(src,srcRect,dst,dstRect,colorKey,0,0);}

int BltSurfaces(IDirectDrawSurface* src,RECT srcRect,IDirectDrawSurface* dst,RECT dstRect,int colorKey){return BltSurfacesEx(src,srcRect,dst,dstRect,colorKey,0,0);}

int BltSurfaceEx(int src,RECT srcRect,int dst,RECT dstRect,int colorKey,int flags,_DDBLTFX* fx){IDirectDrawSurface* s=GetSurface(src);IDirectDrawSurface* d=GetSurface(dst);return BltSurfacesEx(s,srcRect,d,dstRect,colorKey,flags,fx);}

int BltToSurfaceIdEx(IDirectDrawSurface* src,RECT srcRect,int dst,RECT dstRect,int colorKey,int flags,_DDBLTFX* fx){IDirectDrawSurface* d=GetSurface(dst);return BltSurfacesEx(src,srcRect,d,dstRect,colorKey,flags,fx);}

int BltFromSurfaceIdEx(int src,RECT srcRect,IDirectDrawSurface* dst,RECT dstRect,int colorKey,int flags,_DDBLTFX* fx){IDirectDrawSurface* s=GetSurface(src);return BltSurfacesEx(s,srcRect,dst,dstRect,colorKey,flags,fx);}

/* Clips a blit to dst's size, scaling the source's part with it (and mirrored, from the other side): 1 if nothing
   is left. (The source's size is the game's first parameter, which it doesn't use.) */
int ClipBlt(IDirectDrawSurface* src,RECT *s,IDirectDrawSurface* dst,RECT *d,unsigned flags,DDBLTFX *fx){
DDSURFACEDESC desc;
int sx=s->left,sy=s->top,dx=d->left,dy=d->top;
int sw=s->right-sx,sh=s->bottom-sy;
unsigned dw=d->right-dx,dh=d->bottom-dy;
unsigned ow=sw,oh=sh;
desc.dwSize=sizeof(desc);desc.dwFlags=DDSD_HEIGHT|DDSD_WIDTH;
dst->GetSurfaceDesc(&desc);
if((int)dx<0){unsigned cut=-(sw*dx)/dw;sx+=cut;sw-=cut;dw+=dx;dx=0;}
if(dw+dx>desc.dwWidth){unsigned cut=dw-desc.dwWidth+dx;sw-=cut*sw/dw;dw-=cut;}
if((flags&DDBLT_DDFX)&&fx&&(fx->dwDDFX&DDBLTFX_MIRRORLEFTRIGHT)){if(sx==0)sx=ow-sw;else sx=0;}
if((int)dy<0){unsigned cut=-(sh*dy)/dh;sy+=cut;sh-=cut;dh+=dy;dy=0;}
if(dh+dy>desc.dwHeight){unsigned cut=dh-desc.dwHeight+dy;sh-=cut*sh/dh;dh-=cut;}
if((flags&DDBLT_DDFX)&&fx&&(fx->dwDDFX&DDBLTFX_MIRRORUPDOWN)){if(sy==0)sy=oh-sh;else sy=0;}
if((int)sw>0&&(int)sh>0&&(int)dw>0&&(int)dh>0){
s->left=sx;s->top=sy;d->left=dx;d->top=dy;
s->right=sw+sx;s->bottom=sh+sy;d->right=dw+dx;d->bottom=dh+dy;return 0;
}return 1;
}

/* The blit everything comes to: clipped, retried while the surfaces are lost; dst's plane is drawn again. */
int BltSurfacesEx(IDirectDrawSurface* src,RECT srcRect,IDirectDrawSurface* dst,RECT dstRect,int colorKey,int flags,_DDBLTFX* fx) {
GetSurfaceId(src); int dstId=GetSurfaceId(dst);
if(ClipBlt(src,&srcRect,dst,&dstRect,flags,(DDBLTFX*)fx)==1)return 1;
int result;
for(;;) {
if(colorKey) {SetColorKeyOf(src);result=dst->Blt(&dstRect,src,&srcRect,flags|DDBLT_WAIT|DDBLT_KEYSRC|DDBLT_ASYNC,(DDBLTFX*)fx);}
else result=dst->Blt(&dstRect,src,&srcRect,flags|DDBLT_WAIT|DDBLT_ASYNC,(DDBLTFX*)fx);
if(!result)break;
if(result==DDERR_SURFACELOST) {DebugTrace0("Surface Lost!\n");if(!RestoreSurfaces())return 0;}
}
do {result=dst->GetBltStatus(DDGBS_ISBLTDONE);}while(result && result!=DDERR_NOBLTHW);
if(dstId)SetRedraw(dstId,1);return 1;
}

int func_00407780(Args_00407780 p) {
int GetSurface(int); DDSURFACEDESC desc; int obj=GetSurface(p.a);if(!obj)return 0;
unsigned width=p.r.right-p.r.left,height=p.r.bottom-p.r.top,stride=width*2;
int result=BlendPixels(p.b,stride,0,0,width,height,p.g,(p.t.right-p.t.left)*2,0,0,p.t.right-p.t.left,p.t.bottom-p.t.top,p.l,p.m,0,0);
char* src=(char*)p.g;
if(result){desc.dwSize=108;int err=((IDirectDrawSurface*)obj)->Lock((LPRECT)0,&desc,0,(HANDLE)0);while(err==0x8876021c)err=((IDirectDrawSurface*)obj)->Lock((LPRECT)0,&desc,0,(HANDLE)0);if(err)return 0;
unsigned end=p.t.top+height;for(unsigned y=p.t.top;y<end;++y){memcpy((char*)desc.lpSurface+desc.lPitch*y+p.t.left*2,src,stride);src+=stride;}
((IDirectDrawSurface*)obj)->Unlock((LPVOID)0);}return result;
}
/* src on dst blended: alphaMode's low 16 bits are the alpha (256: opaque), its high ones the mode (BlendPixels). */
int BlendSurfaces(IDirectDrawSurface* src,RECT srcRect,IDirectDrawSurface* dst,RECT dstRect,int colorKey,unsigned alphaMode){return BlendSurfacesEx(src,srcRect,dst,dstRect,colorKey,alphaMode,0);}





static __forceinline int Blend_00407950(IDirectDrawSurface* a,RECT* s,IDirectDrawSurface* b,RECT* d,int e,unsigned f,int g){
int sx=s->left,sy=s->top,dx=d->left,dy=d->top;
int sw=s->right-sx,sh=s->bottom-sy;
unsigned dw=d->right-dx,dh=d->bottom-dy;
unsigned mode=f&0xffff0000,alpha=f&65535;
DDSURFACEDESC ds,dd,dt;RECT r;IDirectDrawSurface* temp;
if(mode!=0&&mode!=0x10000){
 {int hr; ds.dwSize=sizeof(ds); while((hr=((IDirectDrawSurface*)a)->Lock(0,&ds,0,0))==DDERR_WASSTILLDRAWING); if(hr)return 1;}
 {int hr; dd.dwSize=sizeof(dd); while((hr=((IDirectDrawSurface*)b)->Lock(0,&dd,0,0))==DDERR_WASSTILLDRAWING); if(hr)return 1;}
BlendPixels((int)ds.lpSurface,ds.lPitch,sx,sy,sw,sh,(int)dd.lpSurface,dd.lPitch,dx,dy,dw,dh,e,alpha,mode,g);
((IDirectDrawSurface*)a)->Unlock(0);((IDirectDrawSurface*)b)->Unlock(0);
return 1;
}else if(g_ddraw.backIsFlip){
 SetRect(&r,0,0,dw,dh);
 temp=NewSystemSurface(dw,dh);
 {int hr; while(1){hr=temp->Blt(&r,(LPDIRECTDRAWSURFACE)b,(LPRECT)d,DDBLT_WAIT,0); if(hr==DD_OK)break; if(hr==DDERR_SURFACELOST){if(!((int (*)(...))RestoreSurfaces)())break;}}}
 {int hr; do hr=temp->GetBltStatus(DDGBS_ISBLTDONE);while(hr&&hr!=DDERR_NOBLTHW);}
 {int hr; ds.dwSize=sizeof(ds);
 while((hr=((IDirectDrawSurface*)a)->Lock(0,&ds,0,0))==DDERR_WASSTILLDRAWING);
 if(!hr){
  dt.dwSize=sizeof(dt);
  while((hr=temp->Lock(0,&dt,0,0))==DDERR_WASSTILLDRAWING);
  if(!hr){
   BlendPixels((int)ds.lpSurface,ds.lPitch,sx,sy,sw,sh,(int)dt.lpSurface,dt.lPitch,0,0,dw,dh,e,alpha,mode,g);
   ((IDirectDrawSurface*)a)->Unlock(0);temp->Unlock(0);
   {int hr; while(1){hr=((IDirectDrawSurface*)b)->Blt((LPRECT)d,temp,&r,DDBLT_WAIT,0); if(hr==DD_OK)break; if(hr==DDERR_SURFACELOST){if(!((int (*)(...))RestoreSurfaces)())break;}}}
   do hr=((IDirectDrawSurface*)b)->GetBltStatus(DDGBS_ISBLTDONE);while(hr&&hr!=DDERR_NOBLTHW);
  }
 }}
 FreeSurface(temp);
 return 1;
}else{
 {int hr; ds.dwSize=sizeof(ds); while((hr=((IDirectDrawSurface*)a)->Lock(0,&ds,0,0))==DDERR_WASSTILLDRAWING); if(hr)return 1;}
 {int hr; dd.dwSize=sizeof(dd); while((hr=((IDirectDrawSurface*)b)->Lock(0,&dd,0,0))==DDERR_WASSTILLDRAWING); if(hr)return 1;}
BlendPixels((int)ds.lpSurface,ds.lPitch,sx,sy,sw,sh,(int)dd.lpSurface,dd.lPitch,dx,dy,dw,dh,e,alpha,mode,g);
((IDirectDrawSurface*)a)->Unlock(0);((IDirectDrawSurface*)b)->Unlock(0);
return 1;
}
}
int BlendSurfacesEx(IDirectDrawSurface* a,RECT s,IDirectDrawSurface* b,RECT d,int e,unsigned f,int g){
if(ClipBlt(a,&s,b,&d,0,0)==1)return 1;
return Blend_00407950(a,&s,b,&d,e,f,g);
}


int BlitKeyed565(int,int,int,int,int,int,int,int,int,int,int,int,unsigned,int,short,int);
int Blit565(int,int,int,int,int,int,int,int,int,int,int,int,unsigned,int,short,int);
int BlitKeyed555(int,int,int,int,int,int,int,int,int,int,int,int,unsigned,int,short,int);
int Blit555(int,int,int,int,int,int,int,int,int,int,int,int,unsigned,int,short,int);
int BlendPixels(int a1,int a2,int a3,int a4,int a5,int a6,int a7,int a8,int a9,int a10,int a11,int a12,int a13,unsigned a14,int a15,int a16) {if(a14>256)a14=256; unsigned mask=((int (*)(int))GetColorMask)(2)|((int (*)(int))GetColorMask)(1)|((int (*)(int))GetColorMask)(0);if((mask&65535)==65535){if(a13)BlitKeyed565(a7,a8,a9,a10,a11,a12,a1,a2,a3,a4,a5,a6,a14,a15,(*(short*)&g_ddraw.colorKey),a16);else Blit565(a7,a8,a9,a10,a11,a12,a1,a2,a3,a4,a5,a6,a14,a15,(*(short*)&g_ddraw.colorKey),a16);}else {if(a13)BlitKeyed555(a7,a8,a9,a10,a11,a12,a1,a2,a3,a4,a5,a6,a14,a15,(*(short*)&g_ddraw.colorKey),a16);else Blit555(a7,a8,a9,a10,a11,a12,a1,a2,a3,a4,a5,a6,a14,a15,(*(short*)&g_ddraw.colorKey),a16);}return 1;}

void SetScreenFade(unsigned fade)
{
  if (0x100 < fade) {
    fade = 0x100;
  }
  g_ddraw.screenFade = fade;
}

void SetScreenFadeMode(int a0) {
    
    g_ddraw.screenFadeMode = a0;
}


/* The screen fade: C compiled with optimisation off, around the game's hand-written 16-bit pixel loops.
 * level (0..256) scales every pixel of the 640x480 screen by 256 - level; mode 0 fades to black, mode 1 to white.
 * The pixel format comes from GetColorMask's red, green and blue masks: 5-6-5 unless they make 0x7FFF (5-5-5). */






/* The game's code for this function is unoptimised (every local stored and reloaded, `while (1)` tested). */
int FadeScreen(int level, int mode)
{
    /* Steering: at /Od, Visual C++ 6 lays out locals by a hash of their names (bucket by bucket, the last declared
     * first in a shared bucket), not by declaration order. These names, declared in this order, give the game's
     * frame: gBit at ebp-4 down to sel at ebp-0xBC. */
    int sel;
    int m;
    HRESULT hrBlt2;
    BOOL bOk;
    HRESULT lockResult;
    HRESULT hr;
    int rBit;
    int h;
    LPDIRECTDRAWSURFACE frontSurf;
    int bBit;
    int ypos;
    int pixels;
    int width;
    int xpos;
    DDSURFACEDESC desc;
    LPDIRECTDRAWSURFACE lpWork;
    RECT rc;
    int gBit;

    ypos = 0;
    xpos = ypos;
    width = 640;
    h = 480;
    SetRect(&rc, xpos, ypos, xpos + width, ypos + h);
    pixels = width * h;
    rBit = ((unsigned short (*)(int))GetColorMask)(0);
    gBit = ((unsigned short (*)(int))GetColorMask)(1);
    bBit = ((unsigned short (*)(int))GetColorMask)(2);
    g_fadeScale = 256 - level;
    frontSurf = ((LPDIRECTDRAWSURFACE (*)(int))GetSurface)(2);
    if (g_ddraw.backIsFlip) {
        lpWork = ((LPDIRECTDRAWSURFACE (*)(int, int))NewSystemSurface)(width, h);
        while (1) {
            hr = lpWork->Blt(&rc, frontSurf, &rc, DDBLT_WAIT, 0);
            if (hr == DD_OK) break;
            if (hr == DDERR_SURFACELOST && !RestoreSurfaces()) break;
        }
        do hr = lpWork->GetBltStatus(DDGBS_ISBLTDONE);
        while (hr != DD_OK && hr != DDERR_NOBLTHW);
    } else {
        lpWork = frontSurf;
    }
    desc.dwSize = sizeof(desc);
retry:
    lockResult = lpWork->Lock(0, &desc, 0, 0);
    if (lockResult == DDERR_WASSTILLDRAWING) goto retry;
    if (lockResult != DD_OK) bOk = FALSE;
    else bOk = TRUE;
    if (!bOk) return FALSE;
    m = mode;
    /* The dispatch on m (a copy of m in sel, then `cmp 0`, `sub 1`, `cmp 0` on it in memory) opens the same block
     * as the hand-written loops. It is most likely the original's own assembly: no switch Visual C++ 6 RTM compiles
     * with optimisation off tests that way (it compares with each case value; about 400 forms were tried). If the
     * original was a switch after all, these lines stand in for it (steering), with the same meaning. */
    sel = m;
    __asm {
            cmp sel, 0
            je fade
            sub sel, 1
            cmp sel, 0
            je white
            jmp unlock
        fade:  /* the game's hand-written loop from here to the end of the block */
            push eax
            push ebx
            push ecx
            push edx
            push esi
            push edi
            push ebp
            mov eax, rBit
            or eax, gBit
            or eax, bBit
            mov esi, desc.lpSurface
            mov edi, desc.lpSurface
            mov edx, pixels
            mov ebp, g_fadeScale
            cmp eax, 0x7fff
            je fade555
        fade565:
            mov ax, word ptr [esi]
            mov bx, ax
            mov cx, ax
            and eax, 0xf800
            and ebx, 0x7e0
            and ecx, 0x1f
            imul eax, ebp
            imul ebx, ebp
            imul ecx, ebp
            and eax, 0xf80000
            and ebx, 0x7e000
            and ecx, 0x1f00
            or ecx, eax
            or ecx, ebx
            shr ecx, 8
            mov word ptr [edi], cx
            add esi, 2
            add edi, 2
            dec edx
            jne fade565
            jmp fadedone
        fade555:
            mov ax, word ptr [esi]
            mov bx, ax
            mov cx, ax
            and eax, 0x7c00
            and ebx, 0x3e0
            and ecx, 0x1f
            imul eax, ebp
            imul ebx, ebp
            imul ecx, ebp
            and eax, 0x7c0000
            and ebx, 0x3e000
            and ecx, 0x1f00
            or ecx, eax
            or ecx, ebx
            shr ecx, 8
            mov word ptr [edi], cx
            add esi, 2
            add edi, 2
            dec edx
            jne fade555
        fadedone:
            pop ebp
            pop edi
            pop esi
            pop edx
            pop ecx
            pop ebx
            pop eax
            jmp unlock
        white: /* the same, adding a growing amount of white */
            push eax
            push ebx
            push ecx
            push edx
            push esi
            push edi
            push ebp
            mov eax, rBit
            or eax, gBit
            or eax, bBit
            mov esi, desc.lpSurface
            mov edi, desc.lpSurface
            mov edx, pixels
            mov ebp, g_fadeScale
            mov ebx, ebp
            neg ebx
            add ebx, 0x100
            imul ebx, ebx, 0x1f
            shr ebx, 8
            cmp eax, 0x7fff
            je white555
        white565:
            push ebx
            mov ax, word ptr [esi]
            mov bx, ax
            mov cx, ax
            and eax, 0xf800
            and ebx, 0x7e0
            and ecx, 0x1f
            imul eax, ebp
            imul ebx, ebp
            imul ecx, ebp
            and eax, 0xf80000
            and ebx, 0x7e000
            and ecx, 0x1f00
            or ecx, eax
            or ecx, ebx
            shr ecx, 8
            pop ebx
            mov eax, ebx
            add ecx, eax
            shl eax, 6
            add ecx, eax
            shl eax, 5
            add ecx, eax
            mov word ptr [edi], cx
            add esi, 2
            add edi, 2
            dec edx
            jne white565
            jmp whitedone
        white555:
            push ebx
            mov ax, word ptr [esi]
            mov bx, ax
            mov cx, ax
            and eax, 0x7c00
            and ebx, 0x3e0
            and ecx, 0x1f
            imul eax, ebp
            imul ebx, ebp
            imul ecx, ebp
            and eax, 0x7c0000
            and ebx, 0x3e000
            and ecx, 0x1f00
            or ecx, eax
            or ecx, ebx
            shr ecx, 8
            pop ebx
            mov eax, ebx
            add ecx, eax
            shl eax, 5
            add ecx, eax
            shl eax, 5
            add ecx, eax
            mov word ptr [edi], cx
            add esi, 2
            add edi, 2
            dec edx
            jne white555
        whitedone:
            pop ebp
            pop edi
            pop esi
            pop edx
            pop ecx
            pop ebx
            pop eax
    }
unlock:
    lpWork->Unlock(0);
    if (g_ddraw.backIsFlip) {
        while (1) {
            hrBlt2 = frontSurf->Blt(&rc, lpWork, &rc, DDBLT_WAIT, 0);
            if (hrBlt2 == DD_OK) break;
            if (hrBlt2 == DDERR_SURFACELOST && !RestoreSurfaces()) break;
        }
        do hrBlt2 = frontSurf->GetBltStatus(DDGBS_ISBLTDONE);
        while (hrBlt2 != DD_OK && hrBlt2 != DDERR_NOBLTHW);
        FreeSurface(lpWork);
    }
    return TRUE;
}




#define SetRect (*SetRect)


/* Draws the part srcRect of src on dst turned by angle (256 a radian) about dstRect's top left corner (left .. bottom:
   the corners' offsets from it), or keystoned by zoom4 (SprBufSprite's), mirrored by fx. */
int BltRotated(IDirectDrawSurface* src,RECT* srcRect,IDirectDrawSurface* dst,RECT* dstRect,int colorKey,unsigned flags,_DDBLTFX* fx,int angle,int* zoom4,int left,int right,int top,int bottom) {

void DrawQuad(int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int);
void DrawQuadKeyed(int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,short);
DDSURFACEDESC srcDesc,dstDesc;
int l=srcRect->left,t=srcRect->top,r=srcRect->right-1,b=srcRect->bottom-1;
double a=angle*0.00390625;
int ox=dstRect->left-left,oy=dstRect->top-top;
int x0,y0,x1,y1,x2,y2,x3,y3;

if(!zoom4){
x0=(int)(left*cos(a)-top*sin(a))+ox;y0=(int)(left*sin(a)+top*cos(a))+oy;
x1=(int)(right*cos(a)-top*sin(a))+ox;y1=(int)(right*sin(a)+top*cos(a))+oy;
x2=(int)(right*cos(a)-bottom*sin(a))+ox;y2=(int)(right*sin(a)+bottom*cos(a))+oy;
x3=(int)(left*cos(a)-bottom*sin(a))+ox;y3=(int)(left*sin(a)+bottom*cos(a))+oy;
}else{
x0=(int)((zoom4[0]*left)*cos(a)-(zoom4[3]*top)*sin(a))/65536+ox;y0=(int)((zoom4[0]*left)*sin(a)+(zoom4[3]*top)*cos(a))/65536+oy;
x1=(int)((zoom4[0]*right)*cos(a)-(zoom4[1]*top)*sin(a))/65536+ox;y1=(int)((zoom4[0]*right)*sin(a)+(zoom4[1]*top)*cos(a))/65536+oy;
x2=(int)((zoom4[2]*right)*cos(a)-(zoom4[1]*bottom)*sin(a))/65536+ox;y2=(int)((zoom4[2]*right)*sin(a)+(zoom4[1]*bottom)*cos(a))/65536+oy;
x3=(int)((zoom4[2]*left)*cos(a)-(zoom4[3]*bottom)*sin(a))/65536+ox;y3=(int)((zoom4[2]*left)*sin(a)+(zoom4[3]*bottom)*cos(a))/65536+oy;
}
if(flags&DDBLT_DDFX){
int tmp;
if(((DDBLTFX*)fx)->dwDDFX&DDBLTFX_MIRRORLEFTRIGHT){tmp=x0;x0=x1;x1=tmp;tmp=y0;y0=y1;y1=tmp;tmp=x2;x2=x3;x3=tmp;tmp=y2;y2=y3;y3=tmp;}
if(((DDBLTFX*)fx)->dwDDFX&DDBLTFX_MIRRORUPDOWN){tmp=x0;x0=x3;x3=tmp;tmp=y0;y0=y3;y3=tmp;tmp=x1;x1=x2;x2=tmp;tmp=y1;y1=y2;y2=tmp;}
}
srcDesc.dwSize=sizeof(srcDesc);int hr=src->Lock(0,&srcDesc,0,0);
while(hr==DDERR_WASSTILLDRAWING) hr=src->Lock(0,&srcDesc,0,0);
if(hr)return 0;
dstDesc.dwSize=sizeof(dstDesc);hr=dst->Lock(0,&dstDesc,0,0);
while(hr==DDERR_WASSTILLDRAWING) hr=dst->Lock(0,&dstDesc,0,0);
if(hr)return 0;
if(!colorKey)DrawQuad((int)dstDesc.lpSurface,dstDesc.lPitch,x0,y0,x1,y1,x2,y2,x3,y3,(int)srcDesc.lpSurface,srcDesc.lPitch,l,t,r,t,r,b,l,b);
else DrawQuadKeyed((int)dstDesc.lpSurface,dstDesc.lPitch,x0,y0,x1,y1,x2,y2,x3,y3,(int)srcDesc.lpSurface,srcDesc.lPitch,l,t,r,t,r,b,l,b,(short)g_ddraw.colorKey);
src->Unlock(0);
dst->Unlock(0);
return 1;
}

/* Draws the polygon (SprBufPoly: its points scaled, turned about z, then y and x in perspective at its depth, moved
   to x, y) on surface. */
int DrawPoly(IDirectDrawSurface* surface,SprBufPoly* p){
void FillQuad(unsigned,unsigned,int,int,int,int,int,int,int,int,short);
DDSURFACEDESC desc;int tx[4],z[4],tz[4],x[4],y[4],ty[4];
desc.dwSize=sizeof(desc);
int hr;
hr=surface->Lock(0,&desc,0,0);while(hr==DDERR_WASSTILLDRAWING){hr=surface->Lock(0,&desc,0,0);}
if(hr)return 0;
int sx=p->scaleX,sy=p->scaleY;int i;
int* vertex=(int*)&p->points[0].y;   /* (a pointer to the points' y: steering) */
for(i=0;i<4;i++,vertex+=2){x[i]=vertex[-1]*sx/65536;y[i]=sy*vertex[0]/65536;}
if(p->angles[2]){
double a=p->angles[2]*0.00390625;double c=cos(a),s=sin(a);
for(i=0;i<4;i++){tx[i]=(int)(x[i]*c-y[i]*s);ty[i]=(int)(x[i]*s+y[i]*c);x[i]=tx[i];y[i]=ty[i];}
}
int depth=p->depth;int dy=depth*sy/65536;
if(p->angles[1]){
double a=p->angles[1]*0.00390625;double c=cos(a),s=sin(a);
for(i=0;i<4;i++){tx[i]=(int)(x[i]*c);tz[i]=(int)(x[i]*s);x[i]=tx[i];z[i]=tz[i];y[i]=(z[i]+dy)*y[i]/dy;}
}
int dx=depth*sx/65536;
if(p->angles[0]){
double a=p->angles[0]*0.00390625;double c=cos(a),s=sin(a);
for(i=0;i<4;i++){ty[i]=(int)(y[i]*c-z[i]*s);tz[i]=(int)(y[i]*s+z[i]*c);y[i]=ty[i];z[i]=tz[i];x[i]=(z[i]+dx)*x[i]/dx;}
}
for(i=0;i<4;i++){x[i]+=p->x;y[i]+=p->y;}
FillQuad((unsigned)desc.lpSurface,desc.lPitch,x[0],y[0],x[1],y[1],x[2],y[2],x[3],y[3],*(short*)&p->color);
surface->Unlock(0);
return 1;
}

void ClearSurface(int a,int b) { RECT r; SetRect(&r,0,0,640,480); ClearSurfaceRect(a,r,b); }

/* All of the plane's surface (or 640x480). */
void ClearPlaneSurface(int plane,int colorKey) { RECT r; Plane* p=GetPlane(plane); if(!p) SetRect(&r,0,0,640,480); else SetRect(&r,0,0,p->width,p->height); ClearSurfaceRect(plane,r,colorKey); }

/* Fills r of surface number id with the colour key (colorKey 1) or black; a plane's scroll goes back to 0, 0. Not the
   primary surface. */
int ClearSurfaceRect(int id,RECT r,int colorKey) {  int FillSurfaceRect(...); if(id==1)return 0; if(GetPlaneOrder(id)!=-1) { Plane* p=GetPlane(id); p->scrollX=0; p->scrollY=0; } IDirectDrawSurface* surface=GetSurface(id); return FillSurfaceRect(surface,r,colorKey); }

int FillSurfaceRect(int *surface,RECT r,int flag) {
   unsigned data[25]; unsigned *p=data; for(int i=25;i;--i)*p++=0; data[0]=100; data[20]=flag ? g_ddraw.colorKey : 0;
 int hr;
 while(1) {
  hr=((IDirectDrawSurface*)surface)->Blt((LPRECT)&r,(LPDIRECTDRAWSURFACE)0,(LPRECT)0,0x400,(LPDDBLTFX)data);
  if(!hr) break;
  if(hr==(int)0x887601c2 && !RestoreSurfaces()) return 0;
 }
 do { hr=((IDirectDrawSurface*)surface)->GetBltStatus(2); } while(hr && hr!=(int)0x8876023f);
 return 1;
}

int CreatePoolSurfaceIn(int width,int height,int mode);
/* A new surface in the pool: its index; -1 if there's no room or no surface. */
int CreatePoolSurface(int width, int height) {
    return CreatePoolSurfaceIn(width, height, 0);
}

/* mode 0: in system memory, 1: in video memory if it can be. */
int CreatePoolSurfaceIn(int width,int height,int mode)
{
  unsigned i;
  for(i=0; i<1024; i++) {
    if(g_ddraw.pool[i]==0) break;
  }
  if(i>=1024) return -1;
  switch(mode) {
  case 0:g_ddraw.pool[i]=NewSystemSurface(width,height);break;
  case 1:g_ddraw.pool[i]=NewVideoSurface(width,height);break;
  default:g_ddraw.pool[i]=0;
  }
  if(!g_ddraw.pool[i]) return -1;
  return i;
}

int ReleasePoolSurface(int i) {  IDirectDrawSurface* p=g_ddraw.pool[i]; if(p) { p->Release(); g_ddraw.pool[i]=0; } return 1; }

IDirectDrawSurface* GetPoolSurface(int i)
{
  return g_ddraw.pool[i];
}

int FindPoolSurface(IDirectDrawSurface* v){int i;for(i=0;i<1024;++i)if(g_ddraw.pool[i]==v)return i;return -1;}

/* A pool surface becomes the plane's, the plane's goes in its place in the pool. */
int SwapPlaneSurface(int a,int b) {
IDirectDrawSurface* p=GetSurface(a);
IDirectDrawSurface* q=GetPoolSurface(b);
if(p && q) {
switch(a) {
case 4:g_ddraw.plane[0]=q; break;
case 5:g_ddraw.plane[1]=q; break;
case 6:g_ddraw.plane[2]=q; break;
case 7:g_ddraw.plane[3]=q; break;
case 8:g_ddraw.plane[4]=q; break;
default: return 0;
}
g_ddraw.pool[b]=p; return 1;
} return 0;
}

void PaintRect(int a,int b,RECT r,int c) { int PaintRectEx(...); PaintRectEx(a,b,r,c,1); }

int PaintRectEx(int a,int b,RECT r,int c,int d) { int GetSurface(int); int PaintSurfaceRectEx(...); if(a==1)return 0; int p=GetSurface(a); if(!p)return 0; return PaintSurfaceRectEx(p,b,r,c,d)!=0; }

void PaintSurfaceRect(int a,int b,RECT r,int c) { int PaintSurfaceRectEx(...); PaintSurfaceRectEx(a,b,r,c,1); }


#undef SetRect








struct DDSurf4093;
struct DDSurfVtbl4093 { void* f0[17]; int (__stdcall *GetDC)(DDSurf4093*,int*); void* f1[8]; int (__stdcall *ReleaseDC)(DDSurf4093*,int); };
struct DDSurf4093 { DDSurfVtbl4093* vtbl; };

struct Rect_00408FF0 { int left, top, right, bottom; };
struct Gdi_004095C0 { int dc, memdc, bitmap; };   /* the screen DC, the memory DC and the loaded bitmap, kept together */





int PaintSurfaceRectEx(int *surf, int color, Rect_00408FF0 r, int mode, int id) {
int ColorToPixel(...), GetSurface(...), BlendSurfacesEx(...);

int fx[25];
int sd[27];
int c, x, y, cnt, row, ym, offset;
unsigned int hr;
short *p;
c = ColorToPixel(2, color);
switch (mode) {
case 0:
  memset(fx, 0, sizeof(fx));
  fx[0] = 100;
  fx[20] = c;
  do {
    do {
      hr = ((IDirectDrawSurface*)surf)->Blt((LPRECT)&r,(LPDIRECTDRAWSURFACE)0,(LPRECT)0,0x400,(LPDDBLTFX)fx);
      if(hr==0)goto blit_status;
    }while(hr!=0x887601c2);
    hr=RestoreSurfaces();
    if(!hr)return hr;
  }while(1);
blit_status:
  do {
    hr = ((IDirectDrawSurface*)surf)->GetBltStatus(2);
    switch(hr){case 0:goto done;case 0x8876023f:return 1;}
  }while(1);
case 1:
  sd[0] = 0x6c;
  while (((IDirectDrawSurface*)surf)->Lock((LPRECT)0,(LPDDSURFACEDESC)sd,0,(HANDLE)0) == 0x8876021c);
  cnt = 0;
  for (y = r.top; y < r.bottom; y++) {
    p = (short*)sd[9] + (r.left + y*640);
    for (x = r.left; x < r.right; p++, x++) {
      ym=y%2;
      if ((x % 2 + ym) % 2) *p = (short)c;
      else *p = (*(short*)&g_ddraw.colorKey);
      if (cnt++ >= 0xa0) {
        ((IDirectDrawSurface*)surf)->Unlock((LPVOID)0);
        while (((IDirectDrawSurface*)surf)->Lock((LPRECT)0,(LPDDSURFACEDESC)sd,0,(HANDLE)0) == 0x8876021c);
        cnt = 0;
        p = (short*)sd[9] + (x + y*640);
      }
    }
  }
  ((IDirectDrawSurface*)surf)->Unlock((LPVOID)0);
  return 1;
case 2: case 3: case 4: case 5:
  BlendSurfacesEx(GetSurface(id), r, surf, r, 1, (0x100 >> (char)(mode - 1)) + 0x70000, c);
  break;
case 6: case 7: case 8: case 9:
  BlendSurfacesEx(GetSurface(id), r, surf, r, 1, (0x100 >> (char)(mode - 5)) + 0x70000, c);
  break;
}
done:
return 1;
}





int DrawSurfaceText(char* text,int x,int y,int flag,int surfid,int font)
{
  int GetSurface(...);
  int surface,hr,len;
  int hdc;

  while(1){
    surface = GetSurface(surfid);
    hr = ((IDirectDrawSurface*)surface)->GetDC((HDC *)&hdc);
    if(hr==0)goto acquired;
    if(hr==0x887601c2&&!RestoreSurfaces())break;
  }
  return 0;
 acquired:
  ((int (__stdcall *)(int,int))SelectObject)(hdc,font);
  if (flag) {
    ((int (__stdcall *)(int,unsigned int))SetTextColor)(hdc,0xf0f0f);
    ((int (__stdcall *)(int,unsigned int))SetBkColor)(hdc,0xffff00);
    ((int (__stdcall *)(int,int,int,const char*,int,int,int,int))TabbedTextOutA)(hdc,x+1,y+1,text,((int (__stdcall *)(const char*))lstrlen)(text),0,0,0);
    ((int (__stdcall *)(int,unsigned int))SetTextColor)(hdc,0xffffff);
    ((int (__stdcall *)(int,int))SetBkMode)(hdc,1);
    ((int (__stdcall *)(int,int,int,const char*,int,int,int,int))TabbedTextOutA)(hdc,x,y,text,((int (__stdcall *)(const char*))lstrlen)(text),0,0,0);
  }
  hr = ((int (__stdcall *)(int,const char*,int,int,int))GetTabbedTextExtentA)(hdc,text,((int (__stdcall *)(const char*))lstrlen)(text),0,0);
  ((IDirectDrawSurface*)surface)->ReleaseDC((HDC)hdc);
  return hr;
}

int ResizePlane(int a,int b,unsigned int w,unsigned int h) {
 int GetPlane(...); int CreatePoolSurface(...);int DebugTrace0(...);int DebugTrace2(...);int SwapPlaneSurface(...);int ClearSurface(...);
 if(w<640)w=640;if(h<480)h=480;
 unsigned int* p=(unsigned int*)GetPlane(a);int id=CreatePoolSurface(w,h);
 if(id==-1){DebugTrace0("Surface Resize Failed\n");return 0;}
 DebugTrace2("Surface Resized Width=%d Height=%d\n",w,h);SwapPlaneSurface(a,id);ClearSurface(a,b);
 p[2]=w;p[3]=h;p[8]=id;if(p[6]+p[4]>w)p[6]=w-p[4];if(p[7]+p[5]>h)p[7]=h-p[5];return 1;
}

int LoadBitmapFile(char* name,int x,int y,int color,int id)
{
int DebugTrace2(...),FileOpenRead(...),FileRead(...),FileClose(...),GetPlaneOrder(...),GetPlane(...),SwapPlaneSurface(...),ClearSurface(...),ReleasePoolSurface(...),ResizePlane(...),CreatePoolSurface(...),GetPoolSurface(...),BltToSurfaceId(...),DebugTrace0(...);


Gdi_004095C0 gdi;int imageid;int* surf;
BITMAPINFOHEADER hdr;RECT r;char tag[14];DDSURFACEDESC desc;
DebugTrace2("LoadBitmap Filename %s, Surface:%d\n",name,id);
int f=FileOpenRead(name);
if(f==-1)return 0;
FileRead(f,tag,0xe);
FileRead(f,&hdr,sizeof(hdr));
FileClose(f);
if(GetPlaneOrder(id)!=-1){
Plane* p=(Plane*)GetPlane(id);
p->scrollX=0;p->scrollY=0;
if(p->poolSurface!=-1){
SwapPlaneSurface(id,p->poolSurface);
ClearSurface(id,color);
ReleasePoolSurface(p->poolSurface);
p->width=640;p->height=480;p->poolSurface=-1;
}
if(x+hdr.biWidth>640||y+hdr.biHeight>480){
if(!ResizePlane(id,color,x+hdr.biWidth,y+hdr.biHeight))return 0;
}
}else if(x+hdr.biWidth>640||y+hdr.biHeight>480)goto ERR;
g_ddraw.bitmapRect.left=x;g_ddraw.bitmapRect.right=x+hdr.biWidth;g_ddraw.bitmapRect.top=y;g_ddraw.bitmapRect.bottom=y+hdr.biHeight;
imageid=CreatePoolSurface(x+hdr.biWidth,y+hdr.biHeight);
surf=(int*)GetPoolSurface(imageid);
if(!surf)return 0;
ClearSurface(0xc,color);
gdi.bitmap=((int (__stdcall*)(int,const char*,int,int,int,int))LoadImageA)(0,name,0,0,0,0x2010);
if(gdi.bitmap){
desc.dwSize=108;desc.dwFlags=6;
((IDirectDrawSurface*)surf)->GetSurfaceDesc(&desc);
if(((IDirectDrawSurface*)surf)->GetDC((HDC *)&gdi.dc)==0){
gdi.memdc=((int (__stdcall*)(int))CreateCompatibleDC)(0);
if(gdi.memdc){
((int (__stdcall*)(int,int))SelectObject)(gdi.memdc,gdi.bitmap);
((int (__stdcall*)(int,int,int,int,int,int,int,int,int))BitBlt)(gdi.dc,x,y,desc.dwWidth,desc.dwHeight,gdi.memdc,0,0,0xcc0020);
if(hdr.biBitCount==16){
for(unsigned j=0;j<(unsigned)hdr.biHeight;++j)
for(unsigned i=0;i<(unsigned)hdr.biWidth;++i)
{ int pixel=((int (__stdcall*)(int,int,int))GetPixel)(gdi.memdc,i,j); if(pixel==0xffff00)((int (__stdcall*)(int,int,int,unsigned int))SetPixel)(gdi.dc,i+x,j+y,pixel); }
}
((int (__stdcall*)(int))DeleteDC)(gdi.memdc);
((IDirectDrawSurface*)surf)->ReleaseDC((HDC)gdi.dc);
((int (__stdcall*)(int))DeleteObject)(gdi.bitmap);
((int (__stdcall*)(RECT*,int,int,int,int))SetRect)(&r,x,y,x+hdr.biWidth,y+hdr.biHeight);
if(!BltToSurfaceId((int)surf,r,id,r,color)){DebugTrace0("Blt Failed\n");return 0;}
ReleasePoolSurface(imageid);
return 1;
}
((IDirectDrawSurface*)surf)->ReleaseDC((HDC)gdi.dc);
}
((int (__stdcall*)(int))DeleteObject)(gdi.bitmap);
}
ReleasePoolSurface(imageid);
return 0;
ERR:
DebugTrace0("Bitmap Size is too Large\n");
return 0;
}
void GetBitmapRect(RECT* rect)
{
  rect->left = g_ddraw.bitmapRect.left;
  rect->top = g_ddraw.bitmapRect.top;
  rect->right = g_ddraw.bitmapRect.right;
  rect->bottom = g_ddraw.bitmapRect.bottom;
}

int GetBmxSurface(int x,int y,int w,int h,int surf,int b) {
 int GetSurfaceId(...),GetPlaneOrder(...),GetPlane(...),SwapPlaneSurface(...),ClearSurface(...),ReleasePoolSurface(...),ResizePlane(...),GetSurface(...),DebugTrace4(...);
 
 int id=GetSurfaceId(surf);
 if(GetPlaneOrder(id)!=-1) {
  int* p=(int*)GetPlane(id);
  p[0]=0;p[1]=0;
  if(p[8]!=-1) {
   SwapPlaneSurface(id,p[8]);
   ClearSurface(id,b);
   ReleasePoolSurface(p[8]);
   p[2]=0x280;p[3]=0x1e0;p[8]=-1;
  }
  if((unsigned)(x+w)>0x280||(unsigned)(y+h)>0x1e0) {
   if(!ResizePlane(id,b,x+w,y+h))return 0;
  }
  surf=GetSurface(id);
 } else {
  DDSURFACEDESC desc;
  desc.dwSize=0x6c;desc.dwFlags=6;
  ((IDirectDrawSurface*)surf)->GetSurfaceDesc(&desc);
  if((unsigned)(x+w)>desc.dwWidth||(unsigned)(y+h)>desc.dwHeight) {
   DebugTrace4("Bmx Size is too Large (x:%d y:%d w:%d h:%d\n",x,y,w,h);
   return 0;
  }
 }
 return surf;
}

int CountBits(unsigned int a) {int n=0;for(int i=0;i<32;i++)if(a&(1<<i))++n;return n;}




int DrawBmx(unsigned short* src,int x,int y,unsigned w,unsigned h,int surf,int transparent,unsigned scale) {
int shift;
surf=GetBmxSurface(x,y,w,h,surf,transparent);if(!surf)return 0;
unsigned rs=(unsigned short)GetColorMask(0),gs=(unsigned short)GetColorMask(1),bs=(unsigned short)GetColorMask(2);
bs=CountBits(bs);gs=CountBits(gs);rs=CountBits(rs);
unsigned key=GetColorKey();unsigned short* in=src;
DDSURFACEDESC desc;memset(&desc,0,sizeof(desc));desc.dwSize=108;
do {} while(((IDirectDrawSurface*)surf)->Lock((LPRECT)0,&desc,0,(HANDLE)0)==0x8876021c);
char* row=(char*)desc.lpSurface+desc.lPitch*y+x*2;
for(unsigned j=h;j>0;--j){unsigned short* out=(unsigned short*)row;for(unsigned i=w;i>0;--i){
unsigned short pixel=*in;
if(!(pixel&0x8000)){
unsigned rm=(1<<rs)-1,gm=(1<<gs)-1,bm=(1<<bs)-1;
unsigned r=((pixel>>10)&31)*rm/31,g=((pixel>>5)&31)*gm/31,b=(pixel&31)*bm/31;
shift=gs+bs;unsigned value=(r<<shift)|(g<<bs)|b;
if(scale<256&&(unsigned short)value!=key){int ro,go,bo;DimColor(scale,r,rm,g,gm,b,bm,&ro,&go,&bo);value=(ro<<shift)|(go<<bs)|bo;}
*out=(unsigned short)value;
}else if(!transparent)*out=(unsigned short)key;
++in;++out;
}row+=desc.lPitch;}
((IDirectDrawSurface*)surf)->Unlock((LPVOID)0);return 1;
}

void DimColor(int scale,int r,int rm,int g,int gm,int b,int bm,int* ro,int* go,int* bo) {
#define R ((double)r)
#define RM ((double)rm)
#define G ((double)g)
#define GM ((double)gm)
#define B ((double)b)
#define BM ((double)bm)
double cr=R*0.5/RM-G*0.41869/GM-B*0.08131/BM;
double cb=B*0.5/BM-(G*0.33126/GM+R*0.16874/RM);
double y=(G*0.587/GM+R*0.299/RM+B*0.114/BM)*scale*0.00390625;
*ro=(int)((cr*1.402+y)*RM);
*go=(int)((y-cb*0.34414-cr*0.71414)*GM);
*bo=(int)((cb*1.772+y)*BM);
if(*ro<0)*ro=0;if(*go<0)*go=0;if(*bo<0)*bo=0;
#undef R
#undef RM
#undef G
#undef GM
#undef B
#undef BM
}
void SetSurfaceColorKey(int id)
{
  int GetSurface(...);
  int SetColorKeyOf(...);
  SetColorKeyOf(GetSurface(id));
}

/* The surface's source colour key: the display's (cyan). */
int SetColorKeyOf(IDirectDrawSurface* surface) {DDCOLORKEY key;key.dwColorSpaceLowValue=g_ddraw.colorKey;key.dwColorSpaceHighValue=g_ddraw.colorKey;return surface->SetColorKey(DDCKEY_SRCBLT,&key);}

/* the pixels' mask of channel 0 red, 1 green, 2 blue */
int GetColorMask(int channel)
{
  return (&g_ddraw.redMask)[channel];
}

int GetColorKey(void) {
    
    return g_ddraw.colorKey;
}



#define LineTo LineTo
int DrawRectOutline(int id,unsigned color,int left,int top,int right,int bottom){
  int GetSurface(...);
  IDirectDrawSurface* s;LOGBRUSH v;
  s=(IDirectDrawSurface*)GetSurface(id);
  if(s->GetDC((HDC *)&id)==0){
    v.lbStyle=0; v.lbColor=color;
    int pen=((int (__stdcall*)(unsigned,unsigned,void*,unsigned,void*))ExtCreatePen)(0x10200,1,&v,0,0);
    int old=((int (__stdcall*)(int,int))SelectObject)(id,pen);
    ((int (__stdcall*)(int,int,int,void*))MoveToEx)(id,left,top,0);
    ((int (__stdcall*)(int,int,int))LineTo)(id,right,top);
    ((int (__stdcall*)(int,int,int))LineTo)(id,right,bottom);
    ((int (__stdcall*)(int,int,int))LineTo)(id,left,bottom);
    ((int (__stdcall*)(int,int,int))LineTo)(id,left,top);
    ((int (__stdcall*)(int,int))SelectObject)(id,old);
    ((int (__stdcall*)(int))DeleteObject)(pen);
    s->ReleaseDC((HDC)id);
    return 1;
  }
  return 0;
}

#undef LineTo



unsigned int ColorToPixel(int surfid,int color)
{
 int GetSurface(...);
 DDSURFACEDESC desc;
 unsigned int mask=~0u;
 int surface=GetSurface(surfid);
 int hr;
 int (__stdcall *setPixel)(int,int,int,int);
 if (((IDirectDrawSurface*)surface)->GetDC((HDC *)&surfid)==0) {
 int c;
 setPixel=(int (__stdcall*)(int,int,int,int))SetPixel;
 c=((int (__stdcall*)(int,int,int))GetPixel)(surfid,0,0);
 setPixel(surfid,0,0,color);
 color=c;
 ((IDirectDrawSurface*)surface)->ReleaseDC((HDC)surfid);
 } else { setPixel=(int (__stdcall*)(int,int,int,int))SetPixel; color=surfid; }
 desc.dwSize=108;
 while((hr=((IDirectDrawSurface*)surface)->Lock((LPRECT)0,&desc,0,(HANDLE)0))==0x8876021c);
 if(!hr) {
 mask=((1u<<desc.ddpfPixelFormat.dwRGBBitCount)-1)&*(unsigned int*)desc.lpSurface;
 ((IDirectDrawSurface*)surface)->Unlock((LPVOID)0);
 }
 if(((IDirectDrawSurface*)surface)->GetDC((HDC *)&surfid)==0){
 setPixel(surfid,0,0,color);
 ((IDirectDrawSurface*)surface)->ReleaseDC((HDC)surfid);
 }
 return mask;
}

void SetSurfaceColorKeyTo(int a,unsigned int b) { int v[2]; int *p=((int* (*)(int))GetSurface)(a); v[0]=b; v[1]=b; ((IDirectDrawSurface*)p)->SetColorKey(8,(LPDDCOLORKEY)v); }

int func_0040A0A0(int a,int b,int flag)
{
 int IsPlaneEnabled(...); int WindowDrawPlane(...); int BltScreen(...); int GetSurface(...);
  
 DDSURFACEDESC d1,d2,d3;
 unsigned int i=0;
 while(g_ddraw.planeOrder[i]!=a){
   if(IsPlaneEnabled(g_ddraw.planeOrder[i])){
    if(!WindowDrawPlane(g_ddraw.planeOrder[i]))return 0;
    if(i==0){if(!BltScreen(g_ddraw.planeOrder[0],b,i))return 0;}
    else if(!BltScreen(g_ddraw.planeOrder[i],b,1))return 0;
   }
   i++;
 }
 unsigned int k=i;
 for(;k<5;k++){
   if(IsPlaneEnabled(g_ddraw.planeOrder[k])){
   if(!WindowDrawPlane(g_ddraw.planeOrder[k]))return 0;
   a=g_ddraw.planeOrder[k];
   int s1=GetSurface(a);
   int s2=GetSurface(b);
   int s3=GetSurface(1);
   d1.dwSize=108;d2.dwSize=108;d3.dwSize=108;
   while(((IDirectDrawSurface*)s1)->Lock(0,&d1,0,0)==0x8876021c);
   while(((IDirectDrawSurface*)s2)->Lock(0,&d2,0,0)==0x8876021c);
   while(((IDirectDrawSurface*)s3)->Lock(0,&d3,0,0)==0x8876021c);
   unsigned short* p1=(unsigned short*)d1.lpSurface;
   unsigned short* p2=(unsigned short*)d2.lpSurface;
   unsigned short* p3=(unsigned short*)d3.lpSurface;
   for(unsigned int m=0;m<16;m++){
    for(int y=0;y<120;y++){
     for(int x=0;x<160;x++){
      int j=(m>>2)*640+(m&3)+y*0xa00+x*4;
      if(!flag||p1[j]!=g_ddraw.colorKey)p3[j]=p1[j];
      else if(b!=a)p3[j]=p2[j];
     }
    }
   }
   ((IDirectDrawSurface*)s1)->Unlock(0);
   ((IDirectDrawSurface*)s2)->Unlock(0);
   ((IDirectDrawSurface*)s3)->Unlock(0);
   flag=1;
   BltScreen(1,b,0);
   }
 }
 return 1;
}

int func_0040A380(int surfid,unsigned char shift,int flag)
{
  int GetSurface(...);
 
 DDSURFACEDESC desc;
 unsigned short r=((int (*)(int))GetColorMask)(0),g=((int (*)(int))GetColorMask)(1),b=((int (*)(int))GetColorMask)(2);
 unsigned short mask=(b>>shift&b)+(g>>shift&g)+(r>>shift&r);
 int surface=GetSurface(surfid);
 desc.dwSize=108;
 while(((IDirectDrawSurface*)surface)->Lock((LPRECT)0,&desc,0,(HANDLE)0)==0x8876021c);
 unsigned short* p=(unsigned short*)desc.lpSurface;
 int n=0x4b000;
 do {
  if(*p!=g_ddraw.colorKey){
   unsigned short v=(*p>>shift)&mask;
   *p=v;
   if(flag) *p=~mask|v;
  }
  p++;
 } while(--n);
 ((IDirectDrawSurface*)surface)->Unlock((LPVOID)0);
 return 1;
}



int func_0040A480(int a,unsigned int b,int color)
{
 int GetSurface(...); 
 struct BltFx { int dwSize; int pad[19]; int dwFillColor; int pad2[4]; };
 int dr[4], sr[4];
 BltFx fx;
 int hr;
 int src=GetSurface(a);
 int dst=GetSurface(12);
 if(a==12) return 0;
 memset(&fx,0,sizeof(fx));
 fx.dwSize=100;
 fx.dwFillColor=color;
 ((int (__stdcall*)(int*,int,int,int,int))SetRect)(sr,0,0,640,480);
 ((int (__stdcall*)(int*,int,int,int,int))SetRect)(dr,0,0,640,480);
 while(1) {
  hr=((IDirectDrawSurface*)dst)->Blt((LPRECT)dr,(LPDIRECTDRAWSURFACE)0,(LPRECT)0,0x400,(LPDDBLTFX)&fx);
  if(hr==0) break;
  if(hr!=0x887601c2) continue;
  hr=((int (*)(...))RestoreSurfaces)();
  if(hr!=0) continue;
  return hr;
 }
 do {
  hr=((IDirectDrawSurface*)dst)->GetBltStatus(2);
 } while(hr!=0 && hr!=0x8876023f);
 while(1) {
  SetSurfaceColorKeyTo(a,b);
  hr=((IDirectDrawSurface*)dst)->Blt((LPRECT)dr,(LPDIRECTDRAWSURFACE)src,(LPRECT)sr,0x1008000,(LPDDBLTFX)0);
  if(hr==0) break;
  if(hr!=0x887601c2) continue;
  hr=((int (*)(...))RestoreSurfaces)();
  if(hr!=0) continue;
  return hr;
 }
 do {
  hr=((IDirectDrawSurface*)dst)->GetBltStatus(2);
 } while(hr!=0 && hr!=0x8876023f);
 return 1;
}


