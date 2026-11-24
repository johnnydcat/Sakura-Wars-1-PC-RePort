/* 68 functions from 0x0045F910 to 0x00461F00: the minigames' screen and services (one original object: its .data from
   0x542664, no strings; its .bss from 0x678130: two 1 MB buffers, the surfaces and the font). The minigames
   (text_0044A260 ...) call these through their own wrappers (MgSetObjectWithZ ...): 1,024 surfaces (MgSurface; the
   last is the screen), blits, pictures from files, text, the buttons and the cursor, the music, voices and sound
   effects, files. */
#include "common.h"
#include <windows.h>
#include <ddraw.h>
#include <stdlib.h>
#include <string.h>
#include "layout.h"
#include "macro.h"
#include "string.h"

/* Its data, in the order the game has it. */
unsigned D_00542664 = 0xffff00;
short D_00542668 = 0x7ff;
short D_0054266A = 0x3ff;     /* (nothing refers to it by its address) */

char g_mgFileBuffer[0x100000] = {0};
char g_mgFileBuffer2[0x100000] = {0};
int g_mgButtonsPressed = 0;
int g_mgsClipRight = 0;
short g_mgColorKey = 0;
short D_0087813A = 0;         /* (nothing refers to it by its address) */
int g_mgsClipLeft = 0;
int g_mgsClipBottom = 0;
int g_mgsClipTop = 0;
int D_00878148 = 0;
int D_0087814C = 0;
char D_00878150 = 0;
char D_00878151 = 0;          /* (nothing refers to it by its address) */
short D_00878152 = 0;         /* (nothing refers to it by its address) */
int D_00878154[30] = {0}; /* (nothing refers to it by its address) */
char g_mgMusicName = 0;
char D_008781CD = 0;          /* (nothing refers to it by its address) */
short D_008781CE = 0;         /* (nothing refers to it by its address) */
int D_008781D0[63] = {0}; /* (nothing refers to it by its address) */
int D_008782CC = 0;
/* A surface of the minigames' screen (136 bytes; g_mgSurfaces[1024], MgCreateSurface makes one; 1023 is the screen's
   back surface, which the draws go to by default: g_mgTarget). */
struct MgSurface {
    int* surface;               /* +0x00 its IDirectDrawSurface (0: none; read as int* and cast at each call) */
    DDSURFACEDESC desc;         /* +0x04 its description (lPitch: the bytes of a row) */
    RECT clip;              /* +0x70 its area: 0, 0, width, height */
    int poolIndex;              /* +0x80 its surface in the display's pool (CreatePoolSurfaceIn) */
    int pixels;                 /* +0x84 its pixels while it is locked (MgLockSurface), else 0 */
};
LAYOUT_CHECK(MgSurface, sizeof(MgSurface) == 0x88 && OFFSET_IS(MgSurface, clip, 0x70) && OFFSET_IS(MgSurface, pixels, 0x84));
/* A surface by its byte offset in the table (where the code works out n * 136 first) */
#define MG_SURFACE_AT(offset) ((MgSurface*)((char*)g_mgSurfaces + (offset)))
/* The table read through its struct (defined as ints: a struct array would be 8-aligned, unlike the game's .bss) */
#define MG_SURFACES ((MgSurface*)g_mgSurfaces)
int g_mgSurfaces[0x22000 / 4] = {0};   /* the surfaces (g_mgSurfaces): MgSurface[1024]; the last, 1023, is the screen */
char* D_0089A2D0 = 0;
int D_0089A2D4 = 0;
unsigned char D_0089A2D8[16] = {0};
int g_mgButtons = 0;
int g_mgTarget = 0;
unsigned char D_0089A2F0[16] = {0};
int D_0089A300 = 0;
int D_0089A304[2] = {0};  /* (nothing refers to it by its address) */
int D_0089A30C = 0;
int D_0089A310[63] = {0}; /* (nothing refers to it by its address) */
int g_mgScreenOpen = 0;
int D_0089A410 = 0;
int D_0089A414 = 0;
int g_mgMusicPlaying = 0;
unsigned g_mgSoundList = 0;
int g_mgsFont = 0;
int D_0089A424 = 0;
int MgRedrawScreen(void);
struct FontDesc_0045F910 { int height,width,escapement,orientation,weight; unsigned char italic,underline,strikeout,charset,outprecision,clipprecision,quality,pitch; char face[32]; };

/* Opens the minigames' screen: saves the planes' state, takes the back surface (plane 2, or 4 with plane 4 shown) as
   surface 1023, clears it and makes the font ("MS Gothic", 28 x 14) once. */
int MgOpenScreen(void)
{
  int MgCloseScreen(...), HideSystemCursor(...), SavePlaneFlags(...);
  int GetClearBack(...), GetBackIsFlip(...), GetVramDirectUse(...);
  int BackIsFlipOn(...), SetClearBack(...), SetPlaneEnabled(...);
  int *GetSurface(...);
  int MgFillRect(...), MgRedrawScreen(...), GetColorKey(...);
  FontDesc_0045F910 f;
  MgCloseScreen();
  HideSystemCursor();
  memset(g_mgSurfaces, 0, 0x22000);
  g_mgScreenOpen = 1;
  SavePlaneFlags(&D_00878150);
  D_008782CC = GetClearBack();
  D_0087814C = GetBackIsFlip();
  if (GetVramDirectUse() != 0) {
    BackIsFlipOn();
    SetClearBack(0);
    SetPlaneEnabled(4, 0);
    SetPlaneEnabled(5, 0);
    SetPlaneEnabled(6, 0);
    SetPlaneEnabled(7, 0);
    SetPlaneEnabled(8, 0);
    D_00878148 = 2;
    D_0089A2D4 = 1;
  } else {
    BackIsFlipOn();
    SetClearBack(0);
    SetPlaneEnabled(4, 1);
    SetPlaneEnabled(5, 0);
    SetPlaneEnabled(6, 0);
    SetPlaneEnabled(7, 0);
    SetPlaneEnabled(8, 0);
    D_00878148 = 4;
    D_0089A2D4 = 0;
  }
  MG_SURFACES[1023].surface = GetSurface(D_00878148);
  MG_SURFACES[1023].desc.dwSize = 0x6c;
  MG_SURFACES[1023].desc.dwFlags = 0xf;
  ((IDirectDrawSurface*)MG_SURFACES[1023].surface)->GetSurfaceDesc(&MG_SURFACES[1023].desc);
  MG_SURFACES[1023].clip.left = 0;
  MG_SURFACES[1023].clip.top = 0;
  MG_SURFACES[1023].clip.right = 0x280;
  MG_SURFACES[1023].clip.bottom = 0x1e0;
  g_mgTarget = 0x3ff;
  MgFillRect(0x3ff, 0, 0, 0x280, 0x1e0, 0);
  MgRedrawScreen();
  MgFillRect(0x3ff, 0, 0, 0x280, 0x1e0, 0);
  g_mgColorKey = GetColorKey();
  g_mgsClipLeft = 0;
  g_mgsClipTop = 0;
  g_mgsClipRight = 0x280;
  g_mgsClipBottom = 0x1e0;
  if (g_mgsFont == 0) {
    f.height = 0x1c;
    f.width = 0xe;
    f.escapement = 0;
    f.orientation = 0;
    f.weight = 0x258;
    f.italic = 0;
    f.underline = 0;
    f.strikeout = 0;
    f.charset = 0x80;
    f.outprecision = 0;
    f.clipprecision = 0;
    f.quality = 0;
    f.pitch = 0x52;
    lstrcpy(f.face, "\202l\202r \203S\203V\203b\203N");
    g_mgsFont = ((int (__stdcall*)(const FontDesc_0045F910*))CreateFontIndirectA)(&f);
  }
  return 1;
}

