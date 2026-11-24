/* The display (src/auto/text_00405390.cpp; the game's CDdrawFunc, as its messages say: "CDdrawFunc::CreateSurface
 * Failed"): DirectDraw at 640x480 in 16 bits, and five planes, 4..8, drawn bottom to top in the order
 * GetPlaneOrder says. Each plane shows part of its surface (scroll, view) at a place on the screen; DrawScreen
 * composes the enabled ones on the back buffer (blending the snapshot in after the fade plane), the overlays over
 * them, and flips.
 *
 * Surfaces by number (GetSurface): 1 the primary, 2 the back buffer (the flip chain's own when backIsFlip), 3 the
 * flip chain's back buffer, 4..8 the planes', 9 the snapshot a cross-fade blends from, 10 and 11 overlays drawn over
 * the planes, 12 and 13 work surfaces (12: where bitmaps are loaded). The pool's surfaces (CreatePoolSurface) go by
 * their index there. Colours are COLORREFs; ColorToPixel gives a surface's pixel for one. The colour key (the
 * transparent colour) is cyan, 0xFFFF00. Region A (the engine) owns this header. */
#ifndef DISPLAY_H
#define DISPLAY_H
#include <windows.h>
#include "layout.h"

struct IDirectDraw;
struct IDirectDrawSurface;
struct IDirectDrawClipper;
struct _DDBLTFX;
struct SprBufPoly;

/* A plane: the part of its surface it shows and where. */
struct Plane {
    unsigned scrollX;        /* +0x00 the part of the surface shown: from here */
    unsigned scrollY;        /* +0x04 */
    unsigned width;          /* +0x08 the surface's size (640x480, or a pool surface's swapped in) */
    unsigned height;         /* +0x0C */
    unsigned x;              /* +0x10 where on the screen */
    unsigned y;              /* +0x14 */
    unsigned viewWidth;      /* +0x18 how much of it */
    unsigned viewHeight;     /* +0x1C */
    int poolSurface;    /* +0x20 the pool index holding the plane's own surface while another is swapped in; -1 */
    int field_24;       /* +0x24 (100) */
};
LAYOUT_CHECK(Plane, sizeof(Plane) == 0x28 && OFFSET_IS(Plane, poolSurface, 0x20));

enum { SURFACE_PRIMARY = 1, SURFACE_BACK = 2, SURFACE_FLIP = 3, SURFACE_SNAPSHOT = 9, SURFACE_WORK = 12 };

/* The display's global object (g_ddraw, 0x552AA8: its constructor and destructor, the compiler's $E functions at
 * 0x4053A0 and 0x4054E0, address its planes from there). The two globals before it are separate: g_fadeScale and
 * g_windowed. */
struct CDdrawFunc {
    int field_00;                       /* +0x00 (1 from InitDisplay on) */
    IDirectDraw* ddraw;                 /* +0x04 */
    IDirectDrawSurface* primary;        /* +0x08 surface 1 */
    IDirectDrawSurface* back;           /* +0x0C 2 */
    IDirectDrawSurface* flipBack;       /* +0x10 3 */
    IDirectDrawSurface* plane[5];       /* +0x14 4..8 (by plane, not by order) */
    IDirectDrawSurface* snapshot;       /* +0x28 9 */
    IDirectDrawSurface* overlay[2];     /* +0x2C 10, 11 */
    IDirectDrawSurface* work[2];        /* +0x34 12, 13 */
    IDirectDrawSurface* pool[1024];     /* +0x3C CreatePoolSurface's */
    IDirectDrawClipper* clipper;        /* +0x103C the back buffer's: the screen */
    int colorKey;                       /* +0x1040 the transparent colour (cyan) as a pixel */
    int redMask;                        /* +0x1044 the pixels' masks (GetColorMask 0..2) */
    int greenMask;                      /* +0x1048 */
    int blueMask;                       /* +0x104C */
    int clearBack;                      /* +0x1050 1: DrawScreen clears the back buffer when the bottom plane
                                           doesn't cover it */
    int backIsFlip;                     /* +0x1054 1: surface 2 is the flip chain's back buffer itself */
    int field_1058;                     /* +0x1058 */
    int planesEnabled;                  /* +0x105C a bit per plane: its sprites are drawn (SetPlaneEnabled) */
    int planesShown;                    /* +0x1060 a bit per plane: its surface is drawn (SetPlaneShown) */
    int redraw;                         /* +0x1064 a bit per plane to draw again; 0: DrawScreen does nothing */
    int fadePlane;                      /* +0x1068 the order after which the snapshot is blended in; -1 none */
    int fadeAlpha;                      /* +0x106C its weight, 0..256 */
    RECT fadeRect;                      /* +0x1070 */
    int planeOrder[5];                  /* +0x1080 the planes, bottom first */
    Plane* planes[5];                   /* +0x1094 their geometry, in that order */
    int screenFade;                     /* +0x10A8 FadeScreen's level after the planes (0: none), */
    int screenFadeMode;                 /* +0x10AC and its mode: 0 to black, 1 to white */
    RECT bitmapRect;                    /* +0x10B0 the last bitmap LoadBitmapFile loaded */
    int pad_10C0[2];
};
LAYOUT_CHECK(CDdrawFunc, sizeof(CDdrawFunc) == 0x10C8 && OFFSET_IS(CDdrawFunc, pool, 0x3C) &&
             OFFSET_IS(CDdrawFunc, colorKey, 0x1040) && OFFSET_IS(CDdrawFunc, planes, 0x1094));

