/* 56 functions from 0x004172F0 to 0x0041A920: the save menu (CSakuraBup: the saves, their copies, the master control; its global object's initialiser at 0x4172F0 first). */
#include "common.h"
#include <windows.h>
#include <stdlib.h>
#include "string.h"
#include "bup.h"

/* The save menu's data, in the order the game has it (.bss from 0x606D98; its .data is its strings): its global
   object's fields (func_00417300 clears them, func_004173B0 frees its saves' descriptions at exit), the saves'
   flags and descriptions (saves 1 to 21: BupReadSaves reads them). */
CSakuraBup g_bup = {0};

/* The runtime calls func_004172F0 at startup: the initialiser of the save menu's global object (func_00417300 builds
   it, func_004173A0 registers its destructor with atexit). As for the debug menu's (text_0040D410), the compiler's
   four functions are written out as functions and their entry in the initialisers' list too. */
void func_004172F0();
#pragma data_seg(".CRT$XCU")
void (*D_00529038)() = func_004172F0;
#pragma data_seg()
#include "task.h"
#include "gamestate.h"
#include "trace.h"

#pragma intrinsic(memset)
void func_00417300();
void func_004173A0(void);
int GetSaveScene(...);
/* The saves there are (1..21). */
static inline int CountSaves(){
int count=0, i;
for(i=0;i<21;i++){if(GetSaveScene(i+1))count += 1;}
return count;
}

void func_004172F0() { func_00417300(); func_004173A0(); }

/* g_bup's constructor: clears its handles (not the chapters: .bss is zero anyway) */
void func_00417300(){g_bup.sprites=0;g_bup.icons=0;g_bup.timer=0;g_bup.fade=0;g_bup.titleFade=0;g_bup.askFade=0;g_bup.messageFade=0;g_bup.buttonsFade=0;g_bup.cursor=0;g_bup.cursor2=0;g_bup.yesNoCursor=0;g_bup.buttonCursor=0;memset(g_bup.slotIcons,0,16);g_bup.preview=0;g_bup.listWindow=0;g_bup.titleWindow=0;g_bup.askWindow=0;g_bup.messageWindow=0;g_bup.buttonsWindow=0;memset(g_bup.saveTimes,0,84);g_bup.loaded=0;}
void func_004173B0(void);
void func_004173A0(void) { atexit(func_004173B0); }

/* The save menu's global object's destructor: frees the saves' times. (The loop counts bytes from the object's
   start, as the inlined destructor did with its constant this: steering.) */
void func_004173B0(void)
{
  int i = OFFSET_OF(CSakuraBup, saveTimes);
  do {
    if (*(int *)((unsigned char*)&g_bup + i) != 0) {
      ::operator delete((void*)*(int *)((unsigned char*)&g_bup + i));
    }
    *(int *)((unsigned char*)&g_bup + i) = 0;
    i = i + 4;
  } while (i < (int)OFFSET_OF(CSakuraBup, loaded));
}

void BupCheck(CGameTask* task);
/* Starts BkupCheck, a task of owner's. */
void BupOpenCheck(CGameTask* owner) {
    StartTaskWithBuffer(owner, BupCheck, "CSakuraBup::BkupCheck");
}

/* At the start: notes in SystemData whether there is any save (bit 0 of field_4C: none), then GameMain's mode 15. */
void BupCheck(CGameTask* task){
int SetGeneralMode(...);
BupCheckState* q=(BupCheckState*)task->data;SystemData* r=GetSystemData();
switch(q->step){
case 0:
r->field_4C=0;
if(CountSaves() == 0){r->field_4C|=1;q->step=42;return;}
r->field_4C&=0xfffe;q->step=42;return;
case 32:case 42:case 52:SetGeneralMode(15);task->proc=0;return;
case 62:q->count=0;
case 10:++q->step;return;case 20:++q->step;return;case 30:++q->step;return;case 31:++q->step;return;case 40:++q->step;return;case 41:++q->step;return;case 50:++q->step;return;case 51:++q->step;return;
case 63:if(q->count>120){q->step=42;return;}++q->count;return;
case 100:SetGeneralMode(37);task->proc=0;return;
case 110:SetGeneralMode(39);task->proc=0;return;
}}

void BupSaveMasterCtrl(CGameTask* task);
/* Starts SaveMasterCtrl (GameMain's save: the eye-catch, then mode 38), a task of owner's. */
void BupOpenSaveMasterCtrl(CGameTask* owner) {
    StartTaskWithBuffer(owner, BupSaveMasterCtrl, "CSakuraBup::SaveMasterCtrl");
}

void BupSaveMasterCtrl(CGameTask* task){int StartEyecatchMenu(...);int IsEyecatchMenuRunning(...);int StartScreenFadeMs(...);int IsScreenFadeDone(...);int ClearSurface(...);int ResetAdvPlanes(...);int HideMouseCursor(...);int SetGeneralMode(...);BupCheckState*p=(BupCheckState*)task->data;GetSystemData();switch(p->step){case 0:StartEyecatchMenu();++p->step;return;case 1:if(!IsEyecatchMenuRunning()){StartScreenFadeMs(0,256,1000);++p->step;}return;case 2:if(IsScreenFadeDone()){ClearSurface(4,0);ResetAdvPlanes();HideMouseCursor();++p->step;}return;case 3:SetGeneralMode(38);task->proc=0;StartScreenFadeMs(256,0,0);++p->step;}}

unsigned char BupSceneToChapter(unsigned short);
/* The mode GameMain resumes a load in: 26 (GM_SLG_RET: a save made before a battle) or 29 (GM_ADV_INIT). */
int BupResumeMode(){SystemData* p=GetSystemData();unsigned short a=GetGameState()->scene;if(a==0x109){p->savedBeforeSlg=0;return 29;}BupSceneToChapter(a);return p->savedBeforeSlg?26:29;}

/* A scene's chapter (its high byte; the first scenes of a chapter count as the one before's). */
unsigned char BupSceneToChapter(unsigned short a){switch(a){case 0:return 1;case 0x103:return 2;case 0x205:return 3;case 0x305:return 4;case 0x403:return 5;case 0x503:return 6;case 0x607:return 7;case 0x702:return 8;case 0x807:return 9;case 0x905:return 10;}unsigned char b=a>>8;if(b>10)return 1;return b;}

/* Opens the save menu, a task of owner's: canSave 0 loads only (the option menu's Load), else it saves too. */
void BupOpenMenu(CGameTask* owner,unsigned char canSave){void BupMenu(CGameTask*);BupMenuStep*p=(BupMenuStep*)::operator new(sizeof(BupMenuStep));memset(p,0,sizeof(BupMenuStep));BupMenuState*q=(BupMenuState*)::operator new(sizeof(BupMenuState));memset(q,0,sizeof(BupMenuState));q->canSave=canSave;DebugTrace0("SetTask CSakuraBup::AdvSaveMenu\n");g_bup.loaded=0;StartTask(owner,BupMenu,"CSakuraBup::AdvSaveMenu",p,q);}

