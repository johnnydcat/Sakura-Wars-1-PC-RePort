/* 33 functions from 0x0043E090 to 0x00440050: the trust panel and the faces (CSakuraTrust; its global object's initialiser at 0x43E090 first), then WinMain and the main window's procedure. */
#include "common.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "layout.h"
#include "task.h"
#include "gamestate.h"
#include "macro.h"

/* The trust panel (CSakuraTrust::CheckKaoPanel: the heroines' faces, kao_p.spr, and how their trust in Ogami
   changed, shinriad.spr): the six rows are Sakura, Maria, Iris, Kohran, Sumire and Kanna (names[], the kinds 0..5).
   The trust panel's data, in the order the game has it (.bss from 0x655A20; its .data is its strings): its global
   object, CSakuraTrust (func_0043F850 builds it, func_0043E0C0 frees its strings at exit). */
struct TrustRow {
    unsigned short kind;            /* +0x0 the heroine (names[]: 0 Sakura .. 5 Kanna), 6 none (the low byte read) */
    unsigned short change;          /* +0x2 her trust's change, from 0x8000 (the macro's variable 10*k+11) */
    unsigned short trust;           /* +0x4 her trust (variable 10*k+10): the rows are sorted by it */
};
struct CSakuraTrust {
    TrustRow rows[6];               /* +0x000 the six rows, sorted by SortTrustRows */
    char *windows[12];              /* +0x024 "TrustPanel Window00".. */
    char *faces[12];                /* +0x054 "TrustPanel Face00".. */
    unsigned char faceOf[7][4];     /* +0x084 the faces (kao_p.spr) of each kind: [0] [1] the first set's (as it
                                       is, her trust risen much), [2] [3] the second's ([6]: none) */
    char *names[6];                 /* +0x0A0 the kinds' names */
    char *words[19];                /* +0x0B8 the words of the values, the levels' and the digits */
    int image;                      /* +0x104 kao_p.spr */
    int images[12];                 /* +0x108 each panel's face */
    int blits[12];                  /* +0x138 the face drawn on the panel */
    int timer;                      /* +0x168 */
    int timers[12];                 /* +0x16C each panel's delay */
    int effects[12];                /* +0x19C each panel's turning over (StartSpriteMotion) */
    int moves[12];                  /* +0x1CC each panel's slide in or out (StartWindowMotion) */
    int panels[12];                 /* +0x1FC the panels' windows */
};
LAYOUT_CHECK(CSakuraTrust, sizeof(CSakuraTrust) == 0x22C && OFFSET_IS(CSakuraTrust, image, 0x104) &&
             OFFSET_IS(CSakuraTrust, panels, 0x1FC));
int D_00655A20[2] = {0};   /* (nothing refers to it by its address) */
CSakuraTrust g_trust = {0};
int D_00655C54[6] = {0};   /* (nothing refers to it by its address) */

/* The runtime calls func_0043E090 at startup: the initialiser of the trust panel's global object (func_0043E0A0
   builds it, func_0043E0B0 registers its destructor with atexit). As for the debug menu's (text_0040D410), the
   compiler's four functions are written out as functions and their entry in the initialisers' list too. */
void func_0043E090();
#pragma data_seg(".CRT$XCU")
void (*D_00529074)() = func_0043E090;
#pragma data_seg()
/* CheckKaoPanel's task data (16 bytes). */
struct TrustTaskState {
    unsigned char closed;           /* +0x00 1 once the panels have gone */
    unsigned char step;             /* +0x01 */
    unsigned char pad_02[2];
    int field_04;                   /* +0x04 (cleared, never read) */
    unsigned char pad_08[8];
};
LAYOUT_CHECK(TrustTaskState, sizeof(TrustTaskState) == 0x10 && OFFSET_IS(TrustTaskState, field_04, 4));

/* A panel's state (CheckKaoPanel's task->data2 holds six: 0xD8 bytes). RunTrustPanel turns a panel over (a face,
   then the other side) after its delay; its slide in and out are CheckKaoPanel's. */
struct TrustPanel {
    unsigned char state;            /* +0x00 RunTrustPanel's: 0 waiting, 1 turning, 2 drawing, 3 over */
    unsigned char done;             /* +0x01 */
    unsigned char row;              /* +0x02 its row of g_trust.rows */
    unsigned char faceSet;          /* +0x03 the faces shown (SetTrustFace: faceOf's first set 1, second 2; 0 none) */
    unsigned char face;             /* +0x04 the face (kao_p.spr), 24 none */
    unsigned char nextFaceSet;      /* +0x05 faceSet once turned */
    unsigned char field_06;         /* +0x06 (set, never read) */
    unsigned char drawMode;         /* +0x07 what the panel shows once turned (DrawTrustPanel: 1 the words, 2 the
                                       numbers) */
    short turnFirst;                /* +0x08 the angle of the turn's first half (its end compared with turn) */
    short turnSecond;               /* +0x0A the second half's */
    int x;                          /* +0x0C the slide's start */
    int y;                          /* +0x10 */
    int speed;                      /* +0x14 */
    int field_18;                   /* +0x18 (0: the slide's last argument) */
    short delay;                    /* +0x1C the frames before it starts */
    short field_1E;                 /* +0x1E (cleared, never read) */
    short turn;                     /* +0x20 the half being turned (turnFirst, turnSecond) */
    short pad_22;
};
LAYOUT_CHECK(TrustPanel, sizeof(TrustPanel) == 0x24 && OFFSET_IS(TrustPanel, delay, 0x1C) && OFFSET_IS(TrustPanel, turn, 0x20));

