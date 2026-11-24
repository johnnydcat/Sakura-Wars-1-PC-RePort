/* The task list (src/auto/text_00415760.cpp; the game's own name for it: CGameTask, as its debug output says,
 * "CGameTask::Enum All Task"). Every running part of the game (a menu, the map, a movie, a fade) is a task: a node
 * in one list, run once a frame by RunTasks, which calls its proc with the node. A task's proc ends it by setting
 * proc to 0 (the next RunTasks deletes it) or by EndTask. Tasks are found by their name ("CSakuraMap::MapSeq"),
 * which by the game's own convention is Class::Method of the code that runs it. */
#ifndef TASK_H
#define TASK_H
#include "layout.h"

struct CGameTask;
typedef void (*TaskProc)(CGameTask* task);

struct CGameTask {
    CGameTask* prev;   /* +0x00 */
    CGameTask* next;   /* +0x04 */
    CGameTask* owner;  /* +0x08 the task that started it (a proc checks it's still alive: IsTaskAlive) */
    TaskProc proc;     /* +0x0C run every frame; 0: the task is over, the next RunTasks deletes it */
    char* name;        /* +0x10 (its own copy) */
    void* data;        /* +0x14 the task's state, the proc's to use (freed with the task) */
    void* data2;       /* +0x18 (freed with the task) */
};
LAYOUT_CHECK(CGameTask, sizeof(CGameTask) == 0x1C && OFFSET_IS(CGameTask, proc, 0x0C) && OFFSET_IS(CGameTask, data, 0x14));

extern CGameTask* g_taskRoot;   /* the list's first node, "ROOT", which is never run */

int LinkTask(CGameTask* owner, CGameTask* task);
void StartTaskWithBuffer(CGameTask* owner, TaskProc proc, const char* name);
void StartTask(CGameTask* owner, TaskProc proc, const char* name, void* data, void* data2);
int EndTask(CGameTask* task);
int EndAllTasks();
CGameTask* FindTask(const char* name);
int IsTaskAlive(CGameTask* task);
int DumpTasks();
int RunTasks();

#endif
