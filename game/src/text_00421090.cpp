/* 16 functions from 0x00421090 to 0x00421E70: the eye-catch (CSakuraIcat, include/eyecatch.h; its global
   object's initialiser at 0x421090 first). */
#include "common.h"
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include "task.h"
#include "gamestate.h"
#include "eyecatch.h"

/* The eye-catch's data, in the order the game has it (.bss from 0x607370; its .data is its strings). */
char* g_eyecatchLines[3] = {0};   /* the menu's three lines (func_004210A0) */
unsigned g_eyecatchSprites = 0;   /* ic01.spr: the eye-catch, the window closed and open */
int g_eyecatchTimer = 0;
int g_eyecatchAnime = 0;          /* the window's open or close animation (StartWindowMotion's handle) */
int g_eyecatchWindow = 0;         /* the menu's window (WindowOpen's) */
int D_0060738C[3] = {0};   /* (nothing refers to it by its address) */

/* The runtime calls func_00421090 at startup: the initialiser of the eye-catch's global object (func_004210A0
   builds it, func_00421110 registers func_00421120, which frees it, with atexit). As for the debug menu's
   (text_0040D410), the compiler's four functions are written out as functions and their entry in the
   initialisers' list too. */
void func_00421090();
#pragma data_seg(".CRT$XCU")
void (*D_0052904C)() = func_00421090;
#pragma data_seg()

void func_00421120(void);
void func_004210A0();
void func_00421110();
void LoadSaveBg();
void LoadTrustBg();
int IsInRect(int,int,RECT);
void func_00421090() { func_004210A0(); func_00421110(); }

void func_004210A0() {
 for(int i=0;i<12;i+=4) *(char**)((char*)g_eyecatchLines+i)=(char*)::operator new(16);   /* (i counts bytes, as the game's code does) */
 lstrcpy(g_eyecatchLines[0]," \203Z\201[\203u\202\267\202\351 ");                      /* " セーブする " */
 lstrcpy(g_eyecatchLines[1]," \221\340\210\365\202\314\217\363\213\265 ");              /* " 隊員の状況 " */
 lstrcpy(g_eyecatchLines[2],"\203Q\201[\203\200\202\360\215\304\212J");                 /* "ゲームを再開" */
 g_eyecatchSprites=0; g_eyecatchTimer=0; g_eyecatchAnime=0; g_eyecatchWindow=0;
}

void func_00421110(void) { atexit(func_00421120); }

void func_00421120(void)
{
  int i = 0;
  do {
    ::operator delete(*(char**)((char*)g_eyecatchLines + i));
    i = i + 4;
  } while (i < 0xc);
}

void EyecatchSeq(CGameTask* task);
/* Starts the eye-catch: the planes reset to the full screen, its task. */
void StartEyecatchMenu() {
int SetPlaneEnabled(...);int GetPlane(...);int ClearSurface(...);int DestroyMessageWindow(...);int GetPlaneOrder(...);int SwapPlaneOrder(...);

int* p;
SetPlaneEnabled(5,0);SetPlaneEnabled(6,0);SetPlaneEnabled(7,0);SetPlaneEnabled(8,0);
p=(int*)GetPlane(5);   /* (display.h's Plane: scroll 0, 0, at 0, 0, 640x480; as ints, as the other files' copies) */
p[0]=0;p[1]=0;p[4]=0;p[5]=0;p[6]=640;p[7]=480;
p=(int*)GetPlane(6);
p[0]=0;p[1]=0;p[4]=0;p[5]=0;p[6]=640;p[7]=480;
p=(int*)GetPlane(7);
p[0]=0;p[1]=0;p[4]=0;p[5]=0;p[6]=640;p[7]=480;
ClearSurface(5,1);ClearSurface(8,1);DestroyMessageWindow();
unsigned a=GetPlaneOrder(6);unsigned b=GetPlaneOrder(5);if(b>a)SwapPlaneOrder(5,6);
SetPlaneEnabled(8,1);
p=(int*)::operator new(0x10);
memset(p,0,16);
StartTask(0,EyecatchSeq,"CSakuraIcat::Icat_SvCnt",p,0);
}

bool IsEyecatchMenuRunning(void)
{
  return FindTask("CSakuraIcat::Icat_SvCnt") != 0;
}

/* The eye-catch's task: fade in, the music (sm01.wav), open the window, the choice; save or the members' state
 * and back; resume: close it, fade the music out, end. The sounds: PlaySoundEffect's (1 back, 2 chosen, 3 moved,
 * 4 OK, 5 refused). */