void BupReadSaves();
void BupMenu(CGameTask* task)
{
  int BupLoadSprites(...);
  int BupInitMenuState(...);
  int BupOpenListWindow(...);
  int StartWindowMotion(...);
  int SetHandleAutoClear(...);
  int BupDrawList(...);
  int PlaySoundEffect(...);
  int BupFreeSprites(...);
  
  int BupLoadMode(...);
  int BupCopyMode(...);
  int BupDeleteMode(...);
  int BupSaveMode(...);
  int BupCopyToMode(...);
  int StopAnime(...);
  int EndMouseCursorSeq(...);
  int ComposePlanes(...);
  int FillFaceArea(...);
  int ClearMessageWindow(...);
  int HideShadeBg(...);
  int StartCrossFade(...);
  int IsCrossFadeDone(...);
  int SetPlaneEnabled(...),FreeFace(...),DestroyMessageWindow(...),SetGeneralMode(...);
  
  
  BupMenuStep* step = (BupMenuStep*)task->data;
  BupMenuState* s = (BupMenuState*)task->data2;
  int* icon;
  switch(step->step) {
  case 0:
    step->closed = 0;
    step->step++;
    return;
  case 1:
    BupLoadSprites();
    step->step++;
    return;
  case 2:
    BupReadSaves();
    BupInitMenuState(s);
    s->mode = 1;
    step->step++;
    BupOpenListWindow(s);
    g_bup.fade = StartWindowMotion(g_bup.listWindow,0,100,0xc,0,100,0xc,1,0x21);
    SetHandleAutoClear(&g_bup.fade);
    BupDrawList(s);
    PlaySoundEffect(1);
    return;
  case 3:
    if (g_bup.fade == 0) {
      step->step++;
      return;
    }
    break;
  case 4:
    if (s->canSave == 0) {
      s->mode = 2;
    }
    else {
      s->mode = 3;
    }
    s->selected = 1;
    s->redraw = 1;
    BupDrawList(s);
    step->step = 10;
    return;
  case 10:
    s->button = BUP_BUTTON_NONE;
    s->step = 0;
    switch(s->mode) {
    case 2:
      step->step = 20;
      return;
    case 3:
      step->step = 50;
      return;
    case 4:
      step->step = 30;
      return;
    case 5:
      step->step = 60;
      return;
    case 6:
      step->step = 40;
      return;
    default:
      DebugTrace0("This Command is not Installed\n");
      return;
    }
  case 20:
    BupLoadMode(task);
    BupDrawList(s);
    return;
  case 30:
    BupCopyMode(task);
    BupDrawList(s);
    return;
  case 40:
    BupDeleteMode(task);
    BupDrawList(s);
    return;
  case 50:
    BupSaveMode(task);
    BupDrawList(s);
    return;
  case 60:
    BupCopyToMode(task);
    BupDrawList(s);
    return;
  case 90:
  case 100:
  case 110:
    icon = &g_bup.slotIcons[0];
    do {
      StopAnime(icon);
      icon++;
    } while ((int)icon < (int)&g_bup.preview);   /* (a signed comparison of the addresses, as the game's) */
    StopAnime(&g_bup.cursor);
    StopAnime(&g_bup.cursor2);
    g_bup.fade = StartWindowMotion(g_bup.listWindow,100,0,0xc,100,0,0xc,1,0x21);
    SetHandleAutoClear(&g_bup.fade);
    PlaySoundEffect(2);
    EndMouseCursorSeq();
    step->step++;
    return;
  case 101:
  case 111:
    if (g_bup.fade == 0) {
      ComposePlanes(8,9);
      SetPlaneEnabled(5,0);
      SetPlaneEnabled(6,0);
      SetPlaneEnabled(7,0);
      FreeFace();
      FillFaceArea(1);
      ClearMessageWindow();
      DestroyMessageWindow();
      HideShadeBg();
      StartCrossFade(8,62);
      step->step++;
      return;
    }
    break;
  case 102:
  case 112:
    if (IsCrossFadeDone() != 0) {
      SetGeneralMode(37);
      g_bup.loaded = 1;
      step->closed = 1;
      step->step = 93;
      return;
    }
  break;
  case 91:
    if (g_bup.fade == 0) {
      step->closed = 1;
      step->step = 93;
      return;
    }
    break;
  default:
    BupFreeSprites();
    EndTask(task);
    break;
  }
  return;
}

int BupIsMenuClosed() { return FindTask("CSakuraBup::AdvSaveMenu")==0; }

int BupWasLoaded(void) {
    
    return g_bup.loaded;
}

void BupClearLoaded(void) {
    
    g_bup.loaded = 0;
}

unsigned int BupGetSaveChapter(int);
unsigned int BupGetSaveChapter(unsigned char);
void BupReadSaves(){int GetSaveTime(...);unsigned char b=1;int i=1;int*p=&g_bup.saveTimes[0];do{g_bup.saveChapters[i-1]=BupGetSaveChapter(b);if(*p){::operator delete((void*)(*p));*p=0;}if(g_bup.saveChapters[i-1]){*p=(int)::operator new(32);if(!GetSaveTime(i,*p)){::operator delete((void*)(*p));*p=0;}}++b;++i;++p;}while(b<21);}

unsigned int BupGetSaveChapter(int a){int GetSaveScene(...);int GetNextScene(...);unsigned int r=GetSaveScene(a&255);if(r)r=GetNextScene(r)&65535;return r>>8;}




int WindowClose(void (*callback)(void));
void BupCloseListWindow();
void __stdcall BupFreeSprites();
/* Sets up the menu's state: the origin, the windows' positions from it (16.16), the list at its top. */
void BupInitMenuState(BupMenuState* p) {
p->returnMode=0; p->x=0; p->y=-4 << 16;
p->field_0C=0; p->field_0E=0; p->field_1F=0; p->step=0; p->flags=0;
p->field_28=p->x-0x380000;
p->firstLine=0; p->cursorLine=1;
p->field_2C=p->y-0x480000;
p->field_30=0; p->field_32=256; p->field_34=0;
if(!p->canSave){p->field_45=0; p->buttonsX=p->x+0x480000; p->flags=BUP_MUST_EXIST;}else {p->field_45=1; p->buttonsX=p->x+0x300000;}
p->messageX=p->x; p->field_42=256;
p->buttonsY=p->y+0x560000;
p->messageY=p->y+0x580000;
p->askX=p->x-0x480000;
p->askY=p->y+0x580000;
p->yesNoY=p->y+0x560000;
p->field_52=256; p->field_62=256;
p->field_40=0; p->button=BUP_BUTTON_NONE; p->field_50=0; p->message=0; p->messageStep=0;
p->field_60=0; p->field_64=0; p->askStep=0;
p->yesNoX=p->x+0x480000;
p->field_72=256;
p->field_70=0; p->yesNo=0;
}

void __stdcall BupLoadSprites(){int LoadSpriteSet(...);void PushShadeMes();BupFreeSprites();g_bup.sprites=LoadSpriteSet("sakura1\\system\\sistem.spr");g_bup.icons=LoadSpriteSet("sakura1\\system\\sis_icon.spr");PushShadeMes();}

void __stdcall BupFreeSprites(){int ReleaseSpriteSet(...);void PopShadeMes();if(g_bup.sprites)ReleaseSpriteSet(&g_bup.sprites);if(g_bup.icons)ReleaseSpriteSet(&g_bup.icons);BupCloseListWindow();PopShadeMes();}

void BupOpenListWindow(BupMenuState* p) {

int WindowOpen(...),GetAnimeUnitSet(...),GetUnitSetSprId(...),DrawSpriteOn(...),WindowBltToSprite(...);
RECT a,b,c,d;
if(!g_bup.listWindow){
SetRect(&a,24,64,616,400);
SetRect(&b,32,72,608,392);
SetRect(&c,32,72,608,392);
g_bup.listWindow=WindowOpen(8,a,b,c,0xffff00,0);
}
int image=GetUnitSetSprId(GetAnimeUnitSet(g_bup.sprites),0);
DrawSpriteOn(image,0,0,12,1);
SetRect(&d,0,0,592,336);
WindowBltToSprite(g_bup.listWindow,1,d,d,12,1);
p->redraw=1;
}

