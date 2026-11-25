/* The movie player's object, in place of the game's text_00415AD0.cpp.

   The original played its movies (MPEG-1 video, MPEG layer II audio) with DirectShow: a filter graph, and a video
   renderer of the game's own, built on the DirectShow base classes (which no current SDK has), that copied each
   frame into a DirectDraw surface and stretched it onto the screen. This plays them with pl_mpeg (third_party/),
   a decoder in one file, on a thread of its own as DirectShow's was, and draws each frame as the original
   renderer did: the game's per-frame callback (text_00411450.cpp's MovieCheckEnd, which ends the movie), the
   frame notifications before and after the blit (MovieFrameNotify), the frame cropped and stretched onto the
   primary surface by the rectangles MovieSetRect and MovieSetCrop were given. The sound goes to the wave device.

   The object's layout and its methods' names are the game's: text_00411450.cpp (the player) calls them, and reads
   the position through the object's IMediaPosition. */
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dshow.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
extern "C" {
#include "../third_party/pl_mpeg/pl_mpeg.h"
}

/* the game's (text_00411450.cpp): what the movie's frames tell the player */
void MovieFrameNotify(int stage);

namespace {

int s_x = 32, s_y = 16, s_width = 576, s_height = 320;      /* where the movie goes on the screen */
int s_cropLeft, s_cropTop = 30, s_cropRight, s_cropBottom = 27;   /* how much of each frame's edges is left out */

/* the position, as the player reads it (IMediaPosition::get_CurrentPosition) */
struct Position final : IMediaPosition {
    volatile double seconds = 0, duration = 0;
    STDMETHODIMP QueryInterface(REFIID, void** out) override { *out = 0; return E_NOINTERFACE; }
    STDMETHODIMP_(ULONG) AddRef() override { return 1; }
    STDMETHODIMP_(ULONG) Release() override { return 1; }   /* (it lives and dies with its movie) */
    STDMETHODIMP GetTypeInfoCount(UINT*) override { return E_NOTIMPL; }
    STDMETHODIMP GetTypeInfo(UINT, LCID, ITypeInfo**) override { return E_NOTIMPL; }
    STDMETHODIMP GetIDsOfNames(REFIID, LPOLESTR*, UINT, LCID, DISPID*) override { return E_NOTIMPL; }
    STDMETHODIMP Invoke(DISPID, REFIID, LCID, WORD, DISPPARAMS*, VARIANT*, EXCEPINFO*, UINT*) override { return E_NOTIMPL; }
    STDMETHODIMP get_Duration(REFTIME* out) override { *out = duration; return S_OK; }
    STDMETHODIMP put_CurrentPosition(REFTIME) override { return E_NOTIMPL; }
    STDMETHODIMP get_CurrentPosition(REFTIME* out) override { *out = seconds; return S_OK; }
    STDMETHODIMP get_StopTime(REFTIME* out) override { *out = duration; return S_OK; }
    STDMETHODIMP put_StopTime(REFTIME) override { return E_NOTIMPL; }
    STDMETHODIMP get_PrerollTime(REFTIME* out) override { *out = 0; return S_OK; }
    STDMETHODIMP put_PrerollTime(REFTIME) override { return E_NOTIMPL; }
    STDMETHODIMP put_Rate(double) override { return E_NOTIMPL; }
    STDMETHODIMP get_Rate(double* out) override { *out = 1; return S_OK; }
    STDMETHODIMP CanSeekForward(LONG* out) override { *out = 0; return S_OK; }
    STDMETHODIMP CanSeekBackward(LONG* out) override { *out = 0; return S_OK; }
};

const int SOUND_BLOCKS = 24;

struct Player {
    plm_t* movie = 0;
    HANDLE thread = 0;
    volatile LONG stop = 0, paused = 1, ended = 0;
    int (*callback)() = 0;                 /* the game's, before each frame */
    IDirectDrawSurface* screen = 0;        /* the game's primary surface */
    IDirectDrawSurface* frame = 0;         /* the frame, in the screen's pixels */
    unsigned char* rgb = 0;
    int width = 0, height = 0;
    Position position;
    HWAVEOUT sound = 0;
    WAVEHDR blocks[SOUND_BLOCKS];
    short* samples = 0;
    PortSubtitles* subtitles = 0;          /* -english: the movie's, if it has any (port/english_assets.cpp) */
    IDirectDraw* ddraw = 0;
    IDirectDrawSurface* titled = 0;        /* the frame at its size on the screen, with the subtitle on it */
    int titledWidth = 0, titledHeight = 0;

