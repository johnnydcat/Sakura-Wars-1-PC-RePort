/* The display: DirectDraw as the game uses it, done in software, shown in an ordinary window.

   The game asks DirectDraw for the whole screen at 640x480 in 16-bit colour and flips a primary surface, which
   today's Windows only does through a compatibility layer (and a tool like DxWnd to get a window). All of its
   drawing is its own, in system-memory surfaces, so DirectDraw is little more than memory and copies. This file is
   that part of DirectDraw: surfaces are 16-bit 5-6-5 pixels in memory, Blt and BltFast copy (stretched, mirrored,
   through a colour key, or a fill), GetDC gives GDI a surface to draw text on, and the primary surface is shown
   in the game's window, scaled to its size. The game's code is unchanged: it calls DirectDrawCreate and gets
   this.

   What isn't here is what the game doesn't use; such a call logs its name and fails. */
#include <windows.h>
#include <ddraw.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <math.h>
#include <initializer_list>
#include "port.h"

namespace {

const DWORD RED = 0xF800, GREEN = 0x07E0, BLUE = 0x001F;
const int GUARD_ROWS = 8;   /* spare rows around a surface's memory, for drawing code that runs a little over */

struct Surface;
Surface* s_primary;
HWND s_window;
WNDPROC s_gameProc;
wchar_t s_title[128];
bool s_cursorHidden, s_fullscreen;
WINDOWPLACEMENT s_placement = { sizeof(WINDOWPLACEMENT) };
FILE* s_log;

struct Bitfields { BITMAPINFOHEADER header; DWORD masks[3]; };

Bitfields BitmapInfo(int width, int height)
{
    Bitfields info;
    memset(&info, 0, sizeof(info));
    info.header.biSize = sizeof(BITMAPINFOHEADER);
    info.header.biWidth = width;
    info.header.biHeight = -height;   /* top-down */
    info.header.biPlanes = 1;
    info.header.biBitCount = 16;
    info.header.biCompression = BI_BITFIELDS;
    info.masks[0] = RED; info.masks[1] = GREEN; info.masks[2] = BLUE;
    return info;
}

HRESULT Unsupported(const char* what)
{
    PortLog("DirectDraw: %s is not implemented\n", what);
    return DDERR_UNSUPPORTED;
}

/* where the game's screen is in the window: as large as fits, in the screen's shape, centred. With the `stretch`
   setting it fills the window; with `integer` it is a whole number of times the game's screen (each way, when
   stretched), if the window has room for one. */
RECT ScreenRect()
{
    RECT client, r;
    GetClientRect(s_window, &client);
    int cw = client.right, ch = client.bottom;
    if (cw <= 0 || ch <= 0) { SetRect(&r, 0, 0, GAME_WIDTH, GAME_HEIGHT); return r; }
    int w = cw, h = cw * GAME_HEIGHT / GAME_WIDTH;
    if (h > ch) { h = ch; w = ch * GAME_WIDTH / GAME_HEIGHT; }
    if (g_port.stretch) { w = cw; h = ch; }
    if (g_port.integer) {
        int nx = cw / GAME_WIDTH, ny = ch / GAME_HEIGHT;
        if (!g_port.stretch) nx = ny = min(nx, ny);
        if (nx >= 1 && ny >= 1) { w = nx * GAME_WIDTH; h = ny * GAME_HEIGHT; }
    }
    SetRect(&r, (cw - w) / 2, (ch - h) / 2, (cw - w) / 2 + w, (ch - h) / 2 + h);
    return r;
}

void Present();

struct Clipper final : IDirectDrawClipper {
    LONG refs = 1;
    STDMETHODIMP QueryInterface(REFIID, void** out) override { *out = 0; return E_NOINTERFACE; }
    STDMETHODIMP_(ULONG) AddRef() override { return ++refs; }
    STDMETHODIMP_(ULONG) Release() override { LONG n = --refs; if (!n) delete this; return n; }
    STDMETHODIMP GetClipList(LPRECT, LPRGNDATA, LPDWORD) override { return Unsupported("Clipper::GetClipList"); }
    STDMETHODIMP GetHWnd(HWND*) override { return Unsupported("Clipper::GetHWnd"); }
    STDMETHODIMP Initialize(LPDIRECTDRAW, DWORD) override { return DD_OK; }
    STDMETHODIMP IsClipListChanged(BOOL* changed) override { *changed = FALSE; return DD_OK; }
    STDMETHODIMP SetClipList(LPRGNDATA, DWORD) override { return DD_OK; }   /* every blit is clipped to its surface */
    STDMETHODIMP SetHWnd(DWORD, HWND) override { return DD_OK; }
};

struct Surface final : IDirectDrawSurface {
    LONG refs = 1;
    int width = 0, height = 0, pitch = 0;
    BYTE* bits = 0;          /* the pixels, top row first: where they are never changes (the game keeps the address) */
    void* memory = 0;        /* what `bits` is in */
    HBITMAP bitmap = 0;      /* while GDI draws on it (GetDC to ReleaseDC): a copy of the pixels GDI can draw on */
    void* bitmapBits = 0;
    HDC dc = 0;
    HGDIOBJ oldBitmap = 0;
    DWORD caps = 0;
    bool hasKey = false;
    WORD key = 0;
    Surface* back = 0;       /* the primary's back buffer */
    IDirectDrawClipper* clipper = 0;

