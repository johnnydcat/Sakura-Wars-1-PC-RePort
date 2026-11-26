/* The keyboard and the mouse: DirectInput as the game uses it.

   The game reads a DirectInput 7 keyboard (256 keys by scan code) and mouse (its buttons; whether it moved) once
   a frame. The original devices were "background" ones: they saw keys typed in any program. These get their
   state from the game window's own messages (port/ddraw.cpp's window procedure calls PortKey and
   PortMouseButton), so they follow the keyboard focus, need no dinput.dll, and can be driven by a test: the
   window takes the registered message "SW1PortInput" (PORT_INPUT_MESSAGE) as input of its own, apart from the
   user's.

   The game pad is further down. */
#define DIRECTINPUT_VERSION 0x0700
#include <windows.h>
#include <dinput.h>
#include <mmsystem.h>
#include <string.h>
#include <initializer_list>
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

/* ---- the game pad

   The game takes the first joystick DirectInput lists, reads its X and Y axes (below a quarter or above three
   quarters of the range is a direction) and its first ten buttons, once a frame. This is that joystick: always
   listed, so a pad can be plugged in at any time, and at rest while there is none. It reads an XInput pad (Xbox
   and the like) if one is connected, else the first joystick Windows' multimedia interface knows (other pads),
   whose buttons are taken in their own order. An XInput pad's ten buttons, in the game's order:

       0 A   1 B   2 X   3 Y   4 LB   5 RB   6 LT   7 RT   8 Start   9 Back

   which with the game's own defaults makes A and X "OK", B "cancel", the triggers "skip" and Start the menu.
   The directional pad and the left stick are both the directions.

   While a multimedia joystick is read, the XInput pads are still looked for every 3 seconds (and when Windows
   says a device came or went), and one found is taken instead. Windows may list a joystick with nothing behind it
   ("Microsoft PC-joystick driver"): with only the first look, an Xbox pad unplugged and plugged in again was never
   taken back, for that joystick had been taken meanwhile. */

struct XState { DWORD packet; WORD buttons; BYTE leftTrigger, rightTrigger; SHORT lx, ly, rx, ry; };
typedef DWORD (WINAPI *XGetState)(DWORD, XState*);

XGetState s_xinput;
bool s_xinputTried;
int s_padKind;            /* 0: none found, 1: XInput, 2: multimedia joystick */
UINT s_padIndex;
JOYCAPSA s_padCaps;
DWORD s_padLooked;        /* when the pads were last looked for (GetTickCount) */
bool s_padLookNow = true;
unsigned char s_testPad[PORT_PAD_COUNT];

/* An XInput pad, if one is connected: it is taken (true). */
bool FindXInputPad()
{
    if (!s_xinputTried) {
        s_xinputTried = true;
        static const char* const names[] = { "xinput1_4.dll", "xinput1_3.dll", "xinput9_1_0.dll" };
        for (int i = 0; i < 3 && !s_xinput; ++i) {
            HMODULE dll = LoadLibraryA(names[i]);
            if (dll) s_xinput = (XGetState)GetProcAddress(dll, "XInputGetState");
        }
    }
    XState x;
    for (DWORD i = 0; s_xinput && i < 4; ++i)
        if (s_xinput(i, &x) == ERROR_SUCCESS) { s_padKind = 1; s_padIndex = i; PortLog("Game pad: XInput pad %u\n", i); return true; }
    return false;
}

void FindPad()
{
    s_padLooked = GetTickCount();
    s_padLookNow = false;
    if (FindXInputPad()) return;
    UINT count = joyGetNumDevs();
    for (UINT i = 0; i < count && i < 16; ++i) {
        JOYINFOEX info = { sizeof(info), JOY_RETURNX | JOY_RETURNY | JOY_RETURNBUTTONS };
        if (joyGetPosEx(i, &info) == JOYERR_NOERROR && joyGetDevCapsA(i, &s_padCaps, sizeof(s_padCaps)) == JOYERR_NOERROR) {
            s_padKind = 2; s_padIndex = i; PortLog("Game pad: joystick %u (%s)\n", i, s_padCaps.szPname); return;
        }
    }
}

LONG Axis(DWORD value, UINT low, UINT high)
{
    if (high <= low) return 0x7FFF;
    if (value < low) value = low;
    if (value > high) value = high;
    return (LONG)((unsigned long long)(value - low) * 0xFFFF / (high - low));
}

