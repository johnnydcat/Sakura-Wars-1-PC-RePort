/* 43 functions from 0x00415AD0 to 0x00416D60: one file in the original (see the movie renderer's comment). */
#include "common.h"
#include <streams.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* The movie renderer: a DirectShow video renderer that copies each frame into a DirectDraw surface and blits it to
   the screen. Its base classes are the DirectShow base classes' (STRMBASE.LIB), as the DirectX 8.1 SDK declares them.

   The compiler emits its vtables here, and with them the inline methods they point to: CBaseVideoRenderer's
   QueryInterface, AddRef and Release (DECLARE_IUNKNOWN; the game's are at 0x416D20, 0x416D40, 0x416D50) and their
   adjustor thunks for the interfaces after the first, IAMovieSetup (this - 4), IQualProp (this - 0xD4) and
   IQualityControl (this - 0xD8): ?QueryInterface@CBaseVideoRenderer@@W3AGJABU_GUID@@PAPAX@Z ... at 0x416C40 to
   0x416CC0, by those names in functions.json. The linker kept the game's copies of them, this file's (STRMBASE's
   own vtables point to them too). After them, at 0x416CD0 to 0x416D5F, come the file's other compiler-made
   functions, also by their own names in functions.json: CCritSec's and CAutoLock's destructors,
   CBaseFilter::GetSetupData, CBaseRenderer::OnReceiveFirstSample and PrepareRender, then QueryInterface, AddRef
   and Release. They all follow the file's last function, MovieSetCrop, as a file's COMDATs do. */
/* The file's data, in the order the game has it (.data from 0x52C6DC, .rdata from 0x51B468, .bss from 0x5C6D5C). */
int D_0052C6DC = 32;     /* where the movie goes on the screen: x, y, width, height (MovieSetRect) */
int D_0052C6E0 = 16;
int D_0052C6E4 = 576;
int D_0052C6E8 = 320;
int D_0052C6EC = 30;     /* how much of the frame's top and bottom is left out (MovieSetCrop) */
int D_0052C6F0 = 27;
int D_0052C6F4 = 1;      /* stretch the frame onto the screen (Blt) rather than copy it (BltFast) */
int D_0052C6F8 = 1;
extern const CLSID D_0051B468 = {0x7af77a70, 0xa8f8, 0x11d0, {0x89, 0xb7, 0x00, 0x20, 0xaf, 0xef, 0x46, 0x1e}};
IDirectDrawSurface *D_005C6D5C = 0;   /* the surface each frame is copied into */
int D_005C6D60[2] = {0};              /* (nothing refers to it by its address) */
IDirectDraw *D_005C6D68 = 0;
IDirectDrawSurface *D_005C6D6C = 0, *D_005C6D70 = 0;
int D_005C6D74 = 0, D_005C6D78 = 0;   /* how much of the frame's left and right is left out */
int D_005C6D7C = 0;

class CMovieRenderer : public CBaseVideoRenderer {
public:
    void (*m_callback)();          // called before each frame is drawn
    CMediaType m_mt;               // the connection's media type
    CCritSec m_lock;
    char m_shift;                  // red mask's shift minus green's: 6 for 5-6-5, 5 for 5-5-5
    DDCAPS m_caps;
    DDSURFACEDESC m_desc;          // the screen surface's

    CMovieRenderer(LPUNKNOWN pUnk, HRESULT *phr, IDirectDraw *dd, IDirectDrawSurface *surface, BOOL backbuffer);
    ~CMovieRenderer();
    HRESULT BreakConnect();
    HRESULT CheckMediaType(const CMediaType *pmt);
    HRESULT SetMediaType(const CMediaType *pmt);
    HRESULT DoRenderSample(IMediaSample *pSample);
    int CreateFrameSurface();
    void ReadScreenFormat();
    int DrawFrame(int w, int h);
};

CMovieRenderer::CMovieRenderer(LPUNKNOWN pUnk, HRESULT *phr, IDirectDraw *dd, IDirectDrawSurface *surface, BOOL backbuffer)
    : CBaseVideoRenderer(D_0051B468, NAME("Movie renderer"), pUnk, phr)
{
    m_callback = 0;
    if (dd && surface) {
        D_005C6D68 = dd; D_005C6D6C = surface; D_005C6D5C = 0;
        HRESULT hr = 0;
        if (backbuffer) {
            DDSCAPS caps;
            caps.dwCaps = DDSCAPS_BACKBUFFER;
            hr = D_005C6D6C->GetAttachedSurface(&caps, &D_005C6D70);
        }
        if (hr >= 0) {
            m_desc.dwFlags = 0xfff9ee;
            m_desc.dwSize = sizeof(DDSURFACEDESC);
            hr = D_005C6D6C->GetSurfaceDesc(&m_desc);
            if (hr >= 0) { ReadScreenFormat(); *phr = 0; return; }
        }
    }
    *phr = E_FAIL;
}

void CMovieRenderer::ReadScreenFormat()
{
    DDCAPS hel;
    if (D_005C6D68) D_005C6D68->GetCaps(&m_caps, &hel);
    DWORD a = m_desc.ddpfPixelFormat.dwRBitMask, b = m_desc.ddpfPixelFormat.dwGBitMask;
    char x = 0, y = 0;
    for (; !(a & 1); a >>= 1) ++x;
    for (; !(b & 1); b >>= 1) ++y;
    m_shift = x - y;
}

int CMovieRenderer::DrawFrame(int w, int h)
{
int MovieFrameNotify(...),FlipToGdi(...),DebugTrace0(...);int RestoreSurfaces();
void BltSurface(int,RECT,int,RECT,int);
RECT r,src,dst;
src.left=D_005C6D74>0?D_005C6D74:0;
src.top=D_0052C6EC>0?D_0052C6EC:0;
src.right=D_005C6D78>0?w-D_005C6D78:w;
src.bottom=D_0052C6F0>0?h-D_0052C6F0:h;
dst.left=D_0052C6DC;dst.top=D_0052C6E0;dst.right=D_0052C6DC+D_0052C6E4;dst.bottom=D_0052C6E0+D_0052C6E8;
if(D_0052C6F8)MovieFrameNotify(2);
int result;
int x=D_0052C6DC,y=D_0052C6E0;
if(D_0052C6F4){
result=D_005C6D6C->Blt((LPRECT)&dst,D_005C6D5C,(LPRECT)&src,DDBLT_WAIT,0);
if(result==DDERR_SURFACELOST){
if(!RestoreSurfaces())return 0;
((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&r,0,0,640,480);
BltSurface(0xd,r,1,r,0);
DebugTrace0("surface lost1\n");return 0;}
if(result)return 0;
x=D_0052C6DC;y=D_0052C6E0;
}else result=*(volatile int*)&w;
if(D_005C6D7C){
if(!D_0052C6F4){
r.left=0;r.top=0;r.right=w;r.bottom=h;
result=D_005C6D70->BltFast(x,y,D_005C6D5C,(LPRECT)&r,DDBLTFAST_WAIT|DDBLTFAST_SRCCOLORKEY);
if(result==DDERR_SURFACELOST){
if(!RestoreSurfaces())return 0;
FlipToGdi(1);DebugTrace0("surface lost2\n");return 0;}
if(result)return 0;
}else{
r.left=x;r.top=y;r.right=x+D_0052C6E4;r.bottom=y+D_0052C6E8;
if(result==DDERR_SURFACELOST){
if(!RestoreSurfaces())return 0;
FlipToGdi(1);DebugTrace0("surface lost3\n");return 0;}
if(result)return 0;}}
if(!D_0052C6F4&&!D_005C6D7C){
r.left=0;r.top=0;r.right=w;r.bottom=h;
result=D_005C6D70->Blt((LPRECT)&r,D_005C6D5C,(LPRECT)&r,DDBLT_WAIT,0);
if(result==DDERR_SURFACELOST){
if(!RestoreSurfaces())return 0;
FlipToGdi(1);DebugTrace0("surface lost4\n");return 0;}
if(result)return 0;}
if(D_0052C6F8)MovieFrameNotify(3);
return result;}

CMovieRenderer::~CMovieRenderer()
{
    if (D_005C6D5C) { D_005C6D5C->Release(); D_005C6D5C = 0; }
}

HRESULT CMovieRenderer::BreakConnect()
{
    m_pQSink = NULL;
    return CBaseVideoRenderer::BreakConnect();
}

HRESULT CMovieRenderer::CheckMediaType(const CMediaType *pmt)
{
    if (!IsEqualGUID(pmt->formattype, FORMAT_VideoInfo)) return E_INVALIDARG;
    int bpp = m_desc.ddpfPixelFormat.dwRGBBitCount;
    VIDEOINFOHEADER *v = (VIDEOINFOHEADER *)pmt->pbFormat;
    HRESULT hr = E_FAIL;
    switch (bpp) {
    case 16:
        if ((short)v->bmiHeader.biBitCount == 16) {
            if (m_shift == 6 && IsEqualGUID(pmt->majortype, MEDIATYPE_Video) && IsEqualGUID(pmt->subtype, MEDIASUBTYPE_RGB565)) hr = 0;
            else if (m_shift == 5 && IsEqualGUID(pmt->majortype, MEDIATYPE_Video) && IsEqualGUID(pmt->subtype, MEDIASUBTYPE_RGB555)) hr = 0;
        }
        break;
    case 24:
        if ((short)v->bmiHeader.biBitCount == 24 && IsEqualGUID(pmt->majortype, MEDIATYPE_Video) && IsEqualGUID(pmt->subtype, MEDIASUBTYPE_RGB24)) hr = 0;
        break;
    case 32:
        if ((short)v->bmiHeader.biBitCount == bpp && IsEqualGUID(pmt->majortype, MEDIATYPE_Video) && IsEqualGUID(pmt->subtype, MEDIASUBTYPE_RGB32)) hr = 0;
        break;
    }
    return hr;
}

HRESULT CMovieRenderer::SetMediaType(const CMediaType *pmt)
{
    m_mt = *pmt;
    return CreateFrameSurface();
}

HRESULT CMovieRenderer::DoRenderSample(IMediaSample *pSample)
{
    CAutoLock lock(&m_lock);
    m_callback();
    if (!D_005C6D5C) return S_FALSE;
    DDSURFACEDESC desc; memset(&desc, 0, sizeof(desc)); desc.dwSize = sizeof(desc);
    HRESULT result = D_005C6D5C->GetSurfaceDesc(&desc);
    if (result < 0) return result;
    BYTE *src; pSample->GetPointer(&src);
    VIDEOINFOHEADER *info = (VIDEOINFOHEADER *)m_mt.pbFormat;
    int width = info->bmiHeader.biWidth; int height = abs(info->bmiHeader.biHeight);
    unsigned int bytes = desc.ddpfPixelFormat.dwRGBBitCount >> 3;
    int stride = (bytes * width + 3) & ~3; int pitch = desc.lPitch;
    result = D_005C6D5C->Lock(0, &desc, 0, 0);
    if (result < 0) return result;
    char *dst = (char *)desc.lpSurface;
    if (dst) {
        int outHeight = desc.dwHeight, outWidth = desc.dwWidth;
        int copyWidth;
        if (width <= outWidth) { copyWidth = width; dst += (outWidth - width) / 2 * bytes; }
        else { copyWidth = outWidth; src += (width - outWidth) / 2; }
        int rows;
        if (height <= (int)desc.dwHeight) { rows = height; dst += ((int)desc.dwHeight - height) / 2 * pitch; }
        else { rows = desc.dwHeight; src += (height - (int)desc.dwHeight) / 2 * stride; }
        dst += (rows - 1) * pitch;
        int size = copyWidth * bytes;
        for (; rows > 0; --rows) { memcpy(dst, src, size); src += stride; dst -= pitch; }
        D_005C6D5C->Unlock(0);
        DrawFrame(outWidth, outHeight);
    } else D_005C6D5C->Unlock(0);
    return 0;
}

/* the surface each frame is copied into, the size of the video and in the screen's pixel format */
int CMovieRenderer::CreateFrameSurface()
{
    CAutoLock lock(&m_lock);
    VIDEOINFOHEADER *p = (VIDEOINFOHEADER *)m_mt.pbFormat;
    DDSURFACEDESC desc; memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc); desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT | DDSD_CKSRCBLT;
    desc.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY | DDSCAPS_MODEX;
    desc.dwWidth = p->bmiHeader.biWidth; desc.dwHeight = p->bmiHeader.biHeight;
    desc.ddpfPixelFormat.dwRGBBitCount = m_desc.ddpfPixelFormat.dwRGBBitCount;
    desc.ddpfPixelFormat.dwFlags = m_desc.ddpfPixelFormat.dwFlags;
    desc.ddpfPixelFormat.dwSize = sizeof(DDPIXELFORMAT);
    desc.ddpfPixelFormat.dwRBitMask = m_desc.ddpfPixelFormat.dwRBitMask;
    desc.ddpfPixelFormat.dwGBitMask = m_desc.ddpfPixelFormat.dwGBitMask;
    desc.ddpfPixelFormat.dwBBitMask = m_desc.ddpfPixelFormat.dwBBitMask;
    desc.ddckCKSrcBlt.dwColorSpaceLowValue = 0; desc.ddckCKSrcBlt.dwColorSpaceHighValue = 0;
    return D_005C6D68->CreateSurface(&desc, &D_005C6D5C, 0);
}

/* A movie ("MovieObject::End"): its DirectShow filter graph, run by its IMediaControl, positioned by its
   IMediaPosition, drawn by its renderer (CMovieRenderer). */
struct MovieObject {
    int state;                  /* +0x00 0 closed, 1 open, 2 running, 3 stopped, 4 paused */
    int eventHandle;            /* +0x04 the graph's event handle (GetEventHandle) */
    double duration;            /* +0x08 seconds */
    IGraphBuilder* graph;       /* +0x10 */
    IMediaControl* control;     /* +0x14 */
    IMediaPosition* position;   /* +0x18 */
    CMovieRenderer* renderer;   /* +0x1C */
    MovieObject* func_00416510(int*,int,int); void MovieClose(); void MovieStop(); void MovieDestroy(); void MoviePlay(); int MovieOpen(int,int,int,int,int); int MovieOpenFile(int,int,int,int); int MovieCreateRenderer(int,int,int,IGraphBuilder*,char*); void MovieForward(int); int MovieCheckEvent(); void MovieRewind(int); void MovieRestart(); int MovieAtEnd(); };
struct C_00416990 { int f[6]; void MoviePause(); };   /* (the same object: its Pause, called through another type; f[5] is its control) */

MovieObject* MovieObject::func_00416510(int* p,int a,int b) {graph=0;control=0;position=0;eventHandle=0;state=0;renderer=0;*p=0;return this;}

void MovieObject::MovieDestroy() { MovieClose(); }

/* whether the movie is over (its graph's event: complete, aborted or the user's), and then closes it */
int MovieObject::MovieCheckEvent() {
 IMediaEvent* events;
 long code, param1, param2;
 int result = 1;
 if (eventHandle == 0) return result;
 if (graph->QueryInterface(IID_IMediaEvent,(LPVOID*)&events) >= 0) {
  if (events->GetEvent(&code,&param1,&param2,0) >= 0) {
   if (code == EC_COMPLETE || code == EC_USERABORT || code == EC_ERRORABORT) { MovieClose(); result = 1; }
   else result = 0;
  }
  events->Release();
 }
 return result;
}
/* the renderer for the surface, added to the graph, and the file rendered through it */
int MovieObject::MovieCreateRenderer(int a,int b,int c,IGraphBuilder* graph,char* name) {
 HRESULT status; IBaseFilter* iface;
 CMovieRenderer* p=new CMovieRenderer(0,&status,(IDirectDraw*)a,(IDirectDrawSurface*)b,c);
 if(status>=0) {
 p->NonDelegatingQueryInterface(IID_IBaseFilter,(void**)&iface);
 status=graph->AddFilter(iface,0);
 iface->Release();
 if(status>=0 && graph->RenderFile((LPCWSTR)name,0)>=0) return (int)p;
 }
 return 0;
}


int MovieObject::MovieOpen(int a,int b,int c,int d,int e) {
 int DebugTrace0(...);
 if(MovieOpenFile(a,b,c,d)) {
 if(renderer) {renderer->m_callback=(void (*)())e; return 0; }
 DebugTrace0("render object not found.\n"); return -1;
 }
 DebugTrace0("open failed.\n"); return -2;
}

/* opens the movie file a: its graph, its renderer (b, c, d: the DirectDraw, the surface, unclear) */
int MovieObject::MovieOpenFile(int a,int b,int c,int d) {
int DebugTrace0(...);

int child;char buf[520];IGraphBuilder* obj;IMediaPosition* timing;IMediaControl* ctl;IMediaEvent* temp;int value;int result;
swprintf((wchar_t*)buf,L"%hs",a);CoInitialize(0);obj=0;ctl=0;timing=0;
while(1){
if(CoCreateInstance(CLSID_FilterGraph,0,CLSCTX_INPROC_SERVER,IID_IGraphBuilder,(void**)&obj)<0){DebugTrace0("1\n");break;}
child=MovieCreateRenderer(b,c,d,obj,buf);
if(!child){DebugTrace0("2\n");break;}
if(obj->QueryInterface(IID_IMediaEvent,(LPVOID*)&temp)<0){DebugTrace0("3\n");break;}
result=temp->GetEventHandle((OAEVENT*)&value);
temp->Release();
if(result<0){DebugTrace0("4\n");break;}
if(obj->QueryInterface(IID_IMediaControl,(LPVOID*)&ctl)<0){DebugTrace0("5\n");break;}
if(obj->QueryInterface(IID_IMediaPosition,(LPVOID*)&timing)<0){DebugTrace0("6\n");break;}
if(timing->get_Duration(&duration)<0){DebugTrace0("7\n");break;}
graph=obj;control=ctl;position=timing;eventHandle=value;state=1;renderer=(CMovieRenderer*)child;return 1;
}
if(timing){timing->Release();timing=0;}
if(ctl){ctl->Release();ctl=0;}
if(obj)obj->Release();
return 0;
}
void MovieObject::MovieClose() { if(state!=3) MovieStop(); IUnknown *p=control; if(p) { p->Release(); control=0; } p=position; if(p) { p->Release(); position=0; } p=graph; if(p) { p->Release(); graph=0; } renderer=0; }

void MovieObject::MoviePlay() { int ErrorLogWrite(...); int ErrorLogFlush(...); char buf[100]; if(control) {sprintf(buf,"MC = %X ",control); ErrorLogWrite(buf); ErrorLogWrite("MC Play\n"); ErrorLogFlush(); state=2; IMediaControl *p=control; p->Run(); } }

void C_00416990::MoviePause() { int *p=(int *)f[5]; if(p) { ((IMediaControl*)p)->Pause(); f[0]=4; } }

void MovieObject::MovieStop() { int ErrorLogWrite(...); int ErrorLogFlush(...); char buf[100]; int value; if(control) { int result; do { IMediaControl *p=control; result=p->GetState(10,(OAFilterState*)&value); sprintf(buf,"result = %X,State = %d ",result,value); ErrorLogWrite(buf); ErrorLogFlush(); } while(result==2); IMediaControl *p=control; p->Stop(); ErrorLogWrite("MC stop after\n"); ErrorLogFlush(); state=3; } }

/* forward by a n-th of the movie */
void MovieObject::MovieForward(int n) { double pos; if(control) { IMediaPosition *p=position; p->get_CurrentPosition(&pos); pos=duration/n+pos; if(pos>duration) pos=duration; p=position; p->put_CurrentPosition(pos); } }


void MovieObject::MovieRewind(int n) { double pos; if(control) { IMediaPosition *p=position; p->get_CurrentPosition(&pos); pos-=duration/n; if(pos<0.0) pos=0; p=position; p->put_CurrentPosition(pos); } }

void MovieObject::MovieRestart() { if(control) position->put_CurrentPosition((REFTIME)0.0); }

/* whether the movie has played to its end (within a tenth of a second) */
int MovieObject::MovieAtEnd() {
 int ErrorLogWrite(...); int ErrorLogFlush(...);
 double pos;
 if(!control) return 1;
 if(!position) return 1;
 position->get_CurrentPosition(&pos);
 if(duration-pos<0.1) return 1;
 char *buf=(char *)::operator new(256);
 wsprintfA(buf,"MovieObject::End = MovieTime=%d NowPos=%d\n",(int)(duration*10000.0),(int)(pos*10000.0));
 ErrorLogWrite(buf); ErrorLogFlush(); ::operator delete((void*)buf); return 0;
}

/* where the movie goes on the screen, and how much of each frame's edges is left out */
void __stdcall MovieSetRect(int x, int y, int right, int bottom) {

 D_0052C6DC = x; D_0052C6E0 = y; D_0052C6E4 = right - x; D_0052C6E8 = bottom - y;
}

void __stdcall MovieSetCrop(int left, int top, int right, int bottom) {

 D_005C6D74 = left; D_0052C6EC = top; D_005C6D78 = right; D_0052C6F0 = bottom;
}