    Surface(int w, int h, DWORD caps_) : width(w), height(h), caps(caps_)
    {
        pitch = (w * 2 + 3) & ~3;
        memory = calloc((size_t)pitch * (h + 2 * GUARD_ROWS), 1);
        bits = (BYTE*)memory + (size_t)pitch * GUARD_ROWS;
    }
    ~Surface()
    {
        if (dc) { SelectObject(dc, oldBitmap); DeleteDC(dc); }
        if (bitmap) DeleteObject(bitmap);
        free(memory);
        if (clipper) clipper->Release();
        if (back) back->Release();
        if (s_primary == this) s_primary = 0;
    }
    WORD* Row(int y) const { return (WORD*)(bits + (size_t)pitch * y); }

    void Describe(DDSURFACEDESC* desc, void* pixels)
    {
        desc->dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PITCH | DDSD_PIXELFORMAT | (pixels ? DDSD_LPSURFACE : 0)
                        | (hasKey ? DDSD_CKSRCBLT : 0);
        desc->dwHeight = height;
        desc->dwWidth = width;
        desc->lPitch = pitch;
        desc->dwBackBufferCount = back ? 1 : 0;
        desc->lpSurface = pixels;
        desc->ddckCKSrcBlt.dwColorSpaceLowValue = desc->ddckCKSrcBlt.dwColorSpaceHighValue = key;
        memset(&desc->ddpfPixelFormat, 0, sizeof(DDPIXELFORMAT));
        desc->ddpfPixelFormat.dwSize = sizeof(DDPIXELFORMAT);
        desc->ddpfPixelFormat.dwFlags = DDPF_RGB;
        desc->ddpfPixelFormat.dwRGBBitCount = 16;
        desc->ddpfPixelFormat.dwRBitMask = RED;
        desc->ddpfPixelFormat.dwGBitMask = GREEN;
        desc->ddpfPixelFormat.dwBBitMask = BLUE;
        desc->ddsCaps.dwCaps = caps;
    }
    void Changed() { if (this == s_primary) Present(); }

    /* The one copy: `from`'s rectangle `s` onto this one's `d` (stretched if their sizes differ), mirrored, with
       or without the source's colour key. Clipped to both surfaces. */
    HRESULT Copy(RECT d, Surface* from, RECT s, bool keyed, bool mirrorX, bool mirrorY)
    {
        int dw = d.right - d.left, dh = d.bottom - d.top, sw = s.right - s.left, sh = s.bottom - s.top;
        if (dw <= 0 || dh <= 0 || sw <= 0 || sh <= 0) return DDERR_INVALIDRECT;
        int x0 = max(d.left, 0L), y0 = max(d.top, 0L), x1 = min(d.right, (LONG)width), y1 = min(d.bottom, (LONG)height);
        if (x0 >= x1 || y0 >= y1) return DD_OK;
        Surface* source = from;
        Surface* copy = 0;
        if (from == this) {   /* onto itself: from a copy, so no pixel is read after it was written */
            copy = new Surface(width, height, 0);
            memcpy(copy->bits, bits, (size_t)pitch * height);
            source = copy;
        }
        bool plain = dw == sw && dh == sh && !mirrorX && !mirrorY;
        WORD k = from->key;
        keyed = keyed && from->hasKey;
        for (int y = y0; y < y1; ++y) {
            int v = y - d.top;
            if (mirrorY) v = dh - 1 - v;
            int sy = s.top + (plain ? v : (int)((long long)v * sh / dh));
            if (sy < 0 || sy >= source->height) continue;
            const WORD* in = source->Row(sy);
            WORD* out = Row(y);
            if (plain) {
                int sx = s.left + (x0 - d.left), n = x1 - x0, x = x0;
                if (sx < 0) { x -= sx; n += sx; sx = 0; }
                if (sx + n > source->width) n = source->width - sx;
                if (n <= 0) continue;
                if (!keyed) memcpy(out + x, in + sx, (size_t)n * 2);
                else for (int i = 0; i < n; ++i) { WORD p = in[sx + i]; if (p != k) out[x + i] = p; }
                continue;
            }
            for (int x = x0; x < x1; ++x) {
                int u = x - d.left;
                if (mirrorX) u = dw - 1 - u;
                int sx = s.left + (int)((long long)u * sw / dw);
                if (sx < 0 || sx >= source->width) continue;
                WORD p = in[sx];
                if (!keyed || p != k) out[x] = p;
            }
        }
        if (copy) copy->Release();
        Changed();
        return DD_OK;
    }

    STDMETHODIMP QueryInterface(REFIID iid, void** out) override
    {
        if (iid == IID_IUnknown || iid == IID_IDirectDrawSurface) { *out = this; AddRef(); return S_OK; }
        *out = 0;
        return E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return ++refs; }
    STDMETHODIMP_(ULONG) Release() override { LONG n = --refs; if (!n) delete this; return n; }