CSakuraTrust* __fastcall func_0043F850(CSakuraTrust* p);

void func_0043E0C0(void);
void func_0043E0A0();
void func_0043E0B0();
void func_0043E090() { func_0043E0A0(); func_0043E0B0(); }

void func_0043E0A0(void) {
    func_0043F850(&g_trust);
}

void func_0043E0B0(void) { atexit((void (__cdecl*)(void))func_0043E0C0); }

/* g_trust's destructor: frees its strings. (The loops count bytes from the object's start, as the inlined destructor
   did with its constant this: steering.) */
#define TRUST_STRING(i) (*(char**)((char*)&g_trust+(i)))
void func_0043E0C0(){
int i=OFFSET_OF(CSakuraTrust,windows);do {::operator delete(TRUST_STRING(i));i+=4;}while(i<(int)OFFSET_OF(CSakuraTrust,faces));
i=OFFSET_OF(CSakuraTrust,faces);do {::operator delete(TRUST_STRING(i));i+=4;}while(i<(int)OFFSET_OF(CSakuraTrust,faceOf));
i=OFFSET_OF(CSakuraTrust,names);do {::operator delete(TRUST_STRING(i));i+=4;}while(i<(int)OFFSET_OF(CSakuraTrust,words));
i=OFFSET_OF(CSakuraTrust,words);do {::operator delete(TRUST_STRING(i));i+=4;}while(i<(int)OFFSET_OF(CSakuraTrust,image));}
#undef TRUST_STRING

void StartTrustPanel(int arg){int StartTask(...);int CheckKaoPanel(...);void *p=(void*)::operator new(16);memset(p,0,16);StartTask(arg,CheckKaoPanel,"CSakuraTrust::CheckKaoPanel",p,0);}

int IsTrustPanelOpen(){int FindTask(...);return FindTask("CSakuraTrust::CheckKaoPanel")!=0;}

int OpenTrustPanels(){
int LoadUnitSet(...),GetUnitSetSprId(...),WindowOpen(...),LoadSpx(...),WindowBltToSprite(...),CopySprite(...),WindowPutSpr(...);
RECT a,b,c,d;
g_trust.image=LoadUnitSet("sakura1\\icatch\\kao_p.spr");int image=GetUnitSetSprId(g_trust.image,g_trust.faceOf[6][0]);
unsigned i=0;
do{if(!g_trust.panels[i]){int x=(i&1)*288+32;int y=(i>>1)*128+48;
SetRect(&a,x,y,x+288,y+128);
SetRect(&b,x+48,y+16,x+272,y+112);
SetRect(&c,x+144,y+16,x+272,y+112);
g_trust.panels[i]=WindowOpen(8,a,b,c,0xffffff,0);}
LoadSpx("sakura1\\icatch\\shinriad.spr",i,12,0);
SetRect(&d,0,0,288,128);
WindowBltToSprite(g_trust.panels[i],1,d,d,12,1);
g_trust.images[i]=CopySprite(image,0);
g_trust.blits[i]=WindowPutSpr(g_trust.panels[i],g_trust.images[i],48,16,0,1);
++i;}while(i<6);return 1;}

void CloseTrustPanels(){int WindowRemoveAllSpr(...);int WindowClose(...);int FreeSpriteVar(...);int ReleaseUnitSetVar(...);int i=0;do {WindowRemoveAllSpr(g_trust.panels[i]);WindowClose(&g_trust.panels[i]);FreeSpriteVar(&g_trust.images[i]);++i;}while(i<6);ReleaseUnitSetVar(&g_trust.image);}

/* CheckKaoPanel: the panels slide in, turn over (her face, then how her trust changed: the words, and with
   button 7 or 8 the numbers), wait for a button and slide out. */