/* Closes it: clears the screen, frees every surface, restores the planes' state and deletes the font. */
int MgCloseScreen(){int MgFillRect(...);int MgFreeSurface(...);int MgFreeBustup(...);int MgFreeFace(...);int SetClearBack(...);int RestorePlaneFlags(...);int SetBackIsFlip(...);int ShowSystemCursor(...);int MgsSetKeyMode(...);MgFillRect(1023,0,0,640,480,0);MgRedrawScreen();MgFillRect(1023,0,0,640,480,0);for(int i=0;i<1024;++i)MgFreeSurface(i);MgFreeBustup();MgFreeFace();if(g_mgScreenOpen){SetClearBack(D_008782CC);RestorePlaneFlags(&D_00878150);SetBackIsFlip(D_0087814C);}g_mgScreenOpen=0;ShowSystemCursor();if(g_mgsFont){DeleteObject((void*)g_mgsFont);g_mgsFont=0;}MgsSetKeyMode(0);return 1;}

/* Has the screen's plane redrawn (while the screen is open). */
int MgRedrawScreen(void)
{
  int SetRedraw(...);
  if (g_mgScreenOpen == 1) {
    SetRedraw(D_00878148,1);
  }
  return 1;
}

/* Sets the area the draws are clipped to (left, top, right, bottom). */
int MgSetClip(int a,int b,int c,int d){g_mgsClipLeft=a;g_mgsClipTop=b;g_mgsClipRight=c;g_mgsClipBottom=d;return 1;}

/* The colour key (the transparent colour). */
short MgGetColorKey(void) {
    return g_mgColorKey;
}

/* Sets a pixel of surface n (through its DC). */
int MgSetPixel(int n,int x,int y,int color)
{
  int MgGetDC(...);
  int MgReleaseDC(...);
  int dc;
  if (MG_SURFACES[n].surface == 0) {
    return 0;
  }
  dc = MgGetDC(n);
  ((int (__stdcall *)(int,int,int,int))SetPixel)(dc,x,y,color);
  MgReleaseDC(n,dc);
  return 1;
}

/* Reads a pixel of surface n (16 bits; outside it, the colour key). */
short MgGetPixel(int n,int x,int y)
{
  int MgLockSurface(...);
  int MgUnlockSurface(...);
  short v;
  if (MG_SURFACES[n].surface != 0) {
    if (MG_SURFACES[n].clip.left <= x) {
      if (MG_SURFACES[n].clip.right > x) {
        if (MG_SURFACES[n].clip.top <= y) {
          if (MG_SURFACES[n].clip.bottom > y) {
            MgLockSurface(n);
            v = *(short *)(MG_SURFACES[n].pixels
                          + ((MG_SURFACES[n].desc.lPitch / 2) * y + x) * 2);
            MgUnlockSurface(n);
            return v;
          }
        }
      }
    }
  }
  return g_mgColorKey;
}

/* The screen's pixel format: 15 (5-5-5) or 16 (5-6-5) bits, by the colour key's value. */
int MgGetPixelBits(void)
{
  return (MgGetColorKey() != D_00542668) ? 0xf : 0x10;
}

/* Makes surface n, w x h (flags bit 0: CreatePoolSurfaceIn's last argument 0, not D_0089A2D4; unclear), keyed on the colour key. */
int MgCreateSurface(int n,int w,int h,unsigned char flags) {
int CreatePoolSurfaceIn(...);
int* GetPoolSurface(...);
int MgFreeSurface(...);
unsigned int key[2];
MgFreeSurface(n); n*=136;
int* desc=(int*)&MG_SURFACE_AT(n)->desc;
*desc=108;
MG_SURFACE_AT(n)->desc.dwFlags=7;
MG_SURFACE_AT(n)->desc.ddsCaps.dwCaps=64;
MG_SURFACE_AT(n)->desc.dwWidth=w;
MG_SURFACE_AT(n)->desc.dwHeight=h;
if(flags&1) MG_SURFACE_AT(n)->poolIndex=CreatePoolSurfaceIn(w,h,0); else MG_SURFACE_AT(n)->poolIndex=CreatePoolSurfaceIn(w,h,D_0089A2D4);
int* p=GetPoolSurface(MG_SURFACE_AT(n)->poolIndex);
MG_SURFACE_AT(n)->surface=p;
key[0]=(*(int*)&g_mgColorKey)&0xffff;key[1]=0;
((IDirectDrawSurface*)p)->SetColorKey(8,(LPDDCOLORKEY)key);
*desc=108;MG_SURFACE_AT(n)->desc.dwFlags=15;
p=MG_SURFACE_AT(n)->surface;
((IDirectDrawSurface*)p)->GetSurfaceDesc((LPDDSURFACEDESC)desc);
MG_SURFACE_AT(n)->clip.left=0;MG_SURFACE_AT(n)->clip.top=0;
MG_SURFACE_AT(n)->clip.right=w;MG_SURFACE_AT(n)->clip.bottom=h;
return 1;
}