    void Draw(plm_frame_t* picture)
    {
        if (callback) callback();
        if (stop || paused || !frame) return;
        plm_frame_to_bgra(picture, rgb, width * 4);
        DDSURFACEDESC desc;
        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(desc);
        if (frame->Lock(0, &desc, DDLOCK_WAIT, 0) != DD_OK) return;
        for (int y = 0; y < height; ++y) {
            const unsigned char* in = rgb + (size_t)y * width * 4;
            WORD* out = (WORD*)((BYTE*)desc.lpSurface + (size_t)y * desc.lPitch);
            for (int x = 0; x < width; ++x, in += 4) out[x] = (WORD)((in[2] >> 3) << 11 | (in[1] >> 2) << 5 | in[0] >> 3);
        }
        frame->Unlock(0);
        RECT from = { max(s_cropLeft, 0), max(s_cropTop, 0), s_cropRight > 0 ? width - s_cropRight : width,
                      s_cropBottom > 0 ? height - s_cropBottom : height };
        RECT to = { s_x, s_y, s_x + s_width, s_y + s_height };
        MovieFrameNotify(2);
        if (subtitles && Subtitled(&to, &from, picture->time)) screen->Blt(&to, titled, 0, DDBLT_WAIT, 0);
        else screen->Blt(&to, frame, &from, DDBLT_WAIT, 0);
        MovieFrameNotify(3);
    }
    /* The frame stretched to its size on the screen, on a surface of that size (`titled`), and the subtitle of
       the moment drawn on that: the text is in the screen's pixels, not the movie's, and the screen gets both at
       once. */
    bool Subtitled(const RECT* to, RECT* from, double seconds)
    {
        int w = to->right - to->left, h = to->bottom - to->top;
        if (w <= 0 || h <= 0) return false;
        DDSURFACEDESC desc;
        if (!titled || titledWidth != w || titledHeight != h) {
            if (titled) titled->Release();
            titled = 0;
            memset(&desc, 0, sizeof(desc));
            desc.dwSize = sizeof(desc);
            desc.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT;
            desc.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
            desc.dwWidth = titledWidth = w;
            desc.dwHeight = titledHeight = h;
            if (ddraw->CreateSurface(&desc, &titled, 0) != DD_OK) { titled = 0; return false; }
        }
        RECT all = { 0, 0, w, h };
        if (titled->Blt(&all, frame, from, DDBLT_WAIT, 0) != DD_OK) return false;
        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(desc);
        if (titled->Lock(0, &desc, DDLOCK_WAIT, 0) != DD_OK) return false;
        PortSubtitlesDraw(subtitles, seconds, desc.lpSurface, desc.lPitch, &all);
        titled->Unlock(0);
        return true;
    }
    void Play(plm_samples_t* heard)
    {
        if (!sound) return;
        for (int i = 0; i < SOUND_BLOCKS; ++i) {
            WAVEHDR& block = blocks[i];
            if (block.dwFlags & WHDR_INQUEUE) continue;
            short* out = (short*)block.lpData;
            int count = min((int)heard->count, PLM_AUDIO_SAMPLES_PER_FRAME) * 2;
            float loud = 327.67f * PortVolume();   /* (the volume setting) */
            for (int n = 0; n < count; ++n) {
                float v = heard->interleaved[n] * loud;
                out[n] = (short)(v > 32767.0f ? 32767 : v < -32768.0f ? -32768 : v);
            }
            block.dwBufferLength = count * sizeof(short);
            waveOutWrite(sound, &block, sizeof(block));
            return;
        }   /* (every block still waiting to be played: this one is dropped) */
    }
    static void OnVideo(plm_t*, plm_frame_t* picture, void* user) { ((Player*)user)->Draw(picture); }
    static void OnAudio(plm_t*, plm_samples_t* heard, void* user) { ((Player*)user)->Play(heard); }

