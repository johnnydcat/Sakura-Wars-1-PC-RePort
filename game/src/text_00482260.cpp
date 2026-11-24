/* 11 functions from 0x00482230 to 0x00483780: one original object (its .data from 0x545AF0, its .bss from 0xAF8970, its
   7.0, 8.0, 4.0 and 3.0 in .rdata from 0x51E8A8): the actors' deaths (the Flower Division's "ActPlayerDead", the
   Wakiji's "ActWakijiDead", the Kouma's "ActKoumaDead", the map objects' "ActMapObjDead": each a state handler and
   the task that plays the wreck) and the smoke over a badly hurt unit. */
#include "common.h"
#include <windows.h>
#include "math.h"
#include <string.h>
#include "slg.h"

/* Its data, in the order the game has it. */
short D_00545AF0[8] = {5, 0, 4, 0, 4, 16, 5, 16};  /* the smoke's (bank, flip) by facing */

char g_mapObjDeaths = 0;             /* the map objects' deaths so far (their tasks' numbers) */
char D_00AF8971 = 0;      /* (nothing refers to it by its address) */
char D_00AF8972 = 0;      /* (nothing refers to it by its address) */
char D_00AF8973 = 0;      /* (nothing refers to it by its address) */
SlgAnime* g_actorSmoke[64] = {0};  /* the smoke over each kind's actor (StartActorSmoke) */
signed char g_enemyDeaths = 0;      /* the enemies' deaths so far */
signed char g_playerDeaths = 0;      /* the Flower Division's */
char D_00AF8A76 = 0;      /* (nothing refers to it by its address) */
char D_00AF8A77 = 0;      /* (nothing refers to it by its address) */
int D_00AF8A78[2] = {0};  /* (nothing refers to it by its address) */

/* Clear the smoke table and the deaths' counters. */
void ResetActorDeaths(void) {
    int n;
    SlgAnime** p;
    p = g_actorSmoke;
    for (n = 0x40; n != 0; n = n + -1) {
        *p = 0;
        p = p + 1;
    }
    g_playerDeaths = 0;
    g_enemyDeaths = 0;
    g_mapObjDeaths = 0;
}

/* The data of a death's task (0x1C bytes): where the wreck is. */
struct DeathEffect {
    short step;                     /* +0x00 */
    short wait;                     /* +0x02 frames */
    int x;                          /* +0x04 the actor's position and height then, 16.16 */
    int y;                          /* +0x08 */
    int height;                     /* +0x0C */
    int scaleX;                     /* +0x10 the Kouma's wreck's scale as it falls (ActKoumaDeadTask) */
    int scaleY;                     /* +0x14 */
    int resource;                   /* +0x18 the unit type's anime resource 0x15 (freed with the task) */
};
LAYOUT_CHECK(DeathEffect, sizeof(DeathEffect) == 0x1C && OFFSET_IS(DeathEffect, resource, 0x18));

/* An actor's death: state 15 of the Flower Division's units ("ActPlayerDead:%d:%d"): the two halves of the
   wreck's animation in a task of their own (ActPlayerDeadTask), the unit blinking out; then it is taken off the map (an
   Ogami's death, character 0, sets D_00AEAF00). */
