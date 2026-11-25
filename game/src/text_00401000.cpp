/* 161 functions from 0x00401000 to 0x00405390: the handles' table and its tasks (CDdrawAnime: the timers, the animations, the bustups, the eye blinks, the talk animations, the moves, the fades; its global object's initialiser at 0x401000 first). */
#include "common.h"
#include <stdlib.h>
#include "window.h"   /* (here, before anime.h: StartCrossFadeTask depends on the number of names in front of it, see anime.h's CrossFadeData) */
#include <windows.h>
#include <string.h>
#include <ddraw.h>
#include "math.h"
#include "anime.h"
#include "sprite.h"
#include "trace.h"


/* The handles' table's data, in the order the game has it (.bss from 0x551268; its .data is its strings, its
   .rdata the tasks' vtables and the numbers of TurnAnime). */

HandleEntry g_handles[512] = {0}; /* the handles' table (anime.h) */
int g_freeHandles[512] = {0}; /* the free entries' indexes (a stack, g_freeHandleCount its count; read 1-based) */
PlayNode* g_playlist = 0; /* the running tasks' handles */
void (*g_animeCommandHook)(short) = 0; /* SetAnimeCommandHook: given an animation's command frames */
int g_textPause = 0;
unsigned short g_pauseChars[10] = {0}; /* Shift-JIS punctuation (as little-endian shorts: 0x4181 is "\201A") a text
                                          pauses the mouth at (PutTextChar); the 10th only ends the list */
int g_freeHandleCount = 0;
int D_00552A8C[3] = {0}; /* (nothing refers to it by its address) */
unsigned int GetInputHeld();
int SetRedraw(int,int);
void func_00401000();
void func_00401010();
void func_00401070();
void func_00401080();


int DrawWave(RECT r,int phase,int step,int amplitude,int period,int id);
int ShowAnime(int a);
void RedrawAnime(AnimeDesc* p,int update);


#pragma data_seg(".CRT$XCU")
void (*D_00529004)() = func_00401000;
#pragma data_seg()



/* The runtime calls func_00401000 at startup: the initialiser of the handles' table's global object
   (func_00401010 builds it, func_00401070 registers its destructor, func_00401080, with atexit). As for the debug
   menu's (text_0040D410), the compiler's four functions are written out as functions and their entry in the
   initialisers' list too. */



void func_00401000() { func_00401010(); func_00401070(); }
void func_00401010() {
    g_pauseChars[0]=0x4181; g_playlist=0; g_animeCommandHook=0;
    g_pauseChars[1]=0x4281; g_pauseChars[2]=0x6381; g_pauseChars[3]=0x4881; g_pauseChars[4]=0x4981; g_pauseChars[5]=0xac81; g_pauseChars[6]=0xb881; g_pauseChars[7]=0x7781; g_pauseChars[8]=0x7881;
}
void func_00401070() { atexit((void (__cdecl*)(void))func_00401080); }
void func_00401080() { EndAllHandles(); }

/* Every entry free, its handle its index + 1. */
void InitHandles(void) {
int i;
for (i=0; i<512; i++) { g_freeHandles[i]=i; g_handles[i].index=(short)(i+1); }
g_freeHandleCount=512;
}

/* Deletes the task (and its data) and frees the entry. */
void FreeHandle(unsigned int handle) {
unsigned int i=(handle&65535)-1;
if(i<512 && g_handles[i].handle==handle && g_handles[i].task) {
delete g_handles[i].task;
g_handles[i].task=0;
g_freeHandles[g_freeHandleCount++]=i;
}
}

/* The handle's task; 0 if the handle is stale. */
HandleTask* GetHandleTask(unsigned int handle) { unsigned int i=(handle&65535)-1; if(i<512 && g_handles[i].handle==handle) return g_handles[i].task; return 0; }

int AddToPlaylist(int handle) { PlayNode* node=(PlayNode*)::operator new(8); if(node) { node->next=0; node->handle=handle; } else node=0; node->next=g_playlist; g_playlist=node; return 1; }

/* a jump through a table found from the return address (the code that calls this pushes its return address as the table's base) */
__declspec(naked) void func_00401183(void (**target)())
{
__asm {
  /* mov eax, 0x8b */
  _emit 0xb8
  _emit 0x8b
  _emit 0x00
  _emit 0x00
  _emit 0x00
  /* pop ecx */
  _emit 0x59
  /* lea eax, [eax + ecx] */
  _emit 0x8d
  _emit 0x04
  _emit 0x08
  /* mov eax, dword ptr [eax] */
  _emit 0x8b
  _emit 0x00
  /* jmp eax */
  _emit 0xff
  _emit 0xe0
}
}

int RemoveFromPlaylist(unsigned int handle) { PlayNode** link=&g_playlist; while (*link) { if ((*link)->handle==handle) { *link=(*link)->next; return 1; } link=&(*link)->next; } return 0; }
int EndHandle(unsigned int handle) { if(RemoveFromPlaylist(handle)) { FreeHandle(handle); return 1; } return 0; }

/* Ends the task whose handle *handle holds, and clears it. */
int EndHandleVar(int *handle)
{
  int h = *handle;
  *handle = 0;
  if (h != 0) {
    return EndHandle(h);
  }
  return 0;
}

int EndAllHandles(void)
{
  while (g_playlist != 0) {
    EndHandle(g_playlist->handle);
  }
  return 1;
}

int DumpPlaylist(void) { DebugTrace0("CDdrawAnime::Enum Anime Playlist\n"); int i=0; for(PlayNode* node=g_playlist;node;node=node->next) { HandleTask* task=GetHandleTask(node->handle); DebugTrace2("\tNo%3d Commnad:%.02d ",i,task->kind); DebugTrace1("Next:%.08x ",node->next); DebugTrace2("Param:%.08x Data:%.08x\n",task->object,task->buffer); ++i; } DebugTrace0("CDdrawAnime::Enum Anime Playlist End.\n"); return 1; }

/* Once a frame: each running task's Run function by its kind, with the time; the tasks that are over end. */
int RunPlaylist(int arg) {
 int RunEyeBlink(...);
int RunRandomBlink(...);
int RunTalkAnime(...);
int RunText(...);
int RunCrossFade(...);
int RunWindowMotion(...);
int RunSpriteMotion(...);
int RunPlaneScroll(...);
int RunMotion(...);
int RunScreenFade(...);
int RunAnime(...);
int RunWave(...);
 PlayNode* node=g_playlist;
 if (node) do {
 PlayNode* next=node->next;
 HandleTask* entry=GetHandleTask(node->handle);
 if (!entry->paused) {
 switch((unsigned)entry->kind) {
 case HANDLE_OVER: if (entry->callback) ((void (__cdecl *)(int))entry->callback)(entry->argument);
 EndHandle(node->handle);break;
 case 4:RunEyeBlink(entry,arg);break;
case 5:RunRandomBlink(entry,arg);break;
case 6:RunTalkAnime(entry,arg);break;
case 7:RunText(entry,arg);break;
case 8:RunCrossFade(entry,arg);break;
case 9:RunWindowMotion(entry,arg);break;
case 10:RunSpriteMotion(entry,arg);break;
case 11:RunPlaneScroll(entry,arg);break;
case 14:RunMotion(entry,arg);break;
case 15:RunScreenFade(entry,arg);break;
case 12:RunAnime(entry,arg);break;
case 13:RunWave(entry,arg);break;
 }
 }
 node=next;
 } while(node);
 return 1;
}

/* After the surfaces were restored (RestoreSurfaces): kind 7's tasks draw again, the cross-fades start over. */
int PlaylistAfterRestore() {
int PutTextChar(TextData*,const char*);
PlayNode* node=g_playlist;
unsigned i=0;
if(node) do {
PlayNode* next=node->next;
HandleTask* entry=GetHandleTask(node->handle);
if(!entry->paused) {
switch(entry->kind) {
case HANDLE_TEXT: {   /* the text typed so far, again */
TextData *p=(TextData*)entry->object;
const char* text=(const char*)entry->buffer;
int x=p->x; unsigned n=p->pos; int y;
p->pos=0; y=p->y;p->x=p->x0;p->y=p->y0;
for(i=0;i<n;i+=2) {
if(!PutTextChar(p,text)) {EndHandle(node->handle);break;}
}
p->pos=n;p->x=x;p->y=y;
break;}
case HANDLE_CROSS_FADE: ((CrossFadeData*)entry->object)->phase=0;break;   /* (laid back from its first cell again) */
}}
node=next;
}while(node);
return 1;
}

