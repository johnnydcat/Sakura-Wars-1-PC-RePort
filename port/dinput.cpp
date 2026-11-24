/* The keyboard and the mouse: DirectInput as the game uses it.

   The game reads a DirectInput 7 keyboard (256 keys by scan code) and mouse (its buttons; whether it moved) once
   a frame. The original devices were "background" ones: they saw keys typed in any program. These get their
   state from the game window's own messages (port/ddraw.cpp's window procedure calls PortKey and
   PortMouseButton), so they follow the keyboard focus, need no dinput.dll, and can be driven by a test: the
   window takes the registered message "SW1PortInput" (PORT_INPUT_MESSAGE) as input of its own, apart from the
   user's.

   No game pad yet: the list of joysticks is empty, as on a computer without one. */
#define DIRECTINPUT_VERSION 0x0700
#include <windows.h>
#include <dinput.h>
#include <string.h>
#include "port.h"

/* The data formats the game names (SetDataFormat). The devices here have one format each, so these only need to
   exist; they say which is which. */
extern "C" {
const DIDATAFORMAT c_dfDIKeyboard = { sizeof(DIDATAFORMAT), sizeof(DIOBJECTDATAFORMAT), DIDF_RELAXIS, 256, 0, 0 };
const DIDATAFORMAT c_dfDIMouse = { sizeof(DIDATAFORMAT), sizeof(DIOBJECTDATAFORMAT), DIDF_RELAXIS, sizeof(DIMOUSESTATE), 0, 0 };
const DIDATAFORMAT c_dfDIJoystick = { sizeof(DIDATAFORMAT), sizeof(DIOBJECTDATAFORMAT), DIDF_ABSAXIS, sizeof(DIJOYSTATE), 0, 0 };
}

namespace {

unsigned char s_keys[256], s_testKeys[256];
unsigned char s_buttons[4], s_testButtons[4];
bool s_testCursor;
POINT s_testAt;

HRESULT No(const char* what)
{
    PortLog("DirectInput: %s is not implemented\n", what);
    return DIERR_UNSUPPORTED;
}

struct Device final : IDirectInputDeviceA {
    LONG refs = 1;
    bool keyboard;
    POINT last = { 0, 0 };
    bool moved = false;
    explicit Device(bool keyboard_) : keyboard(keyboard_) { GetCursorPos(&last); }

    STDMETHODIMP QueryInterface(REFIID iid, void** out) override
    {
        if (iid == IID_IUnknown || iid == IID_IDirectInputDeviceA) { *out = this; AddRef(); return S_OK; }
        *out = 0;
        return E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return ++refs; }
    STDMETHODIMP_(ULONG) Release() override { LONG n = --refs; if (!n) delete this; return n; }