void ActPlayerDead(SlgActor* actor, int* pos)
{
  SlgAnime* anime;
  int frames;
  SlgAnime* front;
  SlgAnime* back;
  DeathEffect* data;
  SlgTask* task;
  int ok;
  int resource;
  char unused[12];
  int now;
  char name[256];
  int GetGameTime(...);
  int SlgAllocAnime(...);
  int SlgFreeAnime(...);
  int SlgAlloc(...);
  int SlgStartTask(...);
  void GeneralManeger();
  int SlgIsTaskAlive(...);
  int SlgFree(...);
  int SlgSetUpAnime(...);
  int SlgLoadUnitImages(...);
  int SlgMoveAnime(...);
  int SlgSetAnimePos(...);
  int SlgRestartActorAnime(...);
  int SetAnimeBlink(...);
  int SlgTakeActorOffCell(...);
  void ActPlayerDeadTask(SlgTask*);
  extern int D_00AEAF00;

  now = GetGameTime();
  anime = actor->anime;
  frames = now >= anime->userStartTime ? now - anime->userStartTime : now - anime->userStartTime;
  frames = frames * 60 / 1000;
  switch (anime->userState) {
  case 0: {
    front = (SlgAnime*)SlgAllocAnime();
    if (front == 0) {
      actor->anime->userState = 3;
      return;
    }
    back = (SlgAnime*)SlgAllocAnime();
    if (back == 0) {
      SlgFreeAnime(front);
      actor->anime->userState = 3;
      return;
    }
    data = (DeathEffect*)SlgAlloc(0x1c);
    if (data == 0) {
      SlgFreeAnime(front);
      SlgFreeAnime(back);
      actor->anime->userState = 3;
      return;
    }
    wsprintfA(name, "ActPlayerDead:%d:%d", (unsigned char)actor->kind, (int)g_playerDeaths);
    task = (SlgTask*)SlgStartTask(GeneralManeger, &ActPlayerDeadTask, name);
    ok = SlgIsTaskAlive(task);
    if (ok == 0) {
      SlgFreeAnime(front);
      SlgFreeAnime(back);
      SlgFree(data);
      actor->anime->userState = 3;
      return;
    }
    switch ((unsigned char)actor->facing) {
    case 1: SlgSetUpAnime(front, 0, 0, unused); SlgSetUpAnime(back, 1, 0, unused); break;
    case 2: SlgSetUpAnime(front, 0, 16, unused); SlgSetUpAnime(back, 1, 16, unused); break;
    case 0: SlgSetUpAnime(front, 2, 16, unused); SlgSetUpAnime(back, 3, 16, unused); break;
    case 3: SlgSetUpAnime(front, 2, 0, unused); SlgSetUpAnime(back, 3, 0, unused); break;
    }
    {
    short zero = 0;
    short size = 0x520;
    front->depth = actor->anime->depth - 1;
    front->field_1E = actor->anime->field_1E;
    front->field_2E = zero;
    front->flags = 1;
    front->field_20 = size;
    back->depth = actor->anime->depth + 1;
    back->field_1E = actor->anime->field_1E;
    back->field_2E = zero;
    back->flags = 1;
    back->field_20 = size;
    data->x = actor->x;
    data->y = actor->y;
    data->height = actor->height;
    task->data[1] = front;
    task->data[2] = back;
    task->data[0] = data;
    data->step = zero;
    }
    resource = SlgLoadUnitImages(actor->unitType, 0x15);
    ((DeathEffect*)task->data[0])->resource = resource;
    actor->anime->userState = actor->anime->userState + 1;
    actor->anime->wait = 0x50;
    actor->anime->userStartTime = now;
    SlgMoveAnime(actor->anime->handle, pos);
    SlgSetAnimePos(actor->anime, pos);
    return;
  }
  case 1:
    if (anime->wait <= frames) {
      anime->wait = 0x28;
      actor->anime->userState = actor->anime->userState + 1;
      actor->anime->userStartTime = now;
      actor->anime->flags = 0;
      SlgRestartActorAnime(actor, 4);
      SetAnimeBlink(actor->anime->handle, 2);
    }
    SlgMoveAnime(actor->anime->handle, pos);
    SlgSetAnimePos(actor->anime, pos);
    return;
  case 2:
    if (anime->wait > frames) {
      SlgMoveAnime(anime->handle, pos);
      if ((*(unsigned char*)&actor->anime->wait & 1) != 0)   /* (blinks: drawn on odd frames left) */
        SlgSetAnimePos(actor->anime, pos);
    } else {
      anime->userState += 1;
    }
    return;
  case 3:
    g_playerDeaths = g_playerDeaths + 1;
    actor->step = 0xff;
    actor->flags = 0;
    actor->state = 0;
    SlgTakeActorOffCell(actor);
    if (actor->character == 0) {
      D_00AEAF00 = 1;
    }
    SlgFreeAnime(actor->anime);
    actor->anime = 0;
    if (actor->effect != 0) {
      SlgFreeAnime(actor->effect);
      actor->effect = 0;
    }
  }
}