void PauseHandle(unsigned int handle, int paused)
{
  HandleTask* task = GetHandleTask(handle);
  if (task != 0) {
    task->paused = paused;
  }
  return;
}

/* pushes ecx and eax and calls func_00401183, which jumps through the table after this call */
__declspec(naked) void func_004014E9(void)
{
__asm {
  /* push ecx */
  _emit 0x51
  /* push eax */
  _emit 0x50
  call func_00401183
}
}

int IsHandlePlaying(unsigned int handle) { if(GetHandleTask(handle)) { for(PlayNode* node=g_playlist;node;node=node->next) if (node->handle==handle) return 1; } return 0; }

/* What's called (with argument) when the task is over. */
void SetHandleCallback(unsigned int handle,int callback,int argument) {HandleTask* task=GetHandleTask(handle); if(task) {task->callback=callback; task->argument=argument;}}

void ClearHandleVar(int* handle);
/* When the task is over, *handle (the variable holding its handle) becomes 0. */
void SetHandleAutoClear(int* handle) {HandleTask* task=GetHandleTask(*handle); if(task) {task->callback=(int)ClearHandleVar; task->argument=(int)handle;}}

void ClearHandleVar(int* handle)
{
  *handle = 0;
  return;
}

/* not code: the 5 zeros after ClearHandleVar, which neither VC6's compiler (it pads with nops) nor its linker (int3)
   makes; they were written after the link */
__declspec(naked) void func_0040157B(void)
{
__asm {
  _emit 0x00
  _emit 0x00
  _emit 0x00
  _emit 0x00
  _emit 0x00
}
}




void RemoveSprBufVarChecked(void*);



unsigned int GetGameTime();


/* A timer: GetTimerElapsed gives the time since it started (or RestartTimer). */
int CreateTimer() {
int id=0;
if(g_freeHandleCount) {
id=g_freeHandles[--g_freeHandleCount];
HandleTask* task=new TimerTask;
g_handles[id].task=task; ++g_handles[id].uses; id=g_handles[id].handle;
if(id) { TimerData* data=new TimerData; data->start=GetGameTime(); GetHandleTask(id)->object=data; AddToPlaylist(id); }
}
return id;
}

TimerData::~TimerData() {}

/* The time since the timer started, in frames (60 a second) or ms; with end 1, the timer ends too. */
unsigned int GetTimerElapsed(int timer,int unit,int end) {
HandleTask* task=GetHandleTask(timer); if(!task) return -1;
TimerData* data=(TimerData*)task->object; unsigned int t=GetGameTime()-data->start; unsigned int value;
switch(unit) { case 0: value=t*60/1000; break; case 1: value=t; break; default: value=-1; }
if(end==1) task->kind=HANDLE_OVER;
return value;
}

void RestartTimer(int timer) { HandleTask* task=GetHandleTask(timer); if(task) { unsigned int t=GetGameTime(); ((TimerData*)task->object)->start=t; } }


BustupTask::~BustupTask() { RemoveSprBufVarChecked(&((BustupData*)object)->sprBuf); }

/* A bustup: its face (sprite) on plane, the eye blink and talk animation tasks raised over it. */
int StartBustup(int plane,int field_04,int width,int height,int sprite,int eyeBlink,int talkAnime) {
int id=0;
if(g_freeHandleCount){int k=g_freeHandles[--g_freeHandleCount];HandleTask* p=new BustupTask;
g_handles[k].task=p;++g_handles[k].uses;id=g_handles[k].handle;
if(id){BustupData* q=new BustupData;
q->field_04=field_04;q->width=width;q->height=height;q->sprite=sprite;q->eyeBlink=eyeBlink;q->talkAnime=talkAnime;
q->sprBuf=PutSprite("SetBustup",sprite,0,0,plane,1,0,0);
GetHandleTask(id)->object=q;AddToPlaylist(id);
RaiseSprBuf(((EyeBlinkData*)GetHandleTask(GetBustupEyeBlink(id))->object)->sprBuf);
RaiseSprBuf(((TalkAnimeData*)GetHandleTask(GetBustupTalkAnime(id))->object)->sprBuf);}
}return id;
}

BustupData::~BustupData() {}

BustupData* GetBustupData(int id) { HandleTask* p=GetHandleTask(id); if(p && p->kind==HANDLE_BUSTUP) return (BustupData*)p->object; return 0; }

int GetBustupEyeBlink(int id) { HandleTask* p=GetHandleTask(id); if(p && p->kind==HANDLE_BUSTUP) return ((BustupData*)p->object)->eyeBlink; return 0; }

int GetBustupTalkAnime(int id) { HandleTask* p=GetHandleTask(id); if(p && p->kind==HANDLE_BUSTUP) return ((BustupData*)p->object)->talkAnime; return 0; }

EyeBlinkTask::~EyeBlinkTask() { RemoveSprBufVarChecked(&((EyeBlinkData*)object)->sprBuf); }
RandomBlinkTask::~RandomBlinkTask() { RemoveSprBufVarChecked(&((RandomBlinkData*)object)->sprBuf); }


/* An eye blink on plane at x, y: the steps (cell, wait) shown in turn from firstStep; the caller's data object. */
int StartEyeBlink(int plane,EyeBlinkData* q,BlinkStep* steps,int x,int y,int firstStep,int* sprites) {
int id=0;
if(g_freeHandleCount){
int k=g_freeHandles[--g_freeHandleCount];HandleTask* p=new EyeBlinkTask;
g_handles[k].task=p;++g_handles[k].uses;id=g_handles[k].handle;
if(id){q->plane=plane;q->x=x;q->y=y;q->step=firstStep;q->firstStep=firstStep;q->wait=0;q->sprites=sprites;q->sprBuf=0;
q->sprBuf=PutSprite("SetEyeBlink",sprites[firstStep],0,0,plane,1,0,0);
p=GetHandleTask(id);p->object=q;p->buffer=steps;AddToPlaylist(id);}
}return id;
}

int RunEyeBlink(HandleTask*p,unsigned now) {
unsigned char RandomMixed();int NeedsRedraw(int);
EyeBlinkData*q=(EyeBlinkData*)p->object;BlinkStep*r=(BlinkStep*)p->buffer;
switch(p->state){
case 0:q->start=now;++p->state;break;
case 1:{unsigned start=q->start;unsigned elapsed=now>=start?now-start:now-start;
if(elapsed>=(q->wait&0x7fffffff)){
if((q->wait&0x80000000)&&RandomMixed()>3){q->start=now;return 1;}
int old=NeedsRedraw(q->plane);r+=q->step-q->firstStep;int*handle=&q->sprBuf;
if(*handle)RemoveSprBufVarChecked(handle);
*handle=PutSprite("ExeEyeBlink",q->sprites[r->cell],q->x,q->y,q->plane,1,0,0);
q->wait=r->wait;++q->step;if(q->step>q->lastStep+q->firstStep)q->step=q->firstStep;
SetRedraw(q->plane,old);SetRedraw(q->plane,1);q->start=now;return 1;}break;}
default:p->kind=HANDLE_OVER;return 1;
}return 1;
}

#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void StartRandomBlink(int a0, int a1, int a2, int a3, int a4, int a5) {
    int StartRandomBlinkEx(...);
    StartRandomBlinkEx(a0, 0, a1, a2, a3, a4, a5);
}
#pragma optimize("", on)

void func_00403F83(int,int);
/* pushes ecx and eax and calls func_00403F83, which jumps through the table after this call */
__declspec(naked) void __fastcall func_00401C69(int a,int b)
{
__asm {
  /* push ecx */
  _emit 0x51
  /* push eax */
  _emit 0x50
  call func_00403F83
}
}

/* A random blink: when the dice say so, the cells of steps (ending in 0) each wait ms; drawn into the target's
   sprite if there is one, else put on plane. */