void BupCloseListWindow(void) { WindowClose((void (*)(void))&g_bup.listWindow); }

void BupShowTitle(BupMenuState*p){void BupOpenTitleWindow(BupMenuState*,int);int n;switch(p->mode){case 2:n=1;break;case 3:n=2;break;case 4:n=3;break;case 5:n=5;break;case 6:n=4;break;default:n=0;break;}BupOpenTitleWindow(p,n);}


void BupOpenTitleWindow(BupMenuState*p,int n) {

int WindowOpen(...),GetAnimeUnitSet(...),GetUnitSetSprId(...),DrawSpriteOn(...),WindowBltToSprite(...),GetFont24(...),WindowDrawSpriteText(...);
RECT a,b,c,d;char*text[]={"\223\256\215\354\202\310\202\265\201@\201@\201@\201@\201@","\203\215\201[\203h\202\267\202\351\203f\201[\203^\201@","\203Z\201[\203u\202\267\202\351\203f\201[\203^\201@","\203R\203s\201[\202\267\202\351\203f\201[\203^\201@","\217\301\213\216\202\267\202\351\203f\201[\203^\201@\201@","\202\307\202\314\203f\201[\203^\202\326\203R\203s\201["};
if(!g_bup.titleWindow){
SetRect(&a,32,8,384,56);
SetRect(&b,40,16,376,48);
SetRect(&c,40,16,376,48);
g_bup.titleWindow=WindowOpen(8,a,b,c,0xffff00,0);
}
int image=GetUnitSetSprId(GetAnimeUnitSet(g_bup.sprites),1);
DrawSpriteOn(image,0,0,12,1);
SetRect(&d,0,0,352,48);
WindowBltToSprite(g_bup.titleWindow,1,d,d,12,1);
WindowDrawSpriteText(g_bup.titleWindow,0,text[n],4,4,GetFont24(),0x0f0f0f,0xc0c0c0);
}

int WindowClose(void (*callback)(void));
void BupCloseTitleWindow(void) { WindowClose((void (*)(void))&g_bup.titleWindow); }

void BupShowAsk(BupMenuState*p){void BupOpenAskWindow(BupMenuState*,int);int n;switch(p->mode){case 2:n=1;break;case 3:n=2;break;case 4:case 5:n=3;break;case 6:n=4;break;default:n=0;break;}BupOpenAskWindow(p,n);}


void BupOpenAskWindow(BupMenuState* p,int n) {


int WindowOpen(...),GetAnimeUnitSet(...),GetUnitSetSprId(...),DrawSpriteOn(...),WindowBltToSprite(...),GetFont24(...),WindowDrawSpriteText(...);
RECT a,b,c,d;char*text[]={"\223\256\215\354\202\310\202\265\201@\201@\201@\201@","\203\215\201[\203h\202\265\202\334\202\267\202\251\201H","\203Z\201[\203u\202\265\202\334\202\267\202\251\201H","\203R\203s\201[\202\265\202\334\202\267\202\251\201H","\217\301\213\216\202\265\202\334\202\267\202\251\201H\201@"};
if(!g_bup.askWindow){
SetRect(&a,32,0x198,0x140,0x1c8);
SetRect(&b,40,0x1a0,0x138,0x1c0);
SetRect(&c,40,0x1a0,0x138,0x1c0);
g_bup.askWindow=WindowOpen(8,a,b,c,0xffff00,0);
}
int image=GetUnitSetSprId(GetAnimeUnitSet(g_bup.sprites),2);
DrawSpriteOn(image,0,0,12,0);
SetRect(&d,0,0,0x120,0x30);
WindowBltToSprite(g_bup.askWindow,1,d,d,12,1);
WindowDrawSpriteText(g_bup.askWindow,0,text[n],2,2,GetFont24(),0x0f0f0f,0xc0c0c0);
}


int WindowClose(void (*callback)(void));
void BupCloseAskWindow(void) { WindowClose((void (*)(void))&g_bup.askWindow); }

void BupShowMessage(BupMenuState*p){void BupOpenMessageWindow(BupMenuState*,int);int n;switch(p->message){case 1:n=1;break;case 2:n=2;break;case 3:n=3;break;case 4:n=4;break;case 7:n=7;break;case 8:n=8;break;case 9:n=9;break;default:n=0;break;}BupOpenMessageWindow(p,n);}

void BupOpenMessageWindow(BupMenuState* p,int n) {


int WindowOpen(...),GetAnimeUnitSet(...),GetUnitSetSprId(...),DrawSpriteOn(...),WindowBltToSprite(...),GetFont24(...),WindowDrawSpriteText(...);
RECT a,b,c,d;
char*text[]={"\203Z\201[\203u\203t\203@\203C\203\213\202\252\202\240\202\350\202\334\202\271\202\361\201B\201@\201@","\202b\202c\201|\202P\202\311\223\374\202\352\212\267\202\246\202\304\202\255\202\276\202\263\202\242\201B\201@","\202b\202c\201|\202Q\202\311\223\374\202\352\212\267\202\246\202\304\202\255\202\276\202\263\202\242\201B\201@","\202b\202c\201|\202R\202\311\223\374\202\352\212\267\202\246\202\304\202\255\202\276\202\263\202\242\201B\201@","\202b\202c\201|\202S\202\311\223\374\202\352\212\267\202\246\202\304\202\255\202\276\202\263\202\242\201B\201@","\203Z\201[\203u\203t\203@\203C\203\213\202\252\202\240\202\350\202\334\202\271\202\361\201B\201@\201@","\213L\230^\202\360\220\263\202\265\202\255\223\307\202\335\215\236\202\337\202\334\202\271\202\361\202\305\202\265\202\275","\203Z\201[\203u\202\252\212\256\227\271\202\265\202\334\202\265\202\275\201B\201@\201@\201@\201@\201@","\217\301\213\216\202\252\212\256\227\271\202\265\202\334\202\265\202\275\201B\201@\201@\201@\201@\201@\201@","\203R\203s\201[\202\252\212\256\227\271\202\265\202\334\202\265\202\275\201B\201@\201@\201@\201@\201@"};
if(!g_bup.messageWindow){
SetRect(&a,0x40,0x190,0x240,0x1c0);
SetRect(&b,0x48,0x198,0x238,0x1b8);
SetRect(&c,0x48,0x198,0x238,0x1b8);
g_bup.messageWindow=WindowOpen(8,a,b,c,0xffff00,0);
}
int image=GetUnitSetSprId(GetAnimeUnitSet(g_bup.sprites),3);
DrawSpriteOn(image,0,0,12,0);
SetRect(&d,0,0,0x200,0x30);
WindowBltToSprite(g_bup.messageWindow,1,d,d,12,1);
WindowDrawSpriteText(g_bup.messageWindow,0,text[n],0x1a,2,GetFont24(),0x4040F0,0xc0c0c0);
}


void BupCloseMessageWindow(void) { WindowClose((void (*)(void))&g_bup.messageWindow); }