    static DWORD WINAPI Run(void* user)
    {
        Player* self = (Player*)user;
        DWORD last = timeGetTime();
        while (!self->stop) {
            if (self->paused) { Sleep(5); last = timeGetTime(); continue; }
            DWORD now = timeGetTime();
            double passed = (now - last) / 1000.0;
            last = now;
            if (passed > 0.1) passed = 0.1;   /* (after a stall the movie goes on from where it was) */
            if (!self->ended) {
                plm_decode(self->movie, passed);
                self->position.seconds = plm_get_time(self->movie);
                if (plm_has_ended(self->movie)) { self->ended = 1; self->position.seconds = self->position.duration; }
                Sleep(2);
            } else {
                if (self->callback) self->callback();   /* the game ends the movie when its callback finds it at its end */
                Sleep(15);
            }
        }
        return 0;
    }

    bool Open(const char* path, IDirectDraw* draw, IDirectDrawSurface* surface, int (*each)())
    {
        ddraw = draw;
        char english[MAX_PATH];     /* -english: the ENGLISH folder's movie of that name, if there is one */
        if (PortEnglishPath(path, english, MAX_PATH)) {
            movie = plm_create_with_filename(english);
            if (movie && (!plm_probe(movie, 5000 * 1024) || !plm_get_width(movie))) {
                PortLog("movie: %s has no MPEG-1 video: the game's own is played\n", english);
                plm_destroy(movie);
                movie = 0;
            }
        }
        if (!movie) movie = plm_create_with_filename(path);
        if (!movie) { PortLog("movie: can't open %s\n", path); return false; }
        if (!plm_probe(movie, 5000 * 1024) || !plm_get_width(movie)) { PortLog("movie: %s has no MPEG-1 video\n", path); return false; }
        width = plm_get_width(movie);
        height = plm_get_height(movie);
        position.duration = plm_get_duration(movie);
        callback = each;
        screen = surface;
        rgb = (unsigned char*)malloc((size_t)width * height * 4);
        DDSURFACEDESC desc;
        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(desc);
        desc.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT;
        desc.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
        desc.dwWidth = width;
        desc.dwHeight = height;
        if (!rgb || ddraw->CreateSurface(&desc, &frame, 0) != DD_OK) return false;
        plm_set_video_decode_callback(movie, OnVideo, this);
        if (plm_get_num_audio_streams(movie) > 0 && PortVolume() > 0) {
            WAVEFORMATEX format = { WAVE_FORMAT_PCM, 2, (DWORD)plm_get_samplerate(movie), 0, 4, 16, 0 };
            format.nAvgBytesPerSec = format.nSamplesPerSec * format.nBlockAlign;
            if (waveOutOpen(&sound, WAVE_MAPPER, &format, 0, 0, CALLBACK_NULL) == MMSYSERR_NOERROR) {
                samples = (short*)calloc(SOUND_BLOCKS, PLM_AUDIO_SAMPLES_PER_FRAME * 2 * sizeof(short));
                memset(blocks, 0, sizeof(blocks));
                for (int i = 0; i < SOUND_BLOCKS; ++i) {
                    blocks[i].lpData = (LPSTR)(samples + (size_t)i * PLM_AUDIO_SAMPLES_PER_FRAME * 2);
                    blocks[i].dwBufferLength = PLM_AUDIO_SAMPLES_PER_FRAME * 2 * sizeof(short);
                    waveOutPrepareHeader(sound, &blocks[i], sizeof(WAVEHDR));
                }
                waveOutPause(sound);
                plm_set_audio_decode_callback(movie, OnAudio, this);
                plm_set_audio_lead_time(movie, 0.2);   /* the sound is decoded this far ahead of the picture */
            } else sound = 0;
        }
        if (!sound) plm_set_audio_enabled(movie, 0);
        PortLog("movie: %s, %dx%d, %.1f seconds\n", path, width, height, position.duration);
        subtitles = PortSubtitlesOpen(path);
        thread = CreateThread(0, 0, Run, this, 0, 0);
        return thread != 0;
    }
    void Pause(bool on)
    {
        paused = on;
        if (sound) { if (on) waveOutPause(sound); else waveOutRestart(sound); }
    }
    ~Player()
    {
        stop = 1;
        if (thread) {
            /* (the thread may be in the game's callback, which posts to this thread's window: it doesn't wait for it) */
            WaitForSingleObject(thread, 5000);
            CloseHandle(thread);
        }
        if (sound) {
            waveOutReset(sound);
            for (int i = 0; i < SOUND_BLOCKS; ++i) waveOutUnprepareHeader(sound, &blocks[i], sizeof(WAVEHDR));
            waveOutClose(sound);
        }
        if (frame) frame->Release();
        if (titled) titled->Release();
        if (movie) plm_destroy(movie);
        PortSubtitlesClose(subtitles);
        free(samples);
        free(rgb);
    }
};

} // namespace