int StartRandomBlinkEx(int plane,int* target,int* steps,int x,int y,unsigned wait,int* sprites) {
 int id=0;
 
 if(g_freeHandleCount){
 int k=g_freeHandles[--g_freeHandleCount];
 HandleTask* p=new RandomBlinkTask;
 g_handles[k].task=p;++g_handles[k].uses;id=g_handles[k].handle;
 if(id){RandomBlinkData* q=new RandomBlinkData;
 q->plane=plane;q->target=target;q->x=x;q->y=y;q->step=0;q->wait=wait;q->sprites=sprites;q->sprBuf=0;
 HandleTask* r=GetHandleTask(id);r->object=q;r->buffer=steps;AddToPlaylist(id);}
 }return id;
}



RandomBlinkData::~RandomBlinkData() {}

int RunRandomBlink(HandleTask*p,unsigned now) {
unsigned Random();
RandomBlinkData*q=(RandomBlinkData*)p->object;int*r=(int*)p->buffer;
if(p->paused==1){int*h=&q->sprBuf;if(*h){RemoveSprBufVar(h);return 1;}}
else switch(p->state){
case 0:if(Random()<256){q->start=now;++p->state;}break;
case 1:{unsigned start=q->start;unsigned elapsed=now>=start?now-start:now-start;if(elapsed>=q->wait){
r+=q->step;int*h=&q->sprBuf;if(*h)RemoveSprBufVar(h);
if(!q->target)*h=PutSprite("ExeRndBlink",q->sprites[*r],q->x,q->y,q->plane,1,2047,0);
else DrawSprite(q->sprites[*r],q->x,q->y,GetTexture(q->target[18])->surface,1);
++q->step;if(!*r){q->step=0;p->state=0;}
SetRedraw(14,1);q->start=now;return 1;
}break;}
default:p->kind=HANDLE_OVER;return 1;
}return 1;
}

void HideRandomBlink(int id) { HandleTask* p=GetHandleTask(id); if(p) { int* q=&((RandomBlinkData*)p->object)->sprBuf; if(*q) RemoveSprBufVar(q); } }

TalkAnimeTask::~TalkAnimeTask() { RemoveSprBufVarChecked(&((TalkAnimeData*)object)->sprBuf); }

/* A talk animation on plane at x, y, its mouth closed (baseCell); the caller's data object. */
int StartTalkAnime(int plane,TalkAnimeData* q,int x,int y,int baseCell,int* sprites) {
int id=0;
if(g_freeHandleCount){
int k=g_freeHandles[--g_freeHandleCount];HandleTask* p=new TalkAnimeTask;
g_handles[k].task=p;++g_handles[k].uses;id=g_handles[k].handle;
if(id){q->plane=plane;q->x=x;q->y=y;q->cell=baseCell;q->baseCell=baseCell;q->textPos=-1;q->interval=0;q->mode=0;q->clock=1;q->sprites=sprites;q->sprBuf=0;
q->sprBuf=PutSprite("SetTalkAnm",sprites[baseCell],0,0,plane,1,0,0);
p=GetHandleTask(id);p->object=q;AddToPlaylist(id);}
}return id;
}
int SetTalkAnimeMode(int id,int mode,int clock) { HandleTask* p=GetHandleTask(id); if(p && p->kind==HANDLE_TALK_ANIME) { TalkAnimeData* q=(TalkAnimeData*)p->object; q->mode=mode; q->clock=clock; return 1; } return 0; }

/* Each frame: the mouth's next shape, by its mode, when its interval is over (by its clock). */
int RunTalkAnime(HandleTask *p, unsigned now) {
unsigned char RandomMixed(); int VoiceGetPosition();
 
register TalkAnimeData *q = (TalkAnimeData*)p->object;
char *text = (char*)p->buffer;
unsigned len = lstrlen(text);
unsigned tick;
register unsigned v;
unsigned char c;
int *h;
switch (p->state) {
case 0:
  p->state = 1;
  break;
case 1:
  switch (q->mode) {
  case 0: {
    if (!q->cell) break;
    unsigned handle = q->sprBuf;
    h = &q->sprBuf;
    q->cell = q->baseCell;
    if (handle) RemoveSprBufVarChecked(h);
    *h = PutSprite("ExeTalkAnm1", q->sprites[q->cell], q->x, q->y, q->plane, 1, 0, 0);
    return 1; }
  case 2:
    if (text == 0) break;
    if (q->cell != q->baseCell) q->cell = q->baseCell;
    goto start;
  case 1:
    if (q->cell != q->baseCell) q->cell = q->baseCell;
  default:
  start:
    switch (q->clock) {
    case 0:
      q->textPos = 0; q->last = now; p->state++;
      return 1;
    case 1:
      if (VoiceGetPosition() == -1) break;
      q->last = 0; q->textPos = 0; p->state++;
      return 1;
    }
  }
  break;
case 2:
  if (q->mode) {
    switch (q->clock) {
    case 0:
      if ((now >= q->last ? now-q->last : now-q->last) < q->interval) goto end;
      q->last += q->interval;
      break;
    case 1:
      tick = VoiceGetPosition();
      if (tick == -1) { q->textPos = tick; p->state = 0; break; }
      if (tick - q->last < q->interval) goto end;
      q->last += q->interval;
      break;
    default:
      goto end;
    }
  }
  for (;;) {
    switch (q->mode) {
    case 0:
      p->state = 0; v = 0;
      break;
    case 1:
      if (!g_textPause) { v = RandomMixed() % 6; if (5 < v) v = 0; }
      else v = 0;
      q->interval = 100;
      break;
    case 2:
      do {
        if (q->textPos < len) c = text[q->textPos];
        else { c = 'n'; ::operator delete(p->buffer); p->buffer = 0; q->textPos = -1; p->state = 0; }
        q->textPos++;
        switch (c) {
        case '.': v = 99; break;
        case 'a': v = 1; q->interval = 100; break;
        case 'A': v = 1; q->interval = 50; break;
        case 'i': v = 2; q->interval = 100; break;
        case 'I': v = 2; q->interval = 50; break;
        case 'u': v = 3; q->interval = 100; break;
        case 'U': v = 3; q->interval = 50; break;
        case 'e': v = 4; q->interval = 100; break;
        case 'E': v = 4; q->interval = 50; break;
        case 'o': v = 5; q->interval = 100; break;
        case 'O': v = 5; q->interval = 50; break;
        case 'N': v = 0; q->interval = 50; break;
        case 'n': v = 0; q->interval = 100; break;
        }
      } while (v == 99);
      break;
    }
    v += q->baseCell;
    if (v == q->cell) goto end;
    q->cell = v;
    if (!p->state) break;
    switch (q->clock) {
    case 0: if ((now >= q->last ? now-q->last : now-q->last) >= q->interval) continue; break;
    case 1: if (tick - q->last >= q->interval) continue; break;
    }
    break;
  }
  h = &q->sprBuf;
  if (*h) RemoveSprBufVar(h);
  *h = PutSprite("ExeTalkAnm2", q->sprites[q->cell], q->x, q->y, q->plane, 1, 0, 0);
  SetRedraw(q->plane, 1);
  return 1;
}
end:
return 1;
}

/* (the debug menu's) Shows cell index (from its closed mouth), in mode 2. */
void PutTalkAnimeCell(int id,int index) { TalkAnimeData* p=(TalkAnimeData*)GetHandleTask(id)->object; p->mode=2; index+=p->baseCell; p->cell=index; DebugTrace1("Put Cell=%d\n",index); int* q=&p->sprBuf; if(*q) RemoveSprBufVar(q); *q=PutSprite("DebugTalkAnime",p->sprites[index],p->x,p->y,p->plane,1,0,0); SetRedraw(p->plane,1); }

/* data after the jump stubs, not code: the game's four bytes as they are */
__declspec(naked) void func_0040250B(void)
{
__asm {
  /* mov ah, 0x5a */
  _emit 0xb4
  _emit 0x5a
  /* bytes that do not decode */
  _emit 0x82
  _emit 0x66
  /* the zero after them (neither VC6's compiler nor its linker pads with zeros; written after the link) */
  _emit 0x00
}
}





int GetPlaneOrder(int);int GetFadePlane();void SetFadeAlpha(int);void SetFadeRect(RECT*);
int CreatePoolSurface(int,int);IDirectDrawSurface* GetPoolSurface(int);void FillSurfaceRect(IDirectDrawSurface*,RECT,int);void FreeHandle(int);void ReleasePoolSurface(int);void SetFadePlane(int);