/* Frees surface n (not the screen's, 1023). */
int MgFreeSurface(int n)
{
  int ReleasePoolSurface(...);
  if (n == 0x3ff) {
    return 1;
  }
  if (MG_SURFACES[n].surface != 0) {
    ReleasePoolSurface(MG_SURFACES[n].poolIndex);
  }
  MG_SURFACES[n].surface = 0;
  return 1;
}

/* 1 if surface n is lost. */
int MgIsSurfaceLost(int n)
{
  int *p;
  if (n == 0x3ff) {
    return 0;
  }
  p = MG_SURFACES[n].surface;
  if (p == 0) {
    return 0;
  }
  return ((IDirectDrawSurface*)p)->IsLost() != 0;
}

/* Whether surface n exists. */
bool MgHasSurface(int n)
{
  return MG_SURFACES[n].surface != 0;
}

/* Surface n's size. */
int MgGetSurfaceSize(int n, int *width, int *height)
{
  *width = MG_SURFACES[n].clip.right;
  *height = MG_SURFACES[n].clip.bottom;
  return 1;
}

/* Sets the surface the draws go to (g_mgTarget; 1023, the screen, by default). */
int MgSetTarget(int a0) {
    g_mgTarget = a0;
    return 1;
}

/* The surface the draws go to. */
int MgGetTarget(void) {
    return g_mgTarget;
}

/* A .BMP file as read into g_mgFileBuffer: its headers (packed: the info header at +0x0E), then its pixels at
   file.bfOffBits. */
#pragma pack(push, 2)
struct MgBmpFile {
    BITMAPFILEHEADER file;      /* +0x00 */
    BITMAPINFOHEADER info;      /* +0x0E (its size at +0x12, its height at +0x16) */
};
#pragma pack(pop)
LAYOUT_CHECK(MgBmpFile, OFFSET_IS(MgBmpFile, info, 0x0E));
#define MG_BMP ((MgBmpFile*)g_mgFileBuffer)

/* Draws a .BMP file at (x, y) on surface n (read whole into g_mgFileBuffer). */
int MgDrawBmpFile(int n, int x, int y, int name)
{
  int FileOpenRead(...), FileRead(...), FileClose(...);
  int MgGetDC(...), MgReleaseDC(...);
  int h;
  int dc;

  if (MG_SURFACES[n].surface == 0) {
    return 0;
  }
  h = FileOpenRead(name);
  if (h == -1) {
    return 0;
  }
  FileRead(h,g_mgFileBuffer,0x200000);
  FileClose(h);
  dc = MgGetDC(n);
  ((int (__stdcall *)(int,int,int,int,int,int,int,int,int,void*,void*,int))SetDIBitsToDevice)
      (dc,x,y,MG_BMP->info.biWidth,MG_BMP->info.biHeight,0,0,0,MG_BMP->info.biHeight,
       g_mgFileBuffer + MG_BMP->file.bfOffBits,&MG_BMP->info,0);
  MgReleaseDC(n,dc);
  return 1;
}

struct SurfaceDesc0046 { int fields[27]; };
union SwapWord0046 { short word; char byte[2]; };
union SwapDword0046 { unsigned value; char byte[4]; SwapWord0046 word[2]; };
unsigned SwapBytes32(SwapDword0046 n);
short SwapBytes16(short n);
int MgLockSurface(int n);
int MgUnlockSurface(int n);
struct Bmi0046 { int size; int width; int height; short planes; short bits; int comp; int image; int xppm; int yppm; int used; int important; };


int FileOpenRead(...), FileRead(...), FileClose(...), MgReleaseDC(...);
int MgGetDC(int);

int LzssDecode(...);

/* Loads picture idx of a packed picture file (big-endian: five sections; a palette of 2,048 15-bit colours; the
   pictures, compressed) into surface a0 (unclear in detail). */
