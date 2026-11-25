/* 65 functions from 0x00437650 to 0x0043BA10: the option menu (CSakuraOption: the keys, the pad, the items; its global object's initialiser at 0x437650 first). */
#include "common.h"
#include <windows.h>
#include <ddraw.h>
#include <stdlib.h>

#include "option.h"
#include "macro.h"

/* The option menu's data, in the order the game has it (.data from 0x53C99C, .bss from 0x60A178): the keys' names
   by their DirectInput number, the pad buttons' names, the keys the key menu and the pad menu leave out
   (MaskKeys), then its strings. */
char *g_keyNames[256] = {
    " \202\310\202\265 ", "\202d\202r\202b", "  \202P  ", "  \202Q  ", "  \202R  ", "  \202S  ", "  \202T  ", "  \202U  ",
    "  \202V  ", "  \202W  ", "  \202X  ", "  \202O  ", "  \201|  ", "  \201\201  ", " \202a\202r ", "\202s\202`\202a",
    "  \202p  ", "  \202v  ", "  \202d  ", "  \202q  ", "  \202s  ", "  \202x  ", "  \202t  ", "  \202h  ",
    "  \202n  ", "  \202o  ", "  \201m  ", "  \201n  ", "\202q\202d\202s", "CTRL L", "  \202`  ", "  \202r  ",
    "  \202c  ", "  \202e  ", "  \202f  ", "  \202g  ", "  \202i  ", "  \202j  ", "  \202k  ", "  \201G  ",
    "  \201f  ", "  \201e  ", "LSHIFT", "  \201_  ", "  \202y  ", "  \202w  ", "  \202b  ", "  \202u  ",
    "  \202a  ", "  \202m  ", "  \202l  ", "  \201C  ", "  \201D  ", "  \201^  ", "RSHIFT", "  \201\226  ",
    "ALT L ", "SPACE ", " CAPS ", " \202e\202P ", " \202e\202Q ", " \202e\202R ", " \202e\202S ", " \202e\202T ",
    " \202e\202U ", " \202e\202V ", " \202e\202W ", " \202e\202X ", "\202e\202P\202O", "N_LOCK", "S_LOCK", "NUM \202V",
    "NUM \202W", "NUM \202X", "NUM \201|", "NUM \202S", "NUM \202T", "NUM \202U", "NUM \201{", "NUM \202P",
    "NUM \202Q", "NUM \202R", "NUM \202O", "NUM \201D", "", "", "", "\202e\202P\202P",
    "\202e\202P\202Q", "", "", "", "", "", "", "",
    "", "", "", "", "\202e\202P\202R", "\202e\202P\202S", "\202e\202P\202T", "",
    "", "", "", "", "", "", "", "",
    " \203J\203i ", "", "", "", "", "", "", "",
    "", " \225\317\212\267 ", "", "\226\263\225\317\212\267", "", "  \201\217  ", "", "",
    "", "", "", "", "", "", "", "",
    "", "", "", "", "", "NUM \201\201", "", "",
    "CF?\?\?\?", "  \201\227  ", "  \201F  ", "  \201Q  ", " \212\277\216\232 ", " STOP ", " \202`\202w ", " J3100",
    "", "", "", "", "NUMRET", "CTRL R", "", "",
    "", "", "", "", "", "", "", "",
    "", "", "", "", "", "", "", "",
    "", "", "", "NUM \201C", "", "NUM \201^", "", "SYSRQ ",
    "ALT R ", "", "", "", "", "", "", "",
    "", "", "", "", "", "", "", " HOME ",
    "  \201\252  ", " PgUp ", "", "  \201\251  ", "", "  \201\250  ", "", "\202d\202m\202c",
    "  \201\253  ", " PgDn ", "Insert", "Delete", "", "", "", "",
    "", "", "", "WIN L ", "WIN R ", " MENU ", "", "",
    "", "", "", "", "", "", "", "",
    "", "", "", "", "", "", "", "",
    "", "", "", "", "", "", "", "",
    "", "", "", "", "", "", "", "",
};
char *g_padButtonNames[16] = {" \202\310\202\265 ", "  \201\252  ", "  \201\253  ", "  \201\251  ", "  \201\250  ", "  \202`  ", "  \202a  ", "  \202b  ", "  \202w  ", "  \202x  ", "  \202y  ", "  \202k  ", "  \202q  ", "START ", "  \202l  ", ""};
unsigned char g_keyMenuMasked[10] = {0xc8, 0xd0, 0xcb, 0xcd, 0x01, 0x50, 0x4b, 0x4d, 0x48, 0x00};
unsigned char g_padMenuMasked[5] = {1, 2, 3, 4, 0};
CSakuraOption g_option = {0};
unsigned char g_keyMenuOrder[16] = {0};   /* the keys of the 16 commands, as the key menu shows them */
unsigned char g_padMenuOrder[16] = {0};   /* the pad's */
int D_0060A1F4[3] = {0};   /* (nothing refers to it by its address) */

/* The runtime calls func_00437650 at startup: the initialiser of the option menu's global object (func_00437660
   builds it, func_004376D0 registers its destructor with atexit). As for the debug menu's (text_0040D410), the
   compiler's four functions are written out as functions and their entry in the initialisers' list too. */
void func_00437650();
#pragma data_seg(".CRT$XCU")
void (*D_0052906C)() = func_00437650;
#pragma data_seg()
#include "string.h"
#include "task.h"
#include "gamestate.h"
#include "input.h"
#include "trace.h"

/* Elsewhere: the display's message windows (text_0040C5B0), the handles (anime.h), the sprite sets and the system
   sounds (text_0041B880: PlaySoundEffect(n) plays system\se\TE<n-1>: 1 a window opens, 2 it closes, 3 the cursor
   moves, 4 a choice is made, 5 it is refused), the save menu's load (text_004172F0). */
unsigned WindowDrawSpriteText(int window,int index,char* text,int x,int y,int font,unsigned color,unsigned shadow);
int GetFont24(void);
void SetHandleAutoClear(int* handle);   /* (anime.h) */

/* Elsewhere's, their types not settled yet. */
int StartWindowMotion(...);
int StartSpriteMotion(...);
int ShrinkSpriteBounds(...);
int PutSprite(...);
int RemoveSprBufVarChecked(...);
int WindowOpen(...);
int WindowClearSpriteText(...);
int WindowBltToSprite(...);
int WindowPutSpr(...);
int WindowPutSprEx(...);
int WindowRemoveSpr(...);
int WindowRemoveAllSpr(...);
int BupOpenMenu(...);
int BupIsMenuClosed(...);
int BupWasLoaded(...);
int BupClearLoaded(...);
int PrintMessageText(...);
int ClearMessageWindow(...);
int PlaySoundEffect(...);

int MacroGetItem(...);
int QuitGame(...);
int LoadSpriteSet(...);
int ReleaseSpriteSet(...);
int GetAnimeUnitSet(...);
int GetUnitSetSprId(...);
int DrawSpriteOn(...);
int LoadPicture(...);
int NewSpriteFromSurface(...);
int FreeSpriteVar(...);
int GetSurface(...);
int ClearSurface(...);
int SetRedraw(...);
int IsInRect(int,int,RECT);   /* (input.h's, the rectangle passed by value) */

/* This file's. */
void OptionOpenMainWindow(OptionMainState*);
void OptionCloseMainWindow(void);
void OptionDrawMain(OptionMainState* p);
void OptionInitMain(OptionMainState *p);
void OptionMainInput(OptionMainState* p);
void OptionInputTopRow(OptionMainState *p);
void OptionInputSpeed(OptionMainState *p);
void OptionInputVoice(OptionMainState *p);
void OptionInputConfigRow(OptionMainState *p);
void OptionInputItemsRow(OptionMainState* p);
int OptionMainHitTest(OptionMainState* p);
void OptionOpenKeyMenu(CGameTask* owner);
void OptionKeyMenu(CGameTask* task);
int OptionIsKeyMenuClosed();
void OptionOpenKeyWindow();
void OptionCloseKeyWindow(void);
void OptionDrawKeyMenu(OptionConfigState* p);
void OptionKeyMenuInput(OptionConfigState* p);
void OptionReadKey(OptionConfigState* p, char enabled);
int OptionKeyMenuHitTest(OptionConfigState* p);
unsigned char OptionGetKey(unsigned int index);
void OptionSetKey(unsigned index, unsigned char key);
unsigned char OptionDefaultKey(unsigned int index);
void OptionInitKeyOrder();
void OptionOpenPadMenu(CGameTask* owner);
void OptionPadMenu(CGameTask* task);
int OptionIsPadMenuClosed();
void OptionOpenPadWindow();
void OptionClosePadWindow(void);
void OptionDrawPadMenu(OptionConfigState* p);
void OptionPadMenuInput(OptionConfigState* p);
void OptionReadPadButton(OptionConfigState* p, char enabled);
int OptionPadMenuHitTest(OptionConfigState* p);
unsigned char OptionGetPadButton(unsigned int index);
void OptionSetPadButton(unsigned index, unsigned char button);
unsigned char OptionDefaultPadButton(unsigned int index);
void OptionInitPadOrder();
void OptionOpenItemMenu(CGameTask* owner);
void OptionItemMenu(CGameTask* task);
int OptionIsItemMenuClosed();
void OptionOpenItemWindow();
void OptionCloseItemWindow(void);
void OptionDrawItemMenu(OptionItemState* a);
void OptionClearItemWindow();
void OptionItemMenuInput(OptionItemState *p);
int OptionItemMenuHitTest(OptionItemState* p);
void OptionGetItems(OptionItemState *p);
void OptionExitSeq(CGameTask* task);
void OptionOpenExitWindow();
void OptionCloseExitWindow(void);
void OptionDrawExit(OptionExitState *p);
void OptionExitInput(OptionExitState* p);
int OptionExitHitTest(OptionExitState* p);