void BupOpenButtonsWindow() {

int WindowOpen(...),GetAnimeUnitSet(...),GetUnitSetSprId(...),DrawSpriteOn(...),WindowBltToSprite(...);
RECT a,b,c,d;
if(!g_bup.buttonsWindow){
SetRect(&a,320,410,608,470);
SetRect(&b,328,418,600,462);
SetRect(&c,328,418,600,462);
g_bup.buttonsWindow=WindowOpen(8,a,b,c,0xffff00,0);
}
int image=GetUnitSetSprId(GetAnimeUnitSet(g_bup.sprites),4);
DrawSpriteOn(image,0,0,12,1);
SetRect(&d,0,0,288,60);
WindowBltToSprite(g_bup.buttonsWindow,1,d,d,12,1);

}


void BupCloseButtonsWindow(void) { WindowClose((void (*)(void))&g_bup.buttonsWindow); }


/* Draws the list's four lines (each save's chapter icon, title, subtitle and time), the one selected in red. */
void BupDrawList(BupMenuState*p){
extern char D_005C5BFC;

int WindowClearSprite(...),StopAnime(...),PlayAnimeEx(...),GetFont24(...),WindowDrawSpriteText(...);
int pos[10]={0,0,0,0,0,80,0,160,0,240};
char* a[11];char* b[13];int map[10];int ids[11];
b[12]=&D_005C5BFC;a[0]=&D_005C5BFC;b[0]=&D_005C5BFC;
b[1]="\213L\230^\226\263\202\265";b[2]="\222\351\223s\211\324\202\314\211\330\214\202\222c";b[3]="\223G\202\314\226\274\202\315\215\225\224V\221\203\211\357";b[4]="\203I\203\214\202\315\221\340\222\267\216\270\212i!?";b[5]="\226\\\221\226\201I\226\\\221\226\201I\221\345\226\\\221\226\201I";b[6]="\211\324\202\306\215\347\202\251\202\271\202\346\201I\211\263\217\227\202\314\210\323\222n\202\305\201I";b[7]="\222\351\223s\221\345\225\366\211\363!?";b[8]="\214\210\220\355\201I\201@\226\275\202\314\214\300\202\350\201I";b[9]="\225\275\230a\202\310\223\372\201X\202\315\203f\201[\203g\202\276\202\346\201I";b[10]="\214\273\202\352\202\275\215\305\217I\225\272\212\355";b[11]="\215\305\214\343\202\314\220R\224\273";
a[1]="  \221\346\202P\230b";a[2]="  \221\346\202Q\230b";a[3]="  \221\346\202R\230b";a[4]="  \221\346\202S\230b";a[5]="  \221\346\202T\230b";a[6]="  \221\346\202U\230b";a[7]="  \221\346\202V\230b";a[8]="  \221\346\202W\230b";a[9]="  \221\346\202X\230b";a[10]="  \215\305\217I\230b";
ids[0]=0;ids[1]=1;ids[2]=1;ids[3]=1;ids[4]=1;ids[5]=1;ids[6]=1;ids[7]=1;ids[8]=1;ids[9]=1;ids[10]=1;
map[0]=0;map[1]=2;map[2]=3;map[3]=6;map[4]=7;map[5]=0;map[6]=4;map[7]=5;map[8]=8;map[9]=9;
if(p->redraw){
WindowClearSprite(g_bup.listWindow,0);
int row=1;int* y=pos+3;int* slot=&g_bup.slotIcons[0];
do{
int index=p->firstLine+row;int id=g_bup.saveChapters[index-1];int v=ids[id];switch(p->mode){case 2:v+=5;break;}v=map[v];
StopAnime(slot);
if(v&&!g_bup.fade)*slot=PlayAnimeEx(g_bup.icons,v,40,*y+80,0,1,8,1,0);
int top=*y;
WindowDrawSpriteText(g_bup.listWindow,0,b[id+1],96,top+44,GetFont24(),0xf0f0f,0xc0c0c0);
WindowDrawSpriteText(g_bup.listWindow,0,a[id],96,top+12,GetFont24(),0xf0f0f,0xc0c0c0);
char* text=(char*)::operator new(256);

if(g_bup.saveTimes[index-1])wsprintfA(text,"F%.02d %s",index,g_bup.saveTimes[index-1]);else wsprintfA(text,"F%.02d ----/--/-- --:--",index);
WindowDrawSpriteText(g_bup.listWindow,0,text,264,top+8,GetFont24(),0xf0f0f,0xc0c0c0);::operator delete((void*)text);
++row;++slot;y+=2;
}while((int)slot<=(int)&g_bup.slotIcons[3]);
int selected=p->selected;StopAnime(&g_bup.cursor);StopAnime(&g_bup.cursor2);
if(selected){
WindowDrawSpriteText(g_bup.listWindow,0,b[g_bup.saveChapters[p->selected-1]+1],96,pos[p->cursorLine*2+1]+44,GetFont24(),0x4040F0,0xc0c0c0);
WindowDrawSpriteText(g_bup.listWindow,0,a[g_bup.saveChapters[p->selected-1]],96,pos[p->cursorLine*2+1]+12,GetFont24(),0x4040F0,0xc0c0c0);

}p->redraw=0;
}}




void BupRunMode(CGameTask*,unsigned char);   /* (the callers pass the flags as a byte, the definition takes an int: two prototypes, one function, steering) */
/* Draws the Copy and Delete buttons, the one the cursor is on in red with the cursor beside it. */
void BupDrawButtons(BupMenuState* p) {
 
 
 int GetFont24(void); unsigned WindowDrawSpriteText(int,int,char*,int,int,int,unsigned,unsigned); int StopAnime(...); int PlayAnimeEx(...);
 int positions[3][2]={{32,8},{32,8},{160,8}};
 char* labels[3]={"\203R\203s\201[","\203R\203s\201["," \217\301\213\216 "};
 for(int i=1;i<3;i++){
 WindowDrawSpriteText(g_bup.buttonsWindow,0,labels[i],positions[i][0],positions[i][1],GetFont24(),0xf0f0f,0xc0c0c0);
 }
 int selected;
 switch(p->button){
 case 0:selected=0;break;
 case 1:selected=1;break;
 case 2:selected=2;break;
 default:selected=99;break;
 }
 if(selected!=99 && selected!=0) {
 WindowDrawSpriteText(g_bup.buttonsWindow,0,labels[selected],positions[selected][0],positions[selected][1],GetFont24(),0x4040F0,0xc0c0c0);
 }
 done:
 StopAnime(&g_bup.yesNoCursor);
 if(selected!=99 && selected!=0) g_bup.yesNoCursor=PlayAnimeEx(g_bup.sprites,45,positions[selected][0]+300,positions[selected][1]+420,0,1,8,1,0);
}

/* Draws Yes and No, the one the cursor is on in red with the cursor beside it. */
void BupDrawYesNo(BupMenuState* p) {
 
 
 int GetFont24(void); unsigned WindowDrawSpriteText(int,int,char*,int,int,int,unsigned,unsigned); int StopAnime(...); int PlayAnimeEx(...);
 int positions[3][2]={{32,8},{32,8},{160,8}};
 char* labels[3]={" \202\315\202\242 "," \202\315\202\242 ","\202\242\202\242\202\246"};
 for(int i=1;i<3;i++){
 WindowDrawSpriteText(g_bup.buttonsWindow,0,labels[i],positions[i][0],positions[i][1],GetFont24(),0xf0f0f,0xc0c0c0);
 }
 int selected;
 switch(p->yesNo){
 case 0:selected=0;break;
 case 1:selected=1;break;
 case 2:selected=2;break;
 default:selected=99;goto done;
 }
 {
 WindowDrawSpriteText(g_bup.buttonsWindow,0,labels[selected],positions[selected][0],positions[selected][1],GetFont24(),0x4040F0,0xc0c0c0);
 }
 done:
 StopAnime(&g_bup.buttonCursor);
 if(selected!=99 && selected!=0) g_bup.buttonCursor=PlayAnimeEx(g_bup.sprites,45,positions[selected][0]+300,positions[selected][1]+420,0,1,8,1,0);
}

