/* 22 functions from 0x00422800 to 0x00424140: the LIPS, the dialogue choices (CSakuraLips, include/lips.h; its global
   object's initialiser at 0x422800 first). */
#include "common.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "task.h"
#include "lips.h"

/* The LIPS' data, in the order the game has it (.bss from 0x6073B4; its .data is its strings). func_00422810 and
   func_004228A0 reach the three lines' entries (0x6073C0, 0x6073D0, 0x6073DC) as the game's code does, by an
   offset from 28 to 40 added to 0x6073A4 (the icon's global, text_00421E70), 0x6073B4 and 0x6073C0: written so
   because each base has to be a symbol of its own for the compiler to keep that offset (steering; the same
   addresses). StartLipsEx and CreateLipsCursors likewise reach g_lipsTextX, g_lipsY and g_lipsCursors from the
   array before. (It looks like one object, but as a struct, which the compiler places 8-aligned at 0x6073B8, the
   constructor's loop compiles to a pointer, not the game's three bases: tried, left as separate globals.) */
extern unsigned char g_iconHandle;
int D_006073B4[3] = {0};      /* (the code names it only as a base, see above) */
char *g_lipsTexts[3] = {0};   /* the lines' texts, 256 bytes each */
unsigned g_lipsCount = 0;     /* how many: 1..3 */
unsigned g_lipsTextX[3] = {0};    /* where each is drawn in the window */
int g_lipsY[3] = {0};
int D_006073E8 = 0;           /* (nothing refers to it by its address) */
int g_lipsResult = 0;         /* GetLipsResult's: the line chosen, from 1; 0 none; -1 before any */
unsigned g_lipsCursors[3] = {0};  /* each line's highlight (LipsCur.spr) */
int g_lipsCursorShown = 0;    /* the highlight's entry in the window */
int g_lipsWindow = 0;         /* (WindowOpen's windows) */
int g_lipsTimer = 0;
int g_lipsSlide = 0;          /* the window's slide's handle (StartWindowMotion), 0 when it's over */
int g_lipsSteam = 0;          /* jyouki.spr: the time-out's steam, */
int g_lipsSteamLeft = 0;      /* its animations */
int g_lipsSteamRight = 0;
int g_lipsClock = 0;          /* R_hari.spr: the clock */
int g_lipsClockAnime = 0;
int D_00607420[2] = {0};   /* (nothing refers to it by its address) */

/* The runtime calls func_00422800 at startup: the initialiser of the lips' global object (func_00422810 builds
   it, func_00422890 registers func_004228A0, which frees it, with atexit). As for the debug menu's
   (text_0040D410), the compiler's four functions are written out as functions and their entry in the
   initialisers' list too. */
void func_00422800();
#pragma data_seg(".CRT$XCU")
void (*D_00529054)() = func_00422800;
#pragma data_seg()
void FreeLipsSprites();



void func_00422810();
void func_00422890();
void func_00422800() { func_00422810(); func_00422890(); }

void func_00422810(){g_lipsCount=0;g_lipsResult=-1;int i=28;do{void* p=(void*)::operator new(256);*(void**)(&g_iconHandle+i)=p;memset(p,0,256);*(unsigned*)((unsigned char*)D_006073B4+i)=0;*(unsigned*)((unsigned char*)g_lipsTexts+i)=0;i+=4;}while(i<40);g_lipsCursorShown=0;g_lipsWindow=0;g_lipsTimer=0;g_lipsSteam=0;g_lipsSteamLeft=0;g_lipsSteamRight=0;g_lipsClock=0;g_lipsClockAnime=0;}

void func_004228A0(void);
void func_00422890(void) { atexit((void (__cdecl*)(void))func_004228A0); }

void func_004228A0(void) {
  int i = 0x1c;
  g_lipsCount = 0;
  do {
    ::operator delete((void*)(*(unsigned*)(&g_iconHandle + i)));
    *(unsigned*)((unsigned char*)D_006073B4 + i) = 0;
    *(unsigned*)((unsigned char*)g_lipsTexts + i) = 0;
    i += 4;
  } while (i < 0x28);
}

