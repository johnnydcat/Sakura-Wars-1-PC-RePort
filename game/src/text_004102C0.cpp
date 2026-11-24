/* 32 functions from 0x004102C0 to 0x00411450: the input (DirectInput's keyboard, mouse and joystick; its global
   object's initialiser at 0x4102C0 first). */
#include "common.h"
#include <windows.h>
#define DIRECTINPUT_VERSION 0x700
#include <dinput.h>
#include <stdlib.h>
#include <string.h>
#include "trace.h"
#include "input.h"

BOOL CALLBACK EnumJoystick(LPCDIDEVICEINSTANCEA,LPVOID);

/* The input's data, in the order the game has it (.data from 0x52BD68, .bss from 0x5C5C00). */
DIPROPDWORD D_0052BD68 = {{sizeof(DIPROPDWORD), sizeof(DIPROPHEADER), 0, DIPH_DEVICE}, 16};   /* (nothing refers */
DIPROPDWORD D_0052BD80 = {{sizeof(DIPROPDWORD), sizeof(DIPROPHEADER), 0, DIPH_DEVICE}, 16};   /*  to these three */
DIPROPDWORD D_0052BD98 = {{sizeof(DIPROPDWORD), sizeof(DIPROPHEADER), 0, DIPH_DEVICE}, 16};   /*  by their address) */
int D_005C5C00[2] = {0};    /* (nothing refers to it by its address) */
IDirectInputA* g_directInput = 0;
IDirectInputDeviceA* g_keyboard = 0;
IDirectInputDeviceA* g_mouse = 0;
IDirectInputDeviceA* g_joystickDevice = 0;   /* the joystick, while its IDirectInputDevice2 is asked for */
IDirectInputDevice2A* g_joystick = 0;
int g_inputHeld = 0;          /* the INPUT_ bits held, newly pressed, held the frame before */
int g_inputPressed = 0;
int g_inputLastHeld = 0;
int g_cursorX = 0;            /* the cursor (the window's), and the frame before */
int g_cursorY = 0;
int g_lastCursorX = 0;
int g_lastCursorY = 0;
int g_mouseMoved = 0;
int g_hasJoystick = 0;
unsigned char g_keys[256] = {0};        /* each key (DIK_): 0x80 held, 1 newly pressed */
unsigned char g_joyButtons[32] = {0};   /* each joystick button, the same: 1..4 its directions, 5.. its buttons */
unsigned char g_keyConfig[16] = {0};    /* the key of each of the 16 commands (DefaultKeyConfig) */
unsigned char g_joyConfig[16] = {0};    /* the joystick button of each */
int g_keyMouseSpeed = 0;      /* the "key mouse": the cursor keys move the cursor by this (0: off) */
int D_005C5D84[3] = {0};    /* (nothing refers to it by its address) */

/* The runtime calls func_004102C0 at startup: the initialiser of the input's global object (func_004102D0 builds
   it, func_00410310 registers func_00410320 with atexit). As for the debug menu's (text_0040D410), the compiler's
   four functions are written out as functions and their entry in the initialisers' list too. */
void func_004102C0();
#pragma data_seg(".CRT$XCU")
void (*D_00529018)() = func_004102C0;
#pragma data_seg()

void func_004102D0();
void func_00410310();
void func_004102C0() { func_004102D0(); func_00410310(); }

void func_004102D0(void) {
    g_directInput = 0;
    g_keyboard = 0;
    g_mouse = 0;
    g_joystickDevice = 0;
    g_joystick = 0;
    g_lastCursorX = 0;
    g_cursorX = 0;
    g_lastCursorY = 0;
    g_cursorY = 0;
    g_mouseMoved = 0;
    g_keyMouseSpeed = 0;
}

void func_00410310(void) {
    int func_00410320(...);
    atexit((void (__cdecl*)(void))(int)func_00410320);
}

void func_00410320(void) {
}

int CreateDirectInput(int instance) {return DirectInputCreateA((HINSTANCE)instance,0x700,&g_directInput,0)==0;}