int MgLoadSprSurface(int a0, int name, int idx, int a3)
{
int MgGetPixelBits(...);int MgCreateSurface(...);
  typedef unsigned long (__stdcall *SfpProc)(int,long,long*,unsigned long);
  SfpProc sfp=(SfpProc)SetFilePointer;
  int fh;
  int i;
  SwapDword0046 off[5];
  SwapDword0046 size[5];
  int pal[0x800];
  unsigned char hi, lo;
  unsigned v;
  unsigned char *src;
  short count, comp, w, h, flag, bank;
  SwapDword0046 pos, len;
  Bmi0046 bmi;
  unsigned char *p;
  int x, y;

  fh = FileOpenRead(name);
  if (fh == -1) return 0;
  sfp(fh, 0x10, 0, 0);
  for (i = 0; i < 5; i++) {
    off[i].value = 0;
    FileRead(fh, &off[i], 4);
    off[i].value = SwapBytes32(off[i]);
    size[i].value = 0;
    FileRead(fh, &size[i], 4);
    size[i].value = SwapBytes32(size[i]);
    sfp(fh, 8, 0, 1);
  }
  sfp(fh, off[0].value, 0, 0);
  FileRead(fh, g_mgFileBuffer, size[0].value);
  src = (unsigned char*)g_mgFileBuffer + 0x10;   /* the colours, after the section's 16-byte header */
  for (y = 0; y < 0x800; y++) {
    hi = *src++ & 0x7f;
    lo = *src++;
    v = (hi << 8) + lo;
    pal[y] = (((((v >> 10) & 0x1f) << 8) + ((v >> 5) & 0x1f)) << 8) + (v & 0x1f) << 3;
  }
  sfp(fh, off[1].value, 0, 0);
  count = 0;
  FileRead(fh, &count, 2);
  count = SwapBytes16(count);
  FileRead(fh, &comp, 2);
  comp = SwapBytes16(comp);
  sfp(fh, 0xc, 0, 1);
  if (idx >= (unsigned short)count) {
    FileClose(fh);
    return 0;
  }
  sfp(fh, idx << 4, 0, 1);
  w = 0;
  FileRead(fh, &w, 2);
  w = SwapBytes16(w);
  h = 0;
  FileRead(fh, &h, 2);
  h = SwapBytes16(h);
  flag = 0;
  FileRead(fh, &flag, 2);
  flag = SwapBytes16(flag);
  bank = 0;
  FileRead(fh, &bank, 2);
  bank = SwapBytes16(bank);
  pos.value = 0;
  FileRead(fh, &pos, 4);
  pos.value = SwapBytes32(pos);
  len.value = 0;
  FileRead(fh, &len, 4);
  len.value = SwapBytes32(len);
  sfp(fh, ((unsigned short)count + 1) * 16 + pos.value + off[1].value, 0, 0);
  FileRead(fh, g_mgFileBuffer2, len.value);
  FileClose(fh);
  bmi.size = 0x28;
  bmi.width = (unsigned short)w;
  bmi.height = (unsigned short)h;
  bmi.planes = 1;
  bmi.bits = 24;
  bmi.comp = 0;
  bmi.image = 0;
  bmi.xppm = 1;
  bmi.yppm = 1;
  bmi.used = 0;
  bmi.important = 0;
  p = (unsigned char *)g_mgFileBuffer2;
  if (comp == 0) {
    while (p < (unsigned char *)g_mgFileBuffer2 + len.value) {
      for (y = 0; y < (unsigned short)h; y++) {
        D_0089A2D0 = g_mgFileBuffer + ((unsigned short)h - y - 1) * (unsigned short)w * 3;
        for (x = 0; x < (unsigned short)w; x++) {
          unsigned col;
          if (flag == 0) {
            col = pal[(*p >> 4) + (unsigned short)bank];
            if (!(*p & 0xf0)) col = D_00542664;
            *D_0089A2D0 = col >> 16; D_0089A2D0++;
            *D_0089A2D0 = (unsigned short)col >> 8; D_0089A2D0++;
            *D_0089A2D0 = col; D_0089A2D0++;
            col = pal[(*p & 0xf) + (unsigned short)bank];
            if (!(*p & 0xf)) col = D_00542664;
            *D_0089A2D0 = col >> 16; D_0089A2D0++;
            *D_0089A2D0 = (unsigned short)col >> 8; D_0089A2D0++;
            *D_0089A2D0 = col; D_0089A2D0++;
            p++;
            x++;
          } else {
            col = pal[*p + (unsigned short)bank];
            if (!*p) col = D_00542664;
            *D_0089A2D0 = col >> 16; D_0089A2D0++;
            *D_0089A2D0 = (unsigned short)col >> 8; D_0089A2D0++;
            *D_0089A2D0 = col; D_0089A2D0++;
            p++;
          }
          if (p >= (unsigned char *)g_mgFileBuffer2 + len.value) break;
        }
        if (p >= (unsigned char *)g_mgFileBuffer2 + len.value) break;
      }
    }
    if (!MgCreateSurface(a0, bmi.width * 2, bmi.height * 2, a3)) return 0;
    {
      int dc = MgGetDC(a0);
      ((int (__stdcall*)(int,int,int,int,int,int,int,int,int,void*,void*,unsigned,unsigned long))StretchDIBits)(dc, 0, 0, bmi.width * 2, bmi.height * 2, 0, 0, bmi.width, bmi.height, g_mgFileBuffer, &bmi, 0, 0xcc0020);
      MgReleaseDC(a0, dc);
    }
  } else {
    LzssDecode(g_mgFileBuffer2, len.value, g_mgFileBuffer, bmi.height * bmi.width * 2);
    if (!MgCreateSurface(a0, bmi.width, bmi.height, a3)) return 0;
    MgLockSurface(a0);
    for (y = 0; y < bmi.height; y++) {
      unsigned short *s = (unsigned short *)g_mgFileBuffer + bmi.width * y;
      unsigned short *d = (unsigned short *)(MG_SURFACES[a0].pixels) + MG_SURFACES[a0].desc.lPitch / 2 * y;
      if (MgGetPixelBits() == 15) {
        for (x = 0; x < bmi.width; x++)
          *d++ = *s++ & 0x7fff;
      } else {
        for (x = 0; x < bmi.width; x++) {
          int c = *s++;
          struct { int r, g; } k; /* 5-bit red and green */
          k.r = (c >> 10) & 0x1f;
          k.g = (c >> 5) & 0x1f;
          *d++ = (k.r << 11) | (((k.g >> 4) + k.g * 2) << 5) | (c & 0x1f);
        }
      }
    }
    MgUnlockSurface(a0);
  }
  return 1;
}
/* Swaps the bytes of a 32-bit number (the packed files are big-endian). */
unsigned SwapBytes32(SwapDword0046 n){SwapDword0046 result;SwapWord0046 hi;hi.word=n.word[1].word;result.byte[0]=hi.byte[1];result.byte[1]=hi.byte[0];SwapWord0046 lo;lo.word=n.word[0].word;result.byte[2]=lo.byte[1];result.byte[3]=lo.byte[0];return result.value;}

/* Swaps the bytes of a 16-bit number. */
short SwapBytes16(short n){SwapWord0046 v;v.word=n;SwapWord0046 result;result.byte[0]=v.byte[1];result.byte[1]=v.byte[0];return result.word;}

/* Makes surface a of a .BMP file's size and draws the file on it. */
int MgLoadBmpSurface(int a,int b,int c){
int MgCreateSurface(...);int h=FileOpenRead(b);if(h==-1)return 0;FileRead(h,g_mgFileBuffer,0x200000);FileClose(h);if(!MgCreateSurface(a,MG_BMP->info.biWidth,MG_BMP->info.biHeight,c))return 0;int dc=MgGetDC(a);((int (__stdcall*)(int,int,int,int,int,int,int,int,int,void*,void*,int))SetDIBitsToDevice)(dc,0,0,MG_BMP->info.biWidth,MG_BMP->info.biHeight,0,0,0,MG_BMP->info.biHeight,g_mgFileBuffer+MG_BMP->file.bfOffBits,&MG_BMP->info,0);MgReleaseDC(a,dc);return 1;}

/* Surface n's DC (GetDC). */
int MgGetDC(int n){int*p=MG_SURFACES[n].surface;if(!p)return 0;((IDirectDrawSurface*)p)->GetDC((HDC *)&n);return n;}

/* Releases surface n's DC. */
int MgReleaseDC(int n,int dc){int*p=MG_SURFACES[n].surface;((IDirectDrawSurface*)p)->ReleaseDC((HDC)dc);return 1;}

/* Locks surface n (its pixels in .pixels), if it isn't. */
int MgLockSurface(int n){n*=136;int*p=MG_SURFACE_AT(n)->surface;SurfaceDesc0046 desc=*(SurfaceDesc0046*)&MG_SURFACE_AT(n)->desc;if(!p)return 0;if(!MG_SURFACE_AT(n)->pixels){((IDirectDrawSurface*)p)->Lock((LPRECT)&MG_SURFACE_AT(n)->clip,(LPDDSURFACEDESC)&desc,1,(HANDLE)0);MG_SURFACE_AT(n)->pixels=desc.fields[9];}return 1;}