    STDMETHODIMP Blt(LPRECT to, LPDIRECTDRAWSURFACE source, LPRECT from, DWORD flags, LPDDBLTFX fx) override
    {
        RECT d = { 0, 0, width, height };
        if (to) d = *to;
        if (flags & DDBLT_COLORFILL) {
            if (!fx) return DDERR_INVALIDPARAMS;
            int x0 = max(d.left, 0L), y0 = max(d.top, 0L), x1 = min(d.right, (LONG)width), y1 = min(d.bottom, (LONG)height);
            WORD colour = (WORD)fx->dwFillColor;
            for (int y = y0; y < y1; ++y) { WORD* row = Row(y); for (int x = x0; x < x1; ++x) row[x] = colour; }
            Changed();
            return DD_OK;
        }
        if (!source) return DDERR_INVALIDPARAMS;
        Surface* src = (Surface*)source;
        RECT s = { 0, 0, src->width, src->height };
        if (from) s = *from;
        DWORD effects = (flags & DDBLT_DDFX) && fx ? fx->dwDDFX : 0;
        return Copy(d, src, s, (flags & DDBLT_KEYSRC) != 0, (effects & DDBLTFX_MIRRORLEFTRIGHT) != 0,
                    (effects & DDBLTFX_MIRRORUPDOWN) != 0);
    }
    STDMETHODIMP BltFast(DWORD x, DWORD y, LPDIRECTDRAWSURFACE source, LPRECT from, DWORD flags) override
    {
        if (!source) return DDERR_INVALIDPARAMS;
        Surface* src = (Surface*)source;
        RECT s = { 0, 0, src->width, src->height };
        if (from) s = *from;
        RECT d = { (LONG)x, (LONG)y, (LONG)x + (s.right - s.left), (LONG)y + (s.bottom - s.top) };
        return Copy(d, src, s, (flags & DDBLTFAST_SRCCOLORKEY) != 0, false, false);
    }
    STDMETHODIMP Lock(LPRECT area, LPDDSURFACEDESC desc, DWORD, HANDLE) override
    {
        if (!desc) return DDERR_INVALIDPARAMS;
        BYTE* at = bits;
        if (area) at += (size_t)pitch * area->top + (size_t)area->left * 2;
        Describe(desc, at);
        return DD_OK;
    }
    STDMETHODIMP Unlock(LPVOID) override { Changed(); return DD_OK; }
    STDMETHODIMP GetDC(HDC* out) override
    {
        /* GDI draws on a bitmap of its own making: a copy of the pixels, copied back by ReleaseDC */
        if (dc) return DDERR_DCALREADYCREATED;
        Bitfields info = BitmapInfo(width, height);
        bitmap = CreateDIBSection(0, (BITMAPINFO*)&info, DIB_RGB_COLORS, &bitmapBits, 0, 0);
        if (!bitmap) return DDERR_GENERIC;
        memcpy(bitmapBits, bits, (size_t)pitch * height);
        dc = CreateCompatibleDC(0);
        if (!dc) { DeleteObject(bitmap); bitmap = 0; return DDERR_GENERIC; }
        oldBitmap = SelectObject(dc, bitmap);
        *out = dc;
        return DD_OK;
    }
    STDMETHODIMP ReleaseDC(HDC) override
    {
        if (!dc) return DDERR_NODC;
        GdiFlush();
        memcpy(bits, bitmapBits, (size_t)pitch * height);
        SelectObject(dc, oldBitmap);
        DeleteDC(dc);
        DeleteObject(bitmap);
        dc = 0;
        bitmap = 0;
        Changed();
        return DD_OK;
    }
    STDMETHODIMP Flip(LPDIRECTDRAWSURFACE, DWORD) override
    {
        if (!back) return DDERR_NOTFLIPPABLE;
        if (dc || back->dc) return DDERR_SURFACEBUSY;
        /* The back buffer becomes what is shown. The two keep their memory (the game may hold their addresses):
           the pixels are exchanged, so the back buffer then holds the frame before, as after a real flip. */
        static BYTE row[GAME_WIDTH * 2 + 4];
        for (int y = 0; y < height; ++y) {
            memcpy(row, Row(y), (size_t)width * 2);
            memcpy(Row(y), back->Row(y), (size_t)width * 2);
            memcpy(back->Row(y), row, (size_t)width * 2);
        }
        Changed();
        return DD_OK;
    }
    STDMETHODIMP GetAttachedSurface(LPDDSCAPS wanted, LPDIRECTDRAWSURFACE* out) override
    {
        if (back && (wanted->dwCaps & DDSCAPS_BACKBUFFER)) { back->AddRef(); *out = back; return DD_OK; }
        *out = 0;
        return DDERR_NOTFOUND;
    }
    STDMETHODIMP GetSurfaceDesc(LPDDSURFACEDESC desc) override { if (!desc) return DDERR_INVALIDPARAMS; Describe(desc, 0); return DD_OK; }
    STDMETHODIMP GetPixelFormat(LPDDPIXELFORMAT format) override
    {
        DDSURFACEDESC desc;
        Describe(&desc, 0);
        *format = desc.ddpfPixelFormat;
        return DD_OK;
    }
    STDMETHODIMP GetCaps(LPDDSCAPS out) override { out->dwCaps = caps; return DD_OK; }
    STDMETHODIMP SetColorKey(DWORD which, LPDDCOLORKEY value) override
    {
        if (!(which & DDCKEY_SRCBLT)) return Unsupported("SetColorKey (other than the source's)");
        hasKey = value != 0;
        key = value ? (WORD)value->dwColorSpaceLowValue : 0;
        return DD_OK;
    }
    STDMETHODIMP GetColorKey(DWORD, LPDDCOLORKEY value) override
    {
        if (!hasKey) return DDERR_NOCOLORKEY;
        value->dwColorSpaceLowValue = value->dwColorSpaceHighValue = key;
        return DD_OK;
    }
    STDMETHODIMP SetClipper(LPDIRECTDRAWCLIPPER value) override
    {
        if (value) value->AddRef();
        if (clipper) clipper->Release();
        clipper = value;
        return DD_OK;
    }
    STDMETHODIMP GetClipper(LPDIRECTDRAWCLIPPER* out) override
    {
        if (!clipper) return DDERR_NOCLIPPERATTACHED;
        clipper->AddRef();
        *out = clipper;
        return DD_OK;
    }
    /* nothing is ever lost or busy */
    STDMETHODIMP IsLost() override { return DD_OK; }
    STDMETHODIMP Restore() override { return DD_OK; }
    STDMETHODIMP GetBltStatus(DWORD) override { return DD_OK; }
    STDMETHODIMP GetFlipStatus(DWORD) override { return DD_OK; }
    STDMETHODIMP Initialize(LPDIRECTDRAW, LPDDSURFACEDESC) override { return DDERR_ALREADYINITIALIZED; }

