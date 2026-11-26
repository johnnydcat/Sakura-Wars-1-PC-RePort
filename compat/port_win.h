/* The Windows functions the port answers itself, for every game source file (port_pre.h includes this after
   <windows.h>). The game's code keeps calling them by their Windows names; each name is a macro for the port's
   function of the same signature (port/win.cpp says what each one does differently and why). */
#ifndef PORT_WIN_H
#define PORT_WIN_H

#include <mmsystem.h>   /* (HMMIO, for a file that leaves it out of <windows.h>) */

#ifdef __cplusplus
extern "C" {
#endif

/* the registry: the install folder is the folder the game runs in */
LSTATUS WINAPI Port_RegOpenKeyExA(HKEY, LPCSTR, DWORD, REGSAM, PHKEY);
LSTATUS WINAPI Port_RegQueryValueExA(HKEY, LPCSTR, LPDWORD, LPDWORD, LPBYTE, LPDWORD);
LSTATUS WINAPI Port_RegCloseKey(HKEY);

/* the mouse: the game's screen is 640x480, whatever the window's size */
BOOL WINAPI Port_GetCursorPos(LPPOINT);
BOOL WINAPI Port_SetCursorPos(int, int);
BOOL WINAPI Port_ClientToScreen(HWND, LPPOINT);
int WINAPI Port_ShowCursor(BOOL);

/* time and the message loop */
DWORD WINAPI Port_GetTickCount(void);
BOOL WINAPI Port_PeekMessageA(LPMSG, HWND, UINT, UINT, UINT);

/* text: the game's strings are Shift-JIS (code page 932), whatever the system's code page */
HFONT WINAPI Port_CreateFontIndirectA(const LOGFONTA*);
LONG WINAPI Port_TabbedTextOutA(HDC, int, int, LPCSTR, int, int, const INT*, int);
DWORD WINAPI Port_GetTabbedTextExtentA(HDC, LPCSTR, int, int, const INT*);
BOOL WINAPI Port_TextOutA(HDC, int, int, LPCSTR, int);
int WINAPI Port_MessageBoxA(HWND, LPCSTR, LPCSTR, UINT);
ATOM WINAPI Port_RegisterClassA(const WNDCLASSA*);
HWND WINAPI Port_CreateWindowExA(DWORD, LPCSTR, LPCSTR, DWORD, int, int, int, int, HWND, HMENU, HINSTANCE, LPVOID);
HWND WINAPI Port_FindWindowA(LPCSTR, LPCSTR);
LRESULT WINAPI Port_DefWindowProcA(HWND, UINT, WPARAM, LPARAM);
int WINAPI Port_lstrcmpA(LPCSTR, LPCSTR);
int WINAPI Port_lstrcmpiA(LPCSTR, LPCSTR);


/* files: with -english, a file of the game folder's ENGLISH folder stands in for the game's own (port/english_assets.cpp):
   the data files, the sounds' data, and a .BMP picture */
HANDLE WINAPI Port_CreateFileA(LPCSTR, DWORD, DWORD, LPSECURITY_ATTRIBUTES, DWORD, DWORD, HANDLE);
HMMIO WINAPI Port_mmioOpenA(LPSTR, LPMMIOINFO, DWORD);
HANDLE WINAPI Port_LoadImageA(HINSTANCE, LPCSTR, UINT, int, int, UINT);

#ifdef __cplusplus
}
#endif

#ifndef PORT_NO_REDIRECT
#undef RegOpenKeyExA
#define RegOpenKeyExA Port_RegOpenKeyExA
#undef RegQueryValueExA
#define RegQueryValueExA Port_RegQueryValueExA
#define RegCloseKey Port_RegCloseKey
#define GetCursorPos Port_GetCursorPos
#define SetCursorPos Port_SetCursorPos
#define ClientToScreen Port_ClientToScreen
#define ShowCursor Port_ShowCursor
#define GetTickCount Port_GetTickCount
#undef PeekMessageA
#define PeekMessageA Port_PeekMessageA
#undef CreateFontIndirectA
#define CreateFontIndirectA Port_CreateFontIndirectA
#undef TabbedTextOutA
#define TabbedTextOutA Port_TabbedTextOutA
#undef GetTabbedTextExtentA
#define GetTabbedTextExtentA Port_GetTabbedTextExtentA
#undef TextOutA
#define TextOutA Port_TextOutA
#undef MessageBoxA
#define MessageBoxA Port_MessageBoxA
#undef RegisterClassA
#define RegisterClassA Port_RegisterClassA
#undef CreateWindowExA
#define CreateWindowExA Port_CreateWindowExA
#undef FindWindowA
#define FindWindowA Port_FindWindowA
#undef DefWindowProcA
#define DefWindowProcA Port_DefWindowProcA
#undef lstrcmpA
#define lstrcmpA Port_lstrcmpA
#undef lstrcmpiA
#define lstrcmpiA Port_lstrcmpiA
#undef CreateFileA
#define CreateFileA Port_CreateFileA
#undef mmioOpen
#define mmioOpen Port_mmioOpenA
#define mmioOpenA Port_mmioOpenA
#undef LoadImage
#define LoadImage Port_LoadImageA
#define LoadImageA Port_LoadImageA
/* the generic names the game's code also uses */
#undef CreateFile
#define CreateFile Port_CreateFileA
#undef lstrcmp
#define lstrcmp Port_lstrcmpA
#undef lstrcmpi
#define lstrcmpi Port_lstrcmpiA
#undef MessageBox
#define MessageBox Port_MessageBoxA
#undef TextOut
#define TextOut Port_TextOutA
#undef PeekMessage
#define PeekMessage Port_PeekMessageA
#undef DefWindowProc
#define DefWindowProc Port_DefWindowProcA
#endif

#endif
