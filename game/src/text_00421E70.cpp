/* 19 functions from 0x00421E70 to 0x00422800: the icon and the mouse cursor (CSakuraIcon, include/cursor.h; its
   global object's initialiser at 0x421E70 first). */
#include "common.h"
#include <stdlib.h>
#include <string.h>
#include "task.h"
#include "trace.h"
#include "cursor.h"
int PlayAnime(...);
int StopAnime(int* handle);
int SetRedraw(int plane, int on);
void IconSeq(CGameTask* task);
void MouseCursorSeq(CGameTask* task);

/* The icon's data, in the order the game has it (.bss from 0x607398; its .data is its strings). */
char D_00607398 = 0;         /* (cleared, not read) */
char D_00607399 = 0;         /* (cleared, not read) */
char D_0060739A = 0;         /* (cleared, not read) */
char g_iconSteady = 0;       /* 1: no opening or closing is playing (not read) */
char g_icon = 0;             /* the icon's animation shown (cursor.h); ICON_NONE */
unsigned g_iconSprites = 0;  /* icon2.spr */
int g_iconHandle = 0;        /* the icon's animation */
int g_waitIconHandle = 0;    /* ShowWaitIcon's */
int g_cursorSprites = 0;     /* point.spr */
int g_cursorHandle = 0;      /* the mouse cursor's animation */

/* The runtime calls func_00421E70 at startup: the initialiser of the icon's global object (func_00421E80 builds
   it, func_00421EB0 registers its destructor with atexit). As for the debug menu's (text_0040D410), the
   compiler's four functions are written out as functions and their entry in the initialisers' list too. */
void func_00421E70();
#pragma data_seg(".CRT$XCU")
void (*D_00529050)() = func_00421E70;
#pragma data_seg()

void func_00421E80();
void func_00421EB0();

void func_00421E70() { func_00421E80(); func_00421EB0(); }

void func_00421E80(void)
{
    D_00607398 = 0;
    D_00607399 = 0;
    D_0060739A = 0;
    g_iconSprites = 0;
    g_iconHandle = 0;
    g_waitIconHandle = 0;
    g_cursorSprites = 0;
    g_cursorHandle = 0;
}

void func_00421EB0(void) {
    void func_00421EC0(void);
    atexit(func_00421EC0);
}

void func_00421EC0(void) {
}

/* Asks for an icon (cursor.h: 0 the plain one, 3 ... 21); IconSeq opens it. */
void SetIcon(unsigned char icon) {
int GetCursorX(...);int GetCursorY(...);

CGameTask* task=FindTask("CSakuraIcon::IconSeq");
if(task) {IconSeqState* s=(IconSeqState*)task->data;
int y;int x; x=GetCursorX();y=GetCursorY();x-=24;y-=24;
if(x<0)x=0;if(y<0)y=0;if(x+48U>640)x=592;if(y+48U>480)y=432;
switch(s->state){
case 0:case 1:g_icon=icon;return;
case 10:if(!icon)s->state=20;else {if((*(unsigned*)&g_icon&255)==icon-2)return;g_icon=icon-2;}
StopAnime(&g_iconHandle);g_iconHandle=PlayAnime(g_iconSprites,*(unsigned*)&g_icon&255,x,y,0,8,1);return;
case 20:if(icon){g_icon=icon-2;s->state=10;StopAnime(&g_iconHandle);g_iconHandle=PlayAnime(g_iconSprites,*(unsigned*)&g_icon&255,x,y,0,8,1);return;}break;
case 30:if(!icon){s->state=20;StopAnime(&g_iconHandle);g_iconHandle=PlayAnime(g_iconSprites,*(unsigned*)&g_icon&255,x,y,0,8,1);return;}s->next=icon;
}}}

char GetIcon(void) {
    return g_icon;
}