void CheckKaoPanel(CGameTask* task)
{
  int WindowMove(...),StartWindowMotion(...),SetHandleAutoClear(...),CreateTimer(...),RunTrustPanel(...),GetTimerElapsed(...),IsButtonPressed(...),PlaySoundEffect(...),WindowClearText(...);
  void LoadTrustRows();
  TrustTaskState* st;
  TrustPanel* e;
  int i,x,a,n,k;
  int* q;
  unsigned t;
  int r;
  st=(TrustTaskState*)task->data;
  if((TrustPanel*)task->data2)e=(TrustPanel*)task->data2;
  GetSystemData();
  switch(st->step) {
  case 0:
    st->closed=0;
    st->field_04=0;
    if(task->data2)::operator delete(task->data2);
    task->data2=::operator new(6*sizeof(TrustPanel));
    memset(task->data2,0,6*sizeof(TrustPanel));
    st->step++;
    return;
  case 1:
    st->step=7;
    return;
  case 7:
    st->step=10;
    LoadTrustRows();
    return;
  case 10:
    OpenTrustPanels();
    for(i=0;i<6;i++) {
      if((i&1)==0){e[i].speed=0x28;e[i].x=-0x120-i*0x28;e[i].delay=(short)(i/2)*4+10;}
      else {e[i].speed=0x28;e[i].x=0x280+i*0x28;e[i].delay=(short)(i/2)*4+10;}
      e[i].y=(i/2)*0x80+0x30;
      e[i].row=(char)i;
      e[i].faceSet=0;
      e[i].turn=0;
      e[i].field_1E=0;
      e[i].done=0;
      e[i].field_06=0;
      e[i].drawMode=1;
      WindowMove(g_trust.panels[i],e[i].x,e[i].y);
    }
    st->field_04=0;
    st->step++;
    return;
  case 0xb:
    i=0;
    do {
      g_trust.moves[i]=StartWindowMotion(g_trust.panels[i],e[i].x,i%2*0x120+0x20,e[i].speed,e[i].y,i/2*0x80+0x30,e[i].field_18,0,0x21);
      SetHandleAutoClear(&g_trust.moves[i]);
      i++;
    } while(i<6);
    st->step++;
    return;
  case 0xc:
    n=0;
    q=g_trust.moves;
    do {
      if(*q==0)n++;
      q++;
    } while((int)q<(int)(g_trust.moves+6));
    if(n==6) {
      st->field_04=0;
      st->step=0x14;
      return;
    }
    break;
  case 0x14:
    i=0;
    q=g_trust.timers;
    do {
      e[i].state=0;
      e[i].row=(char)i;
      e[i].faceSet=0;
      e[i].turn=0;
      e[i].delay=i*2+10;
      e[i].done=0;
      e[i].turnFirst=0x80;
      e[i].turnSecond=0x100;
      e[i].nextFaceSet=1;
      e[i].field_06=0;
      e[i].drawMode=1;
      *q=CreateTimer();
      i++;
      q++;
    } while((int)q<(int)(g_trust.timers+6));
    st->step++;
  case 0x15:
    n=0;
    for(k=0;k<6;k++) {
      RunTrustPanel(&e[k]);
      if(e[k].done)n++;
    }
  allDone:
    if(n==6) {
      g_trust.timer=CreateTimer();
      st->step++;
      return;
    }
    break;
  case 0x16:
    if(GetSystemData()->savedBeforeSlg!=0) {
      t=GetTimerElapsed(g_trust.timer,0,0);
      if(((0x78<t)||(r=IsButtonPressed(7),r!=0))||(r=IsButtonPressed(8),r!=0)) {
        GetTimerElapsed(g_trust.timer,0,1);
        st->step=0x1e;
        return;
      }
    } else {
      t=GetTimerElapsed(g_trust.timer,0,0);
      if(0x78<t) {
        r=IsButtonPressed(0);
        if(r!=0) {
  toFinal:
          GetTimerElapsed(g_trust.timer,0,1);
          st->step=0x28;
          PlaySoundEffect(4);
          return;
        }
        r=IsButtonPressed(1);
        if(r!=0) {
          GetTimerElapsed(g_trust.timer,0,1);
          st->step=0x28;
          PlaySoundEffect(4);
          return;
        }
      }
    }
    break;
  case 0x1e:
    i=0;
    q=g_trust.timers;
    do {
      e[i].state=0;
      e[i].done=0;
      e[i].delay=i*2+10;
      e[i].turnFirst=0x180;
      e[i].turnSecond=0;
      e[i].nextFaceSet=2;
      e[i].field_06=1;
      e[i].drawMode=2;
      *q=CreateTimer();
      if((short)g_trust.rows[e[i].row].kind==2&&(unsigned char)(GetGameState()->scene>>8)<4) {
        e[i].drawMode=0;
        e[i].nextFaceSet=0;
      }
      i++;
      q++;
    } while((int)q<(int)(g_trust.timers+6));
    st->step++;
  case 0x1f:
    n=0;
    for(k=0;k<6;k++) {
      RunTrustPanel(&e[k]);
      if(e[k].done)n++;
    }
    goto allDone;
  case 0x20:
    t=GetTimerElapsed(g_trust.timer,0,0);
    if(0x1e<t) {
      r=IsButtonPressed(0);
      if((r!=0)||(r=IsButtonPressed(1),r!=0))goto toFinal;
      r=IsButtonPressed(7);
      if((r!=0)||(r=IsButtonPressed(8),r!=0)) {
        GetTimerElapsed(g_trust.timer,0,1);
        st->step=0x21;
        PlaySoundEffect(4);
        return;
      }
    }
    break;
  case 0x21:
    i=0;
    q=g_trust.timers;
    do {
      e[i].state=0;
      e[i].done=0;
      e[i].delay=i*2+10;
      e[i].turnFirst=0x80;
      e[i].turnSecond=0x100;
      e[i].nextFaceSet=1;
      e[i].drawMode=1;
      if(e[i].face!=24)e[i].field_06=2;
      else e[i].field_06=0;
      *q=CreateTimer();
      i++;
      q++;
    } while((int)q<(int)(g_trust.timers+6));
    st->step++;
  case 0x22:
    n=0;
    for(k=0;k<6;k++) {
      RunTrustPanel(&e[k]);
      if(e[k].done)n++;
    }
    goto allDone;
  case 0x23:
    t=GetTimerElapsed(g_trust.timer,0,0);
    if(0x1e<t) {
      r=IsButtonPressed(0);
      if((r!=0)||(r=IsButtonPressed(1),r!=0)) {
        GetTimerElapsed(g_trust.timer,0,1);
        st->step=0x28;
        PlaySoundEffect(4);
        return;
      }
      r=IsButtonPressed(7);
      if((r!=0)||(r=IsButtonPressed(8),r!=0)) {
        GetTimerElapsed(g_trust.timer,0,1);
        st->step=0x1e;
        PlaySoundEffect(4);
        return;
      }
    }
    break;
  case 0x28:
    i=0;
    q=g_trust.timers;
    do {
      e[i].state=0;
      e[i].row=(char)i;
      e[i].turn=0;
      e[i].delay=i*2+10;
      e[i].done=0;
      e[i].turnFirst=0x80;
      e[i].turnSecond=0x100;
      e[i].nextFaceSet=0;
      e[i].drawMode=0;
      WindowClearText(g_trust.panels[i]);
      g_trust.timers[i]=CreateTimer();
      i++;
    } while(i<6);
    st->field_04=0;
    st->step++;
  case 0x29:
    n=0;
    for(k=0;k<6;k++) {
      RunTrustPanel(&e[k]);
      if(e[k].done)n++;
    }
    if(n==6) {
      st->field_04=0;
      st->step++;
      return;
    }
    break;
  case 0x2a:
    for(i=0;i<6;i++) {
      if((i&1)==0){e[i].speed=0x28;e[i].x=-0x120-i*0x28;e[i].delay=(short)(i/2)*4+10;}
      else {e[i].speed=0x28;e[i].x=0x280+i*0x28;e[i].delay=(short)(i/2)*4+10;}
      e[i].y=(i/2)*0x80+0x30;
      e[i].row=(char)i;
      g_trust.timers[i]=CreateTimer();
    }
    st->step++;
    return;
  case 0x2b:
    n=0;
    i=0;
    do {
      if((unsigned short)e[i].delay<(unsigned short)GetTimerElapsed(g_trust.timers[i],0,0)) {
        n++;
        if(g_trust.moves[i]==0)g_trust.moves[i]=StartWindowMotion(g_trust.panels[i],i%2*0x120+0x20,e[i].x,e[i].speed,i/2*0x80+0x30,e[i].y,e[i].field_18,0,0x21);
        SetHandleAutoClear(&g_trust.moves[i]);
      }
      i++;
    } while(i<6);
    if(n==6) {
      q=g_trust.timers;
      do {
        GetTimerElapsed(*q,0,1);
        q++;
      } while((int)q<(int)(g_trust.timers+6));
      st->step++;
      return;
    }
    break;
  case 0x2c:
    n=0;
    q=g_trust.moves;
    do {
      if(*q==0)n++;
      q++;
    } while((int)q<(int)(g_trust.moves+6));
    if(n==6) {
      st->step++;
      return;
    }
    break;
  case 0x2d:
    st->closed=1;
    CloseTrustPanels();
    task->proc=0;
  }
  return;
}