/* func_00482600 was a jump table of the function before it, not a function */

/* func_00482610 was a jump table of the function before it, not a function */

/* The death's task of a Flower Division unit: draw the wreck's two halves at the actor's last place until both
   animations end, then free them and the resource and end. */
void ActPlayerDeadTask(SlgTask* task) {
    int SlgPlayAnime(...), SlgMoveAnime(...), SlgSetAnimePos(...), IsAnimeFinished(...), SlgFreeAnime(...),
        SlgReleaseImages(...), SlgEndTask(...);
    int pos[2];
    DeathEffect* data = (DeathEffect*)task->data[0];
    pos[0] = data->x + (g_slgState.scrollX + 320) * -65536;
    pos[1] = data->y + (g_slgState.scrollY + 216) * -65536 - data->height;
    SlgAnime* front = (SlgAnime*)task->data[1];
    if (!front->handle) SlgPlayAnime(data->resource, front->bank, front, 4);
    SlgAnime* back = (SlgAnime*)task->data[2];
    if (!back->handle) SlgPlayAnime(data->resource, back->bank, back, 4);
    SlgMoveAnime(((SlgAnime*)task->data[1])->handle, pos);
    SlgMoveAnime(((SlgAnime*)task->data[2])->handle, pos);
    SlgSetAnimePos(task->data[1], pos);
    SlgSetAnimePos(task->data[2], pos);
    if (IsAnimeFinished(((SlgAnime*)task->data[1])->handle)) {
        if (IsAnimeFinished(((SlgAnime*)task->data[2])->handle)) {
            SlgFreeAnime(task->data[1]);
            task->data[1] = 0;
            SlgFreeAnime(task->data[2]);
            task->data[2] = 0;
            SlgReleaseImages(&((DeathEffect*)task->data[0])->resource);
            SlgEndTask(task);
        }
    }
}

void ActWakijiDeadTask(SlgTask*);
/* A Wakiji's death ("ActWakijiDead:%d:%d", the Black Demon Society's foot soldiers): the same, its two halves in
   ActWakijiDeadTask's task. */
