/* DirectSound: Windows' own, kept awake, and with a volume over all of it (the `volume` setting; -mute: none).

   Kept awake: Windows now starts the sound device when the first buffer plays and stops it when nothing has played
   for a while, and starting takes about half a second, during which Play doesn't return and the sound's beginning
   is lost. The game times its animations by the clock, so one that starts with a sound (the title's logo) had
   passed most of its frames by then. A second of silence, looping from the start, keeps the device running.

   The game's sound is still DirectSound. DirectSoundCreate here gets it from dsound.dll. The buffer the game gets
   is a stand-in that passes everything on but the volume: the game's volume for it is remembered (so the game's
   own volume fades read back what they set), and what the real buffer is given is that with the port's volume
   taken off it. The stand-ins are in a list, so a change of the setting is heard at once. With -mute, or the
   setting at 0, every buffer is kept at no volume: the game plays, streams and times its sounds as ever, and
   nothing is heard (the tests run so).

   Another program in front: DirectSound silences a buffer while its window isn't the active one, unless the
   buffer was made with DSBCAPS_GLOBALFOCUS. The game's aren't, so with "in background: run" the game went on and
   its sound didn't. Every buffer is now made so, and the port silences them itself when the game is not the
   active program and is to stop then (the setting's "pause", as the original). */
#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>
#include <math.h>
#include "port.h"

int PortVolume() { return g_port.mute ? 0 : min(max(g_port.volume, 0), 100); }

namespace {

bool s_away;                  /* another program is the active one, and the game stops meanwhile: no sound */

struct Buffer;
Buffer* s_buffers;            /* every stand-in there is */
CRITICAL_SECTION s_lock;      /* (the game's sound runs on threads of its own too) */
bool s_lockMade;

void Enter() { if (!s_lockMade) { InitializeCriticalSection(&s_lock); s_lockMade = true; } EnterCriticalSection(&s_lock); }
void Leave() { LeaveCriticalSection(&s_lock); }

/* the game's volume for a buffer (hundredths of a decibel, 0 the loudest) -> what the buffer gets */
LONG Heard(LONG volume)
{
    int percent = PortVolume();
    if (percent <= 0 || s_away) return DSBVOLUME_MIN;
    if (percent < 100) volume += (LONG)(2000.0 * log10(percent / 100.0));
    return max(volume, (LONG)DSBVOLUME_MIN);
}

struct Buffer final : IDirectSoundBuffer {
    LONG refs = 1;
    IDirectSoundBuffer* real;
    LONG volume = 0;
    Buffer* next = 0;
    explicit Buffer(IDirectSoundBuffer* real_) : real(real_)
    {
        real->SetVolume(Heard(volume));
        Enter();
        next = s_buffers;
        s_buffers = this;
        Leave();
    }
    ~Buffer()
    {
        Enter();
        for (Buffer** at = &s_buffers; *at; at = &(*at)->next) if (*at == this) { *at = next; break; }
        Leave();
    }
    STDMETHODIMP QueryInterface(REFIID iid, void** out) override { return real->QueryInterface(iid, out); }
    STDMETHODIMP_(ULONG) AddRef() override { return ++refs; }
    STDMETHODIMP_(ULONG) Release() override { LONG n = --refs; if (!n) { real->Release(); delete this; } return n; }
    STDMETHODIMP GetCaps(LPDSBCAPS caps) override { return real->GetCaps(caps); }
    STDMETHODIMP GetCurrentPosition(LPDWORD play, LPDWORD write) override { return real->GetCurrentPosition(play, write); }
    STDMETHODIMP GetFormat(LPWAVEFORMATEX format, DWORD size, LPDWORD written) override { return real->GetFormat(format, size, written); }
    STDMETHODIMP GetVolume(LPLONG out) override { *out = volume; return DS_OK; }
    STDMETHODIMP GetPan(LPLONG out) override { return real->GetPan(out); }
    STDMETHODIMP GetFrequency(LPDWORD out) override { return real->GetFrequency(out); }
    STDMETHODIMP GetStatus(LPDWORD out) override { return real->GetStatus(out); }
    STDMETHODIMP Initialize(LPDIRECTSOUND sound, LPCDSBUFFERDESC desc) override { return real->Initialize(sound, desc); }
    STDMETHODIMP Lock(DWORD at, DWORD bytes, LPVOID* p1, LPDWORD n1, LPVOID* p2, LPDWORD n2, DWORD flags) override
    {
        return real->Lock(at, bytes, p1, n1, p2, n2, flags);
    }
    STDMETHODIMP Play(DWORD reserved, DWORD priority, DWORD flags) override { return real->Play(reserved, priority, flags); }
    STDMETHODIMP SetCurrentPosition(DWORD at) override { return real->SetCurrentPosition(at); }
    STDMETHODIMP SetFormat(LPCWAVEFORMATEX format) override { return real->SetFormat(format); }
    STDMETHODIMP SetVolume(LONG value) override { volume = value; real->SetVolume(Heard(value)); return DS_OK; }
    STDMETHODIMP SetPan(LONG value) override { return real->SetPan(value); }
    STDMETHODIMP SetFrequency(DWORD value) override { return real->SetFrequency(value); }
    STDMETHODIMP Stop() override { return real->Stop(); }
    STDMETHODIMP Unlock(LPVOID p1, DWORD n1, LPVOID p2, DWORD n2) override { return real->Unlock(p1, n1, p2, n2); }
    STDMETHODIMP Restore() override { return real->Restore(); }
};

struct Sound final : IDirectSound {
    LONG refs = 1;
    IDirectSound* real;
    IDirectSoundBuffer* awake = 0;
    explicit Sound(IDirectSound* real_) : real(real_) {}
    void KeepAwake()
    {
        if (awake) return;
        WAVEFORMATEX format = {};
        format.wFormatTag = WAVE_FORMAT_PCM;
        format.nChannels = 1;
        format.nSamplesPerSec = 22050;
        format.wBitsPerSample = 16;
        format.nBlockAlign = 2;
        format.nAvgBytesPerSec = 44100;
        DSBUFFERDESC desc = {};
        desc.dwSize = sizeof(desc);
        desc.dwFlags = DSBCAPS_GLOBALFOCUS;
        desc.dwBufferBytes = format.nAvgBytesPerSec;
        desc.lpwfxFormat = &format;
        if (real->CreateSoundBuffer(&desc, &awake, 0) != DS_OK) { awake = 0; return; }
        void *p1, *p2;
        DWORD n1, n2;
        if (awake->Lock(0, desc.dwBufferBytes, &p1, &n1, &p2, &n2, 0) == DS_OK) {
            memset(p1, 0, n1);
            if (p2) memset(p2, 0, n2);
            awake->Unlock(p1, n1, p2, n2);
        }
        awake->Play(0, 0, DSBPLAY_LOOPING);
    }
    STDMETHODIMP QueryInterface(REFIID iid, void** out) override { return real->QueryInterface(iid, out); }
    STDMETHODIMP_(ULONG) AddRef() override { return ++refs; }
    STDMETHODIMP_(ULONG) Release() override
    {
        LONG n = --refs;
        if (!n) { if (awake) awake->Release(); real->Release(); delete this; }
        return n;
    }
    STDMETHODIMP CreateSoundBuffer(LPCDSBUFFERDESC desc, LPDIRECTSOUNDBUFFER* out, LPUNKNOWN outer) override
    {
        DSBUFFERDESC with = *desc;
        with.dwFlags |= DSBCAPS_CTRLVOLUME | DSBCAPS_GLOBALFOCUS;   /* (heard in the background too: s_away) */
        IDirectSoundBuffer* buffer = 0;
        HRESULT result = real->CreateSoundBuffer(&with, &buffer, outer);
        if (result != DS_OK) { *out = 0; return result; }
        *out = new Buffer(buffer);
        return DS_OK;
    }
    STDMETHODIMP GetCaps(LPDSCAPS caps) override { return real->GetCaps(caps); }
    STDMETHODIMP DuplicateSoundBuffer(LPDIRECTSOUNDBUFFER original, LPDIRECTSOUNDBUFFER* out) override
    {
        IDirectSoundBuffer* buffer = 0;
        HRESULT result = real->DuplicateSoundBuffer(((Buffer*)original)->real, &buffer);
        if (result != DS_OK) { *out = 0; return result; }
        Buffer* copy = new Buffer(buffer);
        copy->SetVolume(((Buffer*)original)->volume);   /* (a copy starts with its original's volume) */
        *out = copy;
        return DS_OK;
    }
    STDMETHODIMP SetCooperativeLevel(HWND window, DWORD level) override
    {
        HRESULT result = real->SetCooperativeLevel(window, level);
        if (result == DS_OK) KeepAwake();
        return result;
    }
    STDMETHODIMP Compact() override { return real->Compact(); }
    STDMETHODIMP GetSpeakerConfig(LPDWORD out) override { return real->GetSpeakerConfig(out); }
    STDMETHODIMP SetSpeakerConfig(DWORD value) override { return real->SetSpeakerConfig(value); }
    STDMETHODIMP Initialize(LPCGUID device) override { return real->Initialize(device); }
};

} // namespace