/* Unlocks surface n. */
int MgUnlockSurface(int n){n*=136;int*p=MG_SURFACE_AT(n)->surface;if(!p)return 0;int v=MG_SURFACE_AT(n)->pixels;if(v){if(((IDirectDrawSurface*)p)->Unlock((LPVOID)v))return 0;MG_SURFACE_AT(n)->pixels=0;}return 1;}

/* Draws surface n at (x, y) on the target, clipped (BltFast, without its colour key). */
int MgBlit(int x,int y,int n){
unsigned offset=n*136;
int surface=(int)MG_SURFACE_AT(offset)->surface;
if(!surface)return 0;
RECT r=MG_SURFACE_AT(offset)->clip;
if(x<g_mgsClipLeft){r.left+=g_mgsClipLeft-x;x=g_mgsClipLeft;}
if(y<g_mgsClipTop){r.top+=g_mgsClipTop-y;y=g_mgsClipTop;}
if(r.right-r.left+x>g_mgsClipRight)r.right=g_mgsClipRight-x+r.left;
if(r.bottom-r.top+y>g_mgsClipBottom)r.bottom=g_mgsClipBottom-y+r.top;
if(r.left>=r.right)return 1;
if(r.top>=r.bottom)return 1;
{
int*p=MG_SURFACES[g_mgTarget].surface;
((IDirectDrawSurface*)p)->BltFast((DWORD)x,(DWORD)y,(LPDIRECTDRAWSURFACE)surface,(LPRECT)&r,16);
}return 1;}

/* Draws surface n at (x, y) on the target, clipped, through its colour key. */
int MgBlitKeyed(int x,int y,int n){
unsigned offset=n*136;
int surface=(int)MG_SURFACE_AT(offset)->surface;
if(!surface)return 0;
RECT r=MG_SURFACE_AT(offset)->clip;
if(x<g_mgsClipLeft){r.left+=g_mgsClipLeft-x;x=g_mgsClipLeft;}
if(y<g_mgsClipTop){r.top+=g_mgsClipTop-y;y=g_mgsClipTop;}
if(r.right-r.left+x>g_mgsClipRight)r.right=g_mgsClipRight-x+r.left;
if(r.bottom-r.top+y>g_mgsClipBottom)r.bottom=g_mgsClipBottom-y+r.top;
if(r.left>=r.right)return 1;
if(r.top>=r.bottom)return 1;
{
int*p=MG_SURFACES[g_mgTarget].surface;
((IDirectDrawSurface*)p)->BltFast((DWORD)x,(DWORD)y,(LPDIRECTDRAWSURFACE)surface,(LPRECT)&r,17);
}return 1;}

/* Draws surface n at (x, y), mirrored by flags (1: left-right, 2: up-down). */
int MgBlitMirrored(int x,int y,int n,unsigned char flags) {
unsigned offset=n*136;
int surface=(int)MG_SURFACE_AT(offset)->surface;
if(!surface)return 0;
RECT r=MG_SURFACE_AT(offset)->clip;
if(x<g_mgsClipLeft){r.left+=g_mgsClipLeft-x;x=g_mgsClipLeft;}
if(y<g_mgsClipTop){r.top+=g_mgsClipTop-y;y=g_mgsClipTop;}
if(r.right-r.left+x>g_mgsClipRight)r.right=g_mgsClipRight-x+r.left;
if(r.bottom-r.top+y>g_mgsClipBottom)r.bottom=g_mgsClipBottom-y+r.top;
if(r.left>=r.right)return 1;
if(r.top>=r.bottom)return 1;
RECT d;
d.left=x;d.top=y;d.right=r.right-r.left+x;d.bottom=r.bottom-r.top+y;
int fx[25];fx[0]=100;fx[1]=0;
if(flags&1){fx[1]=2;int left=r.left;r.left=MG_SURFACE_AT(offset)->clip.right-r.right;r.right=MG_SURFACE_AT(offset)->clip.right-left;}
if(flags&2){fx[1]|=4;int top=r.top;r.top=MG_SURFACE_AT(offset)->clip.bottom-r.bottom;r.bottom=MG_SURFACE_AT(offset)->clip.bottom-top;}
int*p=MG_SURFACES[g_mgTarget].surface;
((IDirectDrawSurface*)p)->Blt((LPRECT)&d,(LPDIRECTDRAWSURFACE)surface,(LPRECT)&r,0x1000800,(LPDDBLTFX)fx);
return 1;
}

/* The same through the colour key. */
int MgBlitMirroredKeyed(int x,int y,int n,unsigned char flags) {
unsigned offset=n*136;
int surface=(int)MG_SURFACE_AT(offset)->surface;
if(!surface)return 0;
RECT r=MG_SURFACE_AT(offset)->clip;
if(x<g_mgsClipLeft){r.left+=g_mgsClipLeft-x;x=g_mgsClipLeft;}
if(y<g_mgsClipTop){r.top+=g_mgsClipTop-y;y=g_mgsClipTop;}
if(r.right-r.left+x>g_mgsClipRight)r.right=g_mgsClipRight-x+r.left;
if(r.bottom-r.top+y>g_mgsClipBottom)r.bottom=g_mgsClipBottom-y+r.top;
if(r.left>=r.right)return 1;
if(r.top>=r.bottom)return 1;
RECT d;
d.left=x;d.top=y;d.right=r.right-r.left+x;d.bottom=r.bottom-r.top+y;
int fx[25];fx[0]=100;fx[1]=0;
if(flags&1){fx[1]=2;int left=r.left;r.left=MG_SURFACE_AT(offset)->clip.right-r.right;r.right=MG_SURFACE_AT(offset)->clip.right-left;}
if(flags&2){fx[1]|=4;int top=r.top;r.top=MG_SURFACE_AT(offset)->clip.bottom-r.bottom;r.bottom=MG_SURFACE_AT(offset)->clip.bottom-top;}
int*p=MG_SURFACES[g_mgTarget].surface;
((IDirectDrawSurface*)p)->Blt((LPRECT)&d,(LPDIRECTDRAWSURFACE)surface,(LPRECT)&r,0x1008800,(LPDDBLTFX)fx);
return 1;
}