int EndHandle(int);






/* A text typed out on surface from x, y (its lip timing after it, TextData), a character each wait ms. */
int StartText(int surface,int x,int y,char* text,int wait) {
 int id=0;
 if(g_freeHandleCount) {
 int i=g_freeHandles[--g_freeHandleCount];
 HandleTask* p=new TextTask;
 g_handles[i].task=p; ++g_handles[i].uses; id=g_handles[i].handle;
 if(id) {
 TextData* q=new TextData;
 q->x0=x;q->y0=y;q->x=x;q->y=y;q->pos=0;q->timingPos=0;q->wait=wait;q->surface=surface;
 HandleTask* r=GetHandleTask(id);r->object=q;r->buffer=text;AddToPlaylist(id);
 }
 }
 return id;
}


TextData::~TextData() {}

void EndText(int id) { EndHandle(id); }

/* The lip timing up to its next pause ('.'): its frames added to wait. */
void CountLipTiming(TextData* p,const unsigned char* s,unsigned int n) {
while(p->timingPos<n) { unsigned char c=s[p->timingPos]; if(c=='.') break;
switch(c) { case 'a': case 'e': case 'i': case 'n': case 'o': case 'u': p->wait+=6; break;
case 'A': case 'E': case 'I': case 'N': case 'O': case 'U': p->wait+=3; break; }
++p->timingPos;
} ++p->timingPos;
}

/* Draws the next (two-byte) character: 1 while there is more to do now, 0 at the text's end. g_textPause says
   whether it was punctuation (the talk animation's mouth stays shut). */
int PutTextChar(TextData* p,const char* text) {
 
int GetFont24(void); unsigned WindowDrawSpriteText(int,int,char*,int,int,int,unsigned,unsigned);
register const char* str=text;
int zero=0;
TextData* q=p;
while(1) { unsigned int pos=q->pos; if(pos>=(unsigned int)lstrlen(str))break;
union { short s; char b[3]; } buf; memset(buf.b,0,3);
pos+=2;
buf.s=*(short*)(str+pos-2);q->pos=pos;
if((unsigned short)*(volatile char*)buf.b==0xffff)return 1;
g_textPause=zero;
for(short* t=(short*)g_pauseChars;(int)t<(int)(short*)&g_pauseChars[9];t++) if(buf.s==*t){g_textPause=1;break;}
unsigned int result=WindowDrawSpriteText(q->surface,zero,buf.b,q->x,q->y,Port_MessageFont(GetFont24(),str),0xf0f0f,0xc0c0c0);   /* PORT: -english, an English text has a font of its own */
if(result&65535){q->x+=result&65535;return 1;}q->x=zero;q->y+=result>>16;
}
return 0;}

unsigned int GetInputHeld();

int RunText(HandleTask* p,unsigned int now) {
 const char* text=(const char*)p->buffer; TextData* q=(TextData*)p->object;
 const char* timing=text+((int (__stdcall*)(const char*))lstrlen)(text)+2;
 int length=((int (__stdcall*)(const char*))lstrlen)(timing);
 switch(p->state) {
 case 0: p->state=1; break;
 case 1:
 if(((int (__stdcall*)(const char*))lstrlen)(timing)>0) {
 q->wait=0;q->timingPos=0;CountLipTiming(q,(const unsigned char*)timing,length);
 if(q->wait>0)--q->wait;
 q->wait=q->wait*1000/60;
 }
 q->start=now;++p->state;return 1;
 case 2:
 for(;;) { unsigned int start=q->start; unsigned int elapsed=now>=start?now-start:now-start;
 if(elapsed<=q->wait)break;
 q->start=start+q->wait;
 if(((int (__stdcall*)(const char*))lstrlen)(timing)>0) {q->wait=0;CountLipTiming(q,(const unsigned char*)timing,length);q->wait=q->wait*1000/60;}
 /* buttons 2 or 4 held: the rest at once */
 if((GetInputHeld()&2)||(GetInputHeld()&4))q->wait=-1;
 do {if(!PutTextChar(q,text)){p->kind=HANDLE_OVER;return 1;}}while(q->wait==-1);
 }break;
 default:p->kind=HANDLE_OVER;return 1;
 }return 1;
}

/* The text task's text: a copy of str. */
int SetTextString(int id,const char* str) {
HandleTask* p=GetHandleTask(id); if(!p) return 1;
if(p->buffer) ::operator delete(p->buffer);
unsigned int size=lstrlen(str)+1;
void* buffer=::operator new(size); memset(buffer,0,size); memcpy(buffer,str,lstrlen(str)); p->buffer=buffer; return 1;
}

/* a wave (kind 13): the rect of a plane drawn with its rows shifted back and forth (DrawWave), a phase further
   each interval ms */
int StartWave(int left,int top,int right,int bottom,unsigned phase,int step,int amplitude,unsigned period,int plane,unsigned interval) {
 int id=0;
 if(g_freeHandleCount) {
 int k=g_freeHandles[--g_freeHandleCount];
 HandleTask* p=new WaveTask;
 g_handles[k].task=p; ++g_handles[k].uses; id=g_handles[k].handle;
 if(id) {
 WaveData* q=new WaveData;
 SetRect(&q->rect,left,top,right,bottom);
 q->phase=phase;q->step=step;q->amplitude=amplitude;q->period=period;q->plane=plane;q->interval=interval;
 GetHandleTask(id)->object=q;AddToPlaylist(id);
 }
 } return id;
}


WaveData::~WaveData() {}

int RunWave(HandleTask* p,unsigned int now) {
int NeedsRedraw(int),SetRedraw(int,int);
WaveData* q=(WaveData*)p->object;
switch(p->state) {
case 0: q->start=now; ++p->state; break;
case 1: { unsigned int start=q->start; if((now>=start?now-start:now-start)>=q->interval) {
if(++q->phase>=q->period*4)q->phase=0;
int old=NeedsRedraw(q->plane);
DrawWave(q->rect,q->phase,q->step,q->amplitude,q->period,q->plane);
SetRedraw(q->plane,old);q->start=now;return 1;
} break;}
default:p->kind=0;return 1;
}return 1;}

void GetSurface(int);
void ClearSurface(int,int);
void BltSurface(int,RECT,int,RECT,int);

int DrawWave(RECT r,int phase,int step,int amplitude,int period,int id) {
 unsigned speed;
 RECT src,dst;
 register long offset;
 GetSurface(id);GetSurface(12);ClearSurface(12,0);
 
 register unsigned rem=(period+phase)%((unsigned)period*4);
 int dir=rem<period*2;
 if(dir){speed=(unsigned)amplitude/period;offset=speed*rem-amplitude;}
 else{offset=amplitude*2-((unsigned)phase%(period*4))*((unsigned)amplitude/period);speed=(unsigned)amplitude/period;}
 for(unsigned y=r.top;y<r.bottom;y+=step) {
 if(y+step>r.bottom)step=r.bottom-y;
 if(dir){offset+=speed;if(offset>amplitude){offset=amplitude;dir=0;}}
 else {offset-=speed;if(offset< -amplitude){offset=-amplitude;dir=1;}}
 if(offset==0){
 SetRect(&src,0,y-r.top,r.right-r.left,y-r.top+step);
 SetRect(&dst,r.left,y,r.right,y+step);
 BltSurface(id,dst,12,src,0);
 } else if(offset>0) {
 SetRect(&src,0,y-r.top,(unsigned)(r.right-r.left)-offset,y-r.top+step);
 SetRect(&dst,r.left+offset,y,r.right,y+step);
 BltSurface(id,dst,12,src,0);
 SetRect(&src,(unsigned)(r.right-r.left)-offset,y-r.top,r.right-r.left,y-r.top+step);
 SetRect(&dst,r.left,y,r.left+offset,y+step);
 BltSurface(id,dst,12,src,0);
 } else {
 SetRect(&src,-offset,y-r.top,r.right-r.left,y-r.top+step);
 SetRect(&dst,r.left,y,r.right+offset,y+step);
 BltSurface(id,dst,12,src,0);
 SetRect(&src,0,y-r.top,-offset,y-r.top+step);
 SetRect(&dst,r.right+offset,y,r.right,y+step);
 BltSurface(id,dst,12,src,0);
 }
 }
 SetRect(&src,0,0,r.right-r.left,r.bottom-r.top);
 BltSurface(12,src,id,r,0);return 1;
}





