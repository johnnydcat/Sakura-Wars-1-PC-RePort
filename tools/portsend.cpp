/* Test input for a running port, where tools/gamerun.py can't be used (under Wine): posts the port's own input
   message (PORT_INPUT_MESSAGE, port/port.h) to the windows of ADVcore.exe. Nothing is typed into other programs.

       portsend SECONDS:WHAT ...      in the order of their times, counted from portsend's start

   WHAT is  key:SCAN   a key pressed (its DirectInput scan code in hex: 1C enter, 0F tab, C8/D0/CB/CD the arrows)
            pad:N      a game pad's button pressed (0..9; 10 up, 11 down, 12 left, 13 right)
            click:X,Y  the left button clicked at a point of the game's 640x480 screen
            move:X,Y   the cursor put there
            shot       the game's screen written to port_shot.bmp in the game's folder

   Built by hand when needed:  python tools/vsrun.py cl /nologo /O2 /Fobuild/ /Febuild/portsend.exe tools/portsend.cpp user32.lib */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static UINT s_message;
static WPARAM s_kind;
static LPARAM s_value;
static int s_sent;

static BOOL CALLBACK Each(HWND window, LPARAM)
{
    DWORD pid = 0;
    GetWindowThreadProcessId(window, &pid);
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) return TRUE;
    wchar_t path[MAX_PATH];
    DWORD size = MAX_PATH;
    if (QueryFullProcessImageNameW(process, 0, path, &size)) {
        const wchar_t* name = wcsrchr(path, L'\\');
        if (!_wcsicmp(name ? name + 1 : path, L"ADVcore.exe")) { PostMessageW(window, s_message, s_kind, s_value); ++s_sent; }
    }
    CloseHandle(process);
    return TRUE;
}

static void Send(int kind, int value, int other)
{
    s_kind = kind;
    s_value = (value & 0xFFFF) | (other & 0xFFFF) << 16;
    s_sent = 0;
    EnumWindows(Each, 0);
    if (!s_sent) printf("portsend: no window of ADVcore.exe\n");
}

int main(int count, char** args)
{
    s_message = RegisterWindowMessageW(L"SW1PortInput");
    DWORD start = GetTickCount();
    for (int i = 1; i < count; ++i) {
        char* what = strchr(args[i], ':');
        if (!what) { printf("portsend: %s?\n", args[i]); return 2; }
        DWORD at = (DWORD)(atof(args[i]) * 1000);
        DWORD now = GetTickCount() - start;
        if (at > now) Sleep(at - now);
        ++what;
        int x = 0, y = 0;
        if (!strncmp(what, "key:", 4)) { x = strtol(what + 4, 0, 16); Send(1, x, 1); Sleep(120); Send(1, x, 0); }
        else if (!strncmp(what, "pad:", 4)) { x = atoi(what + 4); Send(5, x, 1); Sleep(120); Send(5, x, 0); }
        else if (sscanf(what, "click:%d,%d", &x, &y) == 2) { Send(3, x, y); Sleep(150); Send(2, 0, 1); Sleep(150); Send(2, 0, 0); }
        else if (sscanf(what, "move:%d,%d", &x, &y) == 2) Send(3, x, y);
        else if (!strcmp(what, "shot")) Send(4, 0, 0);
        else { printf("portsend: %s?\n", args[i]); return 2; }
        printf("[%5.1fs] %s\n", (GetTickCount() - start) / 1000.0, what);
        fflush(stdout);
    }
    return 0;
}