void EyecatchSeq(CGameTask* task) {
int StartScreenFadeMs(...),IsScreenFadeDone(...),LoadEyecatchSprites(...),StartMouseCursorSeq(...),ShowMouseCursor(...),BgmPlay(...),CreateTimer(...),GetTimerElapsed(...),SetRedraw(...),StartWindowMotion(...),SetHandleAutoClear(...),EyecatchMenuChoice(...),IsButtonPressed(...),DebugTrace0(...),EnterEyecatchSub(...),BupOpenMenu(...),BupIsMenuClosed(...),ReturnFromEyecatchSub(...),StartTrustPanel(...),IsTrustPanelOpen(...),BgmSetVolume(...),BgmFadeDone(...),BgmStop(...),FreeEyecatchMenu(...);
void DrawEyecatchWindow(EyecatchMenu*); void DrawEyecatchLines(EyecatchMenu*);


void PlaySoundEffect(int);
SystemData* g;
char buf[256];
unsigned char* state=(unsigned char*)task->data;   /* [0] 1: over (not read), [1] the step */
EyecatchMenu* d=(EyecatchMenu*)task->data2;
if(!d) d=(EyecatchMenu*)g;   /* (g not set yet: as the game's code, which keeps d where g goes; d is first used
                                after step 0 has made it) */
g=GetSystemData();
switch(state[1]) {
case 0: {
state[0]=0;
if(task->data2) ::operator delete(task->data2);
EyecatchMenu* q=(EyecatchMenu*)::operator new(0x20);
if(!q){state[0]=1;state[1]=0x5d;return;}
task->data2=q;
q->field_04=0x500000; q->field_08=0xffe00000;
q->field_10=0x100; q->field_12=0x100; q->field_14=0;
q->open=0; q->field_00=0; q->step=0; q->choice=3; q->inTrust=0; q->noSave=0;
if(g->field_4C&2) q->noSave=1;
StartScreenFadeMs(0,0x100,0x3e8);
++state[1];return;
}
case 1:
if(!IsScreenFadeDone())return;
LoadEyecatchSprites(); DrawEyecatchWindow(d); DrawEyecatchLines(d);
if(StartMouseCursorSeq()) {++state[1];return;}
ShowMouseCursor(); ++state[1]; return;
case 2:
wsprintfA(buf,"%s%s%s","sakura1\\bgm\\","sm01",".wav");
BgmPlay(buf);
g_eyecatchTimer=CreateTimer();
StartScreenFadeMs(0x100,0,0x3e8);
state[1]=9;return;
case 9:
if(IsScreenFadeDone()) ++state[1];
return;
case 10:
if((unsigned)GetTimerElapsed(g_eyecatchTimer,0,0)<=8)return;
GetTimerElapsed(g_eyecatchTimer,0,1);
DrawEyecatchWindow(d); DrawEyecatchLines(d);
SetRedraw(0xe,1);
g_eyecatchAnime=StartWindowMotion(g_eyecatchWindow,0,0,0,0,0x5a,0xb,2,0x21);
SetHandleAutoClear(&g_eyecatchAnime);
++state[1];return;
case 11:
if(g_eyecatchAnime)return;
if(!d->open){d->field_14=0x5a;d->open=1;DrawEyecatchWindow(d); DrawEyecatchLines(d);
SetRedraw(0xe,1);
g_eyecatchAnime=StartWindowMotion(g_eyecatchWindow,0,0,0,0x5a,0,0xb,2,0x21);
SetHandleAutoClear(&g_eyecatchAnime);return;}
d->field_14=0;
if(!d->noSave)d->choice=0; else d->choice=1;
++state[1];
DrawEyecatchWindow(d); DrawEyecatchLines(d);
return;
case 12: {
int b=EyecatchMenuChoice(d);
if(IsButtonPressed(0)){
switch(d->choice){
case 0: if(d->noSave){PlaySoundEffect(5);} else {PlaySoundEffect(4);state[1]=0x14;} break;
case 1: PlaySoundEffect(4);state[1]=0x1e;break;
case 2: PlaySoundEffect(4);state[1]=0x5a;break;
}
}
if(!b)return;
DrawEyecatchLines(d); SetRedraw(0xe,1);
return;
}
case 0x14:
PlaySoundEffect(2); d->step=0; ++state[1]; DebugTrace0("Select ADV SAVE\n");
case 0x15:
if(EnterEyecatchSub(d,0)) ++state[1];
return;
case 0x16:
BupOpenMenu(task,1); ++state[1]; return;   /* (the save menu) */
case 0x17:
if(!BupIsMenuClosed()){ if(StartMouseCursorSeq())return; ShowMouseCursor(); return; }
d->step=0; ++state[1];
case 0x18:
++state[1];
case 0x19:
if(ReturnFromEyecatchSub(d)) state[1]=0x50;
return;
case 0x1e:
PlaySoundEffect(2); d->step=0; d->inTrust=1; ++state[1]; DebugTrace0("Select VIEW TRUST\n");
case 0x1f:
if(EnterEyecatchSub(d,1)) ++state[1];
return;
case 0x20:
StartTrustPanel(task); ++state[1]; return;   /* (the trust panel) */
case 0x21:
if(IsTrustPanelOpen())return;
d->step=0; ++state[1];
case 0x22:
++state[1];
case 0x23:
if(ReturnFromEyecatchSub(d)){state[1]=0x50;d->inTrust=0;}
return;
case 0x50:
PlaySoundEffect(1); DrawEyecatchWindow(d); DrawEyecatchLines(d);
g_eyecatchAnime=StartWindowMotion(g_eyecatchWindow,0,100,0xc,0,100,0xc,1,0x21);
SetHandleAutoClear(&g_eyecatchAnime);
++state[1];
case 0x51:
if(g_eyecatchAnime)return;
SetRedraw(0xe,1);
d->field_10=0x100; d->field_12=0x100;
state[1]=0xc;return;
case 0x5a:
d->field_14=0;
g_eyecatchAnime=StartWindowMotion(g_eyecatchWindow,0,0,0,0,0x5a,0xb,2,0x21);
SetHandleAutoClear(&g_eyecatchAnime);
++state[1];
case 0x5b:
if(g_eyecatchAnime)return;
if(d->open==1){
d->field_14=0x5a; d->open=0;
DrawEyecatchWindow(d); DrawEyecatchLines(d);
SetRedraw(0xe,1);
g_eyecatchAnime=StartWindowMotion(g_eyecatchWindow,0,0,0,0x5a,0,0xb,2,0x21);
SetHandleAutoClear(&g_eyecatchAnime);
return;
}
d->field_14=0; ++state[1]; DrawEyecatchWindow(d); DrawEyecatchLines(d); return;
case 0x5c:
BgmSetVolume(0,0x3c); d->field_10=0x100; state[0]=1; ++state[1]; return;
case 0x5d:
if(BgmFadeDone()){BgmSetVolume(100,0);BgmStop();++state[1];}
case 0x5e:
DebugTrace0("EyeCatch Exit\n"); FreeEyecatchMenu(); task->proc=0; return;
default: return;
}
}

