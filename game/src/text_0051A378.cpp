/* 3 functions from 0x0051A378 to 0x0051A3A5, found by Ghidra. */
#include "common.h"

/* A string's length. Nothing calls it: the linker kept it after the exception-handling stubs. It isn't the
   runtime's strlen, which is assembly; no library has these bytes. */
int func_0051A38D(const char* s)
{
    const char* p = s;
    while (*p++) ;
    return p - s - 1;
}
