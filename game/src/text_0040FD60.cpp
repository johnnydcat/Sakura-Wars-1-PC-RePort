/* 31 functions from 0x0040FD60 to 0x004102C0, found by Ghidra. */
#include "common.h"
#include <windows.h>
#define DIRECTINPUT_VERSION 0x700
#include <dinput.h>
#include <stdlib.h>
struct RectFE90 { int left,top,right,bottom; };

void BltSurface(int,RectFE90,int,RectFE90,int);
void ClearSurfaceRect(int,RectFE90,int);
#include <string.h>
#include <stdarg.h>
#include "trace.h"

/* The debug output: DebugTraceN(format, N values) prints with up to N values (DebugOutput formats with four). The
 * release build's DebugOutput does nothing. */
#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void DebugTrace0(const char* format, ...) {
    int DebugOutput0(...);
    DebugOutput0(format);
}
#pragma optimize("", on)

void DebugTrace1(const char* format, ...) {
    int DebugOutput1(...);
    va_list args; va_start(args, format);
    DebugOutput1(format, va_arg(args, int));
}

void DebugTrace2(const char* format, ...) {
    int DebugOutput2(...);
    va_list args; va_start(args, format);
    int a1 = va_arg(args, int); int a2 = va_arg(args, int);
    DebugOutput2(format, a1, a2);
}

void DebugTrace3(const char* format, ...) {
    int DebugOutput3(...);
    va_list args; va_start(args, format);
    int a1 = va_arg(args, int); int a2 = va_arg(args, int); int a3 = va_arg(args, int);
    DebugOutput3(format, a1, a2, a3);
}

void DebugTrace4(const char* format, ...) {
    int DebugOutput(...);
    va_list args; va_start(args, format);
    int a1 = va_arg(args, int); int a2 = va_arg(args, int); int a3 = va_arg(args, int); int a4 = va_arg(args, int);
    DebugOutput(format, a1, a2, a3, a4);
}

#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void DebugOutput0(int a0) {
    int DebugOutput(...);
    DebugOutput(a0, 0, 0, 0, 0);
}
#pragma optimize("", on)

void DebugOutput1(int a0, int a1) {
    int DebugOutput(...);
    DebugOutput(a0, a1, 0, 0, 0);
}

void DebugOutput2(int a0, int a1, int a2) {
    int DebugOutput(...);
    DebugOutput(a0, a1, a2, 0, 0);
}

void DebugOutput3(int a0, int a1, int a2, int a3) {
    int DebugOutput(...);
    DebugOutput(a0, a1, a2, a3, 0);
}

/* PORT: the released program's DebugOutput is empty (`void DebugOutput(void) {}`); the port's prints the trace
   (port/debug.cpp). */
#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void DebugOutput(const char* format,int a,int b,int c,int d) { Port_DebugOutput(format,a,b,c,d); }
#pragma optimize("", on)

/* (unclear: nothing calls it) surface 10 moved up y rows, the rows freed at its bottom cleared */
void func_0040FE90(int y) {
 RectFE90 a,b;
 ((int (__stdcall *)(RectFE90*,int,int,int,int))SetRect)(&a,0,y,639,479);
 ((int (__stdcall *)(RectFE90*,int,int,int,int))SetRect)(&b,0,0,639,479-y);
 BltSurface(10,a,10,b,0);
 ((int (__stdcall *)(RectFE90*,int,int,int,int))SetRect)(&b,0,479-y,639,479);
 ClearSurfaceRect(10,b,1);
 return;
}

void func_0040FF70(int a0, int a1, int a2) {
    int func_00410040(...);
    func_00410040(a0, a1, a2);
}

void func_0040FF90(int a0, int a1, int a2, int a3) {
    int func_00410060(...);
    func_00410060(a0, a1, a2, a3);
}

void func_0040FFB0(int a0, int a1, int a2, int a3, int a4) {
    int func_00410090(...);
    func_00410090(a0, a1, a2, a3, a4);
}

void func_0040FFE0(int a,int b,int c,int d,int e,int f) { void func_004100C0(int,int,int,int,int,int); func_004100C0(a,b,c,d,e,f); }

void func_00410010(int a0, int a1, int a2, int a3, int a4, int a5, int a6) {
    int func_004100F0(...);
    func_004100F0(a0, a1, a2, a3, a4, a5, a6);
}

void func_00410040(int a0, int a1, int a2) {
    int func_004100F0(...);
    func_004100F0(a0, a1, a2, 0, 0, 0, 0);
}

void func_00410060(int a0, int a1, int a2, int a3) {
    int func_004100F0(...);
    func_004100F0(a0, a1, a2, a3, 0, 0, 0);
}

void func_00410090(int a0, int a1, int a2, int a3, int a4) {
    int func_004100F0(...);
    func_004100F0(a0, a1, a2, a3, a4, 0, 0);
}

void func_004100C0(int a0, int a1, int a2, int a3, int a4, int a5) {
    int func_004100F0(...);
    func_004100F0(a0, a1, a2, a3, a4, a5, 0);
}

void func_004100F0(void) {
}

void DebugWindowTrace0(int a0, int a1, int a2, int a3) {
    int DebugWindowOutput0(...);
    DebugWindowOutput0(a0, a1, a2, a3);
}

void DebugWindowTrace1(int a0, int a1, int a2, int a3, int a4) {
    int DebugWindowOutput1(...);
    DebugWindowOutput1(a0, a1, a2, a3, a4);
}

void DebugWindowTrace2(int a,int b,int c,int d,int e,int f) { void DebugWindowOutput2(int,int,int,int,int,int); DebugWindowOutput2(a,b,c,d,e,f); }

void DebugWindowTrace3(int a0, int a1, int a2, int a3, int a4, int a5, int a6) {
    int DebugWindowOutput3(...);
    DebugWindowOutput3(a0, a1, a2, a3, a4, a5, a6);
}

void DebugWindowTrace4(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7) {
    int DebugWindowOutput(...);
    DebugWindowOutput(a0, a1, a2, a3, a4, a5, a6, a7);
}

void DebugWindowOutput0(int a0, int a1, int a2, int a3) {
    int DebugWindowOutput(...);
    DebugWindowOutput(a0, a1, a2, a3, 0, 0, 0, 0);
}

void DebugWindowOutput1(int a0, int a1, int a2, int a3, int a4) {
    int DebugWindowOutput(...);
    DebugWindowOutput(a0, a1, a2, a3, a4, 0, 0, 0);
}

#pragma optimize("t", on)
void DebugWindowOutput2(int a,int b,int c,int d,int e,int f) {void DebugWindowOutput(int,int,int,int,int,int,int,int);DebugWindowOutput(a,b,c,d,e,f,0,0);}

void DebugWindowOutput3(int a0, int a1, int a2, int a3, int a4, int a5, int a6) {
    int DebugWindowOutput(...);
    DebugWindowOutput(a0, a1, a2, a3, a4, a5, a6, 0);
}

#pragma optimize("", on)
/* PORT: the released program's DebugWindowOutput is empty too; the port's draws the debug menu's lines
   (port/debug.cpp). */
void DebugWindowOutput(const char* window,int x,int y,const char* format,int a,int b,int c,int d) { Port_DebugWindowOutput(window,x,y,format,a,b,c,d); }