void func_00437660();
void func_004376D0();
void func_00437650() { func_00437660(); func_004376D0(); }

/* g_option's constructor */
void func_00437660(void)
{
  int i;
  g_option.flags = 0;
  g_option.sprites = 0;
  g_option.itemIcons = 0;
  g_option.fade = 0;
  g_option.mainWindow = 0;
  g_option.keyWindow = 0;
  g_option.padWindow = 0;
  g_option.itemWindow = 0;
  for (i = 0; i < 10; i++) g_option.itemSlots[i] = 0;
  g_option.itemCursor = 0;
  g_option.itemFade = 0;
  g_option.exitSprites = 0;
  g_option.exitWindow = 0;
  g_option.exitFade = 0;
}

void func_004376E0(void);
void func_004376D0(void) {

    atexit(func_004376E0);
}

/* g_option's destructor (nothing to do) */
void func_004376E0(void) {
}

struct MenuRect { int left, top, right, bottom; };

int WindowClose(int* window);   /* frees a window (text_0040C5B0) and clears its variable */


/* Opens the option menu (unless OPTION_DISABLED), a task of owner's. */
void OptionOpen(CGameTask* owner) {
  if(!(g_option.flags&OPTION_DISABLED)){
    void *step=(void*)::operator new(16);memset(step,0,16);
    void *state=(void*)::operator new(20);memset(state,0,20);
    DebugTrace0("SetTask CSakuraOption::OptionMenu\n");
    StartTask(owner,(TaskProc)OptionMenu,"CSakuraOption::OptionMenu",step,state);
  }
}

/* The option menu's task: open its window, read the choices, open the chosen submenu (steps 10.. the load, 20.. the
   quit box, 30.. the keys, 40.. the pad, 50.. the items, each fading the main window out and back in), 90.. close. */
void OptionMenu(CGameTask* task){
MenuStep *p=(MenuStep *)task->data;OptionMainState *q=(OptionMainState *)task->data2;
switch(p->step){
case 0:++p->step;return;
case 1:OptionLoadSprites();OptionInitMain(q);++p->step;return;
case 2:OptionOpenMainWindow(q);g_option.fade=StartWindowMotion(g_option.mainWindow,0,100,12,0,100,12,1,33);SetHandleAutoClear(&g_option.fade);PlaySoundEffect(1);++p->step;return;
case 3:if(!g_option.fade){OptionDrawMain(q);++p->step;}return;
case 4:OptionMainInput(q);switch(q->choice){case OPTION_LOAD:p->step=10;break;case OPTION_EXIT:p->step=90;break;case OPTION_QUIT:p->step=20;break;case OPTION_KEYS:p->step=30;break;case OPTION_PAD:p->step=40;break;case OPTION_ITEMS:p->step=50;break;case OPTION_PORT:p->step=60;break;}OptionDrawMain(q);return;   /* PORT: OPTION_PORT, the port's settings (steps 60..63 below) */
case 10:g_option.fade=StartWindowMotion(g_option.mainWindow,100,0,12,100,0,12,1,33);SetHandleAutoClear(&g_option.fade);PlaySoundEffect(2);goto fade_advance;

case 12:BupOpenMenu(task,0);++p->step;return;
case 13:if(BupIsMenuClosed()){if(BupWasLoaded()){p->step=92;BupClearLoaded();return;}g_option.fade=StartWindowMotion(g_option.mainWindow,0,100,12,0,100,12,1,33);SetHandleAutoClear(&g_option.fade);PlaySoundEffect(1);p->step=3;}return;
case 20:g_option.fade=StartWindowMotion(g_option.mainWindow,100,0,12,100,0,12,1,33);SetHandleAutoClear(&g_option.fade);PlaySoundEffect(2);goto fade_advance;
case 22:OptionOpenExit();++p->step;return;
case 23:if(OptionIsExitClosed()){g_option.fade=StartWindowMotion(g_option.mainWindow,0,100,12,0,100,12,1,33);SetHandleAutoClear(&g_option.fade);PlaySoundEffect(1);p->step=3;}return;
case 30:g_option.fade=StartWindowMotion(g_option.mainWindow,100,0,12,100,0,12,1,33);SetHandleAutoClear(&g_option.fade);++p->step;return;
case 32:OptionOpenKeyMenu(task);++p->step;return;
case 33:if(OptionIsKeyMenuClosed()){g_option.fade=StartWindowMotion(g_option.mainWindow,0,100,12,0,100,12,1,33);SetHandleAutoClear(&g_option.fade);PlaySoundEffect(1);p->step=3;}return;
case 40:g_option.fade=StartWindowMotion(g_option.mainWindow,100,0,12,100,0,12,1,33);SetHandleAutoClear(&g_option.fade);++p->step;return;
case 42:OptionOpenPadMenu(task);++p->step;return;
case 43:if(OptionIsPadMenuClosed()){g_option.fade=StartWindowMotion(g_option.mainWindow,0,100,12,0,100,12,1,33);SetHandleAutoClear(&g_option.fade);PlaySoundEffect(1);p->step=3;}return;
case 50:g_option.fade=StartWindowMotion(g_option.mainWindow,100,0,12,100,0,12,1,33);SetHandleAutoClear(&g_option.fade);++p->step;return;
case 52:OptionOpenItemMenu(task);++p->step;return;
case 53:if(OptionIsItemMenuClosed()){g_option.fade=StartWindowMotion(g_option.mainWindow,0,100,12,0,100,12,1,33);SetHandleAutoClear(&g_option.fade);PlaySoundEffect(1);p->step=3;}return;
/* PORT: the port's settings (port/menu.cpp), a page as the keys' and the pad's: the main window fades out, the page's
   task runs, the main window comes back. Its labels are drawn again then, for the page can change their language. */
case 60:g_option.fade=StartWindowMotion(g_option.mainWindow,100,0,12,100,0,12,1,33);SetHandleAutoClear(&g_option.fade);++p->step;return;
case 61:if(g_option.fade)return;++p->step;return;
case 62:Port_OptionOpenPage(task,g_option.sprites);++p->step;return;
case 63:if(Port_OptionPageClosed()){WindowClearSpriteText(g_option.mainWindow,0);q->dirty=1;OptionDrawMain(q);g_option.fade=StartWindowMotion(g_option.mainWindow,0,100,12,0,100,12,1,33);SetHandleAutoClear(&g_option.fade);PlaySoundEffect(1);p->step=3;}return;
case 90:g_option.fade=StartWindowMotion(g_option.mainWindow,100,0,12,100,0,12,1,33);SetHandleAutoClear(&g_option.fade);PlaySoundEffect(2);fade_advance:++p->step;return;
case 11:case 21:case 31:case 41:case 51:case 91:if(g_option.fade)return;++p->step;return;
case 92:DebugTrace0("OptionMenuSeq Terminated\n");OptionCloseMainWindow();OptionFreeSprites();task->proc=0;return;}}

int OptionIsClosed() { return FindTask("CSakuraOption::OptionMenu")==0; }

/* OPTION_ flags: what the next OptionOpen leaves out. */
void OptionSetFlags(int flags) {
    g_option.flags = flags;
}

void OptionLoadSprites(void)
{


  OptionFreeSprites();
  g_option.sprites = LoadSpriteSet("sakura1\\system\\option.spr");
  g_option.itemIcons = LoadSpriteSet("sakura1\\item\\itemicon.spr");
}

void OptionFreeSprites(void)
{

  if (g_option.sprites != 0) {
    ReleaseSpriteSet(&g_option.sprites);
  }
  if (g_option.itemIcons != 0) {
    ReleaseSpriteSet(&g_option.itemIcons);
  }
}