/* Draws surface n stretched to (x, y, w, h), clipped. */
int MgBlitStretched(int x,int y,int w,int h,int n) {
int offset=n*136;
int src=(int)MG_SURFACE_AT(offset)->surface;
if(!src)return 0;
RECT s;
RECT r=MG_SURFACE_AT(offset)->clip;
RECT d;
d.left=x; d.top=y;d.right=x+w;d.bottom=y+h;
s=r;
if(d.left<g_mgsClipLeft) {int delta=g_mgsClipLeft-d.left; int change=(s.right-s.left)*delta/(d.right-d.left);d.left+=delta;s.left+=change;}
if(d.right>g_mgsClipRight) {int delta=d.right-g_mgsClipRight; int change=(s.right-s.left)*delta/(d.right-d.left);d.right-=delta;s.right-=change;}
if(d.top<g_mgsClipTop) {int delta=g_mgsClipTop-d.top; int change=(s.bottom-s.top)*delta/(d.bottom-d.top);d.top+=delta;s.top+=change;}
if(d.bottom>g_mgsClipBottom) {int delta=d.bottom-g_mgsClipBottom; int change=(s.bottom-s.top)*delta/(d.bottom-d.top);d.bottom-=delta;s.bottom-=change;}
if(w>0 && h>0) {
int* dest=MG_SURFACES[g_mgTarget].surface;
((IDirectDrawSurface*)dest)->Blt((LPRECT)&d,(LPDIRECTDRAWSURFACE)src,(LPRECT)&s,0x1000000,(LPDDBLTFX)0);
}
return 1;
}


extern "C" int (__stdcall *_imp__lstrcmpA)(LPCSTR,LPCSTR);   /* kernel32's lstrcmpA, as the import table holds it */


int GetJoyConfig(int);
int GetKeyConfig(int);
int SetJoyConfig(int,unsigned char);
int SetKeyConfig(int,unsigned char);

int MgsPlaySound(int);
int MgFreeSounds();

/* The same through the colour key. */
int MgBlitStretchedKeyed(int x,int y,int w,int h,int n) {
int offset=n*136;
int* src=MG_SURFACE_AT(offset)->surface;
if(!src)return 0;
RECT s;
RECT r=MG_SURFACE_AT(offset)->clip;
RECT d;
d.left=x; d.top=y;d.right=x+w;d.bottom=y+h;
s=r;
if(d.left<g_mgsClipLeft) {int delta=g_mgsClipLeft-d.left; int change=(s.right-s.left)*delta/(d.right-d.left);d.left+=delta;s.left+=change;}
if(d.right>g_mgsClipRight) {int delta=d.right-g_mgsClipRight; int change=(s.right-s.left)*delta/(d.right-d.left);d.right-=delta;s.right-=change;}
if(d.top<g_mgsClipTop) {int delta=g_mgsClipTop-d.top; int change=(s.bottom-s.top)*delta/(d.bottom-d.top);d.top+=delta;s.top+=change;}
if(d.bottom>g_mgsClipBottom) {int delta=d.bottom-g_mgsClipBottom; int change=(s.bottom-s.top)*delta/(d.bottom-d.top);d.bottom-=delta;s.bottom-=change;}
if(w>0 && h>0) {
int* dest=MG_SURFACES[g_mgTarget].surface;
((IDirectDrawSurface*)dest)->Blt((LPRECT)&d,(LPDIRECTDRAWSURFACE)src,(LPRECT)&s,0x1008000,(LPDDBLTFX)0);
}
return 1;
}

/* Copies the area (x, y, w, h) of surface d to (b, c) of surface a (unclear which parameters are which). */
int MgCopyRect(int a,int b,int c,int d,int x,int y,int w,int h){int *s=MG_SURFACES[d].surface;int r[4];if(!s)return 0;int *p=MG_SURFACES[a].surface;if(!p)return 0;r[0]=x;r[1]=y;r[2]=x+w;r[3]=y+h;((IDirectDrawSurface*)p)->BltFast((DWORD)b,(DWORD)c,(LPDIRECTDRAWSURFACE)s,(LPRECT)r,16);return 1;}

/* The same through the colour key. */
int MgCopyRectKeyed(int a,int b,int c,int d,int x,int y,int w,int h){int *s=MG_SURFACES[d].surface;int r[4];if(!s)return 0;int *p=MG_SURFACES[a].surface;if(!p)return 0;r[0]=x;r[1]=y;r[2]=x+w;r[3]=y+h;((IDirectDrawSurface*)p)->BltFast((DWORD)b,(DWORD)c,(LPDIRECTDRAWSURFACE)s,(LPRECT)r,17);return 1;}

/* Draws surface s on the target through DrawQuad (by the software: a..h four corners? unclear). */
int MgDrawQuad(int a,int b,int c,int d,int e,int f,int g,int h,int s) {
 int MgLockSurface(...);int DrawQuad(...);int MgUnlockSurface(...);
 int i=s*136;
 if(!MG_SURFACE_AT(i)->surface)return 0;
 MgLockSurface(g_mgTarget);
 MgLockSurface(s);
 DrawQuad(MG_SURFACES[g_mgTarget].pixels,MG_SURFACES[g_mgTarget].desc.lPitch,
  a,b,c,d,e,f,g,h,
  MG_SURFACE_AT(i)->pixels,MG_SURFACE_AT(i)->desc.lPitch,
  MG_SURFACE_AT(i)->clip.left,MG_SURFACE_AT(i)->clip.top,MG_SURFACE_AT(i)->clip.right-1,
  MG_SURFACE_AT(i)->clip.top,MG_SURFACE_AT(i)->clip.right-1,MG_SURFACE_AT(i)->clip.bottom-1,
  MG_SURFACE_AT(i)->clip.left,MG_SURFACE_AT(i)->clip.bottom-1);
 MgUnlockSurface(s);
 MgUnlockSurface(g_mgTarget);
 return 1;
}

/* Another software draw of a surface on the target (BlitFadedPixels; unclear). */
int MgBlitFaded(int a,int b,int c,int d,int e,int f,int g,int h,int j){int MgLockSurface(...);int MgGetPixelBits(...);int BlitFadedPixels(...);int MgUnlockSurface(...);int i=a*136;if(!MG_SURFACE_AT(i)->surface)return 0;int k=f*136;if(!MG_SURFACE_AT(k)->surface)return 0;MgLockSurface(a);MgLockSurface(f);int v=MgGetPixelBits();BlitFadedPixels(MG_SURFACE_AT(i)->pixels,MG_SURFACE_AT(i)->desc.lPitch,b,c,d,e,MG_SURFACE_AT(k)->pixels,MG_SURFACE_AT(k)->desc.lPitch,g,h,j,v);MgUnlockSurface(f);MgUnlockSurface(a);return 1;}