IDirectDrawSurface* GetSurface(unsigned id);
int GetSurfaceId(IDirectDrawSurface* surface);
unsigned GetPlaneOrder(int plane);
int SwapPlaneOrder(int a, int b);
Plane* GetPlane(unsigned plane);
void SetPlaneEnabled(int plane, int on);
int IsPlaneEnabled(int plane);
void SetPlaneShown(int plane, int on);
int IsPlaneShown(int plane);
void SetRedraw(int plane, int on);
int NeedsRedraw(int plane);
int ComposePlanes(int top, int surface);
int DrawScreen();
int FlipScreen();
void ClearSurface(int id, int colorKey);
IDirectDrawSurface* NewSystemSurface(int width, int height);
IDirectDrawSurface* NewVideoSurface(int width, int height);
void FreeSurface(IDirectDrawSurface* surface);
int CreatePoolSurface(int width, int height);
int ReleasePoolSurface(int pool);
IDirectDrawSurface* GetPoolSurface(int pool);
int SwapPlaneSurface(int plane, int pool);
int IsVideoSurface(IDirectDrawSurface* surface);
int GetSurfaceBytes(IDirectDrawSurface* surface);

/* The blits: surfaces by number (GetSurface) or by pointer. colorKey 1: the source's colour key is transparent;
   flags, fx: more of IDirectDrawSurface::Blt's (DDBLT_DDFX and a DDBLTFX that mirrors). BltSurfacesEx does them. */
int BltScreen(int src, int dst, int colorKey);
int BltScreenEx(int src, int dst, int colorKey, int flags, _DDBLTFX* fx);
int BltPlaneView(int src, int dst, int colorKey, int mode);
int BltPlaneViewEx(int src, int dst, int colorKey, int flags, _DDBLTFX* fx, int mode);
void BltSurface(int src, RECT srcRect, int dst, RECT dstRect, int colorKey);
int BltSurfaceEx(int src, RECT srcRect, int dst, RECT dstRect, int colorKey, int flags, _DDBLTFX* fx);
int BltToSurfaceId(IDirectDrawSurface* src, RECT srcRect, int dst, RECT dstRect, int colorKey);
int BltToSurfaceIdEx(IDirectDrawSurface* src, RECT srcRect, int dst, RECT dstRect, int colorKey, int flags,
                     _DDBLTFX* fx);
int BltFromSurfaceId(int src, RECT srcRect, IDirectDrawSurface* dst, RECT dstRect, int colorKey);
int BltFromSurfaceIdEx(int src, RECT srcRect, IDirectDrawSurface* dst, RECT dstRect, int colorKey, int flags,
                       _DDBLTFX* fx);
int BltSurfaces(IDirectDrawSurface* src, RECT srcRect, IDirectDrawSurface* dst, RECT dstRect, int colorKey);
int BltSurfacesEx(IDirectDrawSurface* src, RECT srcRect, IDirectDrawSurface* dst, RECT dstRect, int colorKey,
                  int flags, _DDBLTFX* fx);
int BlendSurfaces(IDirectDrawSurface* src, RECT srcRect, IDirectDrawSurface* dst, RECT dstRect, int colorKey,
                  unsigned alphaMode);
int BlendSurfacesEx(IDirectDrawSurface* src, RECT srcRect, IDirectDrawSurface* dst, RECT dstRect, int colorKey,
                    unsigned alphaMode, int g);
int BltRotated(IDirectDrawSurface* src, RECT* srcRect, IDirectDrawSurface* dst, RECT* dstRect, int colorKey,
               unsigned flags, _DDBLTFX* fx, int angle, int* zoom4, int left, int right, int top, int bottom);
int DrawPoly(IDirectDrawSurface* surface, SprBufPoly* poly);
int ClearSurfaceRect(int id, RECT r, int colorKey);
int SetColorKeyOf(IDirectDrawSurface* surface);
int RestoreSurfaces();
int GetColorKey(void);
unsigned int ColorToPixel(int id, int color);

#endif