/* Makes the main menu's window (once) and draws its background (option.spr's unit 0) on it. */
void OptionOpenMainWindow(OptionMainState*) {   /* (the menu passes its state; unused) */
int ClearSurface(...);
MenuRect a,b,c,d;
if(!g_option.mainWindow) {
((int (__stdcall *)(MenuRect*,int,int,int,int))SetRect)(&a,64,16,576,402);
((int (__stdcall *)(MenuRect*,int,int,int,int))SetRect)(&b,77,27,563,364);
((int (__stdcall *)(MenuRect*,int,int,int,int))SetRect)(&c,77,27,563,364);
g_option.mainWindow=WindowOpen(8,a,b,c,0xf0f0f0,0);
}
ClearSurface(12,1);
int image=GetUnitSetSprId(GetAnimeUnitSet(g_option.sprites),0);
DrawSpriteOn(image,0,0,12,1);
Port_OptionMainArt(12);   /* PORT: a box beside the items' for the port's settings, made of the picture's own */
((int (__stdcall *)(MenuRect*,int,int,int,int))SetRect)(&d,0,0,512,386);
WindowBltToSprite(g_option.mainWindow,1,d,d,12,1);
}

void OptionCloseMainWindow(void) { WindowClose(&g_option.mainWindow); }

/* Draws the main menu's labels (greyed: what g_option.flags leaves out; red: the cursor's and the settings'). */
void OptionDrawMain(OptionMainState* p){
char* names[12]={"  \203\215\201[\203h  "," \202d\202w\202h\202s ","\203Q\201[\203\200\217I\227\271","\203J\201[\203\\\203\213\221\254\223x","   \222x\201E\201E\201E\201E\201E\221\254","  \211\271\220\272  ","  \202n\202m\201@\201@","  \202n\202e\202e\201@","\203L\201[\220\335\222\350","\203L\201[\203{\201[\203h","\203Q\201[\203\200\203p\203b\203h"," \203A\203C\203e\203\200 "};
int pos[12][2]={{24,28},{183,28},{342,28},{24,93},{180,93},{24,158},{151,158},{279,158},{24,223},{159,223},{311,223},{183,288}};
int i;
if(p->dirty){
for(i=0;i<12;i++)WindowDrawSpriteText(g_option.mainWindow,0,names[i],pos[i][0],pos[i][1],GetFont24(),0xf0f0f,0xc0c0c0);
if(g_option.flags&OPTION_NO_LOAD){i=0;WindowDrawSpriteText(g_option.mainWindow,0,"  \203\215\201[\203h  ",24,28,GetFont24(),0xc0c0c0,0xc0c0c0);}
if(g_option.flags&OPTION_NO_QUIT){i=2;WindowDrawSpriteText(g_option.mainWindow,0,"\203Q\201[\203\200\217I\227\271",342,28,GetFont24(),0xc0c0c0,0xc0c0c0);}
if(g_option.flags&OPTION_NO_ITEMS){i=11;WindowDrawSpriteText(g_option.mainWindow,0," \203A\203C\203e\203\200 ",183,288,GetFont24(),0xc0c0c0,0xc0c0c0);}
switch(p->row){
case OPTION_ROW_TOP:i=p->column[OPTION_ROW_TOP];break;
case OPTION_ROW_SPEED:i=3;break;
case OPTION_ROW_VOICE:i=5;break;
case OPTION_ROW_CONFIG:i=p->column[OPTION_ROW_CONFIG]+9;WindowDrawSpriteText(g_option.mainWindow,0,names[i],pos[i][0],pos[i][1],GetFont24(),0x4040f0,0xc0c0c0);break;
case OPTION_ROW_ITEMS:i=11;break;
}
WindowDrawSpriteText(g_option.mainWindow,0,names[i],pos[i][0],pos[i][1],GetFont24(),0x4040f0,0xc0c0c0);
WindowDrawSpriteText(g_option.mainWindow,0,"\201E",(GetSystemData()->speed+10)*24,93,GetFont24(),0x4040f0,0xc0c0c0);
i=GetSystemData()->voiceOff+6;
WindowDrawSpriteText(g_option.mainWindow,0,names[i],pos[i][0],pos[i][1],GetFont24(),0x4040f0,0xc0c0c0);
/* PORT: the port's settings' label, on the items' row; red when the cursor is on it (and the items' is not then) */
Port_OptionDrawMain(g_option.mainWindow,g_option.flags,p->row==OPTION_ROW_ITEMS&&p->column[OPTION_ROW_ITEMS],names[11],pos[11][0],pos[11][1]);
p->dirty=0;
}
}
void OptionInitMain(OptionMainState *p) {p->field_04=0;p->choice=0;p->row=0;p->dirty=1;memset(p->column,0,5);p->column[OPTION_ROW_TOP]=1;p->column[OPTION_ROW_SPEED]=(char)GetSystemData()->speed;p->column[OPTION_ROW_VOICE]=GetSystemData()->voiceOff;}

/* The main menu's input: cancel (or shift) leaves (OPTION_EXIT), up and down change the row, the row's own does the
   rest. */
void OptionMainInput(OptionMainState* p) {
int OptionMainHitTest(...);
void OptionInputSpeed(OptionMainState*);void OptionInputConfigRow(OptionMainState*);
 int z=0;
 p->choice=0;
 if(IsButtonPressed(BUTTON_CANCEL)||IsButtonPressed(BUTTON_MENU)) { p->choice=OPTION_EXIT; return; }
 unsigned count=(&g_option.flags)[z];   /* (steering: the flags read through an index 0) */
 unsigned char old=p->row;
 count=(unsigned char)~count; if(count&OPTION_NO_ITEMS) count=5; else count=4;
 count=5;   /* PORT: the items' row can always be reached: the port's settings are on it */
 OptionMainHitTest(p);
 if(IsButtonPressed(BUTTON_UP)) { PlaySoundEffect(3); if(!p->row) p->row=(unsigned char)(count-1); else --p->row; }
 else if(IsButtonPressed(BUTTON_DOWN)) { PlaySoundEffect(3); if(p->row>=(unsigned char)(count-1))p->row=0; else ++p->row; }
 switch(p->row) {
 case OPTION_ROW_TOP:OptionInputTopRow(p);break;
 case OPTION_ROW_SPEED:OptionInputSpeed(p);break;
 case OPTION_ROW_VOICE:OptionInputVoice(p);break;
 case OPTION_ROW_CONFIG:OptionInputConfigRow(p);break;
 case OPTION_ROW_ITEMS:OptionInputItemsRow(p);break;
 }
 if(p->row!=old)p->dirty=1;
}

/* Load, Exit, Quit the game (Load and Quit only when the flags allow them). */
void OptionInputTopRow(OptionMainState *p) {
unsigned min=(g_option.flags>>8)&1;unsigned range=((~g_option.flags&OPTION_NO_QUIT)|0x2000)>>12;unsigned char old=p->column[OPTION_ROW_TOP];
if(p->column[OPTION_ROW_TOP]<(unsigned char)min)p->column[OPTION_ROW_TOP]=(unsigned char)min;unsigned char max=range-1;if(p->column[OPTION_ROW_TOP]>=(unsigned char)max)p->column[OPTION_ROW_TOP]=max;
if(IsButtonPressed(BUTTON_OK)){switch(p->column[OPTION_ROW_TOP]){case 0:PlaySoundEffect(4);p->choice=OPTION_LOAD;break;case 1:PlaySoundEffect(4);p->choice=OPTION_EXIT;break;case 2:PlaySoundEffect(4);p->choice=OPTION_QUIT;break;}}
if(IsButtonPressed(BUTTON_LEFT)){PlaySoundEffect(3);if(p->column[OPTION_ROW_TOP]==min)p->column[OPTION_ROW_TOP]=max;else --p->column[OPTION_ROW_TOP];}else if(IsButtonPressed(BUTTON_RIGHT)){PlaySoundEffect(3);if(p->column[OPTION_ROW_TOP]>=max)p->column[OPTION_ROW_TOP]=(unsigned char)min;else ++p->column[OPTION_ROW_TOP];}if(p->column[OPTION_ROW_TOP]!=old)p->dirty=1;
}