    STDMETHODIMP AddAttachedSurface(LPDIRECTDRAWSURFACE) override { return Unsupported("AddAttachedSurface"); }
    STDMETHODIMP AddOverlayDirtyRect(LPRECT) override { return Unsupported("AddOverlayDirtyRect"); }
    STDMETHODIMP BltBatch(LPDDBLTBATCH, DWORD, DWORD) override { return Unsupported("BltBatch"); }
    STDMETHODIMP DeleteAttachedSurface(DWORD, LPDIRECTDRAWSURFACE) override { return Unsupported("DeleteAttachedSurface"); }
    STDMETHODIMP EnumAttachedSurfaces(LPVOID, LPDDENUMSURFACESCALLBACK) override { return Unsupported("EnumAttachedSurfaces"); }
    STDMETHODIMP EnumOverlayZOrders(DWORD, LPVOID, LPDDENUMSURFACESCALLBACK) override { return Unsupported("EnumOverlayZOrders"); }
    STDMETHODIMP GetOverlayPosition(LPLONG, LPLONG) override { return Unsupported("GetOverlayPosition"); }
    STDMETHODIMP GetPalette(LPDIRECTDRAWPALETTE*) override { return Unsupported("GetPalette"); }
    STDMETHODIMP SetOverlayPosition(LONG, LONG) override { return Unsupported("SetOverlayPosition"); }
    STDMETHODIMP SetPalette(LPDIRECTDRAWPALETTE) override { return Unsupported("SetPalette"); }
    STDMETHODIMP UpdateOverlay(LPRECT, LPDIRECTDRAWSURFACE, LPRECT, DWORD, LPDDOVERLAYFX) override { return Unsupported("UpdateOverlay"); }
    STDMETHODIMP UpdateOverlayDisplay(DWORD) override { return Unsupported("UpdateOverlayDisplay"); }
    STDMETHODIMP UpdateOverlayZOrder(DWORD, LPDIRECTDRAWSURFACE) override { return Unsupported("UpdateOverlayZOrder"); }
};

void SavePicture(const char* name);
int s_recording;          /* frames still to record (F11) */
int s_recordSerial, s_recordFrame, s_shotSerial;

/* the primary surface onto the window */
void Present()
{
    if (!s_primary || !s_window) return;
    if (s_recording > 0 && s_recordFrame++ % 2 == 0) {   /* every other frame shown: about 30 a second */
        char name[64];
        sprintf_s(name, "shots\\rec%02d_%04d.bmp", s_recordSerial, s_recordFrame / 2);
        SavePicture(name);
        if (--s_recording == 0) { MessageBeep(MB_OK); SetWindowTextW(s_window, s_title); }
    }
    HDC dc = GetDC(s_window);
    if (!dc) return;
    RECT r = ScreenRect();
    int w = r.right - r.left, h = r.bottom - r.top;
    Bitfields info = BitmapInfo(GAME_WIDTH, GAME_HEIGHT);
    if (w == GAME_WIDTH && h == GAME_HEIGHT)
        SetDIBitsToDevice(dc, r.left, r.top, GAME_WIDTH, GAME_HEIGHT, 0, 0, 0, GAME_HEIGHT, s_primary->bits,
                          (BITMAPINFO*)&info, DIB_RGB_COLORS);
    else {
        bool whole = w % GAME_WIDTH == 0 && h % GAME_HEIGHT == 0;
        SetStretchBltMode(dc, g_port.smooth || !whole ? HALFTONE : COLORONCOLOR);
        SetBrushOrgEx(dc, 0, 0, 0);
        StretchDIBits(dc, r.left, r.top, w, h, 0, 0, GAME_WIDTH, GAME_HEIGHT, s_primary->bits, (BITMAPINFO*)&info,
                      DIB_RGB_COLORS, SRCCOPY);
    }
    ReleaseDC(s_window, dc);
}

/* The game's screen as it is (640x480, whatever the window's size) to a .bmp file in the game's folder. */
void SavePicture(const char* name)
{
    if (!s_primary) return;
    const int w = GAME_WIDTH, h = GAME_HEIGHT;
    BITMAPFILEHEADER file = { 0x4D42, (DWORD)(sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + w * h * 3), 0, 0,
                              sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) };
    BITMAPINFOHEADER info = { sizeof(BITMAPINFOHEADER), w, h, 1, 24, BI_RGB, (DWORD)(w * h * 3), 0, 0, 0, 0 };
    BYTE* pixels = (BYTE*)malloc(w * h * 3);
    if (!pixels) return;
    for (int y = 0; y < h; ++y) {
        const WORD* in = s_primary->Row(h - 1 - y);   /* (a .bmp's rows go bottom-up) */
        BYTE* out = pixels + y * w * 3;
        for (int x = 0; x < w; ++x) {
            WORD p = in[x];
            int r = p >> 11, g = (p >> 5) & 63, b = p & 31;
            *out++ = (BYTE)(b << 3 | b >> 2); *out++ = (BYTE)(g << 2 | g >> 4); *out++ = (BYTE)(r << 3 | r >> 2);
        }
    }
    char temporary[MAX_PATH];
    sprintf_s(temporary, "%s.tmp", name);
    if (FILE* f = fopen(temporary, "wb")) {
        fwrite(&file, sizeof(file), 1, f);
        fwrite(&info, sizeof(info), 1, f);
        fwrite(pixels, 1, w * h * 3, f);
        fclose(f);
        MoveFileExA(temporary, name, MOVEFILE_REPLACE_EXISTING);   /* (whole, or not there) */
    }
    free(pixels);
}