/* Shows the scroll arrow under the mouse lit (sistem.spr's 38..41), or pressed once (34..37) when it was clicked. */
void BupShowArrow(BupMenuState* p) {
  int StopAnime(...); int PlayAnimeEx(...);int SetHandleAutoClear(...);int SetAnimeHold(...);
 if(!p->arrowClicked) {if(g_bup.preview)StopAnime(&g_bup.preview);if(p->arrow)g_bup.preview=PlayAnimeEx(g_bup.sprites,p->arrow+37,24,64,0,1,8,1,0);}
 else {if(g_bup.preview)StopAnime(&g_bup.preview);if(p->arrow){g_bup.preview=PlayAnimeEx(g_bup.sprites,p->arrow+33,24,64,0,0,8,1,0);if(g_bup.preview){SetHandleAutoClear(&g_bup.preview);SetAnimeHold(g_bup.preview,1);}}p->arrowClicked=0;}
}

void BupSaveMode(CGameTask* a) {BupMenuState* p=(BupMenuState*)a->data2;p->mode=3;BupRunMode(a,p->flags&~(BUP_MUST_EXIST|BUP_NO_BUTTONS));}

void BupLoadMode(CGameTask* a) {BupMenuState* p=(BupMenuState*)a->data2;p->mode=2;BupRunMode(a,(p->flags&~BUP_NO_BUTTONS)|BUP_MUST_EXIST);}

void BupCopyMode(CGameTask* a) {BupMenuState* p=(BupMenuState*)a->data2;p->mode=4;BupRunMode(a,p->flags|BUP_MUST_EXIST|BUP_NO_BUTTONS);}

void BupCopyToMode(CGameTask* a) {BupMenuState* p=(BupMenuState*)a->data2;p->mode=5;BupRunMode(a,(p->flags&~BUP_MUST_EXIST)|BUP_NO_BUTTONS);}

void BupDeleteMode(CGameTask* a) {BupMenuState* p=(BupMenuState*)a->data2;p->mode=6;BupRunMode(a,p->flags|BUP_MUST_EXIST|BUP_NO_BUTTONS);}