extern "C" HRESULT WINAPI DirectSoundCreate(LPCGUID device, LPDIRECTSOUND* out, LPUNKNOWN outer)
{
    typedef HRESULT (WINAPI *Create)(LPCGUID, LPDIRECTSOUND*, LPUNKNOWN);
    static Create create;
    if (!create) {
        HMODULE dll = LoadLibraryA("dsound.dll");
        if (dll) create = (Create)GetProcAddress(dll, "DirectSoundCreate");
    }
    *out = 0;
    if (!create) return DSERR_NODRIVER;
    IDirectSound* real = 0;
    HRESULT result = create(device, &real, outer);
    if (result != DS_OK) return result;
    *out = new Sound(real);
    return DS_OK;
}

/* the volume setting has changed: every buffer gets its volume again */
/* The game's window has become the active one, or another program has: whether its sound is heard meanwhile. */
void PortSoundFocus(bool active)
{
    bool away = !active && !(g_port.keepRunning || g_port.background);
    if (away == s_away) return;
    s_away = away;
    PortVolumeChanged();
}

void PortVolumeChanged()
{
    int count = 0;
    Enter();
    for (Buffer* b = s_buffers; b; b = b->next, ++count) b->real->SetVolume(Heard(b->volume));
    LONG first = 0;
    if (s_buffers) s_buffers->real->GetVolume(&first);
    Leave();
    PortLog("Sound: volume %d%%: %ld hundredths of a decibel off each of %d buffers (the newest now at %ld)\n", PortVolume(), Heard(0), count, first);
}