/* The window's place when it isn't full screen or maximised, kept for the next run (the `remember_window`
   setting; a place on the desktop without the task bar, as GetWindowPlacement's). */
void RememberWindow()
{
    if (!s_window) return;
    WINDOWPLACEMENT placement = { sizeof(WINDOWPLACEMENT) };
    if (s_fullscreen) placement = s_placement;
    else if (!GetWindowPlacement(s_window, &placement)) return;
    PortSaveWindow(placement.rcNormalPosition);
}

void SetFullscreen(bool on)
{
    if (on == s_fullscreen || !s_window) return;
    s_fullscreen = on;
    /* (a test's window stays behind the others and is never the active one, full screen too) */
    UINT test = g_port.background ? SWP_NOACTIVATE : 0;
    if (on) {
        GetWindowPlacement(s_window, &s_placement);
        MONITORINFO monitor = { sizeof(monitor) };
        GetMonitorInfoW(MonitorFromWindow(s_window, MONITOR_DEFAULTTONEAREST), &monitor);
        SetWindowLongW(s_window, GWL_STYLE, WS_POPUP | WS_VISIBLE);
        SetWindowPos(s_window, g_port.background ? HWND_BOTTOM : HWND_TOP, monitor.rcMonitor.left, monitor.rcMonitor.top,
                     monitor.rcMonitor.right - monitor.rcMonitor.left, monitor.rcMonitor.bottom - monitor.rcMonitor.top,
                     SWP_FRAMECHANGED | SWP_NOOWNERZORDER | test);
    } else {
        SetWindowLongW(s_window, GWL_STYLE, WS_OVERLAPPEDWINDOW | WS_VISIBLE);
        if (g_port.background) s_placement.showCmd = SW_SHOWNOACTIVATE;
        SetWindowPlacement(s_window, &s_placement);
        SetWindowPos(s_window, 0, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED | SWP_NOOWNERZORDER | test);
    }
    InvalidateRect(s_window, 0, TRUE);
    RECT client;
    GetClientRect(s_window, &client);
    PortLog("Window: %s, %ld x %ld\n", on ? "full screen" : "a window", client.right, client.bottom);
}

/* The window (its frame included) for `scale` game screens, 0 for the largest whole number that fits `work`;
   centred on `centre`, and inside `work` if it fits. */
RECT ScaledWindow(int scale, const RECT& work, POINT centre, int* used = 0)
{
    DWORD style = WS_OVERLAPPEDWINDOW, exStyle = s_window ? GetWindowLongW(s_window, GWL_EXSTYLE) : 0;
    int most = 1;
    for (; most < 8; ++most) {
        RECT r = { 0, 0, GAME_WIDTH * (most + 1), GAME_HEIGHT * (most + 1) };
        AdjustWindowRectEx(&r, style, FALSE, exStyle);
        if (r.right - r.left > work.right - work.left || r.bottom - r.top > work.bottom - work.top) break;
    }
    if (scale <= 0) scale = most;
    if (used) *used = most;
    RECT r = { 0, 0, GAME_WIDTH * scale, GAME_HEIGHT * scale };
    AdjustWindowRectEx(&r, style, FALSE, exStyle);
    int w = r.right - r.left, h = r.bottom - r.top;
    int x = centre.x - w / 2, y = centre.y - h / 2;
    x = max(work.left, min(x, work.right - w));
    y = max(work.top, min(y, work.bottom - h));
    SetRect(&r, x, y, x + w, y + h);
    return r;
}

RECT WorkArea(HWND window)
{
    MONITORINFO monitor = { sizeof(monitor) };
    GetMonitorInfoW(MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST), &monitor);
    return monitor.rcWork;
}