char BupListInput(BupMenuState* p, int flags, int a, int b);
void BupRunMode(CGameTask* a, int f)
{
    
  void BupShowTitle(BupMenuState*); int BupOpenButtonsWindow(BupMenuState*); int IsButtonHeld(int); int StartWindowMotion(int,int,int,int,int,int,int,int,int);
  int SetHandleAutoClear(int*); int CreateTimer(void); int BupScrollToSelected(BupMenuState*); int IsButtonPressed(int); int PlaySoundEffect(int); int StopAnime(int*);
  int BupScrollByArrow(BupMenuState*); int BupButtonsInput(BupMenuState*); void BupCloseButtonsWindow(void); int BupAsk(BupMenuState*); int SetRedraw(int,int);
  int GetTimerElapsed(int,int,int); int SaveSystemData(void); int SaveGame(int); void BupReadSaves(void); int BupShowMessageSeq(BupMenuState*); int LoadGame(int);
  void BupCloseTitleWindow(void); int CopySave(unsigned char,int); int DeleteSave(int);
  BupMenuStep *w = (BupMenuStep*)a->data;
  BupMenuState *s = (BupMenuState*)a->data2;
  unsigned char old;
  int r;
  int i, any, ret;
  GetSystemData();
  switch (s->step) {
  case 0:
    s->field_11 = 0;
    s->step++;
    BupShowTitle(s);
    BupOpenButtonsWindow(s);
    if (IsButtonHeld(2) == 0) {
      g_bup.titleFade = StartWindowMotion(g_bup.titleWindow, 0, 100, 12, 100, 100, 12, 1, 33);
      SetHandleAutoClear(&g_bup.titleFade);
      g_bup.buttonsFade = StartWindowMotion(g_bup.buttonsWindow, 0, 100, 12, 100, 100, 12, 1, 33);
      SetHandleAutoClear(&g_bup.buttonsFade);
    }
    g_bup.timer = CreateTimer();
    goto done;
  case 1:
    if (g_bup.titleFade != 0) return;
    if (g_bup.buttonsFade != 0) return;
    s->field_19 = 0;
    s->step++;
    return;
  case 2:
    any = 0;
    for (i = 1; i <= 21; i++) if (g_bup.saveChapters[i-1]) any = 1;
    if (s->button != 4) s->button = any == 0 ? (unsigned)BUP_BUTTON_OFF : (unsigned)BUP_BUTTON_NONE;
    s->step++;
    goto done;
  case 3:
    any = 0;
    for (i = 1; i <= 21; i++) if (g_bup.saveChapters[i-1]) any = 1;
    if (s->button != 4) s->button = any == 0 ? (unsigned)BUP_BUTTON_OFF : (unsigned)BUP_BUTTON_NONE;
    BupDrawButtons(s);
    old = s->selected;
    r = (unsigned char)BupListInput(s, f, 0, 0);
    if (s->selected != old) { BupScrollToSelected(s); s->redraw = 1; }
    if (IsButtonPressed(1)) {
      s->step = s->mode != 5 ? 50U : 60U;
      StopAnime(&g_bup.preview);
      goto done;
    }
    switch (r) {
    case 9:
      if (IsButtonPressed(0)) {
        if ((f & 1) && g_bup.saveChapters[s->selected-1] == 0) { PlaySoundEffect(5); goto done; }
        if (s->mode != 5) { s->field_20 = s->field_1F; s->copyFrom = s->selected; }
        else { s->field_22 = s->field_1F; s->copyTo = s->selected; }
        s->step = 0x1e; s->field_64 = 2; s->askStep = 0; s->yesNo = 0;
        PlaySoundEffect(4);
        if (s->mode == 4) s->step = 0x3c;
        StopAnime(&g_bup.preview);
        goto done;
      }
      break;
    case 4: case 5:
      s->choice = r;
      s->step = 0x14;
      StopAnime(&g_bup.preview);
      goto done;
    case 3:
      s->step = 10;
      s->button = s->button != 4 ? 1U : 5U;
      StopAnime(&g_bup.preview);
      goto done;
    case 6:
      s->step = 0x32;
      StopAnime(&g_bup.preview);
      goto done;
    case 11:
      if (g_bup.preview == 0) BupShowArrow(s);
      if (IsButtonPressed(0)) { BupScrollByArrow(s); goto done; }
      break;
    }
    break;
  case 10:
    BupDrawButtons(s);
    ret = BupButtonsInput(s);
    switch (ret) {
    case 6: case 10:
      s->button = 0; BupDrawButtons(s); s->step = 0x32; goto done;
    case 4: case 5:
      s->button = 4; BupDrawButtons(s); s->choice = ret; s->step = 0x14; goto done;
    case 7:
      s->button = 0; s->step = 3;
      any = 0;
      for (i = 1; i <= 21; i++) if (g_bup.saveChapters[i-1]) any = 1;
      s->button = any == 0 ? (unsigned)BUP_BUTTON_OFF : (unsigned)BUP_BUTTON_NONE;
      goto done;
    }
    break;
  case 20:
    DebugTrace0("CopyDel Mode\n");
    if (IsButtonHeld(2) == 0) {
      g_bup.titleFade = StartWindowMotion(g_bup.titleWindow, 100, 0, 12, 100, 100, 12, 1, 33);
      SetHandleAutoClear(&g_bup.titleFade);
      g_bup.buttonsFade = StartWindowMotion(g_bup.buttonsWindow, 100, 0, 12, 100, 100, 12, 1, 33);
      SetHandleAutoClear(&g_bup.buttonsFade);
    }
    s->step++;
    goto done;
  case 21:
    if (g_bup.titleFade == 0 && g_bup.buttonsFade == 0) {
      s->step = 0;
      s->returnMode = s->mode;
      switch (s->choice) {
      case 4: w->step = 0x1e; goto done;
      case 5: w->step = 0x28; goto done;
      }
    }
    break;
  case 30:
    s->field_40 -= 0x20;
    if (IsButtonHeld(2) == 0) {
      g_bup.buttonsFade = StartWindowMotion(g_bup.buttonsWindow, 100, 0, 12, 100, 100, 12, 1, 33);
      SetHandleAutoClear(&g_bup.buttonsFade);
    }
    s->step++;
    goto done;
  case 31:
    if (g_bup.buttonsFade == 0) { s->step++; BupCloseButtonsWindow(); goto done; }
    break;
  case 32:
    ret = BupAsk(s);
    if (ret == 1) { s->step = 0x21; goto done; }
    if (ret == 2) { s->step = 0x28; goto done; }
    break;
  case 33: case 34:
    if (BupAsk(s) == 99) { SetRedraw(14, 1); s->step++; goto done; }
    break;
  case 35:
    switch (s->mode) {
    case 3: s->step = 100; goto done;
    case 2: s->step = 0x6e; goto done;
    case 4: case 5: s->step = 0x78; goto done;
    case 6: s->step = 0x82; goto done;
    }
    break;
  case 40: case 41: case 42: case 43:
    if (BupAsk(s) == 99) { s->step++; goto done; }
    break;
  case 44:
    BupOpenButtonsWindow(s);
    if (IsButtonHeld(2) == 0) {
      g_bup.buttonsFade = StartWindowMotion(g_bup.buttonsWindow, 0, 100, 12, 100, 100, 12, 1, 33);
      SetHandleAutoClear(&g_bup.buttonsFade);
    }
    s->step++;
    goto done;
  case 45: case 103:
    if (g_bup.buttonsFade == 0) { s->step = 3; goto done; }
    break;
  case 50:
    if (IsButtonHeld(2) == 0) {
      g_bup.titleFade = StartWindowMotion(g_bup.titleWindow, 100, 0, 12, 100, 100, 12, 1, 33);
      SetHandleAutoClear(&g_bup.titleFade);
      g_bup.buttonsFade = StartWindowMotion(g_bup.buttonsWindow, 100, 0, 12, 100, 100, 12, 1, 33);
      SetHandleAutoClear(&g_bup.buttonsFade);
    }
    GetTimerElapsed(g_bup.timer, 0, 1);
    s->step++;
    goto done;
  case 51:
    if (g_bup.titleFade != 0) goto done;
    if (g_bup.buttonsFade != 0) goto done;
    s->field_19 = 0;
    if (s->returnMode == 0) { w->step = 0x5a; goto inc; }
    s->mode = s->returnMode;
    goto clr;
  case 60:
    if (IsButtonHeld(2) == 0) {
      g_bup.titleFade = StartWindowMotion(g_bup.titleWindow, 100, 0, 12, 100, 100, 12, 1, 33);
      SetHandleAutoClear(&g_bup.titleFade);
      g_bup.buttonsFade = StartWindowMotion(g_bup.buttonsWindow, 100, 0, 12, 100, 100, 12, 1, 33);
      SetHandleAutoClear(&g_bup.buttonsFade);
    }
    s->step++;
    goto done;
  case 61:
    if (g_bup.titleFade != 0) goto done;
    if (g_bup.buttonsFade != 0) goto done;
    s->field_19 = 0;
    if (s->returnMode == 0) { w->step = 0x5a; goto inc; }
    if (s->mode == 4) { s->mode = 5; w->step = 10; s->step++; BupCloseTitleWindow(); BupCloseButtonsWindow(); break; }
    s->mode = 4;
    goto ten;
  case 90:
    s->field_50 += 0x20;
    if (s->field_50 > 0x100) { s->field_50 = 0x100; goto done; }
    break;
  case 100:
    if (SaveSystemData() == 0) DebugTrace0("SystemSave Failed\n");
    if (SaveGame(s->selected) == 0) DebugTrace0("FileSave Failed\n");
    s->button = 0; s->message = 7; s->messageStep = 0;
    BupReadSaves(); PlaySoundEffect(14);
    s->redraw = 1;
    s->step++;
    goto done;
  case 102:
    BupOpenButtonsWindow(s);
    if (IsButtonHeld(2) == 0) {
      g_bup.buttonsFade = StartWindowMotion(g_bup.buttonsWindow, 0, 100, 12, 100, 100, 12, 1, 33);
      SetHandleAutoClear(&g_bup.buttonsFade);
    }
    s->step++;
    goto done;
  case 110:
    LoadGame(s->selected);
    s->button = 0;
    s->step++;
    goto done;
  case 111: case 122: case 123: case 132: case 133:
    s->step++;
    goto done;
  case 112:
    s->step++;
  case 113:
    if (IsButtonHeld(2) == 0) {
      g_bup.titleFade = StartWindowMotion(g_bup.titleWindow, 100, 0, 12, 100, 100, 12, 1, 33);
      SetHandleAutoClear(&g_bup.titleFade);
      g_bup.buttonsFade = StartWindowMotion(g_bup.buttonsWindow, 100, 0, 12, 100, 100, 12, 1, 33);
      SetHandleAutoClear(&g_bup.buttonsFade);
    }
    s->step++;
    goto done;
  case 114:
    if (g_bup.titleFade == 0 && g_bup.buttonsFade == 0) {
      s->field_19 = 0; w->step = 100; s->step++;
      PlaySoundEffect(2); BupCloseTitleWindow(); BupCloseButtonsWindow();
      goto done;
    }
    break;
  case 120:
    ((int(*)(int,int))CopySave)(s->copyFrom, s->copyTo);
    s->button = 0; s->message = 9; s->messageStep = 0;
    BupReadSaves(); PlaySoundEffect(14);
    s->redraw = 1;
    s->step++;
    goto done;
  case 130:
    DeleteSave(s->selected);
    s->button = 0; s->message = 8; s->messageStep = 0;
    BupReadSaves(); PlaySoundEffect(14);
    s->redraw = 1;
    s->step++;
    goto done;
  case 101: case 121: case 131:
    if (BupShowMessageSeq(s) == 99) { s->step++; goto done; }
    break;
  case 124: case 134:
    if (IsButtonHeld(2) == 0) {
      g_bup.titleFade = StartWindowMotion(g_bup.titleWindow, 100, 0, 12, 100, 100, 12, 1, 33);
      SetHandleAutoClear(&g_bup.titleFade);
      g_bup.buttonsFade = StartWindowMotion(g_bup.buttonsWindow, 100, 0, 12, 100, 100, 12, 1, 33);
      SetHandleAutoClear(&g_bup.buttonsFade);
    }
    s->step++;
    goto done;
  case 125: case 135:
    if (g_bup.titleFade != 0) goto done;
    if (g_bup.buttonsFade != 0) goto done;
    s->field_19 = 0;
    s->mode = s->returnMode;
  clr:
    s->returnMode = 0;
  ten:
    w->step = 10;
  inc:
    s->step++;
    BupCloseTitleWindow();
    BupCloseButtonsWindow();
    break;
  }
done:;
}