/* The cursor speed, 0..4: SystemData's speed. */
void OptionInputSpeed(OptionMainState *p) {unsigned char old=p->column[OPTION_ROW_SPEED];if(IsButtonPressed(BUTTON_LEFT)){PlaySoundEffect(3);if(!p->column[OPTION_ROW_SPEED])p->column[OPTION_ROW_SPEED]=4;else --p->column[OPTION_ROW_SPEED];}else if(IsButtonPressed(BUTTON_RIGHT)){PlaySoundEffect(3);if(p->column[OPTION_ROW_SPEED]>=4)p->column[OPTION_ROW_SPEED]=0;else ++p->column[OPTION_ROW_SPEED];}if(IsButtonPressed(BUTTON_OK)){PlaySoundEffect(4);unsigned char v=p->column[OPTION_ROW_SPEED];GetSystemData()->speed=v;p->dirty=1;}if(p->column[OPTION_ROW_SPEED]!=old){unsigned char v=p->column[OPTION_ROW_SPEED];GetSystemData()->speed=v;p->dirty=1;}}

/* The voice, on or off: SystemData's voiceOff. */
void OptionInputVoice(OptionMainState *p) {unsigned char old=p->column[OPTION_ROW_VOICE];if(IsButtonPressed(BUTTON_LEFT)){PlaySoundEffect(3);if(!p->column[OPTION_ROW_VOICE])p->column[OPTION_ROW_VOICE]=1;else --p->column[OPTION_ROW_VOICE];}else if(IsButtonPressed(BUTTON_RIGHT)){PlaySoundEffect(3);if(p->column[OPTION_ROW_VOICE]>=1)p->column[OPTION_ROW_VOICE]=0;else ++p->column[OPTION_ROW_VOICE];}if(IsButtonPressed(BUTTON_OK)){PlaySoundEffect(4);GetSystemData()->voiceOff=p->column[OPTION_ROW_VOICE];p->dirty=1;}if(p->column[OPTION_ROW_VOICE]!=old){GetSystemData()->voiceOff=p->column[OPTION_ROW_VOICE];p->dirty=1;}}

/* The keyboard's or the pad's configuration. */
void OptionInputConfigRow(OptionMainState *p) {unsigned char old=p->column[OPTION_ROW_CONFIG];if(IsButtonPressed(BUTTON_OK)){switch(p->column[OPTION_ROW_CONFIG]){case 0:PlaySoundEffect(4);p->choice=OPTION_KEYS;break;case 1:PlaySoundEffect(4);p->choice=OPTION_PAD;break;}}if(IsButtonPressed(BUTTON_LEFT)){PlaySoundEffect(3);if(!p->column[OPTION_ROW_CONFIG])p->column[OPTION_ROW_CONFIG]=1;else --p->column[OPTION_ROW_CONFIG];}else if(IsButtonPressed(BUTTON_RIGHT)){PlaySoundEffect(3);if(p->column[OPTION_ROW_CONFIG]>=1)p->column[OPTION_ROW_CONFIG]=0;else ++p->column[OPTION_ROW_CONFIG];}if(p->column[OPTION_ROW_CONFIG]!=old)p->dirty=1;}

void OptionInputItemsRow(OptionMainState* p)
{
  /* PORT: the row has a second column, the port's settings (the only one where the items are left out): left
     and right change the column, and OK on the second opens the settings (OPTION_PORT). 1: the cursor is there */
  if (Port_OptionItemsRow(g_option.flags, &p->column[OPTION_ROW_ITEMS], &p->choice, &p->dirty)) return;

  if (IsButtonPressed(BUTTON_OK) != 0) {
    PlaySoundEffect(4);
    p->choice = OPTION_ITEMS;
  }
}






/* The mouse over the main menu: the row and column under it (0 when it hasn't moved). */
int OptionMainHitTest(OptionMainState* p) {


RECT r1[3]={{0x61,0x32,0xe1,0x56},{0x100,0x32,0x180,0x56},{0x19f,0x32,0x21f,0x56}};
RECT r2[5]={{0x13c,0x73,0x154,0x97},{0x154,0x73,0x16c,0x97},{0x16c,0x73,0x184,0x97},{0x184,0x73,0x19c,0x97},{0x19c,0x73,0x1b4,0x97}};
RECT r3[2]={{0xe0,0xb4,0x158,0xd8},{0x160,0xb4,0x1d8,0xd8}};
RECT r4[2]={{0xe8,0xf5,0x170,0x119},{0x180,0xf5,0x220,0x119}};
RECT r5[1]={{0x100,0x136,0x180,0x15a}};
int x=GetCursorX(); int y=GetCursorY();
if(x==GetLastCursorX() && y==GetLastCursorY()) return 0;
unsigned char oldc=p->row;
unsigned char olds=p->column[oldc];
int i;
for(i=0;i<3;i++) { if(IsInRect(x,y,r1[i])) { p->row=OPTION_ROW_TOP; p->column[OPTION_ROW_TOP]=i; break; } }
for(i=0;i<5;i++) { if(IsInRect(x,y,r2[i])) { p->row=OPTION_ROW_SPEED; p->column[OPTION_ROW_SPEED]=i; break; } }
for(i=0;i<2;i++) { if(IsInRect(x,y,r3[i])) { p->row=OPTION_ROW_VOICE; p->column[OPTION_ROW_VOICE]=i; break; } }
for(i=0;i<2;i++) { if(IsInRect(x,y,r4[i])) { p->row=OPTION_ROW_CONFIG; p->column[OPTION_ROW_CONFIG]=i; break; } }
for(i=0;i<1;i++) { if(IsInRect(x,y,r5[i])) { p->row=OPTION_ROW_ITEMS; p->column[OPTION_ROW_ITEMS]=i; break; } }
if(Port_OptionHit(x,y)) { p->row=OPTION_ROW_ITEMS; p->column[OPTION_ROW_ITEMS]=1; }   /* PORT: the port's settings' box */
if(p->row!=oldc || p->column[p->row]!=olds) {
  if(!(p->row==oldc && (p->row==OPTION_ROW_SPEED||p->row==OPTION_ROW_VOICE))) PlaySoundEffect(3);
  p->dirty=1;
}
return 1;
}

/* Opens the key configuration (KeyMenu), a task of owner's. */
void OptionOpenKeyMenu(CGameTask* owner) {
 void* step=::operator new(16); memset(step,0,16);
 void* state=::operator new(28); memset(state,0,28);
 DebugTrace0("SetTask CSakuraOption::KeyMenu\n"); StartTask(owner,OptionKeyMenu,"CSakuraOption::KeyMenu",step,state);
}

/* The key configuration's task: read the 16 commands' keys, fade the window in, edit them until done (result), fade
   it out. */
void OptionKeyMenu(CGameTask* task)
{







  MenuStep* seq;
  OptionConfigState* state;
  char key;
  int i;

  seq = (MenuStep*)task->data;
  state = (OptionConfigState*)task->data2;
  switch(seq->step) {
  case 0:
    state->cursor = 0;
    state->dirty = 1;
    OptionInitKeyOrder();
    seq->step = seq->step + 1;
    return;
  case 1:
    i = 0;
    do {
      key = OptionGetKey(i);
      state->keys[i] = key;
      i = i + 1;
    } while (i < 16);
    seq->step = seq->step + 1;
    return;
  case 2:
    OptionOpenKeyWindow();
    g_option.fade = StartWindowMotion(g_option.keyWindow,0,100,0xc,0,100,0xc,1,0x21);
    SetHandleAutoClear(&g_option.fade);
    PlaySoundEffect(1);
    ++seq->step;
    return;
  case 3:
    if (g_option.fade == 0) {
      OptionDrawKeyMenu(state);
      seq->step = seq->step + 1;
      return;
    }
    break;
  case 4:
    OptionKeyMenuInput(state);
    OptionDrawKeyMenu(state);
    if (state->result != 0) {
      seq->step = 90;
      return;
    }
    break;
  case 90:
    g_option.fade = StartWindowMotion(g_option.keyWindow,100,0,0xc,100,0,0xc,1,0x21);
    SetHandleAutoClear(&g_option.fade);
    PlaySoundEffect(2);
    seq->step = seq->step + 1;
    return;
  case 91:
    if (g_option.fade == 0) {
      seq->step = seq->step + 1;
      return;
    }
    break;
  case 92:
    OptionCloseKeyWindow();
  default:
    task->proc = 0;
  }
}

int OptionIsKeyMenuClosed() { return FindTask("CSakuraOption::KeyMenu")==0; }

/* Makes the key configuration's window (once) and draws its background (option.spr's unit 2). */
void OptionOpenKeyWindow() {
int WindowOpen(...),GetUnitSetSprId(...),DrawSpriteOn(...),WindowBltToSprite(...);
MenuRect a,b,c,d;
if(!g_option.keyWindow){
((int (__stdcall *)(MenuRect*,int,int,int,int))SetRect)(&a,0x34,0x34,0x24c,0x16c);
((int (__stdcall *)(MenuRect*,int,int,int,int))SetRect)(&b,0x44,0x44,0x23c,0x15c);
((int (__stdcall *)(MenuRect*,int,int,int,int))SetRect)(&c,0x44,0x44,0x23c,0x15c);
g_option.keyWindow=WindowOpen(8,a,b,c,0xf0f0f0,0);
}
ClearSurface(12,1);
int image=GetUnitSetSprId(GetAnimeUnitSet(g_option.sprites),2);
DrawSpriteOn(image,0,0,12,1);
((int (__stdcall *)(MenuRect*,int,int,int,int))SetRect)(&d,0,0,536,312);
WindowBltToSprite(g_option.keyWindow,1,d,d,12,1);
}