/* Fills the rows: the heroines of the chapter (kinds[]: six kinds a set, 6 none; chapter 1 the first set,
   chapter 2 the second, the last chapter's scenes one heroine by the macro's variable 83), each with her trust
   (the macro's variables), then sorts them. */
void LoadTrustRows(void)
{
  int SortTrustRows(...);
  unsigned char kind;
  unsigned short change;
  unsigned short trust;
  unsigned short *row;
  int count;
  unsigned char *set;
  unsigned char kinds [60];

  kinds[0] = 0;
  kinds[1] = 1;
  kinds[2] = 2;
  kinds[3] = 4;
  kinds[4] = 6;
  kinds[5] = 6;
  kinds[6] = 0;
  kinds[7] = 1;
  kinds[8] = 2;
  kinds[9] = 4;
  kinds[10] = 3;
  kinds[11] = 6;
  kinds[12] = 0;
  kinds[13] = 1;
  kinds[14] = 2;
  kinds[15] = 4;
  kinds[16] = 3;
  kinds[17] = 5;
  kinds[18] = 0;
  kinds[19] = 6;
  kinds[20] = 6;
  kinds[21] = 6;
  kinds[22] = 6;
  kinds[23] = 6;
  kinds[24] = 4;
  kinds[25] = 6;
  kinds[26] = 6;
  kinds[27] = 6;
  kinds[28] = 6;
  kinds[29] = 6;
  kinds[30] = 1;
  kinds[31] = 6;
  kinds[32] = 6;
  kinds[33] = 6;
  kinds[34] = 6;
  kinds[35] = 6;
  kinds[36] = 5;
  kinds[37] = 6;
  kinds[38] = 6;
  kinds[39] = 6;
  kinds[40] = 6;
  kinds[41] = 6;
  kinds[42] = 2;
  kinds[43] = 6;
  kinds[44] = 6;
  kinds[45] = 6;
  kinds[46] = 6;
  kinds[47] = 6;
  kinds[48] = 3;
  kinds[49] = 6;
  kinds[50] = 6;
  kinds[51] = 6;
  kinds[52] = 6;
  kinds[53] = 6;
  kinds[54] = 0;
  kinds[55] = 1;
  kinds[56] = 2;
  kinds[57] = 4;
  kinds[58] = 3;
  kinds[59] = 5;
  GetSystemData();
  row = &g_trust.rows[0].change;   /* (the rows through a pointer to their second member, as the game's) */
  do {
    row[-1] = 0;
    *row = 0;
    row[1] = 0;
    row = row + 3;
  } while ((int)row < (int)&g_trust.rows[6].change);
  switch((unsigned char)(GetGameState()->scene >> 8) & 255){
 case 1:set=kinds;break;
 case 2:set=kinds+6;break;
 case 10:
 switch(GetGameState()->scene){
 case 0xa01:if(GetSystemData()->savedBeforeSlg==0) set=kinds+12+(MacroGetVarP(83)&7)*6;else set=kinds+12;break;
 case 0xa02:set=kinds+12+(MacroGetVarP(83)&7)*6;break;
 case 0xa03:if(GetSystemData()->savedBeforeSlg==1) set=kinds+12+(MacroGetVarP(83)&7)*6;else set=kinds+12;break;
 }break;
 default:set=kinds+12;
 }
  count = 0;
  row = &g_trust.rows[0].change;
  do {
    kind = *set;
    set = set + 1;
    switch(kind & 255) {
    case 1:
      change = MacroGetVarP(31);
      trust = MacroGetVarP(30);
      break;
    case 2:
      change = MacroGetVarP(51);
      trust = MacroGetVarP(50);
      break;
    case 3:
      change = MacroGetVarP(61);
      trust = MacroGetVarP(60);
      break;
    case 4:
      change = MacroGetVarP(21);
      trust = MacroGetVarP(20);
      break;
    case 5:
      change = MacroGetVarP(41);
      trust = MacroGetVarP(40);
      break;
    default:
      change = MacroGetVarP(11);
      trust = MacroGetVarP(10);
    }
    row[-1] = (unsigned short)kind;
    *(volatile unsigned short*)row = change;   /* (volatile: steering) */
    row[1] = trust;
    if (kind != 6) {
      count = count + 1;
    }
    row = row + 3;
  } while ((int)row < (int)&g_trust.rows[6].change);
  SortTrustRows(count);
  return;
}