void ActWakijiDead(SlgActor* actor, int* pos)
{
  SlgAnime* anime;
  int frames;
  SlgAnime* front;
  SlgAnime* back;
  DeathEffect* data;
  SlgTask* task;
  int ok;
  int resource;
  char unused[12];
  int now;
  char name[256];
  int GetGameTime(...);
  int SlgAllocAnime(...);
  int SlgFreeAnime(...);
  int SlgAlloc(...);
  int SlgStartTask(...);
  void GeneralManeger();
  int SlgIsTaskAlive(...);
  int SlgFree(...);
  int SlgSetUpAnime(...);
  int SlgLoadUnitImages(...);
  int SlgMoveAnime(...);
  int SlgSetAnimePos(...);
  int SlgRestartActorAnime(...);
  int SetAnimeBlink(...);
  int SlgTakeActorOffCell(...);

  now = GetGameTime();
  anime = actor->anime;
  frames = now >= anime->userStartTime ? now - anime->userStartTime : now - anime->userStartTime;
  frames = frames * 60 / 1000;
  switch (anime->userState) {
  case 0: {
    front = (SlgAnime*)SlgAllocAnime();
    if (front == 0) {
      actor->anime->userState = 2;
      return;
    }
    back = (SlgAnime*)SlgAllocAnime();
    if (back == 0) {
      SlgFreeAnime(front);
      actor->anime->userState = 2;
      return;
    }
    data = (DeathEffect*)SlgAlloc(0x1c);
    if (data == 0) {
      SlgFreeAnime(front);
      SlgFreeAnime(back);
      actor->anime->userState = 2;
      return;
    }
    wsprintfA(name, "ActWakijiDead:%d:%d", (unsigned char)actor->kind, (int)g_enemyDeaths);
    task = (SlgTask*)SlgStartTask(GeneralManeger, ActWakijiDeadTask, name);
    ok = SlgIsTaskAlive(task);
    if (ok == 0) {
      SlgFreeAnime(front);
      SlgFreeAnime(back);
      SlgFree(data);
      actor->anime->userState = 2;
      return;
    }
    SlgSetUpAnime(front, 0, 0, unused); SlgSetUpAnime(back, 1, 0, unused);
    {
    short zero = 0;
    short size = 0x520;
    front->depth = actor->anime->depth - 1;
    front->field_1E = actor->anime->field_1E;
    front->field_2E = zero;
    front->flags = (char)zero;
    front->field_20 = size;
    back->depth = actor->anime->depth + 1;
    back->field_1E = actor->anime->field_1E;
    back->field_2E = zero;
    back->flags = (char)zero;
    back->field_20 = size;
    data->x = actor->x;
    data->y = actor->y;
    data->height = actor->height;
    data->wait = 0x32;
    task->data[1] = front;
    task->data[2] = back;
    task->data[0] = data;
    data->step = zero;
    }
    resource = SlgLoadUnitImages(actor->unitType, 0x15);
    ((DeathEffect*)task->data[0])->resource = resource;
    actor->anime->wait = 0x3c;
    actor->anime->userState = actor->anime->userState + 1;
    actor->anime->userStartTime = now;
    SlgMoveAnime(actor->anime->handle, pos);
    SlgSetAnimePos(actor->anime, pos);
    return;
  }
  case 1:
    if (anime->wait <= frames) {
      anime->wait = 0x3c;
      actor->anime->userState = actor->anime->userState + 1;
      actor->anime->userStartTime = now;
      actor->anime->flags = 0;
      SlgRestartActorAnime(actor, 4);
      SetAnimeBlink(actor->anime->handle, 2);
    }
    SlgMoveAnime(actor->anime->handle, pos);
    SlgSetAnimePos(actor->anime, pos);
    return;
  case 2:
    if (anime->wait <= frames) {
      anime->userState += 1;
    }
    SlgMoveAnime(actor->anime->handle, pos);
    if ((*(unsigned char*)&actor->anime->wait & 1) != 0)
      SlgSetAnimePos(actor->anime, pos);
    return;
  case 3:
    g_enemyDeaths = g_enemyDeaths + 1;
    actor->step = 0xff;
    actor->flags = 0;
    actor->state = 0;
    SlgTakeActorOffCell(actor);
    SlgFreeAnime(actor->anime);
    actor->anime = 0;
    if (actor->effect != 0) {
      SlgFreeAnime(actor->effect);
      actor->effect = 0;
    }
  }
}

/* The Wakiji's death's task: the two halves, then after the wait (50 frames) both flipped for 50 more; then the
   end. */
void ActWakijiDeadTask(SlgTask* task) {
    int SlgPlayAnime(...), SlgMoveAnime(...), SlgSetAnimePos(...), SlgFreeAnime(...), SlgReleaseImages(...),
        SlgEndTask(...);
    int pos[2];
    DeathEffect* data = (DeathEffect*)task->data[0];
    pos[0] = data->x + (g_slgState.scrollX + 320) * -65536;
    pos[1] = data->y + (g_slgState.scrollY + 216) * -65536 - data->height;
    SlgMoveAnime(((SlgAnime*)task->data[1])->handle, pos);
    SlgMoveAnime(((SlgAnime*)task->data[2])->handle, pos);
    SlgSetAnimePos(task->data[1], pos);
    SlgSetAnimePos(task->data[2], pos);
    switch (data->step) {
    case 0:
        {
            SlgAnime* back = (SlgAnime*)task->data[2];
            back->x = pos[0];
            back->y = pos[1];
        }
        {
            SlgAnime* back = (SlgAnime*)task->data[2];
            SlgAnime* front = (SlgAnime*)task->data[1];
            front->x = back->x;
            front->y = back->y;
        }
        {
            SlgAnime* front = (SlgAnime*)task->data[1];
            if (!front->handle) SlgPlayAnime(data->resource, front->bank, front, 4);
        }
        {
            SlgAnime* back = (SlgAnime*)task->data[2];
            if (!back->handle) SlgPlayAnime(data->resource, back->bank, back, 4);
        }
        if (data->wait <= task->frames) {
            ((SlgAnime*)task->data[1])->flip = 16;
            ((SlgAnime*)task->data[2])->flip = 16;
            data->wait = 0x32;
            task->startTime = task->now;
            ++data->step;
        }
        break;
    case 1:
        if (data->wait <= task->frames) {
            SlgFreeAnime(task->data[1]);
            task->data[1] = 0;
            SlgFreeAnime(task->data[2]);
            task->data[2] = 0;
            SlgReleaseImages(&((DeathEffect*)task->data[0])->resource);
            SlgEndTask(task);
        }
        break;
    }
}