/* a cross-fade (kind 8) of a plane over the rect: mode 0 the picture as it is now copied away (and laid back in 4x4
   cells, 16 steps of duration ms), mode 1 the fade's alpha over duration * 16 ms */
int StartCrossFadeTask(int plane,int duration,RECT rect,int mode){
 if(GetPlaneOrder(plane)==-1)return 0;
 if(GetInputHeld()&4)return 0;
 if(GetFadePlane()!=-1)return 0;
 int id=0;
 if(g_freeHandleCount){
 int i=g_freeHandles[--g_freeHandleCount];
 HandleTask*p=new CrossFadeTask;
 g_handles[i].task=p;++g_handles[i].uses;id=g_handles[i].handle;
 if(id){
 CrossFadeData*q=new CrossFadeData;
 q->duration=duration;q->rect=rect;
 if(q->rect.left<0)q->rect.left=0;if(q->rect.top<0)q->rect.top=0;if(q->rect.right>640)q->rect.right=640;if(q->rect.bottom>480)q->rect.bottom=480;
 q->mode=mode;
 void*buffer;
 switch(mode){
 case 1:buffer=0;q->duration=duration<<4;SetFadeAlpha(256);SetFadeRect(&rect);break;
 case 0:{
 int handle=CreatePoolSurface(640,480);IDirectDrawSurface*surf=GetPoolSurface(handle);
 RECT r;SetRect(&r,0,0,640,480);FillSurfaceRect(surf,r,1);
 DDSURFACEDESC desc;desc.dwSize=sizeof(desc);
 int result=surf->Lock(0,&desc,0,0);
 while(result==DDERR_WASSTILLDRAWING)result=surf->Lock(0,&desc,0,0);
 if(result){FreeHandle(id);return 0;}
 int pitch=desc.lPitch;unsigned bits=desc.ddpfPixelFormat.dwRGBBitCount;
 buffer=::operator new((640*480*bits)>>3);
 unsigned row=(640*bits)>>3;char*dst=row ? (char*)buffer : (char*)buffer;unsigned off=0;
 for(int y=480;y;--y){memcpy(dst,(char*)desc.lpSurface+off,row);off+=pitch;dst+=row;}
 surf->Unlock(0);ReleasePoolSurface(handle);break;
 }}
 SetFadePlane(GetPlaneOrder(plane));p=GetHandleTask(id);p->object=q;p->buffer=buffer;AddToPlaylist(id);
 }}
 return id;
}

TimerTask::~TimerTask() {}






TextTask::~TextTask() {}



WaveTask::~WaveTask() {}

CrossFadeData::~CrossFadeData() {}





int GetPlaneOrder(int);
int GetPlane(int);
int GetPlaneScroll(int,int*,int*);



int RunCrossFade(HandleTask* p,unsigned int now){
int  SetFadeAlpha(...),SetRedraw(...),ClearSurface(...),SetFadePlane(...);
IDirectDrawSurface* GetSurface(...);
CrossFadeData* q=(CrossFadeData*)p->object;
unsigned int elapsed;
DDSURFACEDESC d;
int* state=&p->state;
switch(*state){
case 0:p->state=1;return 1;
case 1:q->phase=0;++p->state;q->start=now;return 1;
case 2:
elapsed=now>=q->start?now-q->start:now-q->start;
switch(q->mode){
case 0:
if(elapsed<q->duration)return 1;
if(GetInputHeld()&4)goto done;
if(q->mode!=0)goto flush;
d.dwSize=sizeof(d);
{IDirectDrawSurface* o=GetSurface(9);
int r=o->Lock(0,&d,0,0);
while(r==DDERR_WASSTILLDRAWING){o=GetSurface(9);r=o->Lock(0,&d,0,0);}
if(r!=0)return 0;}
/* the picture copied away laid back over the back buffer's: a cell of each 4x4 a step */
{unsigned int pitch=d.lPitch;unsigned char* saved=(unsigned char*)p->buffer;unsigned char* B=(unsigned char*)d.lpSurface;unsigned int bpp=d.ddpfPixelFormat.dwRGBBitCount>>3;
unsigned int dx=q->rect.right-q->rect.left;unsigned int dy=q->rect.bottom-q->rect.top;
while(elapsed>=q->duration){
unsigned int rows=dy>>2;
for(unsigned int i=0;i<rows;i++){
unsigned int cols=dx>>2;
for(unsigned int j=0;j<cols;j++){
unsigned int o2=((q->phase&3)+(((q->phase>>2)+i*4+q->rect.top)*160+j)*4+q->rect.left)*bpp;
unsigned int o1=((q->phase&3)+j*4+q->rect.left)*bpp+((q->phase>>2)+i*4+q->rect.top)*pitch;
for(unsigned int k=0;k<bpp;k++){B[o1]=saved[o2];o2++;o1++;}
}
}
elapsed-=q->duration;
if(++q->phase>=16){++p->state;break;}
}
{IDirectDrawSurface* o2=GetSurface(9);
o2->Unlock(0);}
q->start=now;}
goto flush;
case 1:
if(GetInputHeld()&4)goto done;
{unsigned q2=q->duration;
if(elapsed>=q2){++p->state;elapsed=q2;}
SetFadeAlpha((((elapsed<<24)-elapsed+q2)<<8)/q2);}
SetRedraw(14,1);
return 1;
default:return 1;
}
default:
if(p->buffer){::operator delete(p->buffer);p->buffer=0;}
p->kind=0;
SetFadePlane(-1);
return 1;
done:
ClearSurface(9,1);
SetRedraw(14,1);
++p->state;
return 1;
flush:
SetRedraw(14,1);
return 1;
}
}


CrossFadeTask::~CrossFadeTask() {}

/* a window's motion (kind 9): moved, scaled or tilted (mode 0, 1, 2) from (x0, y0) to (x1, y1) over duration ms */
int StartWindowMotion(int window,int x0,int x1,int dx,int y0,int y1,int dy,int mode,int duration) {
 int id=0;
 if(g_freeHandleCount) {
 int k=g_freeHandles[--g_freeHandleCount];
 HandleTask* p=new WindowMotionTask;
 g_handles[k].task=p; ++g_handles[k].uses; id=g_handles[k].handle;
 if(id) {
 WindowMotionData* q=new WindowMotionData;
 q->x0=x0;q->x1=x1;q->dx=dx;q->y0=y0;q->y1=y1;q->dy=dy;q->mode=mode;q->duration=duration;q->window=window;
 GetHandleTask(id)->object=q;AddToPlaylist(id);
 }
 } return id;
}


WindowMotionTask::~WindowMotionTask() {}


WindowMotionData::~WindowMotionData() {}

int RunWindowMotion(HandleTask* p,int now){
int SetRedraw(...);
WindowMotionData* q=(WindowMotionData*)p->object;CDdrawWindow* obj=(CDdrawWindow*)q->window;int r=0,x,y;unsigned elapsed,duration;
switch(p->state){
case 0:switch(q->mode){case 0:r=WindowMove(obj,q->x0,q->y0);break;case 1:r=WindowScale(obj,q->x0,q->y0);break;case 2:r=WindowTilt(obj,q->x0,q->y0);break;}
if(!r){p->state=2;return 1;}++p->state;q->start=now;SetRedraw(14,1);break;
case 1:now=(unsigned)now>=(unsigned)q->start?now-q->start:now-q->start;duration=q->duration;
if(duration>0){
if(q->x0<q->x1){x=q->x0+(unsigned)(q->dx*now)/duration;if(x>q->x1)x=q->x1;}else{x=q->x0-(unsigned)(q->dx*now)/duration;if(x<q->x1)x=q->x1;}
if(q->y0<q->y1){y=q->y0+(unsigned)(q->dy*now)/duration;if(y>q->y1)y=q->y1;}else{y=q->y0-(unsigned)(q->dy*now)/duration;if(y<q->y1)y=q->y1;}
}else{x=q->x1;y=q->y1;}
switch(q->mode){case 0:r=WindowMove((CDdrawWindow*)q->window,x,y);break;case 1:r=WindowScale((CDdrawWindow*)q->window,x,y);break;case 2:r=WindowTilt((CDdrawWindow*)q->window,x,y);break;default:r=0;break;}
if(!r){++p->state;return 1;}SetRedraw(14,1);if(x==q->x1&&y==q->y1){++p->state;return 1;}return 1;
case 2:p->kind=0;break;default:p->kind=0;break;
}return 1;}