/* The list's input, by the keys when the mouse hasn't moved, else by the mouse: 9 a save chosen (or nothing
   done by the keys), 3 to the buttons, 11 the mouse is on a scroll arrow (0 nothing). */
char BupListInput(BupMenuState* p, int flags, int a, int b)
{
  int GetCursorX(...);
  int GetCursorY(...);
  int GetLastCursorX(...);
  int GetLastCursorY(...);
  int BupListKeys(...);
  int BupListHitTest(...);
  char result;
  int x;
  int y;
  int lastX;

  x = GetCursorX();
  y = GetCursorY();
  lastX = GetLastCursorX();
  if (x == lastX) {
    x = GetLastCursorY();
    if (y == x) {
      result = BupListKeys(p,flags,a,b);
      if (result == 0) {
        result = 9;
      }
      goto arrow;
    }
  }
  result = BupListHitTest(p,flags,a,b);
arrow:
  if (p->arrow != 0) {
    result = 11;
  }
  return result;
}


/* The list under the mouse: the buttons' window (3), a line (9: it becomes the one selected), or a scroll arrow. */
unsigned char BupListHitTest(BupMenuState*p,unsigned int flags){
 int GetCursorX(...),GetCursorY(...),PlaySoundEffect(...),BupShowArrow(...);
 int IsInRect(int,int,RECT);
 RECT r[4]={{120,76,278,112},{120,156,278,192},{120,236,278,272},{120,316,278,352}};
 RECT r2[4]={{120,112,536,144},{120,192,536,224},{120,272,536,304},{120,352,536,384}};
 RECT r3[4]={{572,78,598,104},{572,110,598,136},{572,328,598,354},{572,360,598,386}};
 RECT button={320,410,608,470};
 int x=GetCursorX(),y=GetCursorY();
 if(IsInRect(x,y,button)&&!(flags&BUP_NO_BUTTONS)&&p->button!=BUP_BUTTON_OFF){PlaySoundEffect(3);p->field_19=10;p->field_45=0;return 3;}
 for(int i=1;i<=4;i++){
 int a=IsInRect(x,y,r[i-1]);int b=IsInRect(x,y,r2[i-1]);
 if(a|b){unsigned char n=p->firstLine+i;if(n!=p->selected){PlaySoundEffect(3);p->selected=n;}return 9;}
 }
 unsigned char selected=0;
 for(int j=1;j<=4;j++){if(IsInRect(x,y,r3[j-1])){selected=j;break;}}
 if(selected!=p->arrow){p->arrow=selected;BupShowArrow(p);}return 0;
}

/* The list's keys: up and down (repeating after a second held), the buttons' window. */
unsigned char BupListKeys(BupMenuState*p,unsigned int flags,int a,int b){
int IsButtonHeld(...),RestartTimer(...),IsButtonPressed(...),PlaySoundEffect(...);
unsigned int GetTimerElapsed(...); unsigned char BupCursorUp(BupMenuState*,unsigned char,unsigned int,int,int),BupCursorDown(BupMenuState*,unsigned char,unsigned int,int,int);

int repeat=0;
if(!IsButtonHeld(5)&&!IsButtonHeld(6))RestartTimer(g_bup.timer);
else if(GetTimerElapsed(g_bup.timer,0,0)>60)repeat=1;
if(IsButtonPressed(5)||(IsButtonHeld(5)&&repeat)){p->selected=BupCursorUp(p,p->selected,flags,a,b);return 0;}
if(IsButtonPressed(6)||(IsButtonHeld(6)&&repeat)){unsigned char current=p->selected;p->selected=BupCursorDown(p,current,flags,a,b);return 0;}
IsButtonPressed(7);
if(IsButtonPressed(8)){if(!(flags&BUP_NO_BUTTONS)&&p->button!=BUP_BUTTON_OFF){PlaySoundEffect(3);p->field_19=10;p->field_45=0;return 3;}PlaySoundEffect(5);}
return 0;
}

/* The selection one up, or with button 4 held a page (four) up; the list scrolls with it. */
unsigned char BupCursorUp(BupMenuState* p, unsigned char selected)
{
  int IsButtonHeld(...);
  int PlaySoundEffect(...);
  unsigned char r;
  unsigned char first;

  if (IsButtonHeld(4) == 0) {
    r = selected - 1;
    if (r < 1) {
      return selected;
    }
  }
  else {
    r = 1;
    first = p->firstLine;
    if (first < r) {
      if (selected == r) {
        return r;
      }
    }
    else {
      if (first < 4) {
        p->firstLine = 0;
      }
      else {
        p->firstLine = first - 4;
      }
      r = p->cursorLine + p->firstLine;
    }
  }
  PlaySoundEffect(3);
  return r;
}

/* The selection one down, or with button 4 held a page down. */
unsigned char BupCursorDown(BupMenuState* p, unsigned char selected)
{
  int IsButtonHeld(...);
  int PlaySoundEffect(...);
  unsigned char r;
  unsigned char first;

  if (IsButtonHeld(4) == 0) {
    r = selected + 1;
    if (r >= 0x15) {
      return selected;
    }
  }
  else {
    first = p->firstLine;
    if (first >= 0x10) {
      r = 0x14;
      if (selected == r) {
        return r;
      }
    }
    else {
      if (first >= 0xc) {
        p->firstLine = 0x10;
      }
      else {
        p->firstLine = first + 4;
      }
      r = p->cursorLine + p->firstLine;
    }
  }
  PlaySoundEffect(3);
  return r;
}

/* Scrolls the list so that the selected save shows (on the last line or the first). */
int BupScrollToSelected(BupMenuState* p)
{
    int d = p->selected - p->firstLine;
    if (d > 4) {
        p->cursorLine = p->selected;
        p->firstLine = 0;
        while (p->cursorLine > 4) {
            p->firstLine++;
            p->cursorLine--;
        }
    } else if (d <= 0) {
        p->cursorLine = p->selected;
        p->firstLine = 0;
        while (p->cursorLine > 1) {
            p->firstLine++;
            p->cursorLine--;
        }
    } else {
        p->cursorLine = p->selected - p->firstLine;
    }
    return 1;
}

/* A click on a scroll arrow: a line up, a page up, a page down, a line down. */
unsigned char BupScrollByArrow(BupMenuState* p) {
int BupScrollToSelected(...),PlaySoundEffect(...),BupShowArrow(...);
switch(p->arrow){
case 1:if(p->firstLine<1)return 0;--p->firstLine;if((int)p->firstLine<=(int)p->selected-5)--p->selected;break;
case 2:if(p->firstLine<1)return 0;if(p->firstLine<4)p->firstLine=0;else p->firstLine-=4;p->selected=p->cursorLine+p->firstLine;break;
case 3:if(p->firstLine>=16)return 0;if(p->firstLine>=12)p->firstLine=16;else p->firstLine+=4;p->selected=p->cursorLine+p->firstLine;break;
case 4:if(p->firstLine>=16)return 0;++p->firstLine;if(p->firstLine>=p->selected)++p->selected;break;
}
BupScrollToSelected(p);p->redraw=1;PlaySoundEffect(3);p->arrowClicked=1;BupShowArrow(p);return 0;
}

char func_0041A180(void) {
    return 0;
}