void ActKoumaDead(SlgActor* actor, int* pos)
{
  SlgAnime* anime;
  int frames;
  SlgAnime* front;
  SlgAnime* back;
  DeathEffect* data;
  SlgTask* task;
  int ok;
  int resource;
  char unused[12];
  int now;
  char name[256];
  int GetGameTime(...);
  int SlgAllocAnime(...);
  int SlgFreeAnime(...);
  int SlgAlloc(...);
  int SlgStartTask(...);
  void GeneralManeger();
  int SlgIsTaskAlive(...);
  int SlgFree(...);
  int SlgSetUpAnime(...);
  int SlgLoadUnitImages(...);
  int SlgMoveAnime(...);
  int SlgSetAnimePos(...);
  int IsButtonHeld(...);
  int StopAnime(...);
  int SlgTakeActorOffCell(...);
  void ActKoumaDeadTask(SlgTask*);

  now = GetGameTime();
  anime = actor->anime;
  frames = now >= anime->userStartTime ? now - anime->userStartTime : now - anime->userStartTime;
  frames = frames * 60 / 1000;
  switch (anime->userState) {
  case 0: {
    front = (SlgAnime*)SlgAllocAnime();
    if (front == 0) {
      actor->anime->userState = 3;
      return;
    }
    back = (SlgAnime*)SlgAllocAnime();
    if (back == 0) {
      SlgFreeAnime(front);
      actor->anime->userState = 3;
      return;
    }
    data = (DeathEffect*)SlgAlloc(0x1c);
    if (data == 0) {
      SlgFreeAnime(front);
      SlgFreeAnime(back);
      actor->anime->userState = 3;
      return;
    }
    wsprintfA(name, "ActKoumaDead:%d:%d", (unsigned char)actor->kind, (int)g_enemyDeaths);
    task = (SlgTask*)SlgStartTask(GeneralManeger, ActKoumaDeadTask, name);
    ok = SlgIsTaskAlive(task);
    if (ok == 0) {
      SlgFreeAnime(front);
      SlgFreeAnime(back);
      SlgFree(data);
      actor->anime->userState = 3;
      return;
    }
    SlgSetUpAnime(front, 0, 0, unused);
    switch ((unsigned char)actor->facing) {
    case 1: case 2: SlgSetUpAnime(back, 1, 0, unused); break;
    case 0: case 3: SlgSetUpAnime(back, 2, 0, unused); break;
    }
    {
    short zero = 0;
    short size = 0x520;
    front->depth = actor->anime->depth - 2;
    front->field_1E = actor->anime->field_1E;
    front->field_2E = zero;
    front->flags = 1;
    front->field_20 = size;
    front->flip = actor->anime->flip;
    back->depth = actor->anime->depth - 1;
    back->field_1E = actor->anime->field_1E;
    back->field_2E = zero;
    back->flags = (unsigned char)zero;
    back->field_20 = size;
    back->flip = actor->anime->flip;
    task->data[1] = front;
    task->data[2] = back;
    task->data[0] = data;
    data->step = zero;
    }
    resource = SlgLoadUnitImages(actor->unitType, 0x15);
    ((DeathEffect*)task->data[0])->resource = resource;
    data->x = actor->x;
    data->y = actor->y;
    data->height = actor->height;
    actor->anime->wait = 0x3c;
    actor->anime->userState = actor->anime->userState + 1;
    actor->anime->userStartTime = now;
    SlgMoveAnime(actor->anime->handle, pos);
    SlgSetAnimePos(actor->anime, pos);
    return;
  }
  case 1:
    if (anime->wait <= frames) {
      anime->wait = 0x3c;
      if (IsButtonHeld(2) != 0) {
        actor->anime->wait = actor->anime->wait / 4;
      }
      actor->anime->userState = actor->anime->userState + 1;
      actor->anime->userStartTime = now;
      StopAnime(&actor->anime->handle);
    }
    SlgMoveAnime(actor->anime->handle, pos);
    SlgSetAnimePos(actor->anime, pos);
    return;
  case 2:
    if (anime->wait <= frames) {
      anime->userState += 1;
    }
    return;
  case 3:
    g_enemyDeaths = g_enemyDeaths + 1;
    actor->step = 0xff;
    actor->flags = 0;
    actor->state = 0;
    SlgTakeActorOffCell(actor);
    SlgFreeAnime(actor->anime);
    actor->anime = 0;
    if (actor->effect != 0) {
      SlgFreeAnime(actor->effect);
      actor->effect = 0;
    }
  }
}