/* a sprite's motion (kind 10): its bounds moved, shrunk or tilted (mode 0, 1, 2) a step each interval ms */
int StartSpriteMotion(int sprite,int x,int xTo,int xStep,int y,int yTo,int yStep,int mode,int interval) {
 int id=0;
 if(g_freeHandleCount) {
 int k=g_freeHandles[--g_freeHandleCount];
 HandleTask* p=new SpriteMotionTask;
 g_handles[k].task=p; ++g_handles[k].uses; id=g_handles[k].handle;
 if(id) {
 SpriteMotionData* q=new SpriteMotionData;
 q->sprite=sprite;q->x=x;q->xTo=xTo;q->xStep=xStep;q->y=y;q->yTo=yTo;q->yStep=yStep;q->mode=mode;q->interval=interval;
 GetHandleTask(id)->object=q;AddToPlaylist(id);
 }
 } return id;
}


SpriteMotionTask::~SpriteMotionTask() {}


SpriteMotionData::~SpriteMotionData() {}

int RunSpriteMotion(HandleTask* p,int now){
int MoveSpriteBounds(...);int ShrinkSpriteBounds(...);int TiltSpriteBounds(...);int SetRedraw(...);
SpriteMotionData* q=(SpriteMotionData*)p->object;int obj=q->sprite,r=0;unsigned elapsed;
switch(p->state){
case 0:switch(q->mode){case 0:r=MoveSpriteBounds(obj,q->x,q->y);break;case 1:r=ShrinkSpriteBounds(obj,q->x,q->y);break;case 2:r=TiltSpriteBounds(obj,q->x,q->y);break;default:break;}
if(!r){fail:p->state=2;return 1;}++p->state;q->start=now;SetRedraw(14,1);break;
case 1:
elapsed=now>=q->start?now-q->start:now-q->start;
if(elapsed<(unsigned)q->interval)break;q->start=now;
while((int)elapsed>=q->interval){
if(q->x<q->xTo){q->x+=q->xStep;if(q->x>q->xTo)q->x=q->xTo;}else{q->x-=q->xStep;if(q->x<q->xTo)q->x=q->xTo;}
if(q->y<q->yTo){q->y+=q->yStep;if(q->y>q->yTo)q->y=q->yTo;}else{q->y-=q->yStep;if(q->y<q->yTo)q->y=q->yTo;}
switch(q->mode){case 0:r=MoveSpriteBounds(obj,q->x,q->y);break;case 1:r=ShrinkSpriteBounds(obj,q->x,q->y);break;case 2:r=TiltSpriteBounds(obj,q->x,q->y);break;default:r=0;break;}
if(!r)goto done;SetRedraw(14,1);if(q->x==q->xTo&&q->y==q->yTo){done:++p->state;return 1;}elapsed-=q->interval;}break;
case 2:p->kind=0;break;default:p->kind=0;break;
}return 1;}

/* The plane's scroll moved by (dx, dy) each interval ms for steps steps (PlaneScrollData). (The plane is a
   volatile parameter, the scroll read back into it: steering.) */
int StartPlaneScroll(volatile int plane,int dx,int dy,int interval,int steps) {
 register int u=plane,t;
 if(GetPlaneOrder(u)==-1)return 0;
 if(GetPlane(u)==0)return 0;
 register unsigned int id=0;
 if(g_freeHandleCount) {
 int k=g_freeHandles[--g_freeHandleCount];
 register HandleTask* p=new PlaneScrollTask;
 g_handles[k].task=p; ++g_handles[k].uses; id=g_handles[k].handle;
 if(id) {
 PlaneScrollData* q=new PlaneScrollData;
 q->plane=u;q->dx=dx;q->dy=dy;q->scaleX=1;q->scaleY=1;
 q->done=0;q->steps=steps;q->wrapX=0;q->wrapY=0;q->interval=interval;q->wait=(u32)interval;
 GetPlaneScroll(u,(int*)&plane,&t);
 q->x=*(int*)&plane;q->y=t;
 GetHandleTask(id)->object=q;AddToPlaylist(id);
 }
 } return id;
}


PlaneScrollTask::~PlaneScrollTask() {}


PlaneScrollData::~PlaneScrollData() {}

void SetPlaneScrollWrap(int id, int wrapX, int wrapY)
{
  HandleTask* p = GetHandleTask(id);
  if (p != 0) {
    PlaneScrollData* q = (PlaneScrollData*)p->object;
    q->wrapX = wrapX;
    q->wrapY = wrapY;
  }
}

void* _ReturnAddress();
#pragma intrinsic(_ReturnAddress)
/* a jump through a table found from the return address (the code that calls this pushes its return address as the table's base) */
__declspec(naked) void func_00403F83()
{
__asm {
  /* mov eax, 0x89b */
  _emit 0xb8
  _emit 0x9b
  _emit 0x08
  _emit 0x00
  _emit 0x00
  /* pop ecx */
  _emit 0x59
  /* lea eax, [eax + ecx] */
  _emit 0x8d
  _emit 0x04
  _emit 0x08
  /* mov eax, dword ptr [eax] */
  _emit 0x8b
  _emit 0x00
  /* jmp eax */
  _emit 0xff
  _emit 0xe0
}
}

/* The scroll kept x (y) times finer: dx and dy are then in 1/x pixels. */
void SetPlaneScrollScale(int id,int x,int y) {HandleTask* p=GetHandleTask(id); if(p) {PlaneScrollData* q=(PlaneScrollData*)p->object;if(x>0){q->scaleX=x;q->x*=x;}if(y>0){q->scaleY=y;q->y*=y;}}}

int RunPlaneScroll(HandleTask* p,int now) {
int SetPlaneScroll(...);int SetRedraw(...);
PlaneScrollData* q=(PlaneScrollData*)p->object;
switch(p->state){
case 0:q->done=0;++p->state;q->start=now;break;
case 1:{
int start=q->start;unsigned int elapsed=now>=start?now-start:now-start;
if(elapsed>(unsigned)q->wait){
q->start=now;
int step=((unsigned char)((int (*)(...))GetInputHeld)()&4)?4:1;
while(elapsed>(unsigned)q->wait){
q->x+=q->dx*step;q->y+=q->dy*step;
if(q->wrapX)q->x=(q->x+q->wrapX*2)%q->wrapX;
if(q->wrapY)q->y=(q->y+q->wrapY*2)%q->wrapY;
q->done+=step;
if((unsigned)q->done>=(unsigned)q->steps){++p->state;break;}
elapsed-=q->wait;q->wait=q->interval;
}
q->wait=q->interval-elapsed;
SetPlaneScroll(q->plane,q->x/q->scaleX,q->y/q->scaleY);SetRedraw(q->plane,1);
}break;}
case 2:p->kind=HANDLE_OVER;break;
default:p->kind=HANDLE_OVER;break;
}return 1;
}


MotionTask::~MotionTask() {
/* (object read again for each: the game's code does) */
if(((MotionData*)object)->pmin)::operator delete(((MotionData*)object)->pmin);
if(((MotionData*)object)->pmax)::operator delete(((MotionData*)object)->pmax);
if(((MotionData*)object)->vmin)::operator delete(((MotionData*)object)->vmin);
if(((MotionData*)object)->vmax)::operator delete(((MotionData*)object)->vmax);
}
int StartMotion(MotionVec* pos,MotionVec* vel,MotionVec* acc,unsigned frames) {
 int id=0;
 if(g_freeHandleCount) {
 int k=g_freeHandles[--g_freeHandleCount];
 HandleTask* p=new MotionTask;
 g_handles[k].task=p; ++g_handles[k].uses; id=g_handles[k].handle;
 if(id) {
 MotionData* q=new MotionData;
 q->pos=pos;q->vel=vel;q->acc=acc;q->p=*pos;q->v=*vel;
 q->pmin=0;q->pmax=0;q->vmin=0;q->vmax=0;q->frames=frames;
 GetHandleTask(id)->object=q;AddToPlaylist(id);
 }
 } return id;
}


MotionData::~MotionData() {}