int InitHandles(...),InitSpriteIds(...),InitSprBufIds(...),InitGame(...),GetIdleFrames(...),RunFrame(...),ShutdownGame(...);

LRESULT __stdcall MainWindowProc(HWND hwnd, unsigned int msg, WPARAM wparam, LPARAM lparam);
int SetMainWindow(...),SetMainInstance(...),SetMainMenu(...),CreateDirectInput(...);
int GetFont32Bold(void);
unsigned WindowDrawTextEx(int,char*,int,int,int,unsigned,unsigned);

int WindowClearText(...);
int DrawTrustWords(...);
int DrawTrustNumbers(...);
int GetUnitSetSprId(...);
int CopySprite(...);
int WindowPutSpr(...);
int WindowRemoveSpr(...);

#define SORT_ROW(k) (g_trust.rows[k])
/* Sorts the first n rows by their trust, largest first (a bubble sort). */
void SortTrustRows(int n) {
 int limit=n-1;
 while(limit>=0) {
 int last=-1;
 for(int i=1;i<=limit;++i) {
 unsigned short trust=((unsigned short*)g_trust.rows)[(i-1)*3+2];   /* (rows[i-1].trust, read as the game's: steering) */
 if(trust<SORT_ROW(i).trust) {
 unsigned short kind=SORT_ROW(i-1).kind, change=SORT_ROW(i-1).change;
 last=i-1; SORT_ROW(i-1).kind=SORT_ROW(i).kind; SORT_ROW(i-1).trust=SORT_ROW(i).trust; SORT_ROW(i-1).change=SORT_ROW(i).change;
 SORT_ROW(i).kind=kind; SORT_ROW(i).trust=trust; SORT_ROW(i).change=change;
 }
 }
 limit=last;
 }
}
#undef SORT_ROW

/* Runs a panel: after its delay it turns over to the middle, its face changes, it turns back; then it is drawn. */
void RunTrustPanel(TrustPanel* p) {
int GetTimerElapsed(...),StartSpriteMotion(...),SetHandleAutoClear(...),PlaySoundEffect(...);
void SetTrustFace(TrustPanel*),SetTrustPanelFace(TrustPanel*),DrawTrustPanel(TrustPanel*,unsigned char);
switch(p->state){
case 2:DrawTrustPanel(p,p->drawMode);p->done=1;++p->state;return;
case 1:if(g_trust.effects[p->row])return;
if(p->turn==p->turnFirst){
p->faceSet=p->nextFaceSet;g_trust.effects[p->row]=StartSpriteMotion(g_trust.images[p->row],0,0,0,90,0,11,2,16);SetHandleAutoClear(&g_trust.effects[p->row]);p->turn=p->turnSecond;
}else if(p->turn==p->turnSecond){++p->state;SetTrustFace(p);SetTrustPanelFace(p);return;}
break;
case 0:
if((unsigned short)p->delay>=(unsigned short)GetTimerElapsed(g_trust.timers[p->row],0,0))return;
GetTimerElapsed(g_trust.timers[p->row],0,1);
if(g_trust.rows[p->row].kind==6){p->state=2;SetTrustFace(p);SetTrustPanelFace(p);return;}
++p->state;if(p->row&1)PlaySoundEffect(12);
g_trust.effects[p->row]=StartSpriteMotion(g_trust.images[p->row],0,0,0,0,90,11,2,16);SetHandleAutoClear(&g_trust.effects[p->row]);p->turn=p->turnFirst;break;
default:return;
}SetTrustFace(p);SetTrustPanelFace(p);
}

/* The panel's face: the kind's in the set shown, its "risen much" one when her trust rose by 11 or more (always
   from chapter 9 on). */
void SetTrustFace(TrustPanel *p) {
unsigned int level=((unsigned char*)&GetGameState()->scene)[1];   /* the chapter (the scene's high byte) */
TrustPanel *q=p;
unsigned int row=q->row;
unsigned char kind=(unsigned char)g_trust.rows[row].kind;
unsigned short value=g_trust.rows[row].change;
if((unsigned char)level>=9)value=0x800b;
if(kind==6){q->face=24;return;}
switch(q->faceSet){
case 2:
if(value>=0x800b){q->face=g_trust.faceOf[kind][3];return;}
if(value<0x8000){q->face=g_trust.faceOf[kind][2];return;}
q->face=g_trust.faceOf[kind][2];return;
case 1:
if(value>=0x800b){q->face=g_trust.faceOf[kind][1];return;}
if(value<0x8000){q->face=g_trust.faceOf[kind][0];return;}
q->face=g_trust.faceOf[kind][0];return;
default:q->face=24;
}
}