struct MovieObject {
    int state;                  /* +0x00 0 closed, 1 open, 2 running, 3 stopped, 4 paused */
    int eventHandle;            /* +0x04 (DirectShow's event handle: not used) */
    double duration;            /* +0x08 seconds */
    void* graph;                /* +0x10 (DirectShow's filter graph: not used) */
    void* control;              /* +0x14 not 0 while a movie is open (the player tests it) */
    IMediaPosition* position;   /* +0x18 the player reads the position through it */
    Player* renderer;           /* +0x1C */
    MovieObject* func_00416510(int*, int, int);
    void MovieClose(); void MovieStop(); void MovieDestroy(); void MoviePlay();
    int MovieOpen(int, int, int, int, int); int MovieAtEnd();
};
struct C_00416990 { int f[8]; void MoviePause(); };   /* (the same object, as the player's file names it for Pause) */

MovieObject* MovieObject::func_00416510(int* result, int, int)
{
    graph = 0; control = 0; position = 0; eventHandle = 0; state = 0; renderer = 0; duration = 0;
    *result = 0;
    return this;
}

void MovieObject::MovieDestroy() { MovieClose(); }

void MovieObject::MovieClose()
{
    if (state != 3) MovieStop();
    Player* player = renderer;
    control = 0; position = 0; graph = 0; renderer = 0;
    delete player;
}

void MovieObject::MovieStop()
{
    if (renderer) renderer->Pause(true);
    state = 3;
}

/* opens the movie file; 0, or less when it can't be played (the game then goes on without it) */
int MovieObject::MovieOpen(int path, int ddraw, int surface, int, int callback)
{
    Player* player = new Player;
    if (!player->Open((const char*)path, (IDirectDraw*)ddraw, (IDirectDrawSurface*)surface, (int (*)())callback)) {
        delete player;
        return -2;
    }
    renderer = player;
    position = &player->position;
    control = player;
    duration = player->position.duration;
    state = 1;
    return 0;
}

void MovieObject::MoviePlay()
{
    if (!renderer) return;
    state = 2;
    renderer->Pause(false);
}

void C_00416990::MoviePause()
{
    MovieObject* self = (MovieObject*)this;
    if (self->renderer) { self->renderer->Pause(true); self->state = 4; }
}

/* whether the movie has played to its end (within a tenth of a second, as the original) */
int MovieObject::MovieAtEnd()
{
    if (!renderer || !control) return 1;
    return renderer->ended || duration - renderer->position.seconds < 0.1;
}

void __stdcall MovieSetRect(int x, int y, int right, int bottom) { s_x = x; s_y = y; s_width = right - x; s_height = bottom - y; }
void __stdcall MovieSetCrop(int left, int top, int right, int bottom) { s_cropLeft = left; s_cropTop = top; s_cropRight = right; s_cropBottom = bottom; }