/* The keyboard, the mouse and the first joystick there is; the key configuration's defaults. */
int InitInput(){
int GetMainWindow();GUID guid;
if(g_directInput->CreateDevice(GUID_SysKeyboard,&g_keyboard,0)){DebugTrace0("DirectInputDevice Keyboard Create Fail\n");return 0;}
if(g_directInput->CreateDevice(GUID_SysMouse,&g_mouse,0)){DebugTrace0("DirectInputDevice Mouse Create Fail\n");return 0;}
g_hasJoystick=1;g_directInput->EnumDevices(DIDEVTYPE_JOYSTICK,EnumJoystick,&guid,DIEDFL_ATTACHEDONLY);
if(g_directInput->CreateDevice(guid,&g_joystickDevice,0))g_hasJoystick=0;
else if(g_joystickDevice->QueryInterface(IID_IDirectInputDevice2A,(LPVOID*)&g_joystick)){DebugTrace0("DirectInputDevice Joystick Create Fail\n");g_hasJoystick=0;}else g_hasJoystick=1;
if(g_joystickDevice){g_joystickDevice->Release();g_joystickDevice=0;}
if(g_keyboard->SetDataFormat(&c_dfDIKeyboard)){DebugTrace0("DirectInputDevice Keyboard SetFormat Fail\n");return 0;}
if(g_mouse->SetDataFormat(&c_dfDIMouse)){DebugTrace0("DirectInputDevice Mouse SetFormat Fail\n");return 0;}
if(g_hasJoystick){if(g_joystick->SetDataFormat(&c_dfDIJoystick)){DebugTrace0("DirectInputDevice Joystick SetFormat Fail\n");g_hasJoystick=0;}else g_joystick->SetCooperativeLevel((HWND)GetMainWindow(),DISCL_EXCLUSIVE|DISCL_FOREGROUND);}
g_keyboard->Acquire();g_mouse->Acquire();if(g_hasJoystick)g_joystick->Acquire();
ResetKeyConfig();ResetJoyConfig();return 1;
}

/* EnumDevices' callback: the first joystick's GUID. ("ゲームパッドの検索": looking for a game pad) */
BOOL CALLBACK EnumJoystick(LPCDIDEVICEINSTANCEA device,LPVOID ref) {GUID *guid=(GUID*)ref;DebugTrace0("\203Q\201[\203\200\203p\203b\203h\202\314\214\237\215\365\n");if(guid) {*guid=device->guidInstance;DebugTrace2("%s\t%s\n",device->tszInstanceName,device->tszProductName);return DIENUM_STOP;}return DIENUM_STOP;}

RECT GetMainMenuItemRect();
int func_00415470(int);

/* Once a frame: the keys, the mouse and the joystick into g_keys, g_joyButtons and the INPUT_ bits; the key mouse
 * moves the cursor. */