/* The buttons' input: 4 Copy, 5 Delete, 6 (the third), 10 cancelled, 7 back to the list (0 nothing). */
int BupButtonsInput(BupMenuState*p) {
int GetCursorX(...),GetCursorY(...),GetLastCursorX(...),GetLastCursorY(...),IsButtonPressed(...),PlaySoundEffect(...),BupButtonsHitTest(...);
unsigned char count=p->field_45==1?3:2;int x=GetCursorX();int y=GetCursorY();
if(x==GetLastCursorX()&&y==GetLastCursorY()){
int result=0;if(!p->button)p->button=1;
if(IsButtonPressed(0)){PlaySoundEffect(4);switch(p->button){case 1:result=4;break;case 2:result=5;break;default:result=6;}}
else if(IsButtonPressed(1)){PlaySoundEffect(4);result=10;}
else if(IsButtonPressed(7)){if(p->button>0){PlaySoundEffect(3);if(--p->button==0)result=7;}}
else if(IsButtonPressed(8)){if(p->button<count){++p->button;PlaySoundEffect(3);}}
return result;
}return BupButtonsHitTest(p);
}

/* The buttons under the mouse: off the window, back to the list (7). */
int BupButtonsHitTest(BupMenuState*p) {
int GetCursorX(...),GetCursorY(...),PlaySoundEffect(...);int IsInRect(int,int,RECT);
RECT rect[3];
rect[0].left=320;rect[0].top=410;rect[0].right=608;rect[0].bottom=470;
rect[1].left=352;rect[1].top=424;rect[1].right=448;rect[1].bottom=456;
rect[2].left=480;rect[2].top=424;rect[2].right=576;rect[2].bottom=456;
int x=GetCursorX();int y=GetCursorY();
if(!IsInRect(x,y,rect[0])){PlaySoundEffect(3);p->button=0;return 7;}
unsigned char selected=0;int i;for(i=1;i<3;++i){if(IsInRect(x,y,rect[i])){selected=(unsigned char)i;break;}}
if(selected!=p->button){if(selected)PlaySoundEffect(3);p->button=(unsigned char)i;}
return 0;
}

/* Asks the question ("load it?" ...) with Yes and No: 1 Yes, 2 No, 99 once its windows have closed (0 meanwhile). */
int BupAsk(BupMenuState* p)
{
  int BupOpenButtonsWindow(...);
  
  
  int BupShowAsk(...);
  
  
  int StopAnime(...);
  
  int BupCloseButtonsWindow(...);
  int BupCloseAskWindow(...);
  int StartWindowMotion(...),SetHandleAutoClear(...),BupDrawYesNo(...),GetCursorX(...),GetCursorY(...),GetLastCursorX(...),GetLastCursorY(...),IsButtonPressed(...),PlaySoundEffect(...),IsButtonHeld(...);
 int BupYesNoHitTest(BupMenuState*);
  int x;
  int y;
  int lastX;
  int result;

  result = 0;
  switch(p->askStep) {
  case 0:
    BupOpenButtonsWindow(p);
    g_bup.buttonsFade = StartWindowMotion(g_bup.buttonsWindow,0,100,0xc,100,100,0xc,1,0x21);
    SetHandleAutoClear(&g_bup.buttonsFade);
    BupShowAsk(p);
    g_bup.askFade = StartWindowMotion(g_bup.askWindow,0,100,0xc,100,100,0xc,1,0x21);
    SetHandleAutoClear(&g_bup.askFade);
    BupDrawYesNo(p);
    p->askStep++;
    break;
  case 1:
    if ((g_bup.buttonsFade == 0) && (g_bup.askFade == 0)) {
      p->yesNo = 1;
      BupDrawYesNo(p);
      p->askStep++;
      break;
    }
    break;
  case 2:
    x = GetCursorX();
    y = GetCursorY();
    lastX = GetLastCursorX();
    if ((x != lastX) || (x = GetLastCursorY(), y != x)) {
      BupYesNoHitTest(p);
      break;
    }
    if (p->yesNo == 0) {
      p->yesNo = 1;
    }
    if(IsButtonPressed(0)){
 PlaySoundEffect(4);
 if(p->yesNo==1){result=1;p->askStep=3;}
 else if(p->yesNo==2){result=2;p->askStep=3;}
 }else if(IsButtonPressed(1)){PlaySoundEffect(4);result=2;p->askStep=3;}
 else if(IsButtonPressed(7)){PlaySoundEffect(3);if(p->yesNo==2){p->yesNo=1;BupDrawYesNo(p);}}
 else if(IsButtonPressed(8)){PlaySoundEffect(3);if(p->yesNo==1){p->yesNo=2;BupDrawYesNo(p);}}
 break;
  case 3:
    StopAnime(&g_bup.buttonCursor);
    if (IsButtonHeld(2) == 0) {
      g_bup.buttonsFade = StartWindowMotion(g_bup.buttonsWindow,100,0,0xc,100,100,0xc,1,0x21);
      SetHandleAutoClear(&g_bup.buttonsFade);
      g_bup.askFade = StartWindowMotion(g_bup.askWindow,100,0,0xc,100,100,0xc,1,0x21);
      SetHandleAutoClear(&g_bup.askFade);
    }
    p->askStep++;
    break;
  case 4:
    if ((g_bup.buttonsFade == 0) && (g_bup.askFade == 0)) {
      p->askStep++;
      BupCloseButtonsWindow();
      BupCloseAskWindow();
      break;
    }
    break;
  case 5:
    result = 99;
  }
  return result;
}

/* Yes or No under the mouse (1, 2; 0 none). */
int BupYesNoHitTest(BupMenuState*p) {
int GetCursorX(...),GetCursorY(...),PlaySoundEffect(...),BupDrawYesNo(...);int IsInRect(int,int,RECT);
RECT rect[3];
rect[0].left=320;rect[0].top=410;rect[0].right=608;rect[0].bottom=470;
rect[1].left=352;rect[1].top=424;rect[1].right=448;rect[1].bottom=456;
rect[2].left=480;rect[2].top=424;rect[2].right=576;rect[2].bottom=456;
int x=GetCursorX();int y=GetCursorY();
if(!IsInRect(x,y,rect[0]))return 0;
unsigned char selected=0;int i;for(i=1;i<3;++i){if(IsInRect(x,y,rect[i])){selected=(unsigned char)i;break;}}
if(!selected)return 0;
if(selected!=p->yesNo){PlaySoundEffect(3);p->yesNo=selected;BupDrawYesNo(p);}
return selected;
}

/* Shows the message (fades in, waits for a button, fades out): 99 when it is over. */
int BupShowMessageSeq(BupMenuState*p){
int BupShowMessage(...),IsButtonHeld(...),IsButtonPressed(...),StartWindowMotion(...),SetHandleAutoClear(...),BupCloseMessageWindow(...);

int result=0;
switch(p->messageStep){
case 0:BupShowMessage(p);if(!IsButtonHeld(2)){g_bup.messageFade=StartWindowMotion(g_bup.messageWindow,0,100,12,100,100,12,1,33);SetHandleAutoClear(&g_bup.messageFade);}++p->messageStep;break;
case 1:if(!g_bup.messageFade)++p->messageStep;break;
case 2:if(IsButtonPressed(0)||IsButtonPressed(1)||IsButtonHeld(2))++p->messageStep;break;
case 3:if(!IsButtonHeld(2)){g_bup.messageFade=StartWindowMotion(g_bup.messageWindow,100,0,12,100,100,12,1,33);SetHandleAutoClear(&g_bup.messageFade);}++p->messageStep;break;
case 4:if(!g_bup.messageFade){++p->messageStep;BupCloseMessageWindow();}break;
case 5:result=99;break;
}return result;
}
