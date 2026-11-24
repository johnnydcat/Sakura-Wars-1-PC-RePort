/* DirectSound: Windows' own, kept awake, and with -mute a silent one.

   Kept awake: Windows now starts the sound device when the first buffer plays and stops it when nothing has played
   for a while, and starting takes about half a second, during which Play doesn't return and the sound's beginning
   is lost. The game times its animations by the clock, so one that starts with a sound (the title's logo) had
   passed most of its frames by then. A second of silence, looping from the start, keeps the device running.

   The game's sound is still DirectSound. DirectSoundCreate here gets it from dsound.dll. With -mute every buffer
   the game makes is kept at no volume: the buffer the game gets is a stand-in that passes everything on but the
   volume, which it only remembers (so the game's own volume fades read back what they set). The game plays,
   streams and times its sounds as ever, and nothing is heard: for tests. */
#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>
#include "port.h"

namespace {

struct Buffer final : IDirectSoundBuffer {
    LONG refs = 1;
    IDirectSoundBuffer* real;
    LONG volume = 0;
    explicit Buffer(IDirectSoundBuffer* real_) : real(real_) { real->SetVolume(DSBVOLUME_MIN); }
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
    STDMETHODIMP SetVolume(LONG value) override { volume = value; return DS_OK; }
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
        if (!g_port.mute) return real->CreateSoundBuffer(desc, out, outer);
        DSBUFFERDESC silent = *desc;
        silent.dwFlags |= DSBCAPS_CTRLVOLUME;
        IDirectSoundBuffer* buffer = 0;
        HRESULT result = real->CreateSoundBuffer(&silent, &buffer, outer);
        if (result != DS_OK) { *out = 0; return result; }
        *out = new Buffer(buffer);
        return DS_OK;
    }
    STDMETHODIMP GetCaps(LPDSCAPS caps) override { return real->GetCaps(caps); }
    STDMETHODIMP DuplicateSoundBuffer(LPDIRECTSOUNDBUFFER original, LPDIRECTSOUNDBUFFER* out) override
    {
        if (!g_port.mute) return real->DuplicateSoundBuffer(original, out);
        IDirectSoundBuffer* buffer = 0;
        HRESULT result = real->DuplicateSoundBuffer(((Buffer*)original)->real, &buffer);
        if (result != DS_OK) { *out = 0; return result; }
        *out = new Buffer(buffer);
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