/* The pad's state as the game reads it. */
void ReadPad(DIJOYSTATE* state)
{
    memset(state, 0, sizeof(*state));
    state->lX = state->lY = 0x7FFF;
    state->rgdwPOV[0] = state->rgdwPOV[1] = state->rgdwPOV[2] = state->rgdwPOV[3] = 0xFFFFFFFF;
    bool up = false, down = false, left = false, right = false;
    bool mine = g_port.background || GetForegroundWindow() == PortWindow();   /* another program's pad use isn't the game's */
    if (g_port.nopad) s_padKind = 0;   /* (the setting can change while the game runs) */
    if (!g_port.nopad && s_padKind != 1 && (s_padLookNow || GetTickCount() - s_padLooked > 3000)) {
        if (!s_padKind) FindPad();
        else { s_padLooked = GetTickCount(); s_padLookNow = false; FindXInputPad(); }   /* (a joystick: an XInput pad goes first) */
    }
    if (s_padKind == 1) {
        XState x;
        if (s_xinput(s_padIndex, &x) != ERROR_SUCCESS) { s_padKind = 0; s_padLooked = GetTickCount(); PortLog("Game pad: gone\n"); }
        else if (mine) {
            static const WORD order[10] = { 0x1000, 0x2000, 0x4000, 0x8000, 0x0100, 0x0200, 0, 0, 0x0010, 0x0020 };
            for (int i = 0; i < 10; ++i) if (x.buttons & order[i]) state->rgbButtons[i] = 0x80;
            if (x.leftTrigger > 64) state->rgbButtons[6] = 0x80;
            if (x.rightTrigger > 64) state->rgbButtons[7] = 0x80;
            state->lX = x.lx + 0x8000;
            state->lY = 0x7FFF - x.ly;
            up = (x.buttons & 1) != 0; down = (x.buttons & 2) != 0; left = (x.buttons & 4) != 0; right = (x.buttons & 8) != 0;
        }
    } else if (s_padKind == 2) {
        JOYINFOEX info = { sizeof(info), JOY_RETURNX | JOY_RETURNY | JOY_RETURNBUTTONS | JOY_RETURNPOV };
        if (joyGetPosEx(s_padIndex, &info) != JOYERR_NOERROR) { s_padKind = 0; s_padLooked = GetTickCount(); PortLog("Game pad: gone\n"); }
        else if (mine) {
            for (int i = 0; i < 10; ++i) if (info.dwButtons & (1u << i)) state->rgbButtons[i] = 0x80;
            state->lX = Axis(info.dwXpos, s_padCaps.wXmin, s_padCaps.wXmax);
            state->lY = Axis(info.dwYpos, s_padCaps.wYmin, s_padCaps.wYmax);
            if ((s_padCaps.wCaps & JOYCAPS_HASPOV) && LOWORD(info.dwPOV) != 0xFFFF) {   /* the hat: hundredths of a degree, clockwise from up */
                DWORD a = info.dwPOV % 36000;
                up = a >= 29250 || a <= 6750; right = a >= 2250 && a <= 15750;
                down = a >= 11250 && a <= 24750; left = a >= 20250 && a <= 33750;
            }
        }
    }
    /* The stick's dead zone. The game takes an axis past a quarter or three quarters of its range for a
       direction, which is the stick pushed half-way: the setting's 50. For another setting the axis is given as
       at rest or pushed all the way. */
    if (g_port.deadZone != 50) {
        LONG reach = 0x8000 * min(max(g_port.deadZone, 1), 99) / 100;
        for (LONG* axis : { &state->lX, &state->lY })
            *axis = *axis - 0x7FFF <= -reach ? 0 : *axis - 0x7FFF >= reach ? 0xFFFF : 0x7FFF;
    }
    for (int i = 0; i < 10; ++i) if (s_testPad[i]) state->rgbButtons[i] = 0x80;
    if (up || s_testPad[PORT_PAD_UP]) state->lY = 0;
    if (down || s_testPad[PORT_PAD_UP + 1]) state->lY = 0xFFFF;
    if (left || s_testPad[PORT_PAD_UP + 2]) state->lX = 0;
    if (right || s_testPad[PORT_PAD_UP + 3]) state->lX = 0xFFFF;
}

/* {53573150-6164-4D50-8000-706F72747061}: the pad's "instance", for the game to hand back to CreateDevice */
const GUID s_padGuid = { 0x53573150, 0x6164, 0x4D50, { 0x80, 0x00, 0x70, 0x6F, 0x72, 0x74, 0x70, 0x61 } };