/* Draws the panel's side: 1 the words, 2 the numbers. */
void DrawTrustPanel(TrustPanel *p, unsigned char mode) {
 WindowClearText(g_trust.panels[p->row]);
 Port_EnglishFit(128);   /* PORT: an English line wider than the panel's text place (128 pixels) gets narrower letters */
 switch(mode) { case 1: DrawTrustWords(p); break; case 2: DrawTrustNumbers(p); break; }
 Port_EnglishFit(0);   /* PORT */
}

#pragma optimize("", on)
/* The panel's words: her name, and how her trust changed in two words (rose much, rose, fell). */
void DrawTrustWords(TrustPanel* p) {
unsigned int level=((unsigned char*)&GetGameState()->scene)[1];   /* the chapter (the scene's high byte) */
unsigned row=p->row;
unsigned kind=(unsigned char)g_trust.rows[row].kind;
unsigned short value=g_trust.rows[row].change;
if((unsigned char)level>=9)value=0x800b;
if(kind!=6){
int b=(int)g_trust.names[kind],a;
WindowDrawTextEx(g_trust.panels[p->row],(char*)b,0,0,GetFont32Bold(),0xf0f0f,0xc0c0c0);
if(value>=0x800b){a=(int)g_trust.words[0];b=(int)g_trust.words[1];}
else if(value<0x8000){a=(int)g_trust.words[4];b=(int)g_trust.words[5];}
else {a=(int)g_trust.words[2];b=(int)g_trust.words[3];}
WindowDrawTextEx(g_trust.panels[p->row],(char*)a,0,32,GetFont32Bold(),0xf0f0f,0xc0c0c0);
WindowDrawTextEx(g_trust.panels[p->row],(char*)b,0,64,GetFont32Bold(),0xf0f0f,0xc0c0c0);
}}
void FormatTrustValue(unsigned char,unsigned char,char*);
/* The panel's numbers: how much her trust changed, as three levels' counts (tab[], by the change). */
void DrawTrustNumbers(TrustPanel* panel)
{
  unsigned char tab[108] = {
    0,1,1,2,2,3,3,4,4,5,5,6,6,6,
    7,7,7,8,8,8,8,
    9,9,9,9,10,10,10,10,10,10,10,10,10,10,10,
    0,0,0,0,1,1,1,1,2,2,2,2,2,3,3,3,3,3,3,4,4,4,4,4,4,5,5,5,5,5,5,5,5,5,5,5,
    0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2,2,2,2,2,2,2,2,2,2,2
  };
  unsigned char a,b,c;
  unsigned short v;
  unsigned char k,kind;
  char* p;
  int row;

  GetGameState();
  row = panel->row;
  kind = (unsigned char)g_trust.rows[row].kind;
  v = g_trust.rows[row].change;
  if (kind == 6) return;
  if (v < 0x8000) { a = 0; b = 0; c = 0; }
  else if (v >= 0x8023) { a = 10; b = 5; c = 2; }
  else {
    k = (unsigned char)v;
    a = tab[k];
    b = tab[k + 0x24];
    c = tab[k + 0x48];
  }
  p = (char *)::operator new(0x80);
  FormatTrustValue(0,a,p);
  WindowDrawTextEx(g_trust.panels[panel->row],p,0,0,GetFont32Bold(),0xf0f0f,0xc0c0c0);
  FormatTrustValue(1,b,p);
  WindowDrawTextEx(g_trust.panels[panel->row],p,0,0x20,GetFont32Bold(),0xf0f0f,0xc0c0c0);
  FormatTrustValue(2,c,p);
  WindowDrawTextEx(g_trust.panels[panel->row],p,0,0x40,GetFont32Bold(),0xf0f0f,0xc0c0c0);
  ::operator delete((void*)p);
  return;
}
#pragma optimize("", on)
void FormatTrustValue(unsigned char kind,unsigned char n,char* out) {
memset(out,0,128);
unsigned char value=*(volatile unsigned char*)&n;
if(value) {
if(value>99){value=99; n=value;}
unsigned char tens=n/10;
n=value-(unsigned char)(tens*10);
if(!tens){wsprintfA(out,"%s\201{\201@%s",g_trust.words[6+kind],g_trust.words[9+n]);
Port_EnglishBuilt(out,"%s\201{\201@%s",g_trust.words[6+kind],g_trust.words[9+n],0);   /* PORT: English: the line's English is built of the format's and the pieces' */
return;}
wsprintfA(out,"%s\201{%s%s",g_trust.words[6+kind],g_trust.words[9+tens],g_trust.words[9+n]);
Port_EnglishBuilt(out,"%s\201{%s%s",g_trust.words[6+kind],g_trust.words[9+tens],g_trust.words[9+n]);   /* PORT: English, likewise */
}}

/* Puts the panel's face on it. */
void SetTrustPanelFace(TrustPanel *p) {
 g_trust.images[p->row]=CopySprite(GetUnitSetSprId(g_trust.image,p->face),g_trust.images[p->row]);
 int old=g_trust.blits[p->row];
 g_trust.blits[p->row]=WindowPutSpr(g_trust.panels[p->row],g_trust.images[p->row],48,16,0,1);
 if(old) WindowRemoveSpr(g_trust.panels[p->row],g_trust.blits[p->row]);
}

