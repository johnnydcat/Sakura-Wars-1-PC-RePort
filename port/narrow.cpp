/* Results of less than 32 bits, widened.

   Many of the game's functions return a bool, a char or a short, and many of their callers (which declare them
   their own way, or call them through a cast) read the whole of eax: `IsCrossFadeDone() == 1`, `if
   (SlgGetCellActor(...) == -1)`. Visual C++ 6 happened to leave the whole register right in those functions. A
   current compiler sets only the low byte or word and leaves the rest as it was, so "is the fade over?" came back
   as noise that read as yes.

   tools/canon.py gives every such function a stub under its name (build/canon/_narrow.obj) and the function
   itself the name with $n after it. The stub pushes the function's address and how to widen (0: a byte, zero
   extended; 1: a byte, sign extended; 2 and 3: the same for 16 bits) and jumps to Port_NarrowEnter. That puts the
   caller's return address aside, on a small stack of the thread's own, has the function return to
   Port_NarrowLeave instead, and jumps to the function: its arguments are where it expects them, whatever its
   calling convention. Port_NarrowLeave widens eax and returns to the caller.

   The thread's stack is found through the thread block's free pointer (fs:[14h], "ArbitraryUserPointer"). */
#include <windows.h>
#include <stdlib.h>

struct NarrowStack {
    int top;
    struct { unsigned ret, kind; } entries[1024];
};

extern "C" NarrowStack* __cdecl Port_NarrowAlloc(void)
{
    NarrowStack* stack = (NarrowStack*)calloc(1, sizeof(NarrowStack));
    __asm {
        mov eax, stack
        mov fs:[0x14], eax
    }
    return stack;
}

extern "C" void Port_NarrowLeave(void);
/* (its address through a variable: clang's assembler spells `offset Port_NarrowLeave` without the name's underscore) */
static void (*s_leave)(void) = Port_NarrowLeave;

/* on entry: [esp] how to widen, [esp+4] the function, [esp+8] the caller's return address, then the arguments;
   ecx and edx may hold arguments (thiscall, fastcall) and are kept */
extern "C" __declspec(naked) void Port_NarrowEnter(void)
{
    __asm {
        mov eax, fs:[0x14]
        test eax, eax
        jnz have
        push ecx
        push edx
        call Port_NarrowAlloc
        pop edx
        pop ecx
    have:
        push ecx
        push edx
        mov ecx, [eax]                  /* the stack's top */
        mov edx, [esp + 16]             /* the caller's return address */
        mov [eax + 4 + ecx * 8], edx
        mov edx, [esp + 8]              /* how to widen */
        mov [eax + 8 + ecx * 8], edx
        inc ecx
        mov [eax], ecx
        mov edx, s_leave
        mov [esp + 16], edx
        pop edx
        pop ecx
        add esp, 4                      /* (how to widen) */
        ret                             /* to the function */
    }
}

/* the function has returned here: eax is its result, ecx and edx are free (a caller expects them changed) */
extern "C" __declspec(naked) void Port_NarrowLeave(void)
{
    __asm {
        mov ecx, fs:[0x14]
        dec dword ptr [ecx]
        mov edx, [ecx]
        push dword ptr [ecx + 4 + edx * 8]      /* the caller's return address */
        mov edx, [ecx + 8 + edx * 8]
        cmp edx, 1
        je signed8
        cmp edx, 2
        je unsigned16
        cmp edx, 3
        je signed16
        movzx eax, al
        ret
    signed8:
        movsx eax, al
        ret
    unsigned16:
        movzx eax, ax
        ret
    signed16:
        movsx eax, ax
        ret
    }
}