/* The Kouma's death's task: step 0, the wreck (front) until its animation ends; then both play, the fall (back)
   scaled by (3/4)^n and (8/7)^n each frame until it is twice as tall; the end when the wreck's ends. */
void ActKoumaDeadTask(SlgTask* task) {
    int SlgMoveAnime(...), SlgSetAnimePos(...), SlgScaleAnime(...), StopAnime(...), IsAnimeFinished(...),
        SlgFreeAnime(...), SlgReleaseImages(...), SlgEndTask(...), SlgPlayAnime(...);
    unsigned int x = g_slgState.scrollX + 320, y = g_slgState.scrollY + 216;
    DeathEffect* data = (DeathEffect*)task->data[0];
    int pos[2];
    pos[0] = data->x - (x * 65536u);
    pos[1] = data->y - (y * 65536u) - data->height;
    switch (data->step) {
    case 1:
        SlgMoveAnime(((SlgAnime*)task->data[1])->handle, pos);
        SlgSetAnimePos(task->data[1], pos);
        if (data->scaleY < 0x20000) {
            SlgMoveAnime(((SlgAnime*)task->data[2])->handle, pos);
            SlgScaleAnime(((SlgAnime*)task->data[2])->handle, &data->scaleX);
            data->scaleX = (int)(pow(3.0, (double)task->frames) * 65536.0 / pow(4.0, (double)task->frames));
            data->scaleY = (int)(pow(8.0, (double)task->frames) * 65536.0 / pow(7.0, (double)task->frames));
        } else StopAnime(&((SlgAnime*)task->data[2])->handle);
        if (IsAnimeFinished(((SlgAnime*)task->data[1])->handle)) {
            SlgFreeAnime(task->data[1]);
            task->data[1] = 0;
            SlgFreeAnime(task->data[2]);
            task->data[2] = 0;
            SlgReleaseImages(&((DeathEffect*)task->data[0])->resource);
            SlgEndTask(task);
        }
        break;
    case 0:
        SlgAnime* front = (SlgAnime*)task->data[1];
        if (!front->handle) SlgPlayAnime(data->resource, front->bank, front, 4);
        SlgMoveAnime(((SlgAnime*)task->data[1])->handle, pos);
        SlgSetAnimePos(task->data[1], pos);
        if (IsAnimeFinished(((SlgAnime*)task->data[1])->handle)) {
            struct Pt { int x, y; };
            *(Pt*)&((SlgAnime*)task->data[2])->x = *(Pt*)pos;
            *(Pt*)&((SlgAnime*)task->data[1])->x = *(Pt*)&((SlgAnime*)task->data[2])->x;
            SlgPlayAnime(data->resource, ((SlgAnime*)task->data[1])->bank, task->data[1], 4);
            SlgPlayAnime(data->resource, ((SlgAnime*)task->data[2])->bank, task->data[2], 4);
            ++data->step;
            data->scaleY = 65536;
            data->scaleX = 65536;
            ((SlgAnime*)task->data[1])->timer ^= 128;
            task->startTime = task->now;
        }
        break;
    }
}