void OptionCloseKeyWindow(void) { WindowClose(&g_option.keyWindow); }

/* The key configuration's labels: the 16 commands (in g_keyMenuOrder's order) with their keys' names, then
   Defaults, Back and OK; the cursor's in red. */
void OptionDrawKeyMenu(OptionConfigState* p){
char* labels[19]={"  \214\210\222\350  ","  \214\210\222\350  ","  \214\210\222\350  ","\216\346\202\350\217\301\202\265","\216\346\202\350\217\301\202\265","\216\346\202\350\217\301\202\265","\203\201\203j\203\205\201[","\203\201\203j\203\205\201["," \221\201\221\227\202\350 "," \221\201\221\227\202\350 ","  \210\332\223\256  ","\222\312\217\355\215U\214\202","  \226h\214\344  ","  \202\275\202\337  ","  \221S\220}  ","  \221\212\222k  ","    \217\211\212\372\220\335\222\350","      \226\337\202\351  ","      \214\210\222\350  "};
int coords[19][2]={{12,12},{12,36},{12,60},{12,84},{12,108},{12,132},{12,156},{12,180},{12,204},{12,228},{276,12},{276,36},{276,60},{276,84},{276,108},{276,132},{276,180},{276,204},{276,228}};
if(p->dirty){
int i=0;int* point=&coords[0][0];char** label=labels;
do {
int y=point[1],x=point[0];
WindowDrawSpriteText(g_option.keyWindow,0,*label,x,y,GetFont24(),0xf0f0f,0xc0c0c0);
if(i<16){WindowDrawSpriteText(g_option.keyWindow,0,g_keyNames[p->keys[i]],x+128,y,GetFont24(),0xf0f0f,0xc0c0c0);}
++i;++label;point+=2;
}while(i<19);
int index=p->cursor;
int y=coords[index][1],x=coords[index][0];
WindowDrawSpriteText(g_option.keyWindow,0,labels[index],x,y,GetFont24(),0x4040F0,0xc0c0c0);
if(index<16){WindowDrawSpriteText(g_option.keyWindow,0,g_keyNames[p->keys[index]],x+128,y,GetFont24(),0x4040F0,0xc0c0c0);}
p->dirty=0;
}
}

/* The key configuration's input. On a command: a new key (OptionReadKey; a command of the first four groups can be
   left without a key only while another of its group has one). Defaults, Back (result 255), OK (saves them, then
   255). Up and down move through the 19, left and right between the columns. */
void OptionKeyMenuInput(OptionConfigState* p){


unsigned char old=p->cursor,saved; char enabled;
p->result=0;
switch(p->cursor){
case 0:case 1:case 2:
saved=p->keys[p->cursor];p->keys[p->cursor]=0;enabled=p->keys[2]|p->keys[1]|p->keys[0];p->keys[p->cursor]=saved;OptionReadKey(p,enabled);break;
case 3:case 4:case 5:
saved=p->keys[p->cursor];p->keys[p->cursor]=0;enabled=p->keys[5]|p->keys[4]|p->keys[3];p->keys[p->cursor]=saved;OptionReadKey(p,enabled);break;
case 6:case 7:
saved=p->keys[p->cursor];p->keys[p->cursor]=0;enabled=p->keys[7]|p->keys[6];p->keys[p->cursor]=saved;OptionReadKey(p,enabled);break;
case 8:case 9:
saved=p->keys[p->cursor];p->keys[p->cursor]=0;enabled=p->keys[9]|p->keys[8];p->keys[p->cursor]=saved;OptionReadKey(p,enabled);break;
case 10:case 11:case 12:case 13:case 14:case 15:OptionReadKey(p,1);break;
case 16:if(IsButtonPressed(BUTTON_OK)){PlaySoundEffect(4);for(int i=0;i<16;++i){p->keys[i]=OptionDefaultKey(i);p->dirty=1;}}break;
case 17:if(IsButtonPressed(BUTTON_OK)){p->result=255;}break;
case 18:if(IsButtonPressed(BUTTON_OK)){PlaySoundEffect(4);for(int i=0;i<16;++i)OptionSetKey(i,p->keys[i]);SaveKeyConfig();p->result=255;}break;
}
OptionKeyMenuHitTest(p);
if(IsButtonPressed(BUTTON_UP)){PlaySoundEffect(3);if(p->cursor==0)p->cursor=18;else --p->cursor;}
else if(IsButtonPressed(BUTTON_DOWN)){PlaySoundEffect(3);if(p->cursor>=18)p->cursor=0;else ++p->cursor;}
if(IsButtonPressed(BUTTON_LEFT)){
PlaySoundEffect(3);
if(p->cursor/10!=0){if(p->cursor>15)++p->cursor;p->cursor-=10;}
else {if(p->cursor>6)--p->cursor;p->cursor+=10;}
}else if(IsButtonPressed(BUTTON_RIGHT)){
PlaySoundEffect(3);
if(p->cursor/10>=1){if(p->cursor>15)++p->cursor;p->cursor-=10;}
else {if(p->cursor>6)--p->cursor;p->cursor+=10;}
}
if(p->cursor!=old)p->dirty=1;
}

/* A new key for the command under the cursor: cancel clears it (if allowed), a key pressed (not one of
   g_keyMenuMasked, nor one another command has) becomes it. */
void OptionReadKey(OptionConfigState* p, char enabled) {

unsigned char keys[256];
if(IsButtonPressed(BUTTON_CANCEL)) {
unsigned char old=p->keys[p->cursor]; p->keys[p->cursor]=0;
if(enabled) {PlaySoundEffect(4);p->dirty=1;return;}
PlaySoundEffect(5);p->keys[p->cursor]=old;return;
}
GetKeys(keys);MaskKeys((char*)keys,g_keyMenuMasked);
for(int i=0;i<256;++i) if(keys[i]&1) {
for(int j=0;j<16;++j) if(p->keys[j]==i) {PlaySoundEffect(5);return;}
PlaySoundEffect(4);p->keys[p->cursor]=(unsigned char)i;p->dirty=1;return;
}
}



/* The mouse over the key configuration: the line under it. */
int OptionKeyMenuHitTest(OptionConfigState* p) {
RECT rects[19]={{80,80,296,104},{80,104,296,128},{80,128,296,152},{80,152,296,176},{80,176,296,200},{80,200,296,224},{80,224,296,248},{80,248,296,272},{80,272,296,296},{80,296,296,320},{344,80,560,104},{344,104,560,128},{344,128,560,152},{344,152,560,176},{344,176,560,200},{344,200,560,224},{344,248,560,272},{344,272,560,296},{344,296,560,320}};
int x=GetCursorX(); int y=GetCursorY();
if(x==GetLastCursorX() && y==GetLastCursorY()) return 0;
char old=p->cursor;
for(int i=0;i<19;i++) { if(IsInRect(x,y,rects[i])) { p->cursor=i; break; } }
if((char)p->cursor!=old) { PlaySoundEffect(3); p->dirty=1; }
return 1;
}

/* The key menu's line i (g_keyMenuOrder: the command it shows) and its key. */
unsigned char OptionGetKey(unsigned int index) { if(index>=16) return 0; return GetKeyConfig(g_keyMenuOrder[index]); }

void OptionSetKey(unsigned index, unsigned char key)
{
  if (index < 16) {
    SetKeyConfig(g_keyMenuOrder[index],key);
  }
}

unsigned char OptionDefaultKey(unsigned int index) { if(index>=16) return 0; return DefaultKeyConfig(g_keyMenuOrder[index]); }

/* The key menu's order of the commands: Menu (8, 9) before Fast-forward (6, 7). */
void OptionInitKeyOrder() { g_keyMenuOrder[0]=0; g_keyMenuOrder[1]=1; g_keyMenuOrder[2]=2; g_keyMenuOrder[3]=3; g_keyMenuOrder[4]=4; g_keyMenuOrder[5]=5; g_keyMenuOrder[6]=8; g_keyMenuOrder[7]=9; g_keyMenuOrder[8]=6; g_keyMenuOrder[9]=7; g_keyMenuOrder[10]=10; g_keyMenuOrder[11]=11; g_keyMenuOrder[12]=12; g_keyMenuOrder[13]=13; g_keyMenuOrder[14]=14; g_keyMenuOrder[15]=15; }