/* In front of the game's window procedure: the window's own business (painting, size, Alt+Enter, the cursor). */
LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
{
    static const UINT input = RegisterWindowMessageW(PORT_INPUT_MESSAGE);
    if (message == input) {   /* a test's input */
        int value = LOWORD(lparam), other = HIWORD(lparam);
        if (wparam == 1) PortKey(value, other != 0, true);
        else if (wparam == 2) PortMouseButton(value, other != 0, true);
        else if (wparam == 3) PortSetTestCursor(value, other);
        else if (wparam == 4) SavePicture("port_shot.bmp");
        else if (wparam == 5) PortPadButton(value, other != 0);
        return 0;
    }
    switch (message) {
    case WM_KEYDOWN: case WM_KEYUP: case WM_SYSKEYDOWN: case WM_SYSKEYUP:
        if (message == WM_KEYDOWN && (wparam == VK_F12 || wparam == VK_F11) && !(lparam & (1 << 30))) {
            /* F12: a picture of the game's screen; F11: starts (or stops) recording 10 seconds of it; both into
               the folder "shots" of the game's folder */
            CreateDirectoryA("shots", 0);
            if (!s_title[0]) GetWindowTextW(window, s_title, 127);
            if (wparam == VK_F12) {
                char name[64];
                do sprintf_s(name, "shots\\shot%04d.bmp", ++s_shotSerial); while (GetFileAttributesA(name) != INVALID_FILE_ATTRIBUTES);
                SavePicture(name);
                MessageBeep(MB_OK);
            } else if (s_recording > 0) {
                s_recording = 0;
                SetWindowTextW(window, s_title);
            } else {
                char name[64];
                do sprintf_s(name, "shots\\rec%02d_0000.bmp", ++s_recordSerial); while (GetFileAttributesA(name) != INVALID_FILE_ATTRIBUTES);
                s_recordFrame = 0;
                s_recording = 300;
                SetWindowTextW(window, L"\x25CF REC (F11 stops)");
            }
            return 0;
        }
        if (message == WM_SYSKEYDOWN && wparam == VK_RETURN && (lparam & (1 << 29))) {
            if (!(lparam & (1 << 30))) PortSettingSet(SETTING_FULLSCREEN, !s_fullscreen);   /* (and kept for the next run) */
            return 0;
        }
        /* the key's scan code, the extended keys (the arrows, the right Ctrl ...) from 0x80: DirectInput's numbering */
        PortKey(((lparam >> 16) & 0x7F) | ((lparam >> 24) & 1) << 7, !(lparam & (1u << 31)), false);
        if (message == WM_SYSKEYDOWN && wparam == VK_F10) return 0;   /* (F10 alone would open the window's menu) */
        break;
    case WM_LBUTTONDOWN: case WM_RBUTTONDOWN: case WM_MBUTTONDOWN:
        PortMouseButton(message == WM_LBUTTONDOWN ? 0 : message == WM_RBUTTONDOWN ? 1 : 2, true, false);
        SetCapture(window);
        break;
    case WM_LBUTTONUP: case WM_RBUTTONUP: case WM_MBUTTONUP:
        PortMouseButton(message == WM_LBUTTONUP ? 0 : message == WM_RBUTTONUP ? 1 : 2, false, false);
        if (!(wparam & (MK_LBUTTON | MK_RBUTTON | MK_MBUTTON))) ReleaseCapture();
        break;
    case WM_KILLFOCUS:
        PortInputFocusLost();
        break;
    case WM_DEVICECHANGE:
        PortPadChanged();
        break;
    case WM_ACTIVATEAPP:
        /* (the game stops while it isn't the active program, unless the setting or a test says to go on) */
        if (!wparam && (g_port.background || g_port.keepRunning)) return 0;
        break;
    case WM_EXITSIZEMOVE:   /* moved or sized by hand */
    case WM_DESTROY:
        RememberWindow();
        break;
    case WM_ERASEBKGND: {
        RECT client;
        GetClientRect(window, &client);
        FillRect((HDC)wparam, &client, (HBRUSH)GetStockObject(BLACK_BRUSH));
        return 1;
    }
    case WM_PAINT: {
        PAINTSTRUCT paint;
        BeginPaint(window, &paint);
        EndPaint(window, &paint);
        Present();
        return 0;
    }
    case WM_SIZE:
        InvalidateRect(window, 0, TRUE);
        break;
    case WM_SYSCHAR:
        if (wparam == VK_RETURN) return 0;   /* (no beep for Alt+Enter) */
        break;
    case WM_SETCURSOR:
        if (LOWORD(lparam) == HTCLIENT && s_cursorHidden) { SetCursor(0); return TRUE; }
        break;
    case WM_NCDESTROY:
        s_window = 0;
        break;
    }
    return CallWindowProcW(s_gameProc, window, message, wparam, lparam);
}

/* The game's window becomes an ordinary one: a title bar, any size, the game's screen scaled into it. */
void TakeWindow(HWND window)
{
    if (s_window == window || !window) return;
    s_window = window;
    s_gameProc = (WNDPROC)SetWindowLongPtrW(window, GWLP_WNDPROC, (LONG_PTR)WindowProc);
    MONITORINFO monitor = { sizeof(monitor) };
    GetMonitorInfoW(MonitorFromWindow(window, MONITOR_DEFAULTTOPRIMARY), &monitor);
    RECT work = monitor.rcWork;
    DWORD style = WS_OVERLAPPEDWINDOW;
    POINT centre = { (work.left + work.right) / 2, (work.top + work.bottom) / 2 };
    RECT r = ScaledWindow(g_port.scale, work, centre);
    SetWindowLongW(window, GWL_STYLE, style | WS_VISIBLE);
    RECT kept;
    if (PortSavedWindow(&kept) && MonitorFromRect(&kept, MONITOR_DEFAULTTONULL)) {
        /* where it was left (if a screen is still there) */
        WINDOWPLACEMENT placement = { sizeof(WINDOWPLACEMENT) };
        placement.showCmd = g_port.background ? SW_SHOWNOACTIVATE : SW_SHOWNORMAL;
        placement.rcNormalPosition = kept;
        SetWindowPlacement(window, &placement);
        GetWindowRect(window, &r);
    }
    if (g_port.background) {
        /* a test's window: behind the others, not the active one; the game is told it is active all the same */
        SetWindowPos(window, HWND_BOTTOM, r.left, r.top, r.right - r.left, r.bottom - r.top, SWP_NOACTIVATE | SWP_FRAMECHANGED | SWP_SHOWWINDOW);
        PostMessageW(window, WM_ACTIVATEAPP, TRUE, 0);
    } else
    SetWindowPos(window, 0, r.left, r.top, r.right - r.left, r.bottom - r.top, SWP_NOZORDER | SWP_FRAMECHANGED | SWP_SHOWWINDOW);
    RECT client;
    GetClientRect(window, &client);
    GetWindowRect(window, &r);
    PortLog("Window: %ld x %ld at %ld, %ld\n", client.right, client.bottom, r.left, r.top);
    if (g_port.fullscreen) SetFullscreen(true);
}