/* g_trust's constructor (this in ecx): the panels' and faces' names, the faces of each kind, the names and words. */
CSakuraTrust* __fastcall func_0043F850(CSakuraTrust* p) {
 unsigned i;
 for(i=0;i<12;++i){ char* q=(char*)::operator new(((int (__stdcall *)(const char*))lstrlen)("TrustPanel Window")+3); p->windows[i]=q; wsprintfA(q,"%s%.02d","TrustPanel Window",i); }
 for(i=0;i<12;++i){ char* q=(char*)::operator new(((int (__stdcall *)(const char*))lstrlen)("TrustPanel Face")+3); p->faces[i]=q; wsprintfA(q,"%s%.02d","TrustPanel Face",i); }
p->faceOf[0][0]=0;
p->faceOf[0][1]=1;
p->faceOf[0][2]=12;
p->faceOf[0][3]=13;
p->faceOf[1][0]=4;
p->faceOf[1][1]=5;
p->faceOf[1][2]=16;
p->faceOf[1][3]=17;
p->faceOf[2][0]=8;
p->faceOf[2][1]=9;
p->faceOf[2][2]=20;
p->faceOf[2][3]=21;
p->faceOf[3][0]=10;
p->faceOf[3][1]=11;
p->faceOf[3][2]=22;
p->faceOf[3][3]=23;
p->faceOf[4][0]=2;
p->faceOf[4][1]=3;
p->faceOf[4][2]=14;
p->faceOf[4][3]=15;
p->faceOf[5][0]=6;
p->faceOf[5][1]=7;
p->faceOf[5][2]=18;
p->faceOf[5][3]=19;
p->faceOf[6][0]=24;
p->faceOf[6][1]=24;
p->faceOf[6][2]=24;
p->faceOf[6][3]=24;
 for(i=0;i<6;++i){char* q=(char*)::operator new(128);p->names[i]=q; memset(q,0,128);}
((char* (__stdcall *)(char*,const char*))lstrcpy)(p->names[0],"\202\263\202\255\202\347");
((char* (__stdcall *)(char*,const char*))lstrcpy)(p->names[1],"\203}\203\212\203A");
((char* (__stdcall *)(char*,const char*))lstrcpy)(p->names[2],"\203A\203C\203\212\203X");
((char* (__stdcall *)(char*,const char*))lstrcpy)(p->names[3],"\215g\227\226");
((char* (__stdcall *)(char*,const char*))lstrcpy)(p->names[4],"\202\267\202\335\202\352");
((char* (__stdcall *)(char*,const char*))lstrcpy)(p->names[5],"\203J\203\223\203i");
for(i=0;i<19;++i){char* q=(char*)::operator new(128);p->words[i]=q;memset(q,0,128);}
((char* (__stdcall *)(char*,const char*))lstrcpy)(p->words[0],"\213C\227\315");
((char* (__stdcall *)(char*,const char*))lstrcpy)(p->words[1],"\201@\217[\216\300\201I");
((char* (__stdcall *)(char*,const char*))lstrcpy)(p->words[2],"\202\323\202\302\202\244\202\314");
((char* (__stdcall *)(char*,const char*))lstrcpy)(p->words[3],"\213C\225\252");
((char* (__stdcall *)(char*,const char*))lstrcpy)(p->words[4],"\202\262\202\253\202\260\202\361");
((char* (__stdcall *)(char*,const char*))lstrcpy)(p->words[5],"\202\310\202\310\202\337");
((char* (__stdcall *)(char*,const char*))lstrcpy)(p->words[6],"\215U");
((char* (__stdcall *)(char*,const char*))lstrcpy)(p->words[7],"\226h");
((char* (__stdcall *)(char*,const char*))lstrcpy)(p->words[8],"\210\332");
((char* (__stdcall *)(char*,const char*))lstrcpy)(p->words[9],"\202O");
((char* (__stdcall *)(char*,const char*))lstrcpy)(p->words[10],"\202P");
((char* (__stdcall *)(char*,const char*))lstrcpy)(p->words[11],"\202Q");
((char* (__stdcall *)(char*,const char*))lstrcpy)(p->words[12],"\202R");
((char* (__stdcall *)(char*,const char*))lstrcpy)(p->words[13],"\202S");
((char* (__stdcall *)(char*,const char*))lstrcpy)(p->words[14],"\202T");
((char* (__stdcall *)(char*,const char*))lstrcpy)(p->words[15],"\202U");
((char* (__stdcall *)(char*,const char*))lstrcpy)(p->words[16],"\202V");
((char* (__stdcall *)(char*,const char*))lstrcpy)(p->words[17],"\202W");
((char* (__stdcall *)(char*,const char*))lstrcpy)(p->words[18],"\202X");
p->image=0; int* q=p->blits; i=12; do{q[-12]=0;q[0]=0;q[13]=0;q[25]=0;q[37]=0;q[49]=0;++q;}while(--i); p->timer=0;return p;   /* (the six arrays cleared through one pointer, from blits: steering) */
}

#pragma optimize("y", off)
unsigned short ByteSwap16(unsigned short p) { __asm { mov ax, p
 ror ax, 8
 mov p, ax } return p; }
#pragma optimize("", on)

#pragma optimize("y", off)
unsigned int ByteSwap32(unsigned int p) { __asm { mov eax, p
 bswap eax
 mov p, eax } return p; }
#pragma optimize("", on)

void SeedRandom() { srand(GetTickCount()); }

unsigned int Random(void) {
    return rand();
}

/* rand()'s bytes XORed together (the low byte random in all of rand()'s bits). */
unsigned int RandomMixed() {unsigned int v=Random();return (unsigned char)(v>>24) ^ (unsigned short)(v>>16) ^ (v>>8) ^v;}

int CreateMainWindow(int,int);

/* WinMain (the C runtime's startup calls it): one copy only ("Sakura Taisen PC" is already running), the window,
   then the message loop, running a frame whenever no message waits (RunFrame). */