struct Pad final : IDirectInputDevice2A {
    LONG refs = 1;
    STDMETHODIMP QueryInterface(REFIID iid, void** out) override
    {
        if (iid == IID_IUnknown || iid == IID_IDirectInputDeviceA || iid == IID_IDirectInputDevice2A) { *out = this; AddRef(); return S_OK; }
        *out = 0;
        return E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return ++refs; }
    STDMETHODIMP_(ULONG) Release() override { LONG n = --refs; if (!n) delete this; return n; }
    STDMETHODIMP GetDeviceState(DWORD size, LPVOID data) override
    {
        if (size != sizeof(DIJOYSTATE)) return DIERR_INVALIDPARAM;
        ReadPad((DIJOYSTATE*)data);
        return DI_OK;
    }
    STDMETHODIMP Poll() override { return DI_OK; }
    STDMETHODIMP SetDataFormat(LPCDIDATAFORMAT) override { return DI_OK; }
    STDMETHODIMP SetCooperativeLevel(HWND, DWORD) override { return DI_OK; }
    STDMETHODIMP Acquire() override { return DI_OK; }
    STDMETHODIMP Unacquire() override { return DI_OK; }
    STDMETHODIMP SetProperty(REFGUID, LPCDIPROPHEADER) override { return DI_OK; }
    STDMETHODIMP GetDeviceData(DWORD, LPDIDEVICEOBJECTDATA, LPDWORD count, DWORD) override
    {
        if (count) *count = 0;
        return DIERR_NOTBUFFERED;
    }
    STDMETHODIMP GetCapabilities(LPDIDEVCAPS) override { return No("GetCapabilities"); }
    STDMETHODIMP EnumObjects(LPDIENUMDEVICEOBJECTSCALLBACKA, LPVOID, DWORD) override { return No("EnumObjects"); }
    STDMETHODIMP GetProperty(REFGUID, LPDIPROPHEADER) override { return No("GetProperty"); }
    STDMETHODIMP SetEventNotification(HANDLE) override { return No("SetEventNotification"); }
    STDMETHODIMP GetObjectInfo(LPDIDEVICEOBJECTINSTANCEA, DWORD, DWORD) override { return No("GetObjectInfo"); }
    STDMETHODIMP GetDeviceInfo(LPDIDEVICEINSTANCEA) override { return No("GetDeviceInfo"); }
    STDMETHODIMP RunControlPanel(HWND, DWORD) override { return No("RunControlPanel"); }
    STDMETHODIMP Initialize(HINSTANCE, DWORD, REFGUID) override { return DI_OK; }
    STDMETHODIMP CreateEffect(REFGUID, LPCDIEFFECT, LPDIRECTINPUTEFFECT*, LPUNKNOWN) override { return No("CreateEffect"); }
    STDMETHODIMP EnumEffects(LPDIENUMEFFECTSCALLBACKA, LPVOID, DWORD) override { return No("EnumEffects"); }
    STDMETHODIMP GetEffectInfo(LPDIEFFECTINFOA, REFGUID) override { return No("GetEffectInfo"); }
    STDMETHODIMP GetForceFeedbackState(LPDWORD) override { return No("GetForceFeedbackState"); }
    STDMETHODIMP SendForceFeedbackCommand(DWORD) override { return No("SendForceFeedbackCommand"); }
    STDMETHODIMP EnumCreatedEffectObjects(LPDIENUMCREATEDEFFECTOBJECTSCALLBACK, LPVOID, DWORD) override { return No("EnumCreatedEffectObjects"); }
    STDMETHODIMP Escape(LPDIEFFESCAPE) override { return No("Escape"); }
    STDMETHODIMP SendDeviceData(DWORD, LPCDIDEVICEOBJECTDATA, LPDWORD, DWORD) override { return No("SendDeviceData"); }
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
        if (which == s_padGuid) { *out = (IDirectInputDeviceA*)new Pad; return DI_OK; }
        *out = 0;
        return DIERR_DEVICENOTREG;
    }
    STDMETHODIMP EnumDevices(DWORD type, LPDIENUMDEVICESCALLBACKA callback, LPVOID ref, DWORD) override
    {
        if (type != DIDEVTYPE_JOYSTICK || !callback) return DI_OK;
        DIDEVICEINSTANCEA pad;
        memset(&pad, 0, sizeof(pad));
        pad.dwSize = sizeof(pad);
        pad.guidInstance = pad.guidProduct = s_padGuid;
        pad.dwDevType = DIDEVTYPE_JOYSTICK | DIDEVTYPEJOYSTICK_GAMEPAD << 8;
        lstrcpyA(pad.tszInstanceName, "Game pad");
        lstrcpyA(pad.tszProductName, "The port's game pad (XInput or joystick)");
        callback(&pad, ref);
        return DI_OK;
    }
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

void PortPadButton(int button, bool down)
{
    if (button >= 0 && button < PORT_PAD_COUNT) s_testPad[button] = down;
}

void PortPadChanged()
{
    s_padLookNow = true;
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