    STDMETHODIMP GetDeviceState(DWORD size, LPVOID data) override
    {
        if (keyboard) {
            if (size != 256) return DIERR_INVALIDPARAM;
            unsigned char* keys = (unsigned char*)data;
            for (int i = 0; i < 256; ++i) keys[i] = (s_keys[i] | s_testKeys[i]) ? 0x80 : 0;
            return DI_OK;
        }
        if (size != sizeof(DIMOUSESTATE)) return DIERR_INVALIDPARAM;
        DIMOUSESTATE* state = (DIMOUSESTATE*)data;
        memset(state, 0, sizeof(*state));
        POINT at;
        if (s_testCursor) at = s_testAt; else GetCursorPos(&at);
        state->lX = at.x - last.x;
        state->lY = at.y - last.y;
        last = at;
        for (int i = 0; i < 4; ++i) state->rgbButtons[i] = (s_buttons[i] | s_testButtons[i]) ? 0x80 : 0;
        return DI_OK;
    }
    STDMETHODIMP SetDataFormat(LPCDIDATAFORMAT) override { return DI_OK; }
    STDMETHODIMP SetCooperativeLevel(HWND, DWORD) override { return DI_OK; }
    STDMETHODIMP Acquire() override { return DI_OK; }
    STDMETHODIMP Unacquire() override { return DI_OK; }
    STDMETHODIMP SetProperty(REFGUID, LPCDIPROPHEADER) override { return DI_OK; }
    STDMETHODIMP GetDeviceData(DWORD, LPDIDEVICEOBJECTDATA, LPDWORD count, DWORD) override
    {
        if (count) *count = 0;
        return DIERR_NOTBUFFERED;   /* (as the original's devices, which were given no buffer) */
    }
    STDMETHODIMP GetCapabilities(LPDIDEVCAPS) override { return No("GetCapabilities"); }
    STDMETHODIMP EnumObjects(LPDIENUMDEVICEOBJECTSCALLBACKA, LPVOID, DWORD) override { return No("EnumObjects"); }
    STDMETHODIMP GetProperty(REFGUID, LPDIPROPHEADER) override { return No("GetProperty"); }
    STDMETHODIMP SetEventNotification(HANDLE) override { return No("SetEventNotification"); }
    STDMETHODIMP GetObjectInfo(LPDIDEVICEOBJECTINSTANCEA, DWORD, DWORD) override { return No("GetObjectInfo"); }
    STDMETHODIMP GetDeviceInfo(LPDIDEVICEINSTANCEA) override { return No("GetDeviceInfo"); }
    STDMETHODIMP RunControlPanel(HWND, DWORD) override { return No("RunControlPanel"); }
    STDMETHODIMP Initialize(HINSTANCE, DWORD, REFGUID) override { return DI_OK; }
};

struct Input final : IDirectInputA {
    LONG refs = 1;
    STDMETHODIMP QueryInterface(REFIID iid, void** out) override
    {
        if (iid == IID_IUnknown || iid == IID_IDirectInputA) { *out = this; AddRef(); return S_OK; }
        *out = 0;
        return E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return ++refs; }
    STDMETHODIMP_(ULONG) Release() override { LONG n = --refs; if (!n) delete this; return n; }
    STDMETHODIMP CreateDevice(REFGUID which, LPDIRECTINPUTDEVICEA* out, LPUNKNOWN) override
    {
        if (which == GUID_SysKeyboard) { *out = new Device(true); return DI_OK; }
        if (which == GUID_SysMouse) { *out = new Device(false); return DI_OK; }
        *out = 0;
        return DIERR_DEVICENOTREG;
    }
    STDMETHODIMP EnumDevices(DWORD, LPDIENUMDEVICESCALLBACKA, LPVOID, DWORD) override { return DI_OK; }   /* (none) */
    STDMETHODIMP GetDeviceStatus(REFGUID) override { return DI_OK; }
    STDMETHODIMP RunControlPanel(HWND, DWORD) override { return No("RunControlPanel"); }
    STDMETHODIMP Initialize(HINSTANCE, DWORD) override { return DI_OK; }
};

} // namespace

extern "C" HRESULT WINAPI DirectInputCreateA(HINSTANCE, DWORD, LPDIRECTINPUTA* out, LPUNKNOWN)
{
    *out = new Input;
    return DI_OK;
}

void PortKey(int scan, bool down, bool test)
{
    if (scan > 0 && scan < 256) (test ? s_testKeys : s_keys)[scan] = down;
}

void PortMouseButton(int button, bool down, bool test)
{
    if (button >= 0 && button < 4) (test ? s_testButtons : s_buttons)[button] = down;
}

void PortInputFocusLost()
{
    memset(s_keys, 0, sizeof(s_keys));
    memset(s_buttons, 0, sizeof(s_buttons));
}

void PortSetTestCursor(int x, int y)
{
    s_testCursor = true;
    s_testAt.x = x;
    s_testAt.y = y;
}

bool PortTestCursor(POINT* at)
{
    if (s_testCursor) *at = s_testAt;
    return s_testCursor;
}