int WINAPI WinMain(HINSTANCE instance,HINSTANCE prev,LPSTR cmd,int show) {
MSG msg;
CoInitialize(0);
if(FindWindowA(0,"\203T\203N\203\211\221\345\220\355\202o\202b")){MessageBoxA(0,"\203T\203N\203\211\221\345\220\355\202o\202b\202\315\212\371\202\311\213N\223\256\202\265\202\304\202\242\202\334\202\267","ERROR",0);return 0;}
int hwnd=CreateMainWindow((int)instance,show); if(!hwnd)return 0;
InitHandles();InitSpriteIds();InitSprBufIds();InitGame(hwnd);
while(1){
if(GetIdleFrames()==1){
if(PeekMessageA(&msg,0,0,0,PM_NOREMOVE)){if(!GetMessageA(&msg,0,0,0))break;TranslateMessage(&msg);DispatchMessageA(&msg);}
else RunFrame(hwnd);
}else{if(!GetMessageA(&msg,0,0,0))break;TranslateMessage(&msg);DispatchMessageA(&msg);RunFrame(hwnd);}
}
CoUninitialize();ShutdownGame(0);return msg.wParam;
}
/* The main window, "Sakura Taisen PC" (its icon 125, its menu 101), and DirectInput. */
int CreateMainWindow(int instance,int show) {
WNDCLASSA wc;
wc.style=CS_HREDRAW|CS_VREDRAW;wc.lpfnWndProc=MainWindowProc;wc.cbClsExtra=0;wc.cbWndExtra=0;wc.hInstance=(HINSTANCE)instance;
wc.hIcon=LoadIconA((HINSTANCE)instance,MAKEINTRESOURCE(125));
wc.hCursor=LoadCursorA(0,IDC_ARROW);
wc.hbrBackground=(HBRUSH)GetStockObject(BLACK_BRUSH);
wc.lpszMenuName=0;wc.lpszClassName="\203T\203N\203\211\221\345\220\355\202o\202b";
if(!RegisterClassA(&wc))return 0;
int hwnd=((int (__stdcall*)(int,const char*,const char*,unsigned,int,int,int,int,int,int,int,int))CreateWindowExA)(0x40000,"\203T\203N\203\211\221\345\220\355\202o\202b","\203T\203N\203\211\221\345\220\355\202o\202b",0x80880000,0x80000000,0x80000000,640,480,0,0,instance,0);
if(!hwnd)return 0;
((int (__stdcall*)(int,int))ShowWindow)(hwnd,show);((int (__stdcall*)(int))UpdateWindow)(hwnd);
SetMainWindow(hwnd);SetMainInstance(instance);
SetMainMenu(((int (__stdcall*)(int,int))LoadMenuA)(instance,101));CreateDirectInput(instance);
return hwnd;
}

#pragma optimize("", on)
/* Stops the movie playing and closes the window (the menu's exit, Alt+F4). */
int CloseMainWindow(int hwnd) { int MovieGetState(...); int MovieEnd(...); if(MovieGetState()) MovieEnd(); ((int (__stdcall*)(int,unsigned,int,int))PostMessageA)(hwnd,0x10,0,0); return 1; }


void OnActivateApp(int,int);
void OnKeyDown(void);
void OnSysKeyDown(unsigned int,int);
void OnMenuCommand(unsigned int,short);
extern "C" LRESULT (__stdcall* _imp__DefWindowProcA)(HWND,UINT,WPARAM,LPARAM);   /* user32's DefWindowProcA, as the import table holds it */
LRESULT __stdcall MainWindowProc(HWND hwnd, unsigned int msg, WPARAM wparam, LPARAM lparam) {
 char paint[64];
 int MovieOnEvent(...);
 switch(msg) {
 case 1: break;
 case 2: UpdateWindow(hwnd); PostQuitMessage(0); break;
 case 15: BeginPaint(hwnd,(PAINTSTRUCT*)paint); EndPaint(hwnd,(PAINTSTRUCT*)paint); return 0;
 case 28: OnActivateApp((int)hwnd,wparam); break;
 case 256: ((void (__cdecl *)(int,int))OnKeyDown)((int)hwnd,wparam); break;
 case 260: OnSysKeyDown((int)hwnd,wparam); break;
 case 273: OnMenuCommand((int)hwnd,(short)wparam); break;
 case 275: break;
 case 529: break;
 case 530: break;
 case 1037: MovieOnEvent(hwnd); break;
 default: return _imp__DefWindowProcA(hwnd,msg,wparam,lparam);
 }
 return DefWindowProcA(hwnd,msg,wparam,lparam);
}

/* The menu's Exit (its command 40002) closes the window. */
void OnMenuCommand(unsigned int hwnd, short command) {
 int CloseMainWindow(...);
 if (command == (short)40002) CloseMainWindow(hwnd);
}

int ResizeWindow(HWND window, int width, int height) {
 RECT rect;
 SetRect(&rect,0,0,width,height);
 if (!AdjustWindowRectEx(&rect,GetWindowLongA(window,-16),GetMenu(window)!=0,GetWindowLongA(window,-20))) return 0;
 return SetWindowPos(window,0,0,0,width,height,0x16)!=0;
}

void OnActivateApp(int a0, int a1) {
    int SetAppActive(...);
    SetAppActive(a1);
}

void OnKeyDown(void) {
}

/* Alt+F4 (VK_F4) closes the window. */
void OnSysKeyDown(unsigned int hwnd, int key)
{
  int CloseMainWindow(...);
  if (key == VK_F4) {
    CloseMainWindow(hwnd);
  }
  return;
}