void ReadInput() {
 POINT point; unsigned char buttons[32]; DIMOUSESTATE mouse; RECT rect; unsigned char keys[256]; DIJOYSTATE joy;
 g_inputLastHeld=g_inputHeld; int active=g_hasJoystick; int hr;
 g_inputHeld=0; g_inputPressed=0; int mask=0;
 do {hr=g_keyboard->GetDeviceState(256,(LPVOID)keys); keys[0]=0; if(hr){ if(hr==DIERR_INPUTLOST){g_keyboard->Acquire();DebugTrace0("DirectInputDevice GetState Keyboard Lost\n"); continue;} DebugTrace1("DirectInputDevice GetState Keyboard Fail:%x\n",hr);return;}
 }while(hr);
 do {hr=g_mouse->GetDeviceState(16,(LPVOID)&mouse); if(hr){ if(hr==DIERR_INPUTLOST){g_mouse->Acquire();DebugTrace0("DirectInputDevice GetState Mouse Lost\n"); continue;} DebugTrace1("DirectInputDevice GetState Mouse Fail:%x\n",hr);return;}
 }while(hr);
 if(active){active=0; hr=g_joystick->Poll();
 if(hr>=0){hr=g_joystick->GetDeviceState(80,(LPVOID)&joy);if(hr>=0)active=1;}
 if(hr==DIERR_NOTACQUIRED||hr==DIERR_INPUTLOST)g_joystick->Acquire();}
 memset(buttons,0,32);
 if(active){if(joy.lX<0x4000){buttons[3]|=128;mask=8;}else if(joy.lX>0xc000){buttons[4]|=128;mask=16;}
 if(joy.lY<0x4000){mask|=2;buttons[1]|=128;}else if(joy.lY>0xc000){mask|=4;buttons[2]|=128;}
 for(int j=0;j<10;++j)if(joy.rgbButtons[j])switch(j){case 0:mask|=32; buttons[5]|=128;break;case 1:mask|=64; buttons[6]|=128;break;case 2:mask|=128; buttons[7]|=128;break;case 3:mask|=256; buttons[8]|=128;break;case 4:mask|=512; buttons[9]|=128;break;case 5:mask|=1024; buttons[10]|=128;break;case 6:mask|=2048; buttons[11]|=128;break;case 7:mask|=4096; buttons[12]|=128;break;case 8:mask|=8192; buttons[13]|=128;break;case 9:mask|=16384; buttons[14]|=128;break;}}
 for(int i=0;i<256;++i){unsigned char k=keys[i]; if(k && !g_keys[i])g_keys[i]=1;else g_keys[i]=0;g_keys[i]|=k;}
 for(i=0;i<32;++i){unsigned char k=buttons[i]; if(k && !g_joyButtons[i])g_joyButtons[i]=1;else g_joyButtons[i]=0;g_joyButtons[i]|=k;}
if((mouse.rgbButtons[0]&128)|keys[g_keyConfig[0]]|keys[g_keyConfig[1]]|keys[g_keyConfig[2]]|buttons[g_joyConfig[0]]|buttons[g_joyConfig[1]]|buttons[g_joyConfig[2]]){g_inputHeld|=INPUT_OK;if(!(g_inputLastHeld&INPUT_OK))g_inputPressed|=INPUT_OK;}
if((mouse.rgbButtons[1]&128)|keys[g_keyConfig[3]]|keys[g_keyConfig[4]]|keys[g_keyConfig[5]]|buttons[g_joyConfig[3]]|buttons[g_joyConfig[4]]|buttons[g_joyConfig[5]]){g_inputHeld|=INPUT_CANCEL;if(!(g_inputLastHeld&INPUT_CANCEL))g_inputPressed|=INPUT_CANCEL;}
if((keys[g_keyConfig[6]]|keys[g_keyConfig[7]]|buttons[g_joyConfig[6]]|buttons[g_joyConfig[7]]) || (GetKeyState(VK_CAPITAL)&1)){g_inputHeld|=INPUT_FAST;if(!(g_inputLastHeld&INPUT_FAST))g_inputPressed|=INPUT_FAST;}
if(keys[g_keyConfig[8]]|keys[g_keyConfig[9]]|buttons[g_joyConfig[8]]|buttons[g_joyConfig[9]]){g_inputHeld|=INPUT_MENU;if(!(g_inputLastHeld&INPUT_MENU))g_inputPressed|=INPUT_MENU;}
if(keys[DIK_TAB]|keys[DIK_DIVIDE]){g_inputHeld|=INPUT_TAB;if(!(g_inputLastHeld&INPUT_TAB))g_inputPressed|=INPUT_TAB;}
if(buttons[1]|keys[DIK_UP]|keys[DIK_NUMPAD8]){g_inputHeld|=INPUT_UP;if(!(g_inputLastHeld&INPUT_UP))g_inputPressed|=INPUT_UP;}
if(buttons[2]|keys[DIK_DOWN]|keys[DIK_NUMPAD2]){g_inputHeld|=INPUT_DOWN;if(!(g_inputLastHeld&INPUT_DOWN))g_inputPressed|=INPUT_DOWN;}
if(buttons[3]|keys[DIK_LEFT]|keys[DIK_NUMPAD4]){g_inputHeld|=INPUT_LEFT;if(!((unsigned char)g_inputLastHeld&(unsigned char)INPUT_LEFT))g_inputPressed|=INPUT_LEFT;}
if(buttons[4]|keys[DIK_RIGHT]|keys[DIK_NUMPAD6]){g_inputHeld|=INPUT_RIGHT;if(!(g_inputLastHeld&INPUT_RIGHT))g_inputPressed|=INPUT_RIGHT;}
if(keys[g_keyConfig[10]]|buttons[g_joyConfig[10]]){g_inputHeld|=INPUT_MOVE;if(!(g_inputLastHeld&INPUT_MOVE))g_inputPressed|=INPUT_MOVE;}
if(keys[g_keyConfig[11]]|buttons[g_joyConfig[11]]){g_inputHeld|=INPUT_ATTACK;if(!(g_inputLastHeld&INPUT_ATTACK))g_inputPressed|=INPUT_ATTACK;}
if(keys[g_keyConfig[12]]|buttons[g_joyConfig[12]]){g_inputHeld|=INPUT_DEFEND;if(!(g_inputLastHeld&INPUT_DEFEND))g_inputPressed|=INPUT_DEFEND;}
if(keys[g_keyConfig[13]]|buttons[g_joyConfig[13]]){g_inputHeld|=INPUT_CHARGE;if(!(g_inputLastHeld&INPUT_CHARGE))g_inputPressed|=INPUT_CHARGE;}
if(keys[g_keyConfig[14]]|buttons[g_joyConfig[14]]){g_inputHeld|=INPUT_WHOLE_MAP;if(!(g_inputLastHeld&INPUT_WHOLE_MAP))g_inputPressed|=INPUT_WHOLE_MAP;}
if(keys[g_keyConfig[15]]|buttons[g_joyConfig[15]]){g_inputHeld|=INPUT_CONSULT;if(!(g_inputLastHeld&INPUT_CONSULT))g_inputPressed|=INPUT_CONSULT;}
if(mouse.lX || (g_mouseMoved=0,mouse.lY))g_mouseMoved=1;
 GetCursorPos(&point); int speed=g_keyMouseSpeed;if(g_inputHeld&INPUT_CANCEL)speed<<=2;
 if(g_inputHeld&INPUT_LEFT)point.x-=speed;if(g_inputHeld&INPUT_RIGHT)point.x+=speed;if(g_inputHeld&INPUT_UP)point.y-=speed;if(g_inputHeld&INPUT_DOWN)point.y+=speed;
 SetCursorPos(point.x,point.y);GetCursorPos(&point);
 g_lastCursorX=g_cursorX;g_lastCursorY=g_cursorY;g_cursorX=point.x;g_cursorY=point.y;
 rect=GetMainMenuItemRect();func_00415470((unsigned)g_cursorY<rect.bottom);
}