struct Position4834E0 { int x, y; };
void ActMapObjDeadTask(SlgTask*);

/* A map object's death (state 15 of the map objects, "ActMapObjDead:%d:%d"): its wreck's animation (by its unit
   type) in ActMapObjDeadTask's task, then it is taken off the map. */
void ActMapObjDead(SlgActor* actor, int* pos) {
    int GetGameTime(...), SlgTakeActorOffCell(...), SlgFreeAnime(...), SlgMoveAnime(...), SlgSetAnimePos(...),
        SlgAllocAnime(...), SlgAlloc(...), SlgStartTask(...), SlgIsTaskAlive(...), SlgFree(...),
        SlgSetUpAnime(...), SlgLoadUnitImages(...), GeneralManeger(...);
    int z = 0;
    int now = GetGameTime();
    SlgAnime* anime = actor->anime;
    int elapsed = now >= anime->userStartTime ? now - anime->userStartTime : now - anime->userStartTime;
    int frames = elapsed * 60 / 1000;
    char unused[12];
    char name[256];
    DeathEffect* data;
    SlgTask* task;
    int bank;
    switch (anime->userState) {
    case 2:
        ++g_mapObjDeaths;
        actor->step = 0xff;
        actor->flags = z;
        actor->state = z;
        SlgTakeActorOffCell(actor);
        SlgFreeAnime(actor->anime);
        *(int*)&actor->anime = z;
        if (*(int*)&actor->effect != z) {
            SlgFreeAnime(actor->effect);
            *(int*)&actor->effect = z;
        }
        return;
    case 1:
        SlgMoveAnime(actor->anime->handle, pos);
        SlgSetAnimePos(actor->anime, pos);
        if (actor->anime->wait <= frames) actor->anime->userState += 1;
        return;
    case 0:
        anime = (SlgAnime*)SlgAllocAnime();
        if ((int)anime == z) {
            actor->anime->userState = 2;
            return;
        }
        data = (DeathEffect*)SlgAlloc(0x1c);
        if ((int)data == z) {
            SlgFreeAnime(anime);
            actor->anime->userState = 2;
            return;
        }
        wsprintfA(name, "ActMapObjDead:%d:%d", (unsigned char)actor->kind, g_mapObjDeaths);
        task = (SlgTask*)SlgStartTask(&GeneralManeger, &ActMapObjDeadTask, name);
        if (!SlgIsTaskAlive(task)) {
            SlgFreeAnime(anime);
            SlgFree(data);
            actor->anime->userState = 2;
            return;
        }
        switch (actor->unitType) {
        case 0x29: case 0x2e: bank = 1; actor->anime->wait = 0x1e; break;
        case 0x2b: bank = 2; actor->anime->wait = 0x28; break;
        default: bank = 0; actor->anime->wait = 0x28; break;
        }
        SlgSetUpAnime(anime, bank, 0, unused);
        anime->depth = actor->anime->depth - 4;
        anime->field_1E = actor->anime->field_1E;
        anime->field_2E = 0;
        anime->flags = 1;
        anime->field_20 = 0x5c0;
        data->x = actor->x;
        data->y = actor->y;
        data->height = actor->height;
        task->data[1] = anime;
        task->data[0] = data;
        data->step = 0;
        ((DeathEffect*)task->data[0])->resource = SlgLoadUnitImages(actor->unitType, 0x15);
        actor->anime->userState += 1;
        actor->anime->userStartTime = now;
        SlgMoveAnime(actor->anime->handle, pos);
        SlgSetAnimePos(actor->anime, pos);
        return;
    }
}

