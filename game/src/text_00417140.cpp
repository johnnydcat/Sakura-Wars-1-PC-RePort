/* 8 functions from 0x00417140 to 0x004172F0: the album (save\album.dat: an entry of 256 bytes for each of the
   65,536 numbers, its first short the number; the macro interpreter traces its "Alubum mode" (sic); its global
   object's initialiser at 0x417140 first). */
#include "common.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>

#pragma intrinsic(memset)

/* The album's data, in the order the game has it (.bss from 0x5C6D90; its .data is its strings): an entry of 256
   bytes for each of the 65,536 numbers, as it is made (NewAlbumEntry). */
unsigned short *g_albumEntries[0x10000] = {0};
int D_00606D90[2] = {0};   /* (nothing refers to it by its address) */

/* The runtime calls func_00417140 at startup: the initialiser of the album's global object (func_00417150 builds
   it, func_00417170 registers func_00417180, which frees it, with atexit). As for the debug menu's
   (text_0040D410), the compiler's four functions are written out as functions and their entry in the
   initialisers' list too. */
void func_00417140();
#pragma data_seg(".CRT$XCU")
void (*D_00529034)() = func_00417140;
#pragma data_seg()

void func_00417150();
void func_00417170();
void func_00417140() { func_00417150(); func_00417170(); }

void func_00417150(void)
{
    unsigned* p = (unsigned*)g_albumEntries;
    for (int i = 0x10000; i != 0; i--) {
        *p = 0;
        p++;
    }
}

void func_00417180(void);
void func_00417170(void) { atexit((void (__cdecl*)(void))func_00417180); }

/* (the loop counts bytes, as the compiler's inlined destructor of the global object did) */
void func_00417180() {
    for (int i = 0; i < 0x40000; i += 4) {
        int entry = *(int*)((unsigned char*)g_albumEntries + i);
        if (entry) ::operator delete((void*)entry);
    }
}

void TraceAlbumStart(unsigned short id)
{
    int DebugTrace1(...);
    DebugTrace1("Alubum mode Start No=%x\n", id);
}

void TraceAlbumEnd(unsigned short id)
{
    int DebugTrace1(...);
    DebugTrace1("Alubum mode End No=%x\n", id);
}

void NewAlbumEntry(unsigned short id) {
    unsigned short** table = g_albumEntries;
    table[id] = (unsigned short*)::operator new(256);
    memset(table[id], 0, 256);
    *table[id] = id;
}

/* Writes a new save\album.dat: the 65,536 entries, empty but for their numbers. */
int CreateAlbumFile() {
    int FileOpenWrite(...), FileWrite(...), DebugTrace1(...), FileClose(...);
    char* path = (char*)::operator new(256);
    wsprintfA(path, "%s%s%s", "save\\", "album", ".dat");
    int file = FileOpenWrite(path);
    if (file == -1) { ::operator delete((void*)path); return 0; }
    short* entry = (short*)::operator new(256);
    memset(entry, 0, 256);
    for (int i = 0; i < 0x10000; i++) { entry[0] = i; FileWrite(file, entry, 256); }
    ::operator delete((void*)entry);
    DebugTrace1("CreateAlbum Filename=%s\n", path);
    FileClose(file);
    ::operator delete((void*)path);
    return 1;
}