/* Fills (x, y, w, h) of surface a with a colour. */
int MgFillRect(int a,int x,int y,int w,int h,int color){int r[4];int fx[25];int*p=MG_SURFACES[a].surface;if(!p)return 0;r[0]=x;r[1]=y;r[2]=x+w;r[3]=y+h;memset(fx,0,100);fx[0]=100;fx[20]=color;((IDirectDrawSurface*)p)->Blt((LPRECT)r,(LPDIRECTDRAWSURFACE)0,(LPRECT)0,0x1000400,(LPDDBLTFX)fx);return 1;}

/* Draws surface n at (x, y) by the software (BlitShadowPixels), clipped. */
int MgBlitShadow(int x,int y,int n){
int MgLockSurface(...),MgUnlockSurface(...),MgGetPixelBits(...),BlitShadowPixels(...);
int offset=n*136;
if(!MG_SURFACE_AT(offset)->surface)return 0;
RECT r=MG_SURFACE_AT(offset)->clip;
if(x<g_mgsClipLeft){r.left+=g_mgsClipLeft-x;x=g_mgsClipLeft;}
if(y<g_mgsClipTop){r.top+=g_mgsClipTop-y;y=g_mgsClipTop;}
if(r.right-r.left+x>g_mgsClipRight)r.right=g_mgsClipRight-x+r.left;
if(r.bottom-r.top+y>g_mgsClipBottom)r.bottom=g_mgsClipBottom-y+r.top;
if(r.left>=r.right)return 1;
if(r.top>=r.bottom)return 1;
{
MgLockSurface(g_mgTarget);MgLockSurface(n);
int dest=g_mgTarget*136;
int v=MgGetPixelBits();
BlitShadowPixels(MG_SURFACE_AT(dest)->pixels,MG_SURFACE_AT(dest)->desc.lPitch,x,y,r.right-r.left,r.bottom-r.top,MG_SURFACE_AT(offset)->pixels,MG_SURFACE_AT(offset)->desc.lPitch,r.left,r.top,v);
MgUnlockSurface(n);MgUnlockSurface(g_mgTarget);
}
return 1;
}

/* Combines surfaces b and c into a by the software (BlitBlendedPixels, mode; unclear). */
int MgBlitBlended(int a,int x,int y,int w,int h,int b,int bx,int by,int c,int cx,int cy,int mode) {
int MgLockSurface(...),MgUnlockSurface(...),MgGetPixelBits(...),BlitBlendedPixels(...);
int ai=a*136;
if(!MG_SURFACE_AT(ai)->surface)return 0;
int bi=b*136;
if(!MG_SURFACE_AT(bi)->surface)return 0;
int ci=c*136;
if(!MG_SURFACE_AT(ci)->surface)return 0;
if(x<g_mgsClipLeft) {int delta=g_mgsClipLeft-x;w-=delta;x+=delta;bx+=delta;cx+=delta;}
if(x+w>g_mgsClipRight)w=g_mgsClipRight-x;
if(y<g_mgsClipTop) {int delta=g_mgsClipTop-y;h-=delta;by+=delta;y+=delta;cy+=delta;}
if(y+h>g_mgsClipBottom)h=g_mgsClipBottom-y;
if(w<=0 || h<=0) return 1;
MgLockSurface(a);MgLockSurface(b);MgLockSurface(c);
BlitBlendedPixels(MG_SURFACE_AT(ai)->pixels,MG_SURFACE_AT(ai)->desc.lPitch,x,y,w,h,
MG_SURFACE_AT(bi)->pixels,MG_SURFACE_AT(bi)->desc.lPitch,bx,by,
MG_SURFACE_AT(ci)->pixels,MG_SURFACE_AT(ci)->desc.lPitch,cx,cy,mode,MgGetPixelBits());
MgUnlockSurface(c);MgUnlockSurface(b);MgUnlockSurface(a);
return 1;
}

/* Writes text on surface a at (x, y) in a colour (TextOut, transparent). */
int MgDrawText(int a,int x,int y,int color,const char*text){int**s=&MG_SURFACES[a].surface;int*p=*s;if(!p)return 0;((IDirectDrawSurface*)p)->GetDC((HDC *)&a);((int (__stdcall*)(int,int))SetTextColor)(a,color);((int (__stdcall*)(int,int))SetBkMode)(a,1);((int (__stdcall*)(int,int,int,const char*,int))TextOutA)(a,x,y,text,lstrlen(text));p=*s;((IDirectDrawSurface*)p)->ReleaseDC((HDC)a);return 1;}

/* The font. */
int MgGetFont(void) {
    return g_mgsFont;
}

/* Reads the buttons into the minigames' bits: returns those held << 16 | those pressed since the last call. */
int MgReadButtons(){
int IsButtonHeld(int);
g_mgButtons=0;
if(IsButtonHeld(0))g_mgButtons|=1;
if(IsButtonHeld(1))g_mgButtons|=2;
if(IsButtonHeld(4))g_mgButtons|=512;
if(IsButtonHeld(5))g_mgButtons|=32;
if(IsButtonHeld(6))g_mgButtons|=64;
if(IsButtonHeld(7))g_mgButtons|=128;
if(IsButtonHeld(8))g_mgButtons|=256;
int pressed=IsButtonHeld(9);
int flags=g_mgButtons;
if(pressed){flags|=1024;g_mgButtons=flags;}
if(flags&1){flags&=0x7ffffdff;g_mgButtons=flags;}
g_mgButtonsPressed=((D_0089A300>>16)^flags)&flags;
return D_0089A300=(flags<<16)|g_mgButtonsPressed;
}

/* Whether a key is held (GetKeys' table). */
bool MgIsKeyHeld(int key)
{
  int GetKeys(...);
  char keys [256];
  GetKeys(keys);
  return keys[key] != '\0';
}

/* The cursor's position. */
int MgGetCursor(int *x, int *y)
{
  int GetCursorX(...);
  int GetCursorY(...);
  int v;
  v = GetCursorX();
  *x = v;
  v = GetCursorY();
  *y = v;
  return 1;
}

/* Moves the cursor, kept on the screen. */
int MgSetCursor(int x,int y){int MoveCursor(...);if(x<0)x=0;else if(x>639)x=639;if(y<0)y=0;else if(y>479)y=479;MoveCursor(x,y);return 1;}