/* The eye-catch's sprites (LoadEyecatch's, then ic01.spr). */
void LoadEyecatchSprites(void)
{
  int LoadEyecatch(...);
  int LoadUnitSet(...);
  LoadEyecatch();
  g_eyecatchSprites = LoadUnitSet("sakura1\\icatch\\ic01.spr");
}

/* The eye-catch left on plane 4 (the closed window's picture), its sprites and the window freed. */
void FreeEyecatchMenu() {
 int GetUnitSetSprId(...); int DrawSpriteOn(...); int ReleaseUnitSetVar(...); int WindowClose(...);
 DrawSpriteOn(GetUnitSetSprId(g_eyecatchSprites,0),0x170,0x20,4,1);
 ReleaseUnitSetVar(&g_eyecatchSprites); WindowClose(&g_eyecatchWindow);
}

/* The window (made the first time, at 368, 32, 224x256) and its picture: ic01's sprite 0 closed, 1 open. */
void DrawEyecatchWindow(EyecatchMenu *menu) {
int WindowOpen(...),GetUnitSetSprId(...),DrawSpriteOn(...),WindowBltToSprite(...);
RECT a,b,c,d;
if(!g_eyecatchWindow){
SetRect(&a,0x170,0x20,0x250,0x120);
SetRect(&b,0x178,0x28,0x248,0x118);
SetRect(&c,0x178,0x28,0x248,0x118);
g_eyecatchWindow=WindowOpen(8,a,b,c,0xffff00,0);
}
DrawSpriteOn(GetUnitSetSprId(g_eyecatchSprites,menu->open),0,0,12,0);
SetRect(&d,0,0,224,256);
WindowBltToSprite(g_eyecatchWindow,1,d,d,12,1);
}

/* The menu's lines in the open window, the chosen one in red. */
void DrawEyecatchLines(EyecatchMenu* menu) {
int WindowClearSprite(...);int GetFont32Bold(void);unsigned WindowDrawSpriteText(int,int,char*,int,int,int,unsigned,unsigned);

if(menu->open!=1){WindowClearSprite(g_eyecatchWindow,0);return;}
int i=0;char** line=g_eyecatchLines;int y=48;
do {
if(menu->choice==i)WindowDrawSpriteText(g_eyecatchWindow,0,*line,8,y,GetFont32Bold(),0x4040F0,0xc0c0c0);
else WindowDrawSpriteText(g_eyecatchWindow,0,*line,8,y,GetFont32Bold(),0xf0f0f,0xc0c0c0);
y+=48;++i;++line;
}while(y<192);
}