int LoadIconSprites(){int ReleaseSpriteSet(...);int LoadSpriteSet(...);if(g_iconSprites)ReleaseSpriteSet(&g_iconSprites);g_iconSprites=LoadSpriteSet("sakura1\\system\\icon\\icon2.spr");return g_iconSprites!=0;}

void FreeIconSprites(void)
{
  int ReleaseSpriteSet(...);
  if (g_iconSprites != 0) {
    ReleaseSpriteSet(&g_iconSprites);
    g_iconSprites = 0;
  }
}

int StartIconSeq(){int GetGameTime(...);int SetKeyMouse(...);int HideSystemCursor(...);if(FindTask("CSakuraIcon::IconSeq")){DebugTrace0("IconSeq Alreadt Stayed\n");return 0;}IconSeqState* s=(IconSeqState*)::operator new(12);s->state=0;s->field_02=99;s->next=99;s->shown=99;s->start=GetGameTime();StartTask(0,&IconSeq,"CSakuraIcon::IconSeq",s,0);g_icon=99;g_iconSteady=1;SetKeyMouse(1);HideSystemCursor();HideMouseCursor();return 1;}

void EndIconSeq(){int SetKeyMouse(...);int ShowSystemCursor(...);CGameTask* task=FindTask("CSakuraIcon::IconSeq");if(task){task->proc=0;StopAnime(&g_iconHandle);SetKeyMouse(0);ShowSystemCursor();ShowMouseCursor();}}

/* Moves the icon with the cursor and plays the openings and closings between the icons asked for. */
void IconSeq(CGameTask* task) {
 int GetCursorX(...);int GetCursorY(...);int GetGameTime(...);int MoveAnime(...);int SetRedraw(...);int IsAnimeFinished(...);

 IconSeqState* s=(IconSeqState*)task->data;
 int x=GetCursorX();int y=GetCursorY();x-=24;y-=24;
 unsigned now=GetGameTime(),start=s->start;
 if((now>=start?now-start:now-start)>16&&g_icon!=99){MoveAnime(g_iconHandle,x,y);SetRedraw(14,1);}
 switch(s->state){
 case 0:D_00607398=0;D_00607399=0;D_0060739A=0;++s->state;break;
 case 1:
 g_iconSteady=1;
 if(g_icon!=0&&g_icon!=3&&g_icon!=6&&g_icon!=9&&g_icon!=12&&g_icon!=15&&g_icon!=18&&g_icon!=21&&g_icon!=99)g_icon=0;
 if(g_icon==99){g_icon=99;s->shown=99;s->next=g_icon;s->field_02=g_icon;StopAnime(&g_iconHandle);break;}
 if((unsigned char)g_icon!=s->shown&&s->shown!=99){
 if(g_icon==0){g_iconSteady=0;g_icon=s->shown-1;StopAnime(&g_iconHandle);g_iconHandle=PlayAnime(g_iconSprites,*(unsigned*)&g_icon&255,x,y,0,8,1);s->state=20;goto update;}
 else if(s->shown==0){g_iconSteady=0;g_icon-=2;StopAnime(&g_iconHandle);g_iconHandle=PlayAnime(g_iconSprites,*(unsigned*)&g_icon&255,x,y,0,8,1);s->state=10;goto update;}
 else {g_iconSteady=0;unsigned char old=s->shown;s->next=g_icon;g_icon=old-1;StopAnime(&g_iconHandle);g_iconHandle=PlayAnime(g_iconSprites,*(unsigned*)&g_icon&255,x,y,0,8,1);s->state=30;goto update;}
 }else{if(IsAnimeFinished(g_iconHandle)){StopAnime(&g_iconHandle);g_iconHandle=PlayAnime(g_iconSprites,*(unsigned*)&g_icon&255,x,y,1,8,1);}update:s->shown=g_icon;}break;
 case 10:if(g_icon==99)s->state=1;else if(IsAnimeFinished(g_iconHandle)){s->shown=g_icon+2;g_icon=s->shown;StopAnime(&g_iconHandle);g_iconHandle=PlayAnime(g_iconSprites,*(unsigned*)&g_icon&255,x,y,0,8,1);s->state=1;}break;
 case 20:if(g_icon==99)s->state=1;else if(IsAnimeFinished(g_iconHandle)){s->shown=0;g_icon=0;StopAnime(&g_iconHandle);g_iconHandle=PlayAnime(g_iconSprites,*(unsigned*)&g_icon&255,x,y,0,8,1);s->state=1;}break;
 case 30:if(g_icon==99)s->state=1;else if(IsAnimeFinished(g_iconHandle)){g_icon=s->next-2;StopAnime(&g_iconHandle);g_iconHandle=PlayAnime(g_iconSprites,*(unsigned*)&g_icon&255,x,y,0,8,1);s->state=10;}break;
 }if((unsigned char)g_icon>21)g_icon=99;
}

