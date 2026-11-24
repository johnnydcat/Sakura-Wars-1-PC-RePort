/* The input: DirectInput's keyboard, mouse and joystick read once a frame into INPUT_ bits
 * (src/auto/text_004102C0.cpp), and the game's buttons over them (src/auto/text_0041B880.cpp: IsButtonPressed,
 * IsButtonHeld; the "fake" buttons a demo presses for the player).
 *
 * The 16 commands (the option menu's key and pad settings): 0..2 OK, 3..5 Cancel, 6..7 Fast-forward, 8..9 Menu, then
 * the battles' 10 Move, 11 Attack, 12 Defend, 13 Charge, 14 Whole map, 15 Consult.
 * Each has a key (g_keyConfig, save\key.dat) and a joystick button (g_joyConfig); the defaults are
 * DefaultKeyConfig's. The arrows (and the keypad's 8, 2, 4, 6) and Tab are fixed. The "key mouse" (SetKeyMouse)
 * moves the cursor with the arrows. Region A (the engine) owns text_004102C0, region B text_0041B880. */
#ifndef INPUT_H
#define INPUT_H

/* The bits of GetInputHeld / GetInputPressed (pressed: this frame, not the one before). */
enum {
    INPUT_OK = 0x1,          /* the left mouse button, commands 0..2 (Enter, the keypad's Enter, X) */
    INPUT_CANCEL = 0x2,      /* the right mouse button, commands 3..5 (Space, the keypad's 0, Z) */
    INPUT_FAST = 0x4,        /* Fast-forward: commands 6..7 (the Ctrl keys), or Caps Lock on */
    INPUT_MENU = 0x8,        /* Menu: commands 8..9 (the Shift keys) */
    INPUT_TAB = 0x10,        /* Tab, the keypad's / */
    INPUT_UP = 0x20,
    INPUT_DOWN = 0x40,
    INPUT_LEFT = 0x80,
    INPUT_RIGHT = 0x100,
    INPUT_MOVE = 0x200,      /* the battles' commands 10..15 (no key by default): Move, */
    INPUT_ATTACK = 0x400,    /* Attack, */
    INPUT_DEFEND = 0x800,    /* Defend, */
    INPUT_CHARGE = 0x1000,   /* Charge, */
    INPUT_WHOLE_MAP = 0x2000, /* the whole map, */
    INPUT_CONSULT = 0x4000    /* Consult */
};

/* The game's buttons (IsButtonPressed's numbers; ButtonMask gives their INPUT_ bits). */
enum {
    BUTTON_OK = 0,
    BUTTON_CANCEL = 1,
    BUTTON_FAST = 2,         /* Fast-forward; held: the messages skip */
    BUTTON_OK_OR_MENU = 3,   /* INPUT_OK | INPUT_MENU */
    BUTTON_MENU = 4,
    BUTTON_UP = 5,
    BUTTON_DOWN = 6,
    BUTTON_LEFT = 7,
    BUTTON_RIGHT = 8,
    BUTTON_MOVE = 9          /* 9..14: INPUT_MOVE .. INPUT_CONSULT */
};

/* text_004102C0 */
int CreateDirectInput(int instance);
int InitInput();
void ReadInput();
void ReadBufferedInput();
int GetInputHeld(void);
int GetInputPressed(void);
int GetInputLastHeld(void);
int GetCursorX(void);
int GetCursorY(void);
int GetLastCursorX(void);
int GetLastCursorY(void);
int GetMouseMoved(void);
void GetKeys(void* out);
void MaskKeys(char* keys, unsigned char* list);
void GetJoyButtons(void* out);
void MaskJoyButtons(char* buttons, unsigned char* list);
void ResetKeyConfig();
void SetKeyConfig(unsigned command, unsigned char key);
unsigned char GetKeyConfig(unsigned command);
unsigned char DefaultKeyConfig(unsigned int command);
void ResetJoyConfig();
void SetJoyConfig(unsigned command, unsigned char button);
unsigned char GetJoyConfig(unsigned command);
unsigned char DefaultJoyConfig(unsigned int command);
void SetKeyMouseSpeed(int speed);
int SaveKeyConfig();
int LoadKeyConfig();

/* text_0041B880 */
void BeginFakeButtons(void);
void EndFakeButtons(void);
void PressFakeButton(int button);
void ClearFakeButtons(void);
int ButtonMask(unsigned button);
unsigned IsButtonPressed(int button);
unsigned IsButtonHeld(int button);
void MoveCursor(unsigned short x, unsigned short y);   /* (SetCursorPos) */
int MouseMoved(void);
void SetKeyMouse(int on);
int IsInRect(int x, int y, int left, int top, int right, int bottom);

#endif