/* The choice moved by the mouse (over a line) or up and down; the line + 1 when it changed (with a sound), else 0. */
int EyecatchMenuChoice(EyecatchMenu* menu)
{
  int WindowGetTextRect(...);
  int GetCursorX(...);
  int GetCursorY(...);
  int GetLastCursorX(...);
  int GetLastCursorY(...);
  int IsButtonPressed(...);
  int PlaySoundEffect(...);

  int state[2]; state[0] = 0;   /* (the result and the cursor's x in one array: steering, as the game's stack) */
  char old = menu->choice;
  state[1] = GetCursorX();
  int y = GetCursorY();
  RECT rects[3];
  RECT r;
  {
    RECT buf;
    r = *(RECT *)WindowGetTextRect(&buf, g_eyecatchWindow);   /* (the window's rectangle) */
  }
  int top = r.top + 0x54;
  int i;
  for (i = 0; i < 3; i++) {
    rects[i].left = r.left;
    rects[i].top = top - 0x30;
    rects[i].right = r.right;
    rects[i].bottom = top;
    top += 0x30;
  }
  bool flag;
  flag = (menu->noSave != 0);
  if (state[1] != GetLastCursorX() || y != GetLastCursorY()) {
    int u = flag;
    for (; u < 3; u++) {
      if (IsInRect(state[1], y, rects[u])) {
        menu->choice = u;
        if ((char)u == old)
          goto out;
        goto done;
      }
    }
  }
  if (menu->choice > 2)
    menu->choice = 2;
  if (IsButtonPressed(5) != 0) {
    if (menu->choice <= flag)
      menu->choice = 2;
    else
      menu->choice -= 1;
    if ((char)menu->choice == old)
      goto out;
  } else {
    if (IsButtonPressed(6) == 0)
      goto out;
    if (menu->choice >= 2)
      menu->choice = flag;
    else
      menu->choice += 1;
    if ((char)menu->choice != old) {
      PlaySoundEffect(3);
      return menu->choice + 1;
    }
    goto out;
  }
done:
  PlaySoundEffect(3);
  return menu->choice + 1;
out:
  return *(volatile int*)&state[0];
}

/* Leaves the menu for the save menu (toTrust 0) or the members' state (1): the window closes, the background
 * cross-fades in. 1 once done. */
int EnterEyecatchSub(EyecatchMenu* menu, char toTrust) {
int ComposePlanes(...); int StartWindowMotion(...); int SetHandleAutoClear(...); int WindowClose(...); int SetRedraw(...); int StartCrossFade(...); int IsCrossFadeDone(...);

int result=0;
switch(menu->step){
case 0: ComposePlanes(4,9);g_eyecatchAnime=StartWindowMotion(g_eyecatchWindow,100,0,12,100,0,12,1,33);SetHandleAutoClear(&g_eyecatchAnime);++menu->step;
case 1: if(!g_eyecatchAnime){WindowClose(&g_eyecatchWindow);SetRedraw(14,1);menu->field_10=0;++menu->step;menu->field_12=0;}break;
case 2: if(!toTrust)LoadSaveBg();else LoadTrustBg();StartCrossFade(4,62);++menu->step;break;
case 3: if(IsCrossFadeDone())result=1;break;
}return result;
}

void LoadSaveBg(void) {
    int LoadPicture(...);
    LoadPicture("sakura1\\system\\sis_bg.spr", 0, 0, 0, 4);
}

void LoadTrustBg(void) {
    int LoadPicture(...);
    LoadPicture("sakura1\\icatch\\shinrai.spr", 0, 0, 0, 4);
}

/* Back from the save menu or the members' state: the eye-catch cross-fades in again. 1 once done. */
int ReturnFromEyecatchSub(EyecatchMenu* menu)
{
    int ComposePlanes(...);
    int LoadEyecatch(...);
    int StartCrossFade(...);
    int IsCrossFadeDone(...);
    int r = 0;
    switch (menu->step) {
    case 0:
        ++menu->step;
        break;
    case 1:
        ComposePlanes(8, 9);
        LoadEyecatch();
        StartCrossFade(8, 0x3e);
        ++menu->step;
        break;
    case 2:
        if (IsCrossFadeDone())
            r = 1;
        break;
    }
    return r;
}