/* Opens the pad configuration (PadMenu), a task of owner's. */
void OptionOpenPadMenu(CGameTask* owner) {
 void* step=::operator new(16); memset(step,0,16);
 void* state=::operator new(28); memset(state,0,28);
 DebugTrace0("SetTask CSakuraOption::PadMenu\n"); StartTask(owner,OptionPadMenu,"CSakuraOption::PadMenu",step,state);
}

/* The pad configuration's task, as the keys' (OptionKeyMenu). */
void OptionPadMenu(CGameTask* task)
{







  MenuStep* seq;
  OptionConfigState* state;
  char button;
  int i;

  seq = (MenuStep*)task->data;
  state = (OptionConfigState*)task->data2;
  switch(seq->step) {
  case 0:
    state->cursor = 0;
    state->dirty = 1;
    OptionInitPadOrder();
    seq->step = seq->step + 1;
    return;
  case 1:
    i = 0;
    do {
      button = OptionGetPadButton(i);
      state->keys[i] = button;
      i = i + 1;
    } while (i < 16);
    seq->step = seq->step + 1;
    return;
  case 2:
    OptionOpenPadWindow();
    g_option.fade = StartWindowMotion(g_option.padWindow,0,100,0xc,0,100,0xc,1,0x21);
    SetHandleAutoClear(&g_option.fade);
    PlaySoundEffect(1);
    ++seq->step;
    return;
  case 3:
    if (g_option.fade == 0) {
      OptionDrawPadMenu(state);
      seq->step = seq->step + 1;
      return;
    }
    break;
  case 4:
    OptionPadMenuInput(state);
    OptionDrawPadMenu(state);
    if (state->result != 0) {
      seq->step = 90;
      return;
    }
    break;
  case 90:
    g_option.fade = StartWindowMotion(g_option.padWindow,100,0,0xc,100,0,0xc,1,0x21);
    SetHandleAutoClear(&g_option.fade);
    PlaySoundEffect(2);
    seq->step = seq->step + 1;
    return;
  case 91:
    if (g_option.fade == 0) {
      seq->step = seq->step + 1;
      return;
    }
    break;
  case 92:
    OptionClosePadWindow();
  default:
    task->proc = 0;
  }
}

int OptionIsPadMenuClosed() { return FindTask("CSakuraOption::PadMenu")==0; }

/* Makes the pad configuration's window (once) and draws its background (option.spr's unit 3). */
void OptionOpenPadWindow() {
int ClearSurface(...);
MenuRect a,b,c,d;
if(!g_option.padWindow) {
((int (__stdcall *)(MenuRect*,int,int,int,int))SetRect)(&a,52,52,588,364);
((int (__stdcall *)(MenuRect*,int,int,int,int))SetRect)(&b,68,68,572,348);
((int (__stdcall *)(MenuRect*,int,int,int,int))SetRect)(&c,68,68,572,348);
g_option.padWindow=WindowOpen(8,a,b,c,0xf0f0f0,0);
}
ClearSurface(12,1);
int image=GetUnitSetSprId(GetAnimeUnitSet(g_option.sprites),3);
DrawSpriteOn(image,0,0,12,1);
((int (__stdcall *)(MenuRect*,int,int,int,int))SetRect)(&d,0,0,536,312);
WindowBltToSprite(g_option.padWindow,1,d,d,12,1);
}

void OptionClosePadWindow(void) { WindowClose(&g_option.padWindow); }

/* The pad configuration's labels, as the keys' (the buttons' names: g_padButtonNames). */
void OptionDrawPadMenu(OptionConfigState* p){
char* labels[19]={"  \214\210\222\350  ","  \214\210\222\350  ","  \214\210\222\350  ","\216\346\202\350\217\301\202\265","\216\346\202\350\217\301\202\265","\216\346\202\350\217\301\202\265","\203\201\203j\203\205\201[","\203\201\203j\203\205\201["," \221\201\221\227\202\350 "," \221\201\221\227\202\350 ","  \210\332\223\256  ","\222\312\217\355\215U\214\202","  \226h\214\344  ","  \202\275\202\337  ","  \221S\220}  ","  \221\212\222k  ","    \217\211\212\372\220\335\222\350","      \226\337\202\351  ","      \214\210\222\350  "};
int coords[19][2]={{12,12},{12,36},{12,60},{12,84},{12,108},{12,132},{12,156},{12,180},{12,204},{12,228},{276,12},{276,36},{276,60},{276,84},{276,108},{276,132},{276,180},{276,204},{276,228}};
if(p->dirty){
int i=0;int* point=&coords[0][0];char** label=labels;
do {
int y=point[1],x=point[0];
WindowDrawSpriteText(g_option.padWindow,0,*label,x,y,GetFont24(),0xf0f0f,0xc0c0c0);
if(i<16){WindowDrawSpriteText(g_option.padWindow,0,g_padButtonNames[p->keys[i]],x+132,y,GetFont24(),0xf0f0f,0xc0c0c0);}
++i;++label;point+=2;
}while(i<19);
int index=p->cursor;
int y=coords[index][1],x=coords[index][0];
WindowDrawSpriteText(g_option.padWindow,0,labels[index],x,y,GetFont24(),0x4040F0,0xc0c0c0);
if(index<16){WindowDrawSpriteText(g_option.padWindow,0,g_padButtonNames[p->keys[index]],x+132,y,GetFont24(),0x4040F0,0xc0c0c0);}
p->dirty=0;
}
}

/* The pad configuration's input, as the keys' (OptionKeyMenuInput; Back sounds here). */
void OptionPadMenuInput(OptionConfigState* p){

unsigned char old=p->cursor,saved; char enabled;
p->result=0;
switch(p->cursor){
case 0:case 1:case 2:
saved=p->keys[p->cursor];p->keys[p->cursor]=0;enabled=p->keys[2]|p->keys[1]|p->keys[0];p->keys[p->cursor]=saved;OptionReadPadButton(p,enabled);break;
case 3:case 4:case 5:
saved=p->keys[p->cursor];p->keys[p->cursor]=0;enabled=p->keys[5]|p->keys[4]|p->keys[3];p->keys[p->cursor]=saved;OptionReadPadButton(p,enabled);break;
case 6:case 7:
saved=p->keys[p->cursor];p->keys[p->cursor]=0;enabled=p->keys[7]|p->keys[6];p->keys[p->cursor]=saved;OptionReadPadButton(p,enabled);break;
case 8:case 9:
saved=p->keys[p->cursor];p->keys[p->cursor]=0;enabled=p->keys[9]|p->keys[8];p->keys[p->cursor]=saved;OptionReadPadButton(p,enabled);break;
case 10:case 11:case 12:case 13:case 14:case 15:OptionReadPadButton(p,1);break;
case 16:if(IsButtonPressed(BUTTON_OK)){PlaySoundEffect(4);for(int i=0;i<16;++i){p->keys[i]=OptionDefaultPadButton(i);p->dirty=1;}}break;
case 17:if(IsButtonPressed(BUTTON_OK)){PlaySoundEffect(4);p->result=255;}break;
case 18:if(IsButtonPressed(BUTTON_OK)){PlaySoundEffect(4);for(int i=0;i<16;++i)OptionSetPadButton(i,p->keys[i]);SaveKeyConfig();p->result=255;}break;
}
OptionPadMenuHitTest(p);
if(IsButtonPressed(BUTTON_UP)){PlaySoundEffect(3);if(p->cursor==0)p->cursor=18;else --p->cursor;}
else if(IsButtonPressed(BUTTON_DOWN)){PlaySoundEffect(3);if(p->cursor>=18)p->cursor=0;else ++p->cursor;}
if(IsButtonPressed(BUTTON_LEFT)){
PlaySoundEffect(3);
if(p->cursor/10!=0){if(p->cursor>15)++p->cursor;p->cursor-=10;}
else {if(p->cursor>6)--p->cursor;p->cursor+=10;}
}else if(IsButtonPressed(BUTTON_RIGHT)){
PlaySoundEffect(3);
if(p->cursor/10>=1){if(p->cursor>15)++p->cursor;p->cursor-=10;}
else {if(p->cursor>6)--p->cursor;p->cursor+=10;}
}
if(p->cursor!=old)p->dirty=1;
}

/* A new button for the command under the cursor, as OptionReadKey (the pad's 32 buttons; g_padMenuMasked). */
void OptionReadPadButton(OptionConfigState* p, char enabled) {
unsigned char keys[32];
if(IsButtonPressed(BUTTON_CANCEL)) {
unsigned char old=p->keys[p->cursor]; p->keys[p->cursor]=0;
if(enabled) {PlaySoundEffect(4);p->dirty=1;return;}
PlaySoundEffect(5);p->keys[p->cursor]=old;return;
}
GetJoyButtons(keys);MaskJoyButtons((char*)keys,g_padMenuMasked);
for(int i=0;i<32;++i) if(keys[i]&1) {
for(int j=0;j<16;++j) if(p->keys[j]==i) {PlaySoundEffect(5);return;}
PlaySoundEffect(4);p->keys[p->cursor]=(unsigned char)i;p->dirty=1;return;
}
}