struct Draw final : IDirectDraw {
    LONG refs = 1;
    STDMETHODIMP QueryInterface(REFIID iid, void** out) override
    {
        if (iid == IID_IUnknown || iid == IID_IDirectDraw) { *out = this; AddRef(); return S_OK; }
        *out = 0;
        return E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return ++refs; }
    STDMETHODIMP_(ULONG) Release() override { LONG n = --refs; if (!n) delete this; return n; }

    STDMETHODIMP SetCooperativeLevel(HWND window, DWORD) override { TakeWindow(window); return DD_OK; }
    STDMETHODIMP SetDisplayMode(DWORD width, DWORD height, DWORD bits) override
    {
        if (width != GAME_WIDTH || height != GAME_HEIGHT || bits != 16) return Unsupported("SetDisplayMode (other than 640x480, 16 bits)");
        return DD_OK;
    }
    STDMETHODIMP RestoreDisplayMode() override { return DD_OK; }
    STDMETHODIMP FlipToGDISurface() override { return DD_OK; }
    STDMETHODIMP WaitForVerticalBlank(DWORD, HANDLE) override { return DD_OK; }
    STDMETHODIMP CreateSurface(LPDDSURFACEDESC desc, LPDIRECTDRAWSURFACE* out, IUnknown*) override
    {
        if (!desc || !out) return DDERR_INVALIDPARAMS;
        DWORD caps = desc->dwFlags & DDSD_CAPS ? desc->ddsCaps.dwCaps : 0;
        if (caps & DDSCAPS_PRIMARYSURFACE) {
            Surface* primary = new Surface(GAME_WIDTH, GAME_HEIGHT, DDSCAPS_PRIMARYSURFACE | DDSCAPS_VISIBLE | DDSCAPS_FRONTBUFFER
                                           | DDSCAPS_FLIP | DDSCAPS_COMPLEX | DDSCAPS_SYSTEMMEMORY);
            if ((desc->dwFlags & DDSD_BACKBUFFERCOUNT) && desc->dwBackBufferCount)
                primary->back = new Surface(GAME_WIDTH, GAME_HEIGHT, DDSCAPS_BACKBUFFER | DDSCAPS_FLIP | DDSCAPS_COMPLEX | DDSCAPS_SYSTEMMEMORY);
            s_primary = primary;
            *out = primary;
            return DD_OK;
        }
        if (!(desc->dwFlags & DDSD_WIDTH) || !(desc->dwFlags & DDSD_HEIGHT) || (int)desc->dwWidth <= 0 || (int)desc->dwHeight <= 0)
            return DDERR_INVALIDPARAMS;
        if ((desc->dwFlags & DDSD_PIXELFORMAT) && desc->ddpfPixelFormat.dwRGBBitCount != 16)
            return Unsupported("CreateSurface (other than 16 bits a pixel)");
        Surface* surface = new Surface(desc->dwWidth, desc->dwHeight, DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY);
        if (!surface->memory) { delete surface; return DDERR_OUTOFMEMORY; }
        if (desc->dwFlags & DDSD_CKSRCBLT) { surface->hasKey = true; surface->key = (WORD)desc->ddckCKSrcBlt.dwColorSpaceLowValue; }
        *out = surface;
        return DD_OK;
    }
    STDMETHODIMP CreateClipper(DWORD, LPDIRECTDRAWCLIPPER* out, IUnknown*) override { *out = new Clipper; return DD_OK; }
    STDMETHODIMP GetCaps(LPDDCAPS driver, LPDDCAPS emulation) override
    {
        /* (what the game reads of it is whether blits stretch: they do) */
        for (LPDDCAPS caps : { driver, emulation }) {
            if (!caps) continue;
            DWORD size = caps->dwSize ? min(caps->dwSize, (DWORD)sizeof(DDCAPS)) : sizeof(DDCAPS_DX3);
            memset(caps, 0, size);
            caps->dwSize = size;
            caps->dwCaps = DDCAPS_BLT | DDCAPS_BLTSTRETCH | DDCAPS_BLTCOLORFILL | DDCAPS_COLORKEY;
            caps->dwCKeyCaps = DDCKEYCAPS_SRCBLT;
        }
        return DD_OK;
    }
    STDMETHODIMP GetDisplayMode(LPDDSURFACEDESC desc) override
    {
        Surface mode(1, 1, 0);
        mode.Describe(desc, 0);
        desc->dwWidth = GAME_WIDTH; desc->dwHeight = GAME_HEIGHT; desc->lPitch = GAME_WIDTH * 2;
        desc->dwFlags |= DDSD_REFRESHRATE;
        desc->dwRefreshRate = 60;
        return DD_OK;
    }
    STDMETHODIMP GetMonitorFrequency(LPDWORD hertz) override { *hertz = 60; return DD_OK; }
    STDMETHODIMP GetVerticalBlankStatus(LPBOOL in) override { *in = FALSE; return DD_OK; }
    STDMETHODIMP Initialize(GUID*) override { return DDERR_ALREADYINITIALIZED; }
    STDMETHODIMP Compact() override { return DD_OK; }