void SetMotionPosLimits(int id,MotionVec *min,MotionVec *max) {HandleTask* p=GetHandleTask(id);if(p){MotionData* q=(MotionData*)p->object;q->pmin=(MotionVec*)::operator new(8);q->pmax=(MotionVec*)::operator new(8);*q->pmin=*min;*q->pmax=*max;}}

void SetMotionVelLimits(int id,MotionVec *min,MotionVec *max) {HandleTask* p=GetHandleTask(id);if(p){MotionData* d=(MotionData*)p->object;if(min){MotionVec *q=(MotionVec*)::operator new(8);d->vmin=q;q->x=min->x;q->y=min->y;}if(max){MotionVec *q=(MotionVec*)::operator new(8);d->vmax=q;q->x=max->x;q->y=max->y;}}}





void func_0043D300(int,int,int);
void func_004053A0();
void func_004054D0();
void func_0043D2D0(int*);










int RunMotion(HandleTask* t,int now){
MotionData* a=(MotionData*)t->object;
switch(t->state){
case 0:t->state=1;a->start=now;return 1;
case 1:{
unsigned elapsed=now>=a->start?now-a->start:now-a->start;
unsigned n=elapsed*60/1000;
if(a->frames>0 && n>=a->frames){t->state=2;return 1;}
MotionVec pos=a->p,vel=a->v;
for(;n>0;--n){
pos.x+=vel.x;pos.y+=vel.y;
if(a->acc){
vel.x+=a->acc->x;vel.y+=a->acc->y;
if(a->vmin||a->vmax){
if(vel.x<a->vmin->x)vel.x=a->vmin->x;else if(vel.x>a->vmax->x)vel.x=a->vmax->x;
if(vel.y<a->vmin->y)vel.y=a->vmin->y;else if(vel.y>a->vmax->y)vel.y=a->vmax->y;
}}
if(a->pmin||a->pmax){
if(pos.x<a->pmin->x)pos.x=a->pmin->x;else if(pos.x>a->pmax->x)pos.x=a->pmax->x;
if(pos.y<a->pmin->y)pos.y=a->pmin->y;else if(pos.y>a->pmax->y)pos.y=a->pmax->y;
}
}
*a->pos=pos;*a->vel=vel;
return 1;
}
case 2:t->kind=HANDLE_OVER;break;
default:t->kind=HANDLE_OVER;break;
}
return 1;
}
/* The screen fades (FadeScreen's level) from one level to another in frames (0: at once, no task). */
int StartScreenFade(int from,int to,int frames,int mode) {
 int SetScreenFadeMode(...),SetScreenFade(...);
 if(frames==0) { SetScreenFadeMode(mode); SetScreenFade(to); SetRedraw(0xe,1); return 0; }
 int id=0;
 if(g_freeHandleCount) {
 id=g_freeHandles[--g_freeHandleCount];
 HandleTask* p=new ScreenFadeTask;
 g_handles[id].task=p; ++g_handles[id].uses; id=g_handles[id].handle;
 if(id) {
 ScreenFadeData* q=new ScreenFadeData;
 q->from=from;q->to=to;q->mode=mode;q->frames=frames;
 GetHandleTask(id)->object=q;AddToPlaylist(id);
 }
 }
 return id;
}


ScreenFadeTask::~ScreenFadeTask() {}


ScreenFadeData::~ScreenFadeData() {}

int RunScreenFade(HandleTask* p,int now) {
 int SetScreenFade(...),SetScreenFadeMode(...);
 ScreenFadeData* o=(ScreenFadeData*)p->object;
 switch(p->state) {
 case 0: SetScreenFade(o->from); SetScreenFadeMode(o->mode); SetRedraw(0xe,1); o->start=now; ++p->state; break;
 case 1: { int start=o->start; unsigned int t=(unsigned)((now>=start?now-start:now-start)*60)/1000;
   if(t>=(unsigned)o->frames) { SetScreenFade(o->to); SetRedraw(0xe,1); ++p->state; }
   else { SetScreenFade((o->to-o->from)*(int)t/o->frames+o->from); SetRedraw(0xe,1); }
 } break;
 /* (its callback here, before RunPlaylist would call it) */
 default: if(p->callback) ((void(*)(int))p->callback)(p->argument); p->callback=0; p->kind=HANDLE_OVER; return 1;
 }
 return 1;
}

/* An animation (HANDLE_ANIME) of the set's anime at x, y on plane, from frame 0 of count: its handle. */
int StartAnime(int set,int anime,int count,int x,int y,int flags,int loop,int plane,int colorKey,int priority) {
 int id=0;
 if(g_freeHandleCount) {
 int k=g_freeHandles[--g_freeHandleCount];
 HandleTask* task=new AnimeTask;
 g_handles[k].task=task; ++g_handles[k].uses; id=g_handles[k].handle;
 if(id) {
 AnimeDesc* p=new AnimeDesc;
 p->x=x;p->y=y;p->flags=flags;p->plane=plane;p->colorKey=colorKey;p->loop=loop;p->count=count;p->anime=anime;p->priority=priority;p->set=set;
 p->drawn=(int)AddAnimeFrameUnit(p);
 HandleTask* r=GetHandleTask(id);
 r->object=p;r->buffer=0;
 AddToPlaylist(id);
 }
 } return id;
}




AnimeTask::~AnimeTask() {}

/* Each frame: when the frame's time is over, the next (a frame whose duration has a bit of 0xF000 is a command for
   g_animeCommandHook, not shown); at the end it starts over (loop), stays (hold: state 2) or ends (state 3). */
int RunAnime(HandleTask *p,int now){
int func_0043D7A0(int,int,int);void BlinkAnime(AnimeDesc*);
AnimeDesc *q=(AnimeDesc*)p->object;int redraw;unsigned duration;
if(p->paused==1)return 1;
switch(p->state){
case 0:{
int *obj=&q->drawn;
while(1){
if(*obj)func_0043D2D0(obj);
q->duration=func_0043D7A0(q->set,q->anime,q->frame);
if(q->overrideDuration)break;
if(!(q->duration&0xf000)){*obj=(int)AddAnimeFrameUnit(q);goto ready;}
if(g_animeCommandHook)g_animeCommandHook(q->duration);
++q->frame;
}
q->frame=-1;q->duration=q->overrideDuration;
ready:
if(!q->duration){p->state=3;goto done;}
q->duration=((unsigned)(q->duration*1000)/60)<<8;q->start=now;p->state=1;goto done;
}
case 1:{
unsigned elapsed=now>=q->start?now-q->start:now-q->start;
unsigned remain=q->speed*elapsed;
if(remain>=(unsigned)q->duration){
int *obj=&q->drawn;if(*obj)func_0043D2D0(obj);
do {
while(1){
remain-=q->duration;unsigned old=q->frame;q->frame=old+1;
if((unsigned)q->frame>=(unsigned)q->count){
q->ended=1;if(!q->loop){q->frame=old;p->state=q->hold?2:3;goto finished;}
q->frame=0;++q->cycles;
}
if(p->state!=1)goto finished;
q->duration=func_0043D7A0(q->set,q->anime,q->frame);
if(!(q->duration&0xf000))break;
if(g_animeCommandHook)g_animeCommandHook((short)q->duration);q->duration=0;
}
duration=((unsigned)(q->duration*1000)/60)<<8;q->duration=duration;
}while(remain>=duration);
q->duration=duration-remain;
obj=&q->drawn;
finished:
q->start=now;if(!q->duration)p->state=2;
*obj=(int)AddAnimeFrameUnit(q);SetRedraw(q->plane,1);
}
redraw=q->blinkPeriod;break;
}
case 3:redraw=q->blinkPeriod;break;
case 2:func_0043D2D0(&q->drawn);
default:p->kind=HANDLE_OVER;goto done;
}
if(redraw){BlinkAnime(q);goto done;}
done:return 1;
}

/* Shown one frame in blinkPeriod. */
void BlinkAnime(AnimeDesc* p) { if(++p->blinkCount%p->blinkPeriod) { if(p->drawn) { func_0043D2D0(&p->drawn); SetRedraw(p->plane,1); } } else if(!p->drawn) { p->drawn=(int)AddAnimeFrameUnit(p); SetRedraw(p->plane,1); } }

