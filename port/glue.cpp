/* What the game's code names that the original program got from its libraries or its import table, and that
   today's libraries don't have under those names. */
#include <windows.h>
#include "../compat/iostream.h"

extern "C" int WINAPI Port_lstrcmpA(LPCSTR, LPCSTR);

/* The game calls two Windows functions through the import table's own slots (`_imp__DefWindowProcA`). */
extern "C" {
void* _imp__DefWindowProcA = (void*)DefWindowProcW;   /* (the window is a Unicode one: port/win.cpp) */
void* _imp__lstrcmpA = (void*)Port_lstrcmpA;             /* (Japanese strings: port/debug.cpp) */
}

/* The battle scripts' text reader deletes its stream (an istrstream, made by TextFile) through a type of its
   own: this is that type's destructor. */
struct Stream_0046C8F0 { ~Stream_0046C8F0(); };
Stream_0046C8F0::~Stream_0046C8F0() { ((istrstream*)this)->~istrstream(); }