/* icon2.spr's animation 22 at the bottom of the screen: while the script waits for the player (text_00424140). */
void ShowWaitIcon(){if(!g_waitIconHandle)g_waitIconHandle=PlayAnime(g_iconSprites,22,320,440,1,8,1);}

void HideWaitIcon(void) {
    StopAnime(&g_waitIconHandle);
    g_waitIconHandle = 0;
}

int StartMouseCursorSeq(){if(FindTask("CSakuraIcon::MouseCursorSeq"))return 0;StartTaskWithBuffer(0,&MouseCursorSeq,"CSakuraIcon::MouseCursorSeq");return 1;}

void EndMouseCursorSeq() { CGameTask* task=FindTask("CSakuraIcon::MouseCursorSeq"); if(task) ((CursorSeqState*)task->data)->state=3; }

/* Loads point.spr, plays it at the cursor and moves it there every frame until ended. */
void MouseCursorSeq(CGameTask* task) {
int GetCursorX(...);int GetCursorY(...);int LoadSpriteSet(...);int HideSystemCursor(...);int MoveAnimeEx(...);int SetRedraw(...);int ShowSystemCursor(...);
CursorSeqState* s=(CursorSeqState*)task->data;
int x=GetCursorX(),y=GetCursorY();
switch(s->state){
case 0: if(!g_cursorSprites)g_cursorSprites=LoadSpriteSet("sakura1\\system\\icon\\point.spr");HideSystemCursor();++s->state;return;
case 1: if(g_cursorHandle)StopAnime(&g_cursorHandle);g_cursorHandle=PlayAnime(g_cursorSprites,0,x,y,1,2,1);++s->state;return;
case 2: if(g_cursorHandle){int GetLastCursorX(...),GetLastCursorY(...);MoveAnimeEx(g_cursorHandle,x,y,x!=GetLastCursorX()||y!=GetLastCursorY());}return;   /* PORT: the game moves the cursor without asking for its plane to be drawn again (0 here), so it showed in its new place only when something else on the screen changed: a few times a second while a message waits or on the title's menu. Drawn again whenever it has moved */
case 3: task->proc=0;StopAnime(&g_cursorHandle);SetRedraw(14,1);ShowSystemCursor();
}
}

bool IsMouseCursorSeqRunning(void)
{
  return FindTask("CSakuraIcon::MouseCursorSeq") != 0;
}

void ShowMouseCursor(void)
{
  int GetCursorX(...);
  int GetCursorY(...);
  int HideSystemCursor(...);
  int x;
  int y;

  StartMouseCursorSeq();
  x = GetCursorX();
  y = GetCursorY();
  HideSystemCursor();
  if (g_cursorHandle == 0) {
    g_cursorHandle = PlayAnime(g_cursorSprites,0,x,y,1,2,1);
  }
}

void HideMouseCursor(){DebugTrace0("HideMouseCursor\n");if(FindTask("CSakuraIcon::MouseCursorSeq")&&g_cursorHandle){StopAnime(&g_cursorHandle);SetRedraw(14,1);}}