/* An animation's data, 0 if the handle isn't one's (the accessors below don't check that it is). */
static inline AnimeDesc* AnimeOf(HandleTask* task) { return (AnimeDesc*)task->object; }

void PauseAnime(int id,int paused) { HandleTask* p=GetHandleTask(id); if(p) { p->paused=paused; if(!paused) ShowAnime(id); } }

int IsAnimeFinished(int id) { HandleTask* p=GetHandleTask(id); if(!p) return 1; if(AnimeOf(p)->loop) return 0; return p->state==3; }

int IsAnimeEnded(int id) { HandleTask* p=GetHandleTask(id); if(!p) return 1; return AnimeOf(p)->ended; }

int ShowAnime(int id) { HandleTask* p=GetHandleTask(id); if(p) { AnimeDesc* q=AnimeOf(p); if(q && !q->drawn) { q->drawn=(int)AddAnimeFrameUnit(q); return 1; } } return 0; }

int HideAnime(int id) { HandleTask* p=GetHandleTask(id); if(p) { AnimeDesc* q=AnimeOf(p); if(q) { func_0043D2D0(&q->drawn); return 1; } } return 0; }

/* Ends the animation whose handle *id holds (its sprites taken away), and clears *id. */
int EndAnimeVar(int* id) { int IsHandlePlaying(int); int EndHandle(int); if(id) { int handle=*id; *id=0; HandleTask* p=GetHandleTask(handle); if(p && IsHandlePlaying(handle)) { func_0043D2D0(&AnimeOf(p)->drawn); return EndHandle(handle); } } return 0; }

/* Ends every animation of the set. */
void EndAnimesOfSet(int set) { PlayNode* node=g_playlist; while(node) { PlayNode* next=node->next; int* id=(int*)&node->handle; HandleTask* q=GetHandleTask(node->handle); if(q->kind==HANDLE_ANIME && AnimeOf(q)->set==set) EndAnimeVar(id); node=next; } }

void MoveAnime(int id, int x, int y) {
    MoveAnimeEx(id, x, y, 1);
}

/* (Not while it holds its last frame.) */
int MoveAnimeEx(int id,int x,int y,int update) { HandleTask* p=GetHandleTask(id); if(!p) return 0; if(p->state==2) return 0; AnimeDesc* q=AnimeOf(p); int dx=x-q->x; int dy=y-q->y; q->x=x; q->y=y; if(q->drawn) {func_0043D300(q->drawn,dx,dy); if(update) SetRedraw(q->plane,1); } else RedrawAnime(q,update); return 1; }

/* Draws it again (unless it blinks), and its plane with update. */
void RedrawAnime(AnimeDesc* p,int update) { if(!p->blinkPeriod) { if(p->drawn) func_0043D2D0(&p->drawn); p->drawn=(int)AddAnimeFrameUnit(p); } if(update) SetRedraw(p->plane,1); }

int GetAnimePos(int id,int* x,int* y) {HandleTask* p=GetHandleTask(id); if(!p)return 0; AnimeDesc* q=AnimeOf(p); *x=q->x; *y=q->y; return 1;}

void SetAnimeScale(int id, int scaleX, int scaleY) {
    SetAnimeScaleEx(id, scaleX, scaleY, 1);
}

int SetAnimeScaleEx(int id,int scaleX,int scaleY,int update) {HandleTask* p=GetHandleTask(id); if(!p)return 0; if(p->state==2)return 0; AnimeDesc* q=AnimeOf(p); q->scaleX=scaleX; q->scaleY=scaleY; RedrawAnime(q,update); return 1;}

#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void SetAnimeZoom4(int id, int top, int right, int bottom, int left) {
    SetAnimeZoom4Ex(id, top, right, bottom, left, 1);
}
#pragma optimize("", on)

int SetAnimeZoom4Ex(int id,int top,int right,int bottom,int left,int update) { HandleTask* p=GetHandleTask(id); if(!p)return 0; if(p->state==2)return 0; AnimeDesc* q=AnimeOf(p); if(!q->zoom4)q->zoom4=(int*)::operator new(16); q->zoom4[0]=top; q->zoom4[1]=right; q->zoom4[2]=bottom; q->zoom4[3]=left; RedrawAnime(q,update); return 1;}

void SetAnimeRotation(int id, int rotation) {
    SetAnimeRotationEx(id, rotation, 1);
}

int SetAnimeRotationEx(int id,int rotation,int update) {HandleTask* p=GetHandleTask(id); if(!p)return 0; if(p->state==2)return 0; AnimeDesc* q=AnimeOf(p); q->rotation=rotation; RedrawAnime(q,update); return 1;}

/* The animation (width wide) as if turned by angle (256 a radian) about its vertical axis, seen from distance: its
   zoom4 (half a turn: mirrored). */
void TurnAnime(int id,int angle,int width,int distance) {
int x1,y1,x2,y2;
double radians;
if(angle!=0 && (radians=(double)angle*0.00390625,(double)angle==804.247719318987)){x2=-65536;y2=65536;x1=x2;y1=y2;}
else if(angle==0){x2=65536;x1=x2;y2=x1;y1=x1;}
else {
double half=(double)(width/2);
double c=cos(radians)*half;
double s=sin(radians)*half;
double d=(double)distance;
double nearSide=d-s;
double left=-(nearSide*c/d);
double farSide=d+s;
double right=farSide*c/d;
double a,b;
if(s!=0.0){a=nearSide/d;b=farSide/d;}else{b=1.0;a=1.0;}
x2=(int)((right-left)*65536.0/width);x1=x2;
y1=(int)(a*65536.0);y2=(int)(b*65536.0);
}
SetAnimeZoom4(id,x1,y1,x2,y2);
}

void SetAnimeObjectAlpha(int id,int alpha) {HandleTask* p=GetHandleTask(id); if(p) {AnimeDesc* q=AnimeOf(p); q->alpha=alpha; RedrawAnime(q,1);} }

int GetAnimeAlpha(int id) { HandleTask* p=GetHandleTask(id); if(!p) return 0x100; return AnimeOf(p)->alpha; }

void SetAnimeHold(int id, int hold) { HandleTask* p=GetHandleTask(id); if(p) AnimeOf(p)->hold=hold; }

void SetAnimeLoop(int id, int loop) { HandleTask* p=GetHandleTask(id); if(p) AnimeOf(p)->loop=loop; }

void SetAnimeColorKey(int id, int colorKey) { HandleTask* p=GetHandleTask(id); if(p) AnimeOf(p)->colorKey=colorKey; }

void SetAnimeOverrideDuration(int id, int duration) { HandleTask* p=GetHandleTask(id); if(p) AnimeOf(p)->overrideDuration=duration; }

void SetAnimePriority(int id,int priority) {void func_0043D380(int,int); HandleTask* p=GetHandleTask(id); if(p) {AnimeDesc* q=AnimeOf(p); q->priority=priority; func_0043D380(q->drawn,priority);} }

void SetAnimeFlags(int id, int flags) { HandleTask* p=GetHandleTask(id); if(p) AnimeOf(p)->flags=flags; }

void SetAnimeSpeed(int id, int speed) { HandleTask* p=GetHandleTask(id); if(p) AnimeOf(p)->speed=speed; }



void func_0043D300(int,int,int);
/* (a period of 2 or more) */
void SetAnimeBlink(int id,int period) { HandleTask* p=GetHandleTask(id); if(p && period>=2) AnimeOf(p)->blinkPeriod=period; }

void SetAnimeFrame(int id,int frame) { HandleTask* p=GetHandleTask(id); if(p) {AnimeDesc* q=AnimeOf(p); q->frame=frame; q->duration=0;} }

int GetAnimeCurrentFrame(int id) { HandleTask* p=GetHandleTask(id); if(!p) return 0; return AnimeOf(p)->frame; }

void SetAnimeCommandHook(void (*hook)(short)) {
    g_animeCommandHook = hook;
}

int GetAnimeNumber(int id) { HandleTask* p=GetHandleTask(id); if(!p) return 0; return AnimeOf(p)->anime; }

int GetAnimeFlags(int id) { HandleTask* p=GetHandleTask(id); if(!p) return 0; return AnimeOf(p)->flags; }

int GetAnimeCycles(int id) { HandleTask* p=GetHandleTask(id); if(!p) return 0; return AnimeOf(p)->cycles; }

