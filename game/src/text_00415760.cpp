/* 13 functions from 0x00415760 to 0x00415AD0: the task list, CGameTask (include/task.h; its global object's
   initialiser at 0x415760 first). */
#include "common.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "task.h"

void func_00415770();
void func_004157F0();
int DebugTrace0(const char* text);
int DebugTrace1(const char* format, ...);

/* The task list's data (.bss 0x5C6D50; its .data is its strings): the list's first task, ROOT. */
CGameTask* g_taskRoot = 0;
int D_005C6D54[2] = {0};   /* (nothing refers to it by its address) */

/* The runtime calls func_00415760 at startup: the initialiser of the task list's global object (func_00415770
   builds it, func_004157F0 registers func_00415800, which frees it, with atexit). As for the debug menu's
   (text_0040D410), the compiler's four functions are written out as functions and their entry in the
   initialisers' list too. */
void func_00415760();
#pragma data_seg(".CRT$XCU")
void (*D_0052902C)() = func_00415760;
#pragma data_seg()

void func_00415760() { func_00415770(); func_004157F0(); }

/* The list's root node, ROOT: never run, never ended. */
void func_00415770()
{
    g_taskRoot = (CGameTask*)::operator new(sizeof(CGameTask));
    g_taskRoot->prev = 0;
    g_taskRoot->next = 0;
    g_taskRoot->owner = 0;
    g_taskRoot->proc = 0;
    g_taskRoot->name = (char*)::operator new(lstrlen("ROOT") + 1);
    lstrcpy(g_taskRoot->name, "ROOT");
    g_taskRoot->data = 0;
    g_taskRoot->data2 = 0;
}

void func_00415800(void);
void func_004157F0(void) { atexit((void (__cdecl*)(void))func_00415800); }

void func_00415800(void)
{
    EndAllTasks();
    ::operator delete(g_taskRoot);
}

/* Appends task at the end of the list. */
int LinkTask(CGameTask* owner, CGameTask* task)
{
    CGameTask* last = g_taskRoot;
    CGameTask* next;
    while (1) {
        next = last->next;
        if (next) { last = next; continue; }
        break;
    }
    last->next = task;
    task->prev = last;
    task->owner = owner;
    task->next = 0;
    return 1;
}

/* Starts a task whose data is 16 bytes of zeros. */
void StartTaskWithBuffer(CGameTask* owner, TaskProc proc, const char* name)
{
    void* data = ::operator new(16);
    memset(data, 0, 16);
    StartTask(owner, proc, name, data, 0);
}

/* Starts a task: proc runs every frame from the next RunTasks on; data and data2 become the task's (it frees them). */
void StartTask(CGameTask* owner, TaskProc proc, const char* name, void* data, void* data2)
{
    CGameTask* task = (CGameTask*)::operator new(sizeof(CGameTask));
    task->proc = proc;
    task->name = (char*)::operator new(lstrlen(name) + 1);
    lstrcpy(task->name, name);
    task->data = data;
    task->data2 = data2;
    LinkTask(owner, task);
}

/* Unlinks a task and frees it, its name and its data. */
int EndTask(CGameTask* task)
{
    CGameTask* next;
    if (task->prev == 0) {
        return 0;
    }
    if (task->proc != 0) {
        task->proc = 0;
    }
    if (task->name != 0) {
        ::operator delete(task->name);
        task->name = 0;
    }
    if (task->data != 0) {
        ::operator delete(task->data);
        task->data = 0;
    }
    if (task->data2 != 0) {
        ::operator delete(task->data2);
        task->data2 = 0;
    }
    next = task->next;
    if (next != 0) {
        task->prev->next = next;
        next->prev = task->prev;
        ::operator delete(task);
        return 1;
    }
    task->prev->next = 0;
    ::operator delete(task);
    return 1;
}

/* Ends every task but ROOT. */
int EndAllTasks() { while (g_taskRoot->next) EndTask(g_taskRoot->next); return 1; }

/* The task of that name (the first), or 0. */
CGameTask* FindTask(const char* name)
{
    int (__stdcall *cmp)(const char*, const char*);
    CGameTask* task;
    cmp = lstrcmp;
    task = g_taskRoot;
    do {
        if (cmp(task->name, "NULL") != 0) {
            if (cmp(task->name, name) == 0) {
                return task;
            }
        }
        task = task->next;
    } while (task != 0);
    return 0;
}

/* Whether task is still in the list. */
int IsTaskAlive(CGameTask* task)
{
    CGameTask* node = g_taskRoot;
    while (1) {
        if (node == task) return 1;
        node = node->next;
        if (node) continue;
        return 0;
    }
}

/* Lists every task in the debug output. */
int DumpTasks(void)
{
    CGameTask* task;
    int i;
    task = g_taskRoot;
    i = 1;
    DebugTrace0("CGameTask::Enum All Task\n");
    do {
        DebugTrace1("No%.03d ", i);
        DebugTrace1("Command:%s\t", task->name);
        DebugTrace1("%.08x ", (int)task);
        DebugTrace1("Owner:%.08x\n", task->owner);
        task = task->next;
    } while (task != 0 && (i = i + 1, 1));
    return 1;
}

/* Runs every task once (a frame); deletes those that are over (proc 0), but ROOT. */
int RunTasks(void)
{
    int (__stdcall *cmp)(const char*, const char*);
    CGameTask* task;
    CGameTask* next;
    cmp = lstrcmp;
    task = g_taskRoot;
    for (;;) {
        next = task->next;
        if (task->proc != 0) {
            task->proc(task);
        } else if (cmp(task->name, "ROOT") != 0) {
            EndTask(task);
        }
        if (next == 0) {
            break;
        }
        task = next;
    }
    return 1;
}