/* Switches the keys' and joystick's assignments: the game's saved first, the minigames' set (a) or the game's
   restored (unclear in detail). */
int MgsSetKeyMode(int a){int i;if(!D_0089A424){for(i=0;i<16;i++)D_0089A2F0[i]=GetJoyConfig(i);for(i=0;i<16;i++)D_0089A2D8[i]=GetKeyConfig(i);}if(D_0089A424!=a){for(i=0;i<16;i++)SetJoyConfig(i,D_0089A2F0[i]);for(i=0;i<16;i++)SetKeyConfig(i,D_0089A2D8[i]);if(a==1){for(i=0;i<16;i++)if(D_0089A2F0[i]==5)SetJoyConfig(i,0);for(i=0;i<16;i++)if(D_0089A2D8[i]==57)SetKeyConfig(i,0);SetJoyConfig(10,5);SetKeyConfig(10,57);}}D_0089A424=a;return 1;}

/* Plays a music file (unless it is the one playing). */
int MgPlayMusic(char*s){int BgmPlay(...);if(!*s)return 1;if(g_mgMusicPlaying&&!lstrcmp(&g_mgMusicName,s))return 1;g_mgMusicPlaying=1;lstrcpy(&g_mgMusicName,s);return BgmPlay(s);}

/* Plays a sound effect by its file name: its index in the list loaded by MgLoadSounds. */
int MgPlaySoundByName(char*s){int SePlay(...);char**p=(char**)g_mgSoundList;if(p){int i=0;if(*p){int (__stdcall *cmp)(const char*,const char*)=_imp__lstrcmpA;for(;*p;p++,i++){char* current=*(char* volatile*)p; if(cmp(current,s)==0){MgsPlaySound(i);return 1;}}}}if(!*s)return 1;return SePlay(s);}

/* Plays a voice file. */
int MgPlayVoice(char *name)
{
  int VoicePlay(...);
  int result;
  if (*name == '\0') {
    return 1;
  }
  result = VoicePlay(name);
  return result;
}

/* Stops the music. */
int MgStopMusic(void) {
    int BgmStop(...);
    g_mgMusicPlaying = 0;
    BgmStop();
    return 1;
}

int MgStopSe(void) {
    int SeStop(...);
    SeStop();
    return 1;
}

int MgStopVoice(void) {
    int VoiceStop(...);
    VoiceStop();
    return 1;
}

#pragma optimize("y", on)
int __stdcall MgIsVoicePlaying(){int IsVoicePlaying();return IsVoicePlaying();}

/* Whether music is playing. */
int MgIsMusicPlaying(void) {
    return g_mgMusicPlaying;
}

#pragma optimize("", on)
/* Loads a list of sound effects (file names, ended by 0), unless it is the one loaded. */
int MgLoadSounds(int*p){int SeLoadStatic(...);if(p&&p!=(int*)g_mgSoundList){MgFreeSounds();int n=0;int*q=p+1;if(*p){do{n++;}while(*q++);if(n>0){SeLoadStatic(p,n);g_mgSoundList=(unsigned)p;}}}return 1;}
/* Frees the sound effects. */
int MgFreeSounds(void)
{
  int SeRemoveStatic(...);
  if (g_mgSoundList != 0) {
    SeRemoveStatic();
    g_mgSoundList = 0;
  }
  return 1;
}

/* Plays sound effect a of the list. */
int MgsPlaySound(int a){int SePlayStatic(...);if(g_mgSoundList)SePlayStatic(a);return 1;}

/* Reads a file into a buffer ("save\\minigame.dat"). */
int MgReadFile(const char* name, void* buffer, int size)
{
  int FileOpenRead(...);
  int FileRead(...);
  int FileClose(...);
  int h;
  h = FileOpenRead(name);
  if (h == -1) {
    return 0;
  }
  FileRead(h,buffer,size);
  FileClose(h);
  return 1;
}

/* Writes a buffer to a file. */
int MgWriteFile(const char* name, void* buffer, int size)
{
  int FileOpenWrite(...);
  int FileWrite(...);
  int FileClose(...);
  int h;
  h = FileOpenWrite(name);
  if (h == -1) {
    return 0;
  }
  FileWrite(h,buffer,size);
  FileClose(h);
  return 1;
}

int MgLoadBustup(int a,int b){int MgFreeBustup();int LoadBustup(...);MgFreeBustup();LoadBustup(a,0,b,7);D_0089A410=1;return 1;}

int MgDrawBustup(void)
{
  int DrawPlaneSprites(...);
  DrawPlaneSprites(7,MG_SURFACES[g_mgTarget].surface);
  return 1;
}

int MgFreeBustup(void)
{
  int FreeBustup(...);
  if (D_0089A410 != 0) {
    FreeBustup(1);
  }
  D_0089A410 = 0;
  return 1;
}

int MgLoadFace(int a){int MgFreeFace();int LoadAdvFaceOn(...);int StartFaceBlink(...);MgFreeFace();LoadAdvFaceOn(a,8,1);int*p=(int*)::operator new(16);p[0]=1;p[1]=2;p[2]=1;p[3]=0;StartFaceBlink(8,p,0,0,50);D_0089A414=1;return 1;}

int MgDrawFace(int x,int y){int GetSurface(...);int DrawPlaneSprites(...);int r[4];DrawPlaneSprites(8,GetSurface(8));r[0]=32;r[1]=354;r[2]=112;r[3]=450;((IDirectDrawSurface*)MG_SURFACES[g_mgTarget].surface)->BltFast(x,y,(LPDIRECTDRAWSURFACE)GetSurface(8),(LPRECT)r,17);return 1;}

int MgFreeFace(void)
{
  int FreeFace(...);
  int ClearFaceArea(...);
  if (D_0089A414 != 0) {
    FreeFace();
    ClearFaceArea(8,1);
  }
  D_0089A414 = 0;
  return 1;
}

int MgsStartTalk(int a0) {
    int StartBustupTalk(...);
    StartBustupTalk(1, a0, 1);
    return 1;
}

int MgsStopTalk(void) {
    int StopBustupTalk(...);
    StopBustupTalk(1);
    return 1;
}

/* The script's variable A[a] (MacroGetVarA), for the minigames. */
int MgGetVarA(int a){return MacroGetVarA(a);}

/* The game's variable P[a] (MacroGetVarP), for the minigames. */
int MgGetVarP(int a){return MacroGetVarP(a);}

int MgGetErrorText(void) {
    return (int)&D_0089A30C;
}