/* The mouse over the pad configuration: the line under it. */
int OptionPadMenuHitTest(OptionConfigState* p) {

RECT rects[19]={{80,80,296,104},{80,104,296,128},{80,128,296,152},{80,152,296,176},{80,176,296,200},{80,200,296,224},{80,224,296,248},{80,248,296,272},{80,272,296,296},{80,296,296,320},{344,80,560,104},{344,104,560,128},{344,128,560,152},{344,152,560,176},{344,176,560,200},{344,200,560,224},{344,248,560,272},{344,272,560,296},{344,296,560,320}};
int x=GetCursorX(); int y=GetCursorY();
if(x==GetLastCursorX() && y==GetLastCursorY()) return 0;
char old=p->cursor;
for(int i=0;i<19;i++) { if(IsInRect(x,y,rects[i])) { p->cursor=i; break; } }
if((char)p->cursor!=old) { PlaySoundEffect(3); p->dirty=1; }
return 1;
}

/* The pad menu's line i (g_padMenuOrder) and its button. */
unsigned char OptionGetPadButton(unsigned int index) {  if(index>=16)return 0; return GetJoyConfig(g_padMenuOrder[index]); }

void OptionSetPadButton(unsigned index, unsigned char button)
{

  if (index < 16) {
    SetJoyConfig(g_padMenuOrder[index],button);
  }
}

unsigned char OptionDefaultPadButton(unsigned int index) {  if(index>=16)return 0; return DefaultJoyConfig(g_padMenuOrder[index]); }

/* The pad menu's order of the commands, as the keys'. */
void OptionInitPadOrder() { g_padMenuOrder[0]=0; g_padMenuOrder[1]=1; g_padMenuOrder[2]=2; g_padMenuOrder[3]=3; g_padMenuOrder[4]=4; g_padMenuOrder[5]=5; g_padMenuOrder[6]=8; g_padMenuOrder[7]=9; g_padMenuOrder[8]=6; g_padMenuOrder[9]=7; g_padMenuOrder[10]=10; g_padMenuOrder[11]=11; g_padMenuOrder[12]=12; g_padMenuOrder[13]=13; g_padMenuOrder[14]=14; g_padMenuOrder[15]=15; }

/* Opens the items (ItemMenu), a task of owner's. */
void OptionOpenItemMenu(CGameTask* owner) {void* step=::operator new(16); memset(step,0,16); void* state=::operator new(40); memset(state,0,40); DebugTrace0("SetTask CSakuraOption::ItemMenu\n"); StartTask(owner,OptionItemMenu,"CSakuraOption::ItemMenu",step,state); }

/* The items' task: the items Ogami has (OptionGetItems), up to 10 icons; a chosen one shows its picture
   (item\itemNN.spr) and its description (the message 0x63C0 below its number) until a button, then the list again. */
void OptionItemMenu(CGameTask* task){



RECT rect;char buffer[256];
MenuStep* seq=(MenuStep*)task->data;OptionItemState* q=(OptionItemState*)task->data2;
switch(seq->step){
case 0:q->cursor=0;q->dirty=1;q->pictureEntry=q->picture=0;OptionGetItems(q);++seq->step;break;
case 1:++seq->step;break;
case 2:OptionOpenItemWindow();g_option.fade=StartWindowMotion(g_option.itemWindow,0,100,12,0,100,12,1,33);SetHandleAutoClear(&g_option.fade);PlaySoundEffect(1);++seq->step;break;
case 3:if(!g_option.fade){OptionDrawItemMenu(q);++seq->step;}break;
case 4:OptionItemMenuInput(q);OptionDrawItemMenu(q);switch(q->choice){case 0:break;case 1:if(q->items[q->cursor])seq->step=10;break;default:seq->step=90;}break;
case 10:OptionClearItemWindow();g_option.fade=StartWindowMotion(g_option.itemWindow,100,0,12,100,0,12,1,33);SetHandleAutoClear(&g_option.fade);++seq->step;break;
case 11:if(!g_option.fade)++seq->step;break;
case 12:
wsprintfA(buffer,"%s%s%.02d%s","sakura1\\item\\","item",q->items[q->cursor],".spr");
LoadPicture(buffer,0,0,0,12);
SetRect(&rect,0,0,224,224);
q->picture=NewSpriteFromSurface(208,64,GetSurface(12),&rect,0);++seq->step;break;
case 13:{int* slot=&q->pictureEntry;if(*slot){RemoveSprBufVarChecked(slot);*slot=0;}
q->pictureEntry=PutSprite("Buffered",q->picture,0,0,8,1,0,0);ShrinkSpriteBounds(q->picture,0,0);SetRedraw(14,1);++seq->step;break;}
case 14:g_option.itemFade=StartSpriteMotion(q->picture,0,100,12,0,100,12,1,33);SetHandleAutoClear(&g_option.itemFade);PlaySoundEffect(1);++seq->step;break;
case 15:if(!g_option.itemFade)seq->step=20;break;
case 20:{MacroMessage* data=(MacroMessage*)::operator new(sizeof(MacroMessage));unsigned short id=q->items[q->cursor]-0x63c0;
if(!MacroGetMessage(data,(unsigned)id)){DebugTrace2("MessageData not Found!:0x%x %d\n",(unsigned)id,(unsigned)id);seq->step=30;::operator delete((void*)data);}
else{ClearMessageWindow();PrintMessageText(data->text,0);::operator delete((void*)data);++seq->step;}break;}
case 21:{if(IsButtonPressed(BUTTON_CANCEL)|IsButtonPressed(BUTTON_OK)){ClearMessageWindow();seq->step=30;}break;}
case 30:g_option.itemFade=StartSpriteMotion(q->picture,100,0,12,100,0,12,1,33);SetHandleAutoClear(&g_option.itemFade);++seq->step;break;
case 31:if(!g_option.itemFade){int* slot=&q->pictureEntry;if(*slot){RemoveSprBufVarChecked(slot);*slot=0;}++seq->step;}break;
case 32:FreeSpriteVar(&q->picture);q->dirty=1;seq->step=2;break;
case 90:OptionClearItemWindow();g_option.fade=StartWindowMotion(g_option.itemWindow,100,0,12,100,0,12,1,33);SetHandleAutoClear(&g_option.fade);PlaySoundEffect(2);++seq->step;break;
case 91:if(!g_option.fade)++seq->step;break;
case 92:OptionCloseItemWindow();
default:task->proc=0;
}}

int OptionIsItemMenuClosed() { return FindTask("CSakuraOption::ItemMenu")==0; }

/* Makes the items' window (once) and draws its background (option.spr's unit 1). */
void OptionOpenItemWindow() {

RECT a,b,c,d;
if(!g_option.itemWindow) {
SetRect(&a,116,40,524,328);
SetRect(&b,132,56,508,272);
SetRect(&c,132,56,508,272);
g_option.itemWindow=WindowOpen(8,a,b,c,0xf0f0f0,0);
}
ClearSurface(12,1);
int image=GetUnitSetSprId(GetAnimeUnitSet(g_option.sprites),1);
DrawSpriteOn(image,0,0,12,1);
SetRect(&d,0,0,408,288);
WindowBltToSprite(g_option.itemWindow,1,d,d,12,1);
}

void OptionCloseItemWindow(void) { WindowClose(&g_option.itemWindow); }

/* The items' window: Back, the items' icons (once each), the cursor's frame. */
void OptionDrawItemMenu(OptionItemState* a) {

char *labels[11]={"","","","","","","","","","","  \226\337\202\351  "};
int pos[11][2]={{20,32},{92,32},{164,32},{236,32},{308,32},{20,104},{92,104},{164,104},{236,104},{308,104},{236,176}};
if(a->dirty){
char **label=labels; int *xy=pos[0]; int n=11;
do{WindowDrawSpriteText(g_option.itemWindow,0,*label,xy[0],xy[1],GetFont24(),0xf0f0f,0xc0c0c0);xy+=2;++label;}while(--n);
int *out=g_option.itemSlots;xy=pos[0];unsigned short *id=a->items;
do{if(*id && !*out){int obj=GetUnitSetSprId(GetAnimeUnitSet(g_option.itemIcons),*id);*out=WindowPutSpr(g_option.itemWindow,obj,xy[0],xy[1],0,1);}++out;++id;xy+=2;}while((int)out<(int)&g_option.itemCursor);   /* (a signed comparison of the addresses, as the game's) */
if(a->cursor<10){unsigned int slot=a->cursor;
if(g_option.itemCursor){WindowRemoveSpr(g_option.itemWindow,g_option.itemCursor);g_option.itemCursor=0;}
int obj=GetUnitSetSprId(GetAnimeUnitSet(g_option.itemIcons),0);g_option.itemCursor=WindowPutSprEx(g_option.itemWindow,obj,pos[slot][0],pos[slot][1],0,1,2047,0);
}else{WindowRemoveSpr(g_option.itemWindow,g_option.itemCursor);g_option.itemCursor=0;}
int index=a->cursor;if(index>=11)index=10;
WindowDrawSpriteText(g_option.itemWindow,0,labels[index],pos[index][0],pos[index][1],GetFont24(),0x4040F0,0xc0c0c0);
a->dirty=0;
}
}