int GetInputHeld(void) {
    return g_inputHeld;
}

int GetInputPressed(void) {
    return g_inputPressed;
}

int GetInputLastHeld(void) {
    return g_inputLastHeld;
}

int GetCursorX(void) {
    return g_cursorX;
}

int GetCursorY(void) {
    return g_cursorY;
}

int GetLastCursorX(void) {
    return g_lastCursorX;
}

int GetLastCursorY(void) {
    return g_lastCursorY;
}

int GetMouseMoved(void) {
    return g_mouseMoved;
}

void GetKeys(void *out){memcpy(out,g_keys,256);}

/* Clears the keys of a 0-terminated list in a copy of g_keys. */
void MaskKeys(char *keys,unsigned char *list){while(*list){keys[*list++]=0;}}

void GetJoyButtons(void *out){memcpy(out,g_joyButtons,32);}

void MaskJoyButtons(char *buttons,unsigned char *list){while(*list){buttons[*list++]=0;}}

void ResetKeyConfig(){for(int i=0;i<16;++i)g_keyConfig[i]=DefaultKeyConfig(i);}

void SetKeyConfig(unsigned command, unsigned char key)
{
  if (command < 16) {
    g_keyConfig[command] = key;
  }
  return;
}

unsigned char GetKeyConfig(unsigned command){if(command>=16)return 0;return g_keyConfig[command];}

/* The commands' keys: 0..2 OK (Enter, the keypad's Enter, X), 3..5 cancel (Space, the keypad's 0, Z), 6..7 skip
 * (the Ctrl keys), 8..9 the Shift keys, 10..15 none. */
unsigned char DefaultKeyConfig(unsigned int command){unsigned char a[16]={DIK_RETURN,DIK_NUMPADENTER,DIK_X,DIK_SPACE,DIK_NUMPAD0,DIK_Z,DIK_LCONTROL,DIK_RCONTROL,DIK_LSHIFT,DIK_RSHIFT,0,0,0,0,0,0};if(command>=16)return 0;return a[command];}

void ResetJoyConfig(){for(int i=0;i<16;++i)g_joyConfig[i]=DefaultJoyConfig(i);}

void SetJoyConfig(unsigned command, unsigned char button)
{
  if (command < 16) {
    g_joyConfig[command] = button;
  }
  return;
}

unsigned char GetJoyConfig(unsigned command){if(command>=16)return 0;return g_joyConfig[command];}