    STDMETHODIMP CreatePalette(DWORD, LPPALETTEENTRY, LPDIRECTDRAWPALETTE*, IUnknown*) override { return Unsupported("CreatePalette"); }
    STDMETHODIMP DuplicateSurface(LPDIRECTDRAWSURFACE, LPDIRECTDRAWSURFACE*) override { return Unsupported("DuplicateSurface"); }
    STDMETHODIMP EnumDisplayModes(DWORD, LPDDSURFACEDESC, LPVOID, LPDDENUMMODESCALLBACK) override { return Unsupported("EnumDisplayModes"); }
    STDMETHODIMP EnumSurfaces(DWORD, LPDDSURFACEDESC, LPVOID, LPDDENUMSURFACESCALLBACK) override { return Unsupported("EnumSurfaces"); }
    STDMETHODIMP GetFourCCCodes(LPDWORD, LPDWORD) override { return Unsupported("GetFourCCCodes"); }
    STDMETHODIMP GetGDISurface(LPDIRECTDRAWSURFACE*) override { return Unsupported("GetGDISurface"); }
    STDMETHODIMP GetScanLine(LPDWORD) override { return Unsupported("GetScanLine"); }
};

} // namespace

extern "C" HRESULT WINAPI DirectDrawCreate(GUID*, LPDIRECTDRAW* out, IUnknown*)
{
    *out = new Draw;
    return DD_OK;
}

HWND PortWindow() { return s_window; }

void PortSetFullscreen(bool on) { SetFullscreen(on); }

int PortMaxScale()
{
    if (!s_window) return 8;
    int most = 1;
    POINT none = { 0, 0 };
    ScaledWindow(0, WorkArea(s_window), none, &most);
    return most;
}

/* The window becomes `scale` game screens large (0: the largest that fits), about where it is. Full screen, it
   is the window to come back to that is changed. */
void PortSetScale(int scale)
{
    if (!s_window) return;
    WINDOWPLACEMENT placement = { sizeof(WINDOWPLACEMENT) };
    if (s_fullscreen) placement = s_placement;
    else GetWindowPlacement(s_window, &placement);
    RECT now = placement.rcNormalPosition, work = WorkArea(s_window);
    POINT centre = { (now.left + now.right) / 2, (now.top + now.bottom) / 2 };
    /* (rcNormalPosition leaves the task bar out; so does the work area made to start at 0, 0) */
    MONITORINFO monitor = { sizeof(monitor) };
    GetMonitorInfoW(MonitorFromWindow(s_window, MONITOR_DEFAULTTONEAREST), &monitor);
    OffsetRect(&work, monitor.rcMonitor.left - monitor.rcWork.left, monitor.rcMonitor.top - monitor.rcWork.top);
    placement.rcNormalPosition = ScaledWindow(scale, work, centre);
    placement.showCmd = g_port.background ? SW_SHOWNOACTIVATE : SW_SHOWNORMAL;
    if (s_fullscreen) s_placement = placement;
    else SetWindowPlacement(s_window, &placement);
    RECT client;
    GetClientRect(s_window, &client);
    PortLog("Window: scale %d, %ld x %ld\n", scale, client.right, client.bottom);
    RememberWindow();
}

void PortDisplayChanged()
{
    if (!s_window) return;
    InvalidateRect(s_window, 0, TRUE);   /* (the bars are painted black again, then the picture) */
    RECT r = ScreenRect();
    PortLog("Picture: %ld x %ld at %ld, %ld%s\n", r.right - r.left, r.bottom - r.top, r.left, r.top, g_port.smooth ? ", smooth" : "");
}

void PortScreenToGame(POINT* point)
{
    if (!s_window) return;
    ScreenToClient(s_window, point);
    RECT r = ScreenRect();
    int w = r.right - r.left, h = r.bottom - r.top;
    int x = (int)floor((double)(point->x - r.left) * GAME_WIDTH / w), y = (int)floor((double)(point->y - r.top) * GAME_HEIGHT / h);
    point->x = min(max(x, 0), GAME_WIDTH - 1);
    point->y = min(max(y, 0), GAME_HEIGHT - 1);
}

void PortGameToScreen(POINT* point)
{
    if (!s_window) return;
    RECT r = ScreenRect();
    int w = r.right - r.left, h = r.bottom - r.top;
    point->x = r.left + (point->x * w + w / 2) / GAME_WIDTH;   /* (the middle of the game's pixel) */
    point->y = r.top + (point->y * h + h / 2) / GAME_HEIGHT;
    ClientToScreen(s_window, point);
}

void PortSetCursorHidden(bool hidden)
{
    s_cursorHidden = hidden;
    POINT at;
    if (s_window && GetCursorPos(&at) && WindowFromPoint(at) == s_window)
        PostMessageW(s_window, WM_SETCURSOR, (WPARAM)s_window, MAKELPARAM(SendMessageW(s_window, WM_NCHITTEST, 0, MAKELPARAM(at.x, at.y)), WM_MOUSEMOVE));
}

void PortLog(const char* format, ...)
{
    static bool tried;
    if (!tried) {
        tried = true;
        if (wcsstr(GetCommandLineW(), L"-log")) s_log = fopen("port.log", "w");
    }
    if (!s_log) return;
    va_list args;
    va_start(args, format);
    vfprintf(s_log, format, args);
    va_end(args);
    fflush(s_log);
}