/* A map object's death's task: its wreck's animation, then the end. */
void ActMapObjDeadTask(SlgTask* task) {
    int SlgPlayAnime(...), SlgMoveAnime(...), SlgSetAnimePos(...), IsAnimeFinished(...), SlgFreeAnime(...),
        SlgReleaseImages(...), SlgEndTask(...);
    int pos[2];
    DeathEffect* data = (DeathEffect*)task->data[0];
    pos[0] = data->x + (g_slgState.scrollX + 320) * -65536;
    pos[1] = data->y + (g_slgState.scrollY + 216) * -65536 - data->height;
    SlgAnime* wreck = (SlgAnime*)task->data[1];
    if (!wreck->handle) SlgPlayAnime(data->resource, wreck->bank, wreck, 4);
    SlgMoveAnime(((SlgAnime*)task->data[1])->handle, pos);
    SlgSetAnimePos(task->data[1], pos);
    if (IsAnimeFinished(((SlgAnime*)task->data[1])->handle)) {
        SlgFreeAnime(task->data[1]);
        task->data[1] = 0;
        SlgReleaseImages(&((DeathEffect*)task->data[0])->resource);
        SlgEndTask(task);
    }
}

/* (Re)make the actor's smoke (g_actorSmoke, by its kind): an animation object by its facing, one below it. */
void StartActorSmoke(SlgActor* actor) {
    int SlgFreeAnime(...);
    int SlgNewAnime(short, short, int);
    short bank = D_00545AF0[(unsigned char)actor->facing * 2], flip = (D_00545AF0 + 1)[(unsigned char)actor->facing * 2];
    if (g_actorSmoke[(unsigned char)actor->kind]) {
        SlgFreeAnime(g_actorSmoke[(unsigned char)actor->kind]);
        g_actorSmoke[(unsigned char)actor->kind] = 0;
    }
#define SMOKE g_actorSmoke[(unsigned char)actor->kind]
    SMOKE = (SlgAnime*)SlgNewAnime(bank, flip, 0);
    SMOKE->flip = actor->anime->flip;
    SMOKE->field_1E = actor->anime->field_1E;
    SMOKE->depth = actor->anime->depth - 1;
    SMOKE->field_2E = 0;
    SMOKE->flags = 1;
    SMOKE->field_20 = 0x5f0;
    *(Position4834E0*)&SMOKE->x = *(Position4834E0*)&actor->x;
    SMOKE->userState = 0;
    SMOKE->handle = 0;
    SMOKE->wait = 0;
}

/* The smoke over a badly hurt unit (life at most a fifth): play it (D_00AE8C7C's), wait a random time (none in
   state 8), again. 0 if the unit isn't hurt that badly. */
int RunActorSmoke(SlgActor* actor, int* pos) {
    int GetGameTime(...), SlgPlayAnime(...), SlgPlayAnimeOnce(...), SlgMoveAnime(...), func_00481370(...),
        SlgRand(...);
    extern int D_00AE8C7C;
    int now = GetGameTime();
    if (actor->unit.hp > actor->unit.maxHp / 5) return 0;
    if (!(*(unsigned char*)&actor->flags & 8)) {
        switch (SMOKE->userState) {
        case 0:
            if (!SMOKE->handle && !SMOKE->wait) {
                SlgPlayAnime(D_00AE8C7C, SMOKE->bank, SMOKE, 4);
                SlgPlayAnimeOnce(&SMOKE->handle);
                SMOKE->wait = 1;
            }
            SlgMoveAnime(SMOKE->handle, pos);
            func_00481370(SMOKE, pos);
            if (!SMOKE->handle) {
                if (actor->state == 8) SMOKE->wait = 0;
                else SMOKE->wait = (SlgRand() >> 3) & 0x1f0;
                SMOKE->userStartTime = now;
                SMOKE->userState = 1;
            }
            break;
        case 1:
            int start = SMOKE->userStartTime;
            int elapsed = now >= start ? now - start : now - start;
            if (SMOKE->wait <= elapsed * 60 / 1000) {
                ((void (*)(SlgActor*, int*))StartActorSmoke)(actor, pos);
                return 1;
            }
            break;
        }
    }
    return 1;
}
#undef SMOKE