/* Takes the icons and the cursor off the items' window. */
void OptionClearItemWindow() {int WindowRemoveSpr(...);WindowRemoveAllSpr(g_option.itemWindow); memset(g_option.itemSlots,0,40); if(g_option.itemCursor) {WindowRemoveSpr(g_option.itemWindow,g_option.itemCursor);g_option.itemCursor=0;} WindowClearSpriteText(g_option.itemWindow,0); }

/* The items' input: a grid of 5 x 2 icons and Back (10). */
void OptionItemMenuInput(OptionItemState *p){

unsigned char old=p->cursor;p->choice=0;if(IsButtonPressed(BUTTON_CANCEL))p->choice=255;
if(IsButtonPressed(BUTTON_OK))p->choice=p->cursor<10?1:-1;
OptionItemMenuHitTest(p);
if(IsButtonPressed(BUTTON_LEFT)){PlaySoundEffect(3);if((int)p->cursor%5==0)p->cursor+=4;else --p->cursor;}
else if(IsButtonPressed(BUTTON_RIGHT)){PlaySoundEffect(3);if((int)p->cursor%5>=4)p->cursor-=4;else ++p->cursor;}
if(IsButtonPressed(BUTTON_UP)){PlaySoundEffect(3);if((int)p->cursor/5==0)p->cursor+=10;else p->cursor-=5;}
else if(IsButtonPressed(BUTTON_DOWN)){PlaySoundEffect(3);if((int)p->cursor/5>=2)p->cursor-=10;else p->cursor+=5;}
if(p->cursor!=old)p->dirty=1;
}




/* The mouse over the items: the icon (or Back) under it. */
int OptionItemMenuHitTest(OptionItemState* p){

RECT rects[11]={{136,72,208,144},{208,72,280,144},{280,72,352,144},{352,72,424,144},{424,72,496,144},{136,144,208,216},{208,144,280,216},{280,144,352,216},{352,144,424,216},{424,144,496,216},{368,216,480,272}};
int x=GetCursorX();int y=GetCursorY();
if(x==GetLastCursorX()&&y==GetLastCursorY())return 0;
char old=p->cursor;
for(int i=0;i<11;i++){if(IsInRect(x,y,rects[i])){p->cursor=i;break;}}
if((char)p->cursor!=old){PlaySoundEffect(3);p->dirty=1;}return 1;
}

/* The items Ogami has (the macro interpreter's list, text_00424140), up to 10. */
void OptionGetItems(OptionItemState *p) {


  int i, n;
  unsigned short *d = p->items;
  memset(d, 0, 20);
  n = MacroCountItems();
  for (i = 0; i < n; i++)
    d[i] = MacroGetItem(i);
}

/* Opens the "quit the game?" box (ExitSeq), a task of its own. */
void OptionOpenExit(void) {
  char *p = (char*)::operator new(0x10);
  memset(p, 0, 0x10);
  char *q = (char*)::operator new(8);
  memset(q, 0, 8);
  StartTask(0, OptionExitSeq, "CSakuraOption::ExitSeq", p, q);
}

/* The quit box's task: Yes quits the game (QuitGame), No closes it. */
void OptionExitSeq(CGameTask* task){


MenuStep* seq=(MenuStep*)task->data;OptionExitState* data=(OptionExitState*)task->data2;
switch(seq->step){
case 0:if(g_option.exitSprites)ReleaseSpriteSet(&g_option.exitSprites);g_option.exitSprites=LoadSpriteSet("sakura1\\system\\exit_w.spr");++seq->step;return;
case 1:data->dirty=1;data->choice=EXIT_NO;++seq->step;return;
case 2:OptionOpenExitWindow();OptionDrawExit(data);g_option.exitFade=StartWindowMotion(g_option.exitWindow,0,100,12,0,100,12,1,33);SetHandleAutoClear(&g_option.exitFade);PlaySoundEffect(1);++seq->step;return;
case 4:if(IsButtonPressed(BUTTON_OK)){if(data->choice==EXIT_YES){seq->step=90;OptionExitInput(data);OptionDrawExit(data);return;}++seq->step;}OptionExitInput(data);OptionDrawExit(data);return;
case 5:g_option.exitFade=StartWindowMotion(g_option.exitWindow,100,0,12,100,0,12,1,33);SetHandleAutoClear(&g_option.exitFade);PlaySoundEffect(2);++seq->step;return;
case 3:if(!g_option.exitFade)++seq->step;return;
case 6:if(!g_option.exitFade)++seq->step;return;
case 7:OptionCloseExitWindow();++seq->step;return;
case 8:task->proc=0;return;
case 90:QuitGame();++seq->step;return;
}
}

int OptionIsExitClosed() { return FindTask("CSakuraOption::ExitSeq")==0; }

/* Makes the quit box's window (once) and draws its background (exit_w.spr's unit 0). */
void OptionOpenExitWindow() {

RECT a,b,c,d;
if(!g_option.exitWindow){
SetRect(&a,64,216,576,264);
SetRect(&b,72,224,568,256);
SetRect(&c,72,224,568,256);
g_option.exitWindow=WindowOpen(8,a,b,c,0xffffff,0);
}
int image=GetUnitSetSprId(GetAnimeUnitSet(g_option.exitSprites),0);
DrawSpriteOn(image,0,0,12,0);
SetRect(&d,0,0,512,48);
WindowBltToSprite(g_option.exitWindow,1,d,d,12,1);
}

void OptionCloseExitWindow(void) { WindowClose(&g_option.exitWindow); }

/* "Quit the game?" ("geemu wo shuuryou shimasu ka?"), Yes, No: the choice in red. */
void OptionDrawExit(OptionExitState *p)
{

  int yes, no;
  if (p->dirty == 0) return;
  switch ((unsigned char)p->choice) {
  case EXIT_YES: yes = 0x4040f0; no = 0xf0f0f; break;
  case EXIT_NO: yes = 0xf0f0f; no = 0x4040f0; break;
  default: yes = 0xf0f0f; no = 0xf0f0f; break;
  }
  WindowDrawSpriteText(g_option.exitWindow, 0, "\203Q\201[\203\200\202\360\217I\227\271\202\265\202\334\202\267\202\251\201H", 0x10, 2, GetFont24(), 0xf0f0f, 0xc0c0c0);
  WindowDrawSpriteText(g_option.exitWindow, 0, "\202\315\202\242", 0x148, 2, GetFont24(), yes, 0xc0c0c0);
  WindowDrawSpriteText(g_option.exitWindow, 0, "\202\242\202\242\202\246", 400, 2, GetFont24(), no, 0xc0c0c0);
  p->dirty = 0;
}
void OptionExitInput(OptionExitState* p) {OptionExitHitTest(p); if(IsButtonPressed(BUTTON_LEFT)) { if(p->choice!=EXIT_YES) { PlaySoundEffect(3); p->choice=EXIT_YES; p->dirty=1; } } else if(IsButtonPressed(BUTTON_RIGHT) && p->choice!=EXIT_NO) { PlaySoundEffect(3); p->choice=EXIT_NO; p->dirty=1; } }

/* The mouse over the quit box: Yes or No under it (0: neither). */
int OptionExitHitTest(OptionExitState* p) {

RECT rect[2];
rect[0].left=400;rect[0].top=226;rect[0].right=472;rect[0].bottom=250;
rect[1].left=472;rect[1].top=226;rect[1].right=544;rect[1].bottom=250;
int x=GetCursorX();int y=GetCursorY();
if(x==GetLastCursorX()&&y==GetLastCursorY())return 0;
char old=p->choice;p->choice=0;
for(int i=0;i<2;++i) {if(IsInRect(x,y,rect[i])){p->choice=(char)i+1;break;}}
if(p->choice!=old) {if(p->choice)PlaySoundEffect(3);p->dirty=1;}return 1;
}