/* The commands' joystick buttons (g_joyButtons' numbers: 5 the first button). */
unsigned char DefaultJoyConfig(unsigned int command){unsigned char a[16]={5,7,0,6,0,0,11,12,13,0,0,0,0,0,0,0};if(command>=16)return 0;return a[command];}

void SetKeyMouseSpeed(int speed) {
    g_keyMouseSpeed = speed;
}

/* save\key.dat: the two configurations. */
int SaveKeyConfig(){int FileOpenMode(...);int FileWrite(...);int FileClose(...);int h=FileOpenMode("save\\key.dat",1,2);if(h==-1)return 0;FileWrite(h,g_keyConfig,16);FileWrite(h,g_joyConfig,16);DebugTrace0("Key Config Save\n");FileClose(h);return 1;}

int LoadKeyConfig(){int FileExistsEx(...);int FileOpenMode(...);int FileRead(...);int FileClose(...);if(!FileExistsEx("save\\key.dat",2))return 0;int h=FileOpenMode("save\\key.dat",0,2);if(h==-1)return 0;FileRead(h,g_keyConfig,16);FileRead(h,g_joyConfig,16);DebugTrace0("Key Config Load\n");FileClose(h);return 1;}

/* The buffered key events since the last call: a command's key pressed adds its bit to g_inputHeld, pressed twice
 * to g_inputPressed. */
void ReadBufferedInput() {
DWORD n0=16,n1=16,n2=16;
int counts[15];
DIDEVICEOBJECTDATA data0[16],data1[16],data2[16];
int active=g_hasJoystick,hr;
memset(counts,0,sizeof(counts));
do {
hr=g_keyboard->GetDeviceData(16,data0,&n0,0);
if(hr){if(hr==DIERR_INPUTLOST){g_keyboard->Acquire();DebugTrace0("DirectInputDevice GetData Keyboard Lost\n");continue;}DebugTrace1("DirectInputDevice GetData Keyboard Fail:%x\n",hr);return;}
}while(hr);
do {
hr=g_mouse->GetDeviceData(16,data1,&n1,0);
if(hr){if(hr==DIERR_INPUTLOST){g_mouse->Acquire();DebugTrace0("DirectInputDevice GetData Mouse Lost\n");continue;}DebugTrace1("DirectInputDevice GetData Mouse Fail:%x\n",hr);return;}
}while(hr);
if(active) do {
hr=g_joystick->GetDeviceData(16,data2,&n2,0);
if(hr){if(hr==DIERR_INPUTLOST){g_joystick->Acquire();DebugTrace0("DirectInputDevice GetData Joystick Lost\n");continue;}DebugTrace1("DirectInputDevice GetData Joystick Fail:%x\n",hr);return;}
}while(hr);
for(unsigned i=0;i<n0;++i) {
unsigned key=data0[i].dwOfs;
if(key==g_keyConfig[0])++counts[0];
if(key==g_keyConfig[1])++counts[0];
if(key==g_keyConfig[2])++counts[0];
if(key==g_keyConfig[3])++counts[1];
if(key==g_keyConfig[4])++counts[1];
if(key==g_keyConfig[5])++counts[1];
if(key==g_keyConfig[6])++counts[2];
if(key==g_keyConfig[7])++counts[2];
if(key==g_keyConfig[8])++counts[3];
if(key==g_keyConfig[9])++counts[3];
if(key==g_keyConfig[10])++counts[9];
if(key==g_keyConfig[11])++counts[10];
if(key==g_keyConfig[12])++counts[11];
if(key==g_keyConfig[13])++counts[12];
if(key==g_keyConfig[14])++counts[13];
if(key==g_keyConfig[15])++counts[14];
if(key==DIK_UP||key==DIK_NUMPAD8)++counts[5];
if(key==DIK_DOWN||key==DIK_NUMPAD2)++counts[6];
if(key==DIK_LEFT||key==DIK_NUMPAD4)++counts[7];
if(key==DIK_RIGHT||key==DIK_NUMPAD6)++counts[8];
}
int twice=g_inputPressed,once=g_inputHeld;
for(int j=0;j<15;++j){if(counts[j]>0)once|=1<<j;if(counts[j]>1)twice|=1<<j;}
g_inputHeld=once;g_inputPressed=twice;
}