int LoadLipsSprites(){int ReleaseSpriteSet(...);int LoadSpriteSet(...);if(g_lipsSteam)ReleaseSpriteSet(&g_lipsSteam);g_lipsSteam=LoadSpriteSet("sakura1\\system\\jyouki.spr");if(!g_lipsSteam){FreeLipsSprites();return 0;}if(g_lipsClock)ReleaseSpriteSet(&g_lipsClock);g_lipsClock=LoadSpriteSet("sakura1\\system\\R_hari.spr");if(!g_lipsClock){FreeLipsSprites();return 0;}return 1;}

void FreeLipsSprites(){int ReleaseSpriteSet(...);if(g_lipsSteam){ReleaseSpriteSet(&g_lipsSteam);g_lipsSteam=0;}if(g_lipsClock){ReleaseSpriteSet(&g_lipsClock);g_lipsClock=0;}}





int WindowOpen(...),WindowBltToSprite(...);
int LoadPicture(char*,int,int,int,int);






int OpenLipsWindow(...),WindowScale(...),DrawGothicText(...),MoveCursor(...),StartTask(...);
void LipsMain();

/* The window: untimed (mode 1) the small one, window_c.spr; timed window_a.spr. */
int OpenLipsWindow(unsigned char mode,int arg) {
RECT a,b,c,d;char text[256];
switch(mode) {
case 1:
((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&a,64,88,576,264);
((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&b,80,104,560,248);
((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&c,92,116,548,236);
g_lipsWindow=WindowOpen(8,a,b,c,0xffffff,arg);
wsprintfA(text,"%s%s%s","sakura1\\system\\window\\","window_c",".spr");
LoadPicture(text,0,0,0,12);
((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&d,0,0,512,176);
WindowBltToSprite(g_lipsWindow,0,d,d,12,1);break;
case 0:
((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&a,48,56,592,296);
((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&b,80,120,560,264);
((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&c,92,132,548,252);
g_lipsWindow=WindowOpen(8,a,b,c,0xffffff,arg);
wsprintfA(text,"%s%s%s","sakura1\\system\\window\\","window_a",".spr");
LoadPicture(text,0,0,0,12);
((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&d,0,0,544,240);
WindowBltToSprite(g_lipsWindow,0,d,d,12,1);break;
} return 1;
}

int CloseLipsWindow(void)
{
  int WindowClearText(...);
  int WindowClose(...);
  WindowClearText(g_lipsWindow);
  WindowClose(&g_lipsWindow);
  return 1;
}





void SetLipsResult(int);
int LoadPicture(char*,int,int,int,int);
int GetSurface(int,int*,int);
int NewSpriteFromSurface(int,int,int);
int SetSpriteAlpha(int,int);
int CreateLipsCursors(unsigned int mode) {
 int r[4];
 char buf[256];
 unsigned i;
 int p;
 switch(mode&0xff) {
 case 1:
  for(i=0;i<g_lipsCount;i++) {
   ((int(__stdcall*)(int*,int,int,int,int))SetRect)(r,0x50,g_lipsY[i]+0x70,0x230,g_lipsY[i]+0x90);
   wsprintfA(buf,"%s%s%s","sakura1\\system\\window\\","LipsCur",".spr");
   LoadPicture(buf,r[0],r[1],0,0xc);
   p=g_lipsY[i]+0x18;
   g_lipsY[i+5]=((int(*)(int,int,int,int*,int))NewSpriteFromSurface)(0x10,p,((int(*)(int))GetSurface)(0xc),r,0);
   SetSpriteAlpha(g_lipsY[i+5],0x7f);
  }
  break;
 case 0:
  for(i=0;i<g_lipsCount;i++) {
   ((int(__stdcall*)(int*,int,int,int,int))SetRect)(r,0x50,g_lipsY[i]+0x80,0x230,g_lipsY[i]+0xa0);
   wsprintfA(buf,"%s%s%s","sakura1\\system\\window\\","LipsCur",".spr");
   LoadPicture(buf,r[0],r[1],0,0xc);
   p=g_lipsY[i]+0x48;
   g_lipsY[i+5]=((int(*)(int,int,int,int*,int))NewSpriteFromSurface)(0x20,p,((int(*)(int))GetSurface)(0xc),r,0);
   SetSpriteAlpha(g_lipsY[i+5],0x7f);
  }
  break;
 }
 return 1;
}



int WindowRemoveAllSpr(...);
int FreeSpriteVar(...);
int WindowRemoveSpr(...);
int WindowPutSpr(...);
int SetRedraw(...);
void FreeLipsCursors() {
 WindowRemoveAllSpr(g_lipsWindow);
 unsigned int i=0;
 if(g_lipsCount>0) {unsigned int *p=g_lipsCursors;
 do {FreeSpriteVar(p); ++i; ++p;}while(i<g_lipsCount);}
}

int ShowLipsCursor(int a,int b) {
 if(g_lipsCursorShown) WindowRemoveSpr(g_lipsWindow,g_lipsCursorShown);
 if(b!=-1) {g_lipsCursorShown=WindowPutSpr(g_lipsWindow,g_lipsCursors[b],0,0,0,1);SetRedraw(8,1);}
 return 1;
}

void StartLips(char* text, int timeLimit) {
    int StartLipsEx(...);
    StartLipsEx(text, timeLimit, 7);
}

/* The lines (text, "$$" between them) centred in the window (the small one when there is no time limit), the
   cursors' sprites under them, and the task. arg: the window's (WindowOpen's last). */
int StartLipsEx(char* str,int timeLimit,int arg) {
char pair[3]; memset(pair,0,3); char* dest; unsigned i;
str=(char*)Port_EnglishChoice(str);   /* PORT: -english, an English text starts with a sign */
char** pp=g_lipsTexts;
do {memset(*pp++,0,256);}while((int)pp<(int)&g_lipsCount);
dest=g_lipsTexts[0]; i=0;
if(*str) { pp=g_lipsTexts; do {
*(short*)pair=*(short*)str;
if(((int(__stdcall*)(const char*,const char*))lstrcmp)(pair,"$$")==0) {++i; dest=*++pp;str+=2;}
else {str+=2;strcat(dest,pair);dest+=2;}
}while(*str);}
g_lipsCount=i+1;
switch(g_lipsCount) {
case 3:g_lipsY[0]=0;g_lipsY[1]=48;g_lipsY[2]=96;break;
case 2:g_lipsY[0]=24;g_lipsY[1]=72;break;
case 1:g_lipsY[0]=48;break;
}
unsigned char flag=timeLimit==0;
((int(*)(unsigned char,int))OpenLipsWindow)(flag,arg);((int(*)(unsigned char))CreateLipsCursors)(flag);WindowScale(g_lipsWindow,0,0);
switch(flag) {
case 1:
for(i=0;i<g_lipsCount;++i) {
int x=228-(((int(__stdcall*)(const char*))lstrlen)(g_lipsTexts[i])*24)/4;
((volatile int*)g_lipsTexts)[i+4]=x;
DrawGothicText(g_lipsWindow,g_lipsTexts[i],x,((int*)g_lipsTexts)[i+7]);
}MoveCursor(320,g_lipsY[0]+128);break;
case 0:
for(i=0;i<g_lipsCount;++i) {
int x=228-(((int(__stdcall*)(const char*))lstrlen)(g_lipsTexts[i])*24)/4;
((volatile int*)g_lipsTexts)[i+4]=x;
DrawGothicText(g_lipsWindow,g_lipsTexts[i],x,((int*)g_lipsTexts)[i+7]);
}MoveCursor(320,g_lipsY[0]+144);break;
}
char* a=(char*)::operator new(16);memset(a,0,16);a[1]=0;
LipsChoice* b=(LipsChoice*)::operator new(24);
b->choice=i+1;b->elapsed=0;b->untimed=flag;b->timeLimit=timeLimit;b->se=0;
StartTask(0,LipsMain,"CSakuraLips::Lips",a,b);
if(!g_lipsSteam)LoadLipsSprites();
return 1;
}

/* (a choice like LipsSelect's that ends the task; nothing calls it) */
void LipsSelectAndEnd(CGameTask* task){
int GetCursorX(...),GetCursorY(...),GetLastCursorX(...),GetLastCursorY(...),IsButtonPressed(...),DebugTrace1(...),EndTask(...);
int IsInRect(int,int,RECT);

int a;LipsChoice* c;int b;unsigned short orig;RECT rects[3];int i;
c=(LipsChoice*)task->data2;
orig=c->choice;
a=GetCursorX();
b=GetCursorY();
if(IsButtonPressed(0)){
DebugTrace1("Lips Selected %d\n",c->choice);
SetLipsResult(c->choice);
FreeLipsCursors();
CloseLipsWindow();
EndTask(task);
return;
}
if(IsButtonPressed(1)&&c->untimed==0){
DebugTrace1("Lips Selected %d\n",0);
SetLipsResult(0);
FreeLipsCursors();
CloseLipsWindow();
EndTask(task);
return;
}
if(a==GetLastCursorX()&&b==GetLastCursorY()){
if(IsButtonPressed(5)){
if(--c->choice<=0) c->choice=g_lipsCount;
((int(__cdecl*)(char,int))ShowLipsCursor)(c->untimed,c->choice-1);
}
if(!IsButtonPressed(6)) return;
++c->choice;
if(c->choice>g_lipsCount) c->choice=1;
((int(__cdecl*)(char,int))ShowLipsCursor)(c->untimed,c->choice-1);
return;
}
switch(c->untimed){
case 1:
for(i=0;i<g_lipsCount;++i)((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&rects[i],0x50,g_lipsY[i]+0x70,0x230,g_lipsY[i]+0x90);
break;
case 0:
for(i=0;i<g_lipsCount;++i)((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&rects[i],0x50,g_lipsY[i]+0x80,0x230,g_lipsY[i]+0xa0);
break;
}
for(i=0;i<g_lipsCount;++i){
if(IsInRect(a,b,rects[i])){
c->choice=(unsigned short)(i+1);
if((unsigned short)(i+1)!=orig)((int(__cdecl*)(char,int))ShowLipsCursor)(c->untimed,(unsigned short)(i+1)-1);
}
}
}

void SetLipsResult(int a0) {
    
    g_lipsResult = a0;
}

int GetLipsResult(void) {
    
    return g_lipsResult;
}







int OpenLipsWindow(...),WindowScale(...),DrawGothicText(...),MoveCursor(...),StartTask(...);
void LipsMain();
int IsLipsDone() { return FindTask("CSakuraLips::Lips")==0; }



struct Rect_00423FB0 { int left, top, right, bottom; };

void func_00424290(void);
void func_00424150();
int LipsSelect(LipsChoice*);
int DrawLipsTimer(LipsChoice*);
int PlayLipsSound(LipsChoice*);
int CreateTimer(...);
void func_00424280();
/* The task: the window slides in, then (timed) the clock and the time bar run until a line is chosen (it blinks)
   or the time is out (steam, the clock's other face); untimed, it waits for a choice; then the window slides out. */
void LipsMain(CGameTask* task)
{
 int PlaySoundEffect(...),StartWindowMotion(...),SetHandleAutoClear(...),PlayAnime(...),
     SeGetVolume(...),SoundGetName(...),SoundGetLoop(...),DebugTrace1(...),SeSetVolume(...),
     GetTimerElapsed(...),RestartTimer(...),
     SePlay(...),SetRedraw(...),DebugTrace0(...),
     SetLipsResult(...),WindowSetBaseColor(...),StopAnime(...),PlayAnimeEx(...),
     IsAnimeFinished(...),IsButtonHeld(...),FreeLipsCursors(...),CloseLipsWindow(...),
     FreeLipsSprites(...),EndTask(...);
 int ShowLipsCursor(char,int);
 
 
 unsigned char v;
 LipsState* s=(LipsState*)task->data;
 LipsChoice* o=(LipsChoice*)task->data2;
 int h;
 switch(task==(CGameTask*)1 ? (int)s->step : (int)s->step)   /* (a test whose branches are the same: steering) */ {
 case 0:
  o->elapsed=0;
  s->step=1;
  return;
 case 1:
  o->choice=0;
  o->elapsed=0;
  PlaySoundEffect(1);
  switch(o->untimed) {
  case 0: s->step=2; break;
  case 1: s->step=9; break;
  }
  g_lipsSlide=StartWindowMotion(g_lipsWindow,0,100,0xc,0,100,0xc,1,0x21);
  SetHandleAutoClear(&g_lipsSlide);
  return;
 case 2:
  if(g_lipsSlide==0) {
   g_lipsClockAnime=PlayAnime(g_lipsClock,0,0x30,0x38,1,8,1);
   o->bgmVolume=SeGetVolume();
   h=SoundGetName(2);
   if(h!=0&&SoundGetLoop(2)!=0) {
    DebugTrace1("Now SE %s\n",h);
    if(o->se!=0) ::operator delete((void*)o->se);
    o->se=(char*)::operator new(0x100);
    ((char*(__stdcall*)(char*,char*))lstrcpy)(o->se,(char*)h);
   }
   SeSetVolume(100,0);
   PlayLipsSound(o);
   o->choice=1;
   ShowLipsCursor(o->untimed,0);
   s->step=3;
   g_lipsTimer=0;
   return;
  }
  break;
 case 3:
  if(g_lipsTimer==0) g_lipsTimer=CreateTimer();
  o->elapsed=GetTimerElapsed(g_lipsTimer,0,0);
  if(LipsSelect(o)!=0) {
   s->ticks=0;
   s->lastPhase=0;
   s->phase=0;
   RestartTimer(g_lipsTimer);
   PlaySoundEffect(0);
   SeSetVolume(o->bgmVolume,0);
   if(o->se!=0) {
    SePlay(o->se);
    ::operator delete((void*)o->se);
    o->se=0;
   }
   s->step=0xb;
   return;
  }
  if(DrawLipsTimer(o)==1) {
   PlaySoundEffect(0);
   SeSetVolume(o->bgmVolume,0);
   if(o->se!=0) {
    SePlay(o->se);
    ::operator delete((void*)o->se);
    o->se=0;
   }
   s->step=6;
   return;
  }
  break;
 case 4:
  s->ticks=GetTimerElapsed(g_lipsTimer,0,0);
  s->phase=s->ticks/6;
  if(s->phase&1) {
   if(!(s->lastPhase&1)) {
    ShowLipsCursor(o->untimed,o->choice-1);
    SetRedraw(14,1);
    s->lastPhase=s->phase;
   }
  } else {
   if(s->lastPhase&1) {
    ShowLipsCursor(o->untimed,-1);
    SetRedraw(14,1);
    s->lastPhase=s->phase;
   }
  }
  if(s->phase>=9) {
   s->lastPhase=0;
   s->phase=0;
   RestartTimer(g_lipsTimer);
   PlaySoundEffect(2);
   s->step=5;
   return;
  }
  break;
 case 5:
  v=GetTimerElapsed(g_lipsTimer,0,0);
  s->phase=v;
  if(v>=0x1e) {
   ShowLipsCursor(o->untimed,-1);
   GetTimerElapsed(g_lipsTimer,0,1);
   PlaySoundEffect(2);
   s->step=8;
   return;
  }
  break;
 case 6:
  DebugTrace0("LIPS_TIMEOUT\n");
  SetLipsResult(0);
  ShowLipsCursor(o->untimed,-1);
  WindowSetBaseColor(g_lipsWindow,0xc0c0ff);
  StopAnime(&g_lipsClockAnime);
  g_lipsClockAnime=PlayAnime(g_lipsClock,1,0x30,0x38,1,8,1);
  RestartTimer(g_lipsTimer);
  PlaySoundEffect(8);
  g_lipsSteamLeft=PlayAnimeEx(g_lipsSteam,0,0,0x18,0,0,8,1,0);
  g_lipsSteamRight=PlayAnimeEx(g_lipsSteam,0,0x280,0x18,0,0,8,1,0x10);
  s->steamLeftDone=0;
  s->lastPhase=0;
  SetRedraw(14,1);
  s->step=7;
  return;
 case 7:
  v=GetTimerElapsed(g_lipsTimer,0,0);
  s->ticks=v;
  if(s->steamLeftDone==0) {
   if(IsAnimeFinished(g_lipsSteamLeft)) {
    StopAnime(&g_lipsSteamLeft);
    SetRedraw(14,1);
    ++s->steamLeftDone;
   }
  }
  if(s->lastPhase==0) {
   if(IsAnimeFinished(g_lipsSteamRight)) {
    StopAnime(&g_lipsSteamRight);
    SetRedraw(14,1);
    ++s->lastPhase;
   }
  }
  if(s->ticks>0x78&&s->ticks>0x96) {
   GetTimerElapsed(g_lipsTimer,0,1);
   PlaySoundEffect(2);
   s->step=8;
   return;
  }
  break;
 case 8:
 case 13:
  StopAnime(&g_lipsClockAnime);
  g_lipsSlide=StartWindowMotion(g_lipsWindow,100,0,0xc,100,0,0xc,1,0x21);
  SetHandleAutoClear(&g_lipsSlide);
  s->step=0xe;
  return;
 case 9:
  if(g_lipsSlide==0) {
   o->choice=1;
   ShowLipsCursor(o->untimed,0);
   s->step=0xa;
   return;
  }
  break;
 case 10:
  if(LipsSelect(o)!=0) {
   s->ticks=0;
   s->lastPhase=0;
   s->phase=0;
   g_lipsTimer=CreateTimer();
   s->step=0xb;
   return;
  }
  break;
 case 11:
  s->ticks=GetTimerElapsed(g_lipsTimer,0,0);
  s->phase=s->ticks/6;
  if(IsButtonHeld(2)) s->phase=9;
  if(s->phase&1) {
   if(!(s->lastPhase&1)) {
    ShowLipsCursor(o->untimed,o->choice-1);
    SetRedraw(14,1);
    s->lastPhase=s->phase;
   }
  } else {
   if(s->lastPhase&1) {
    ShowLipsCursor(o->untimed,-1);
    SetRedraw(14,1);
    s->lastPhase=s->phase;
   }
  }
  if(s->phase>=9) {
   s->lastPhase=0;
   s->phase=0;
   RestartTimer(g_lipsTimer);
   s->step=0xc;
   return;
  }
  break;
 case 12:
  v=GetTimerElapsed(g_lipsTimer,0,0);
  s->phase=v;
  if(v>=0x1e) {
   ShowLipsCursor(o->untimed,-1);
   GetTimerElapsed(g_lipsTimer,0,1);
   PlaySoundEffect(2);
   s->step=0xd;
   return;
  }
  break;
 case 14:
  if(g_lipsSlide==0) {
   FreeLipsCursors();
   CloseLipsWindow();
   FreeLipsSprites();
   EndTask(task);
  }
  break;
 }
}

/* The choice, each frame: OK takes the highlighted line (sound 4; its number, else 0); up and down, or the mouse
   over a line, highlight another (sound 3). */
int LipsSelect(LipsChoice* c){
int GetCursorX(...),GetCursorY(...),GetLastCursorX(...),GetLastCursorY(...),IsButtonPressed(...),PlaySoundEffect(...),DebugTrace1(...),SetLipsResult(...);
int IsInRect(int,int,RECT);
int ShowLipsCursor(char,int);

int a;unsigned short orig;int b;RECT rects[3];int i;
orig=c->choice;
a=GetCursorX();
b=GetCursorY();
if(IsButtonPressed(0)){
DebugTrace1("Lips Selected %d\n",c->choice);
SetLipsResult(c->choice);
PlaySoundEffect(4);
return c->choice;
}
if(a==GetLastCursorX()&&b==GetLastCursorY()){
if(IsButtonPressed(5)){
if(--c->choice<=0) c->choice=g_lipsCount;
ShowLipsCursor(c->untimed,c->choice-1);
}
if(IsButtonPressed(6)){
++c->choice;
if(c->choice>g_lipsCount) c->choice=1;
ShowLipsCursor(c->untimed,c->choice-1);
}
}else{
switch(c->untimed){
case 1:
for(i=0;i<g_lipsCount;++i)((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&rects[i],0x50,g_lipsY[i]+0x70,0x230,g_lipsY[i]+0x90);
break;
case 0:
for(i=0;i<g_lipsCount;++i)((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&rects[i],0x50,g_lipsY[i]+0x80,0x230,g_lipsY[i]+0xa0);
break;
}
for(i=0;i<g_lipsCount;++i){
if(IsInRect(a,b,rects[i])){
c->choice=(unsigned short)(i+1);
if((unsigned short)(i+1)!=orig) ShowLipsCursor(c->untimed,(unsigned short)(i+1)-1);
}
}
}
if(c->choice!=orig) PlaySoundEffect(3);
return 0;
}

void DrawLipsTimerPart(Rect_00423FB0);
/* The time bar: it runs round the window from the bottom's middle, as the time goes (528 steps); 1 when the time
   is out. */
int DrawLipsTimer(LipsChoice* c){int SetRedraw(int,int);int result=0;Rect_00423FB0 a,b;unsigned int n=c->elapsed*528 / c->timeLimit;if(n>528)n=528;
if(n<212){((int(__stdcall*)(Rect_00423FB0*,int,int,int,int))SetRect)(&a,232-n,214,232,220);DrawLipsTimerPart(a);((int(__stdcall*)(Rect_00423FB0*,int,int,int,int))SetRect)(&b,312,214,n+312,220);DrawLipsTimerPart(b);SetRedraw(14,1);}else{
((int(__stdcall*)(Rect_00423FB0*,int,int,int,int))SetRect)(&a,20,214,232,220);DrawLipsTimerPart(a);((int(__stdcall*)(Rect_00423FB0*,int,int,int,int))SetRect)(&b,312,214,524,220);DrawLipsTimerPart(b);
if(n<378){((int(__stdcall*)(Rect_00423FB0*,int,int,int,int))SetRect)(&a,20,432-n,26,220);DrawLipsTimerPart(a);((int(__stdcall*)(Rect_00423FB0*,int,int,int,int))SetRect)(&b,518,432-n,524,220);DrawLipsTimerPart(b);SetRedraw(14,1);}else{
((int(__stdcall*)(Rect_00423FB0*,int,int,int,int))SetRect)(&a,20,54,26,220);DrawLipsTimerPart(a);((int(__stdcall*)(Rect_00423FB0*,int,int,int,int))SetRect)(&b,518,54,524,220);DrawLipsTimerPart(b);((int(__stdcall*)(Rect_00423FB0*,int,int,int,int))SetRect)(&a,26,54,n-352,60);DrawLipsTimerPart(a);((int(__stdcall*)(Rect_00423FB0*,int,int,int,int))SetRect)(&b,896-n,54,518,60);DrawLipsTimerPart(b);
SetRedraw(14,1);}}
if(c->elapsed>c->timeLimit)result=1;return result;}

void DrawLipsTimerPart(Rect_00423FB0 r) {
 int PaintRect(...); int WindowBltToSprite(...); 
 if(r.left!=r.right && r.top!=r.bottom) {
 PaintRect(12,255,r,0);
 WindowBltToSprite(g_lipsWindow,1,r,r,12,1);
 }
}

/* The LIPS' music, by the time limit: TE06.wav, TE06_00..08.wav (the longer the slower). */
int PlayLipsSound(LipsChoice* c)
{
  int DebugTrace1(...);
  int SePlay(...);
  
  char *buf;
  int n = 0;
  if (c->timeLimit <= 0x78) n = 1;
  if (c->timeLimit > 0x78 &&
      c->timeLimit <= 0x96) n = 2;
  if (c->timeLimit > 0x96 &&
      c->timeLimit <= 0xb4) n = 3;
  if (c->timeLimit > 0xb4 &&
      c->timeLimit <= 0xc8) n = 4;
  if (c->timeLimit > 0xc8 &&
      c->timeLimit <= 0xf0) n = 5;
  if (c->timeLimit >= 0x168 &&
      c->timeLimit < 0x1a4) n = 6;
  if (c->timeLimit >= 0x1a4 &&
      c->timeLimit < 0x258) n = 7;
  if (c->timeLimit >= 0x258 &&
      c->timeLimit < 0x4b0) n = 8;
  if (c->timeLimit >= 0x4b0) n = 9;
  buf = (char *)::operator new(0x100);
  if (n == 0)
    wsprintfA(buf, "%s%s06%s", "sakura1\\system\\SE\\", "TE", ".wav");
  else
    wsprintfA(buf, "%s%s06_%.02d%s", "sakura1\\system\\SE\\", "TE", n - 1, ".wav");
  DebugTrace1("Play LipsTEFFECT File = %s\n", buf);
  SePlay(buf);
  ::operator delete((void*)buf);
  return 1;
}
