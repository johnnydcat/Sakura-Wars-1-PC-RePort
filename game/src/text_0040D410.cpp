/* 19 functions from 0x0040D410 to 0x0040FD60: the debug menu (its global object's initialiser at 0x40D410 first). */
#include "common.h"
#include <ddraw.h>
#include <windows.h>
#include <stdlib.h>
#include "layout.h"
#include "window.h"
#include "fileio.h"

/* LipSync.DEF read (LoadLipSyncDef) */
struct LipSyncDef {
    char* text;            /* +0x00 */
    int number;            /* +0x04 (0 read: -1, 0xFFFF read: 0) */
    char* name;            /* +0x08 */
};


struct DebugPage;
void DebugMenuFreePages();
DebugPage* DebugMenuGetPage(unsigned int);

void func_0040D4B0(void);
#include <stdio.h>
#include <string.h>
#include "anime.h"
#include "gamestate.h"
#include "task.h"
#include "macro.h"

/* The debug menu's data, in the order the game has it (.data from 0x529648, .bss from 0x5C5B98). A menu item and a
   page are list nodes (next, prev first): DebugMenuBuildPages copies each table's items into nodes of its own. */
struct DebugItem {
    DebugItem* prev;       /* +0x00 */
    DebugItem* next;       /* +0x04 */
    int x;                 /* +0x08 where its name is drawn */
    unsigned max;          /* +0x0C 0: an action, 1: TRUE or FALSE, else a number from 0 to it */
    unsigned value;        /* +0x10 */
    const char* name;      /* +0x14 */
    int id;                /* +0x18 what it does (DebugMenuHandleInput's switch) */
};
LAYOUT_CHECK(DebugItem, sizeof(DebugItem) == 0x1C && OFFSET_IS(DebugItem, id, 0x18));
struct DebugPage {
    DebugPage* prev;       /* +0x00 */
    DebugPage* next;       /* +0x04 */
    const char* title;     /* +0x08 */
    unsigned count;        /* +0x0C its items */
    DebugItem* items;      /* +0x10 their head node (before the first) */
};
LAYOUT_CHECK(DebugPage, sizeof(DebugPage) == 0x14 && OFFSET_IS(DebugPage, items, 0x10));
DebugItem D_00529648[32] = {
    {0, 0, 24, 0, 0, "\203\201\203\202\203\212\217\363\221\324", 2},
    {0, 0, 24, 1, 0, "\203Q\201[\203\200\202\360\213N\223\256", 1},
    {0, 0, 24, 255, 0, "\203}\203N\203\215 \223\307\215\236", 21},
    {0, 0, 24, 255, 255, "\203V\203~\203\205\203\214\201[\203V\203\207\203\223", 26},
    {0, 0, 24, 1, 1, "SURFACE_DEBUG", 8},
    {0, 0, 24, 1, 1, "SURFACE_DEBUG2", 9},
    {0, 0, 24, 1, 1, "SURFACE_ROOT", 3},
    {0, 0, 24, 1, 1, "SURFACE_BG", 4},
    {0, 0, 24, 1, 1, "SURFACE_FG", 5},
    {0, 0, 24, 1, 1, "SURFACE_FC", 6},
    {0, 0, 24, 1, 1, "SURFACE_TEXT", 7},
    {0, 0, 24, 0, 0, "\203A\203j\203\201\201[\203V\203\207\203\223\203\212\203X\203g", 10},
    {0, 0, 24, 65535, 0, "\203X\203v\203\211\203C\203g\203\212\203X\203g", 11},
    {0, 0, 24, 65535, 0, "\203X\203v\203\211\203C\203g\203o\203b\203t\203@", 12},
    {0, 0, 24, 65535, 0, "\203\206\203j\203b\203g\203\212\203X\203g", 13},
    {0, 0, 24, 65535, 0, "\203\206\203j\203b\203g\203A\203j\203\201\203\212\203X\203g", 14},
    {0, 0, 24, 0, 0, "\203E\203B\203\223\203h\203E\203\212\203X\203g", 15},
    {0, 0, 24, 0, 0, "\203^\203X\203N\203\212\203X\203g", 16},
};
DebugItem D_005299C8[32] = {
    {0, 0, 24, 65535, 0, "\224w\214i\202\360BG\202\311\203\215\201[\203h(255\202\305\217\301\213\216)", 29},
    {0, 0, 24, 65535, 0, "\224w\214i\202\360FG\202\311\203\215\201[\203h(255\202\305\217\301\213\216)", 30},
    {0, 0, 24, 1, 1, "\203\211\203X\203^\201[ BG", 31},
    {0, 0, 24, 1, 1, "\203\211\203X\203^\201[ FG", 32},
    {0, 0, 24, 65535, 0, "\203\206\203j\203b\203g \203\215\201[\203h", 34},
    {0, 0, 24, 255, 0, "\203\206\203j\203b\203g \225\\\216\246(255\202\305\217\301\213\216)", 35},
    {0, 0, 24, 65535, 0, "\203\206\203j\203b\203g\203A\203j\203\201 \203\215\201[\203h", 36},
    {0, 0, 24, 255, 0, "\203\206\203j\203b\203g\203A\203j\203\201 \225\\\216\246", 37},
    {0, 0, 24, 65535, 320, "\203\206\203j\203b\203g\203A\203j\203\201 \225\\\216\246\214\264\223_\202w", 38},
    {0, 0, 24, 65535, 240, "\203\206\203j\203b\203g\203A\203j\203\201 \225\\\216\246\214\264\223_\202x", 39},
    {0, 0, 24, 255, 50, "\203\206\203j\203b\203g\203A\203j\203\201 \225\\\216\246\203X\203s\201[\203h", 42},
    {0, 0, 24, 1, 0, "\203\206\203j\203b\203g\203A\203j\203\201 \203\213\201[\203v\203t\203\211\203O", 43},
    {0, 0, 24, 1, 1, "\203\206\203j\203b\203g\203A\203j\203\201 \224\262\202\253\220F\203t\203\211\203O", 44},
    {0, 0, 24, 1, 0, "\203\206\203j\203b\203g\203A\203j\203\201 \215\266\211E\224\275\223]\203t\203\211\203O", 45},
    {0, 0, 24, 1, 0, "\203\206\203j\203b\203g\203A\203j\203\201 \217\343\211\272\224\275\223]\203t\203\211\203O", 46},
    {0, 0, 24, 65535, 0, "\203\206\203j\203b\203g\203A\203j\203\201 \202y\216\262\211\361\223](\223x\201j", 47},
    {0, 0, 24, 255, 0, "\203t\203\214\201[\203\200\225\\\216\246(255\202\305\217\301\213\216)", 48},
    {0, 0, 24, 65535, 0, "CG Load UnitAnm.DEF:\202P\202\314SprNo", 33},
};
DebugItem D_00529D48[32] = {
    {0, 0, 24, 255, 0, "\202m\202b\203I\203t\203Z\203b\203g", 49},
    {0, 0, 24, 255, 10, "\202m\202b \225\317\215X", 50},
    {0, 0, 24, 255, 0, "\202m\202b \203\215\201[\203h ", 51},
    {0, 0, 24, 255, 0, "\202m\202b \203R\203\212\203W\203\207\203\223", 52},
    {0, 0, 24, 255, 0, "\202m\202b \203`\203F\203b\203N", 53},
    {0, 0, 24, 65535, 0, "\212\347\221\213 \203\215\201[\203h", 54},
    {0, 0, 24, 0, 0, "", 0},
    {0, 0, 24, 255, 0, "\203\201\203b\203Z\201[\203W\203e\201[\203u\203\213\223\307\202\335\215\236\202\335", 56},
    {0, 0, 24, 65535, 0xea61, "\203\212\203b\203v\203V\203\223\203N\203e\203X\203g", 57},
    {0, 0, 24, 1, 0, "\203\212\203b\203v\203V\203\223\203N\203e\203X\203g\202Q", 58},
    {0, 0, 24, 1, 0, "\203\201\203b\203Z\201[\203W\203E\203B\203\223\203h\203E", 55},
    {0, 0, 24, 0, 0, "", 0},
    {0, 0, 24, 1, 1, "\203A\203C\203R\203\223\203V\201[\203P\203\223\203X", 59},
    {0, 0, 24, 255, 0, "\203A\203C\203R\203\223\225\317\215X", 60},
    {0, 0, 24, 0, 0, "", 0},
};
DebugItem D_0052A0C8[32] = {
    {0, 0, 24, 255, 0, "VarA\212m\224F", 22},
    {0, 0, 24, 65535, 0, "VarA\220\335\222\350", 23},
    {0, 0, 24, 255, 0, "VarP\212m\224F", 24},
    {0, 0, 24, 65535, 0, "VarP\220\335\222\350", 25},
    {0, 0, 24, 255, 0, "\203}\203N\203\215 \223\307\215\236", 21},
    {0, 0, 24, 1, 0, "\203}\203N\203\215 \203X\203e\203b\203v\220\335\222\350", 17},
    {0, 0, 24, 1, 0, "\203}\203N\203\215 \203X\203e\203b\203v\225\\\216\246", 18},
    {0, 0, 24, 0, 0, "\203}\203N\203\215 \203X\203e\203b\203v\216\300\215s", 19},
    {0, 0, 24, 1, 0, "\203T\203u\203\213\201[\203`\203\223\213\255\220\247\222E\217o", 20},
    {0, 0, 24, 0, 0, "", 0},
    {0, 0, 24, 1, 0, "\203}\203b\203v\210\332\223\256", 28},
    {0, 0, 24, 1, 0, "\203A\203C\203L\203\203\203b\203`", 61},
    {0, 0, 24, 65535, 0, "LIPS", 62},
    {0, 0, 24, 255, 0, "\203~\203j\203Q\201[\203\200", 80},
    {0, 0, 24, 255, 0, "\203I\203v\203V\203\207\203\223\203\201\203j\203\205\201[", 81},
    {0, 0, 24, 255, 0, "\214x\215\220\203\201\203b\203Z\201[\203W", 82},
    {0, 0, 24, 255, 0, "\203G\203\223\203f\203B\203\223\203O", 83},
    {0, 0, 24, 255, 0, "\203V\203X\203e\203\200\203t\203\211\203O\220\335\222\350", 84},
};
DebugItem D_0052A448[32] = {
    {0, 0, 24, 255, 0, "\203V\203~\203\205\203\214\201[\203V\203\207\203\223\201i\224\324\215\206\216w\222\350\201j", 27},
    {0, 0, 24, 255, 0, "\203V\203~\203\205\203\214\201[\203V\203\207\203\223(ADV\214\304\202\321\217o\202\265)", 26},
    {0, 0, 24, 255, 0, "\225K\216E\213Z\203e\203X\203g", 65},
    {0, 0, 24, 255, 0, "\222\312\217\355\215U\214\202\203e\203X\203g", 63},
    {0, 0, 24, 255, 0, "\211\357\220S\215U\214\202\203e\203X\203g", 64},
    {0, 0, 24, 255, 1, "\215\207\221\314\215U\214\202\203e\203X\203g", 66},
    {0, 0, 24, 255, 0, "\215U\214\202\225\373\214\374", 67},
    {0, 0, 24, 255, 0, "\203}\203b\203v\225\\\216\246\203e\203X\203g", 68},
    {0, 0, 24, 255, 0, "\203}\203b\203v\203\215\201[\203h\203e\203X\203g", 69},
    {0, 0, 24, 1, 0, "\203v\203\211\203C\203I\203\212\203e\203B\203f\203o\203b\203O", 74},
    {0, 0, 24, 1, 1, "\203}\203b\203v UnderGround\226\312 \225`\211\346", 70},
    {0, 0, 24, 1, 1, "\203}\203b\203v Ground\226\312      \225`\211\346", 71},
    {0, 0, 24, 1, 1, "\203}\203b\203v Priority\226\312    \225`\211\346", 72},
    {0, 0, 24, 1, 1, "\203}\203b\203v Sky\226\312         \225`\211\346", 73},
    {0, 0, 24, 65535, 0, "\202r\202k\202f\211\271\220\272\215\304\220\266", 77},
    {0, 0, 24, 65535, 0, "\202r\202k\202f\202r\202d\215\304\220\266", 78},
    {0, 0, 24, 0, 0, "\216G\213\233\221S\226\305", 79},
    {0, 0, 24, 0, 0, "\203v\203\214\203C\203\204\201[\203p\203\211\203\201\201[\203^\202l\202`\202w", 75},
};
DebugItem D_0052A7C8[32] = {
    {0, 0, 24, 255, 0, "\202a\202f\202l", 85},
    {0, 0, 24, 0, 0, "\202a\202f\202l \211\271\227\312", 86},
    {0, 0, 24, 255, 0, "\202a\202f\202l \203t\203F\201[\203h\203\214\201[\203g", 87},
    {0, 0, 24, 255, 100, "\202a\202f\202l \211\271\227\312 \203Z\203b\203g", 88},
    {0, 0, 24, 65535, 0, "\211\271\220\272", 89},
    {0, 0, 24, 65535, 0, "\202r\202d", 90},
    {0, 0, 24, 65535, 0, "\202r\202d \202`\202c\202o", 91},
    {0, 0, 24, 255, 0, "\217\355\222\223\202r\202d\223\307\202\335\215\236\202\335", 92},
    {0, 0, 24, 255, 0, "\217\355\222\223\202r\202d", 93},
    {0, 0, 24, 255, 0, "\217\355\222\223\202r\202d\222\342\216~", 94},
    {0, 0, 24, 0, 0, "", 0},
};
DebugPage D_0052AB48[6] = {
    {0, 0, "DEBUG MENU MAIN", 18, 0},
    {0, 0, "DEBUG MENU GRAPH", 18, 0},
    {0, 0, "DEBUG MENU CHARA", 16, 0},
    {0, 0, "DEBUG MENU GAME", 18, 0},
    {0, 0, "DEBUG MENU SIMULATION", 18, 0},
    {0, 0, "DEBUG MENU SOUND", 10, 0},
};
int D_0052ABC0 = 1;
int D_0052ABC4 = 0x100;
int D_0052ABC8 = 0x140;
int D_0052ABCC = 0xf0;
const char* D_0052ABD0[37] = {
    "sm01", "sm02", "sm03", "sm04", "sm05", "sm06", "sm07", "sm08", "sm09", "sm10",
    "sm01", "sm12", "sm13", "sm14", "sm15", "sm16", "sm17", "sm18", "sm19", "sm01",
    "sm01", "sm22", "sm23", "sm24", "sm25", "sm26", "sm27", "sm28", "sm29", "sm30",
    "sumire", "kohran", "iris", "sakura", "minigame", "maria", "kanna",
};

int D_005C5B98 = 0;
int D_005C5B9C = 0;
int D_005C5BA0 = 0;
int D_005C5BA4 = 0;
int D_005C5BA8 = 0;
int D_005C5BAC = 0;        /* (nothing refers to it by its address) */
int D_005C5BB0 = 0;
int g_debugMenuOpen = 0;
unsigned g_debugPage = 0;
unsigned g_debugItemCount = 0;
unsigned g_debugRow = 0;
DebugPage* g_debugPages = 0;   /* the pages' head node */
int D_005C5BC8 = 0;
int D_005C5BCC = 0;
int D_005C5BD0 = 0;
int D_005C5BD4 = 0;
CDdrawWindow* D_005C5BD8 = 0;
CDdrawWindow* g_debugWindow = 0;
int D_005C5BE0 = 0;
int D_005C5BE4 = 0;
int D_005C5BE8[2] = {0};   /* (nothing refers to it by its address) */
int D_005C5BF0 = 0;
int D_005C5BF4 = 0;
int D_005C5BF8 = 0;

/* The runtime calls func_0040D410 at startup: the initialiser of the menu's global object (func_0040D420 builds
   it, func_0040D4A0 registers func_0040D4B0, which frees it, with atexit). The compiler makes these four functions
   and this entry of a static object with a constructor and destructor, naming the functions $E1 to $E4 as it names
   text_00401010's (functions.json's "names" can't give two files' $E1 different addresses), so the functions
   are written out and their entry in the initialisers' list too. */
void func_0040D410();
#pragma data_seg(".CRT$XCU")
void (*D_00529014)() = func_0040D410;
#pragma data_seg()

void func_0040D420();
void func_0040D4A0();
void func_0040D410() { func_0040D420(); func_0040D4A0(); }

void func_0040D420() { g_debugPages=(DebugPage*)::operator new(sizeof(DebugPage)); g_debugPages->prev=0; g_debugPages->next=0; g_debugPages->title=0; g_debugPages->count=0; g_debugMenuOpen=1; g_debugPage=0; g_debugItemCount=0; g_debugRow=1; D_005C5BC8=0; D_005C5BCC=0; D_005C5BD0=0; D_005C5BD4=0; D_005C5BD8=0; g_debugWindow=0; D_005C5BE0=0; *(short*)&D_005C5BE4=0; }

void func_0040D4A0(void) { atexit((void (__cdecl*)(void))func_0040D4B0); }

void func_0040D4B0() { if(D_005C5BB0) ((int (__stdcall*)(int))DeleteObject)(D_005C5BB0); DebugMenuFreePages(); ::operator delete(g_debugPages); if(D_005C5BE0) {::operator delete((void*)D_005C5BE0); D_005C5BE0=0;} }

void DebugMenuDisable(void) {
    g_debugMenuOpen = 0;
}

/* the pages' lists: each page's items copied from its table into nodes after a head node of its own */
void DebugMenuBuildPages() {
 int j,k;
 DebugItem *A[6],*B[6],*C[6];
 for(k=0;k<6;k++){
  B[k]=A[k]=(DebugItem*)::operator new(sizeof(DebugItem));
  A[k]->prev=0;A[k]->next=0;A[k]->name=0;A[k]->x=0;
 }
 for(j=0;j<32;j++){
  for(k=0;k<6;k++) C[k]=(DebugItem*)::operator new(sizeof(DebugItem));
  {const char* s=D_00529648[j].name;
   if(s){char* t=(char*)::operator new(lstrlen(s)+1);C[0]->name=t;lstrcpy(t,s);}
   else C[0]->name=0;
   C[0]->x=D_00529648[j].x;
   C[0]->max=D_00529648[j].max;
   C[0]->value=D_00529648[j].value;
   C[0]->id=D_00529648[j].id;}
  {const char* s=D_005299C8[j].name;
   if(s){char* t=(char*)::operator new(lstrlen(s)+1);C[1]->name=t;lstrcpy(t,s);}
   else C[1]->name=0;
   C[1]->x=D_005299C8[j].x;
   C[1]->max=D_005299C8[j].max;
   C[1]->value=D_005299C8[j].value;
   C[1]->id=D_005299C8[j].id;}
  {const char* s=D_00529D48[j].name;
   if(s){char* t=(char*)::operator new(lstrlen(s)+1);C[2]->name=t;lstrcpy(t,s);}
   else C[2]->name=0;
   C[2]->x=D_00529D48[j].x;
   C[2]->max=D_00529D48[j].max;
   C[2]->value=D_00529D48[j].value;
   C[2]->id=D_00529D48[j].id;}
  {const char* s=D_0052A0C8[j].name;
   if(s){char* t=(char*)::operator new(lstrlen(s)+1);C[3]->name=t;lstrcpy(t,s);}
   else C[3]->name=0;
   C[3]->x=D_0052A0C8[j].x;
   C[3]->max=D_0052A0C8[j].max;
   C[3]->value=D_0052A0C8[j].value;
   C[3]->id=D_0052A0C8[j].id;}
  {const char* s=D_0052A448[j].name;
   if(s){char* t=(char*)::operator new(lstrlen(s)+1);C[4]->name=t;lstrcpy(t,s);}
   else C[4]->name=0;
   C[4]->x=D_0052A448[j].x;
   C[4]->max=D_0052A448[j].max;
   C[4]->value=D_0052A448[j].value;
   C[4]->id=D_0052A448[j].id;}
  {const char* s=D_0052A7C8[j].name;
   if(s){char* t=(char*)::operator new(lstrlen(s)+1);C[5]->name=t;lstrcpy(t,s);}
   else C[5]->name=0;
   C[5]->x=D_0052A7C8[j].x;
   C[5]->max=D_0052A7C8[j].max;
   C[5]->value=D_0052A7C8[j].value;
   C[5]->id=D_0052A7C8[j].id;}
  for(k=0;k<6;k++){
   DebugItem* c=C[k];DebugItem* b=B[k];
   B[k]=c;
   c->prev=b;c->next=0;b->next=c;
  }
 }
 {DebugPage* n=g_debugPages;
  for(k=0;k<6;k++){
   DebugPage* page=(DebugPage*)::operator new(sizeof(DebugPage));
   if(D_0052AB48[k].title){
    page->title=(char*)::operator new(lstrlen(D_0052AB48[k].title)+1);
    lstrcpy((char*)page->title,D_0052AB48[k].title);
   }
   page->count=D_0052AB48[k].count;
   page->items=A[k];
   page->prev=n;
   page->next=0;
   n->next=page;
   n=page;
  }}
}

void DebugMenuFreePages() {  DebugPage** link=&g_debugPages->next; DebugPage* p=*link; while(p) { *link=p->next; if(p->title) ::operator delete((void*)p->title); for(int i=0;i<32;++i) { DebugItem* head=p->items; DebugItem* q=head->next; if(!q) break; head->next=q->next; if(q->name) ::operator delete((void*)q->name); ::operator delete(q); } ::operator delete(p->items); ::operator delete(p); p=g_debugPages->next; link=&g_debugPages->next; } }

void DebugMenuCloseWindows(void)
{
  WindowClearText(g_debugWindow);
  WindowClearText(D_005C5BD8);
  WindowClose(&g_debugWindow);
  WindowClose(&D_005C5BD8);
}

#pragma optimize("t", on)
DebugPage* DebugMenuGetPage(unsigned int n) {  DebugPage* p=g_debugPages; unsigned int i; for(i=0;i<=n;) { if(!p->next) break; ++i; p=p->next; } return p; }
#pragma optimize("", on)
DebugItem* DebugMenuGetItem(unsigned int page,unsigned int n) { DebugPage* p=DebugMenuGetPage(page); DebugItem* q=p->items; unsigned int count=p->count; if(n>count) n=count; while(n>0) { q=q->next; --n; } return q; }

#pragma optimize("t", on)
int DebugMenuGetValue(int id) { unsigned int i; for(i=0;i<6;++i) { DebugPage* page=DebugMenuGetPage(i); DebugItem* p=page->items; unsigned int count=page->count; for(unsigned int j=0;j<count;++j) { if(p->id==id) return p->value; p=p->next; } } return -1; }
#pragma optimize("", on)
void func_0040D950(void) {
}

int DebugMenuIsOpen(void) {

    return g_debugMenuOpen;
}

void DebugMenuUpdate(){

int GetInputPressed(...),SetPlaneEnabled(...),DebugMenuDraw(...),DebugMenuHandleInput(...);
RECT a,b,c;
if(GetInputPressed()&16){
if(g_debugMenuOpen==1){g_debugMenuOpen=0;WindowClearText(g_debugWindow);WindowClose(&g_debugWindow);}
else{g_debugMenuOpen=1;SetPlaneEnabled(11,1);
SetRect(&a,8,8,328,328);
SetRect(&b,8,8,328,328);
SetRect(&c,16,16,320,320);
g_debugWindow=WindowOpen(11,a,b,c,0xc04040,6);DebugMenuDraw();
}}
if(g_debugMenuOpen)DebugMenuHandleInput();
}

/* draws the page: its title, its items with their values, the cursor */
void DebugMenuDraw(){
int DebugWindowOutput0(...),DebugWindowOutput1(...);
if(g_debugMenuOpen==1){
DebugPage* page=DebugMenuGetPage(g_debugPage);{CDdrawWindow* w=*(CDdrawWindow* volatile*)&g_debugWindow; WindowClearText(w);}{const char* title=page->title;DebugWindowOutput0("DB_MenuWindow",0,0,title);}
g_debugItemCount=page->count;DebugItem* p=page->items;
if((unsigned)g_debugItemCount>0){int y=16;unsigned n=g_debugItemCount;do{p=p->next;DebugWindowOutput0("DB_MenuWindow",p->x,y,p->name);
switch(p->max){case 0:break;case 1:if(p->value==1)DebugWindowOutput0("DB_MenuWindow",p->x+240,y,"TRUE");else DebugWindowOutput0("DB_MenuWindow",p->x+240,y,"FALSE");break;
default:DebugWindowOutput1("DB_MenuWindow",p->x+240,y,"%.03d",p->value);break;}
y+=16;}while(--n);}
DebugWindowOutput0("DB_MenuWindow",0,g_debugRow<<4,"\201\204");
}}

void StartGame();
void QuitGame();
void SetPlaneEnabled(unsigned,unsigned);
void DumpPlaylist();
void DumpSprites(unsigned);
void DumpSprBuffers(unsigned);
void DumpUnitSetsFrom(unsigned);
void DumpAnimeSetsFrom(unsigned);
int GetMemoryStatus(int);
void DebugOutput(const char*,...);

void DebugOutput1(const char*,...);
void ClearSurface(int,int);
int LoadBg(char*,int,int);
void DebugOutput0(const char*);

int RestartAdv(...);
int func_0040D950(...);
void DebugMenuHandleInput() {
 int GetInputPressed(...),GetInputHeld(...),DebugMenuDraw(...);
 int StopAnime(...),ReleaseSpriteSet(...),LoadSpriteSet(...),GetAnimeUnitSet(...),GetAnimeCount(...),DebugOutput2(...),PlayAnimeEx(...),SetAnimeSpeed(...),SetAnimeRotation(...),SetAnimeLoop(...),SetAnimeColorKey(...),SetAnimeFlags(...),GetCursorX(...),GetCursorY(...),PutBustupTalkCell(...);
 int GetAnimeFrameCount(...),GetAnimeFrameUnit(...),GetAnimeFrameDuration(...),AddAnimeFrameUnit(...);
 void GeneralManeger(...);
 int EndAdvScript(...),DebugMenuGetValue(...),SlgEndAdvTasks(...),SlgStartStage(...),MapEndPapet(...),MapClose(...),FreeFace(...),ClearFaceArea(...),LoadAdvFaceOn(...),StartFaceBlink(...),ShowMessageWindow(...),DestroyMessageWindow(...),StartIconSeq(...),EndIconSeq(...),MacroSetCursorIcon(short),StartLips(...),StartMinigameTask(...),OptionSetFlags(...),OptionOpen(...),StartMovieTest(...),StartSoundTest(...),StartPicTest(...),StartCautionSeq(...),EndingOpen(...);
 extern int D_00AEAF50;
 int StartBattleAction(...),SlgDebugShowMap(...),SlgFreePlanes(...),SlgLoadMapTab(...),SlgShowPlane(...),SlgRestoreFlowerUnits(...),SlgDebugDestroyZako(...),SlgDebugRotateAnime(...),SlgPlayVoice(...),VoiceStop(...),SlgPlaySe(...),SeStop(...),BgmPlay(...),BgmStop(...),BgmGetVolume(...),BgmSetVolume(...),VoicePlay(...),SePlay(...),SePlayStatic(...),SeStopStatic(...);
 int FreeBustup(...),LoadBustupAt(...),FileOpenRead(...),FileGetSize(...),FileRead(...),DebugMenuFindMessage(...),StopBustupTalk(...),ClearMessageWindow(...),PrintMessage(...),StartBustupTalk(...),LoadLipSyncDef(...),StartEyecatchMenu(...),SetVramDirectUse(...),BackIsFlipOn(...),BackIsFlipOff(...),LoadSoundEffects(...),SeRemoveStatic(...);
 unsigned u3,u4; DebugItem* r;
 RECT a;
 int LoadUnitSet(...),RemoveUnitVar(...),AddUnit(...),LoadSpxAt(...);
 int EndHandleVar(...),StartWave(...);
 u3=GetInputPressed(); u4=GetInputHeld();
 if(((u3&0x1e0)||(u4&2))&&(u3&0x1e0)){
  u3=GetInputHeld();
  if(u3&0x100){
   if(u3&8){ if(g_debugPage>=5) g_debugPage=0; else ++g_debugPage; }
   else if(u3&2){
    r=DebugMenuGetItem(g_debugPage,g_debugRow);
    if(r->value+10>r->max) r->value=r->max; else r->value+=10;
   } else {
    r=DebugMenuGetItem(g_debugPage,g_debugRow);
    if(r->value>=r->max) r->value=0; else r->value++;
   }
  }
  if(u3&0x80){
   if(u3&8){ if(g_debugPage<=0) g_debugPage=5; else --g_debugPage; }
   else if(u3&2){
    r=DebugMenuGetItem(g_debugPage,g_debugRow);
    if(r->value<=10) r->value=0; else r->value-=10;
   } else {
    r=DebugMenuGetItem(g_debugPage,g_debugRow);
    if(r->value<=0) r->value=r->max; else r->value--;
   }
  }
  if(u3&0x20){
   if(u3&8){ r=DebugMenuGetItem(g_debugPage,g_debugRow); if(r->value+100>r->max) r->value=r->max; else r->value+=100; }
   else if(u3&2){ r=DebugMenuGetItem(g_debugPage,g_debugRow); unsigned v=r->value+(r->max==0xffff?1000:50); if(v>r->max) r->value=r->max; else r->value=v; }
   else { if(g_debugRow<=1) g_debugRow=g_debugItemCount; else --g_debugRow; }
  }
  if(u3&0x40){
   if(u3&8){
    r=DebugMenuGetItem(g_debugPage,g_debugRow);
    if(r->value<=100) r->value=0; else r->value-=100;
   } else if(u3&2){
    r=DebugMenuGetItem(g_debugPage,g_debugRow);
    unsigned d=r->max==0xffff?1000:50;
    if(r->value<=d) r->value=0; else r->value-=d;
   } else {
    if(g_debugRow>=g_debugItemCount) g_debugRow=1; else ++g_debugRow;
   }
  }
  DebugMenuDraw();
  return;
 }
 if(u3&1){
 r=DebugMenuGetItem(g_debugPage,g_debugRow);
 switch(r->id) {
case 1: if(r->value==1) StartGame(); else QuitGame(); break;
case 2: {
 DebugOutput("Physical Memory Total = %d\nPysical Memory Avail = %d\nVirtual Memory Total = %d\nVirtual Memory Avail = %d\n",GetMemoryStatus(0),GetMemoryStatus(1),GetMemoryStatus(2),GetMemoryStatus(3));
 int h=FileOpenWrite("save\\system.dat");
 if(h!=-1){char *p=(char*)::operator new(256); if(FileGetTimeText(h,p)) DebugOutput1("filetime = %s\n",p); ::operator delete((void*)p);FileClose(h);}
 break;
}
case 3: SetPlaneEnabled(4,r->value); break;
case 4: SetPlaneEnabled(5,r->value); break;
case 5: SetPlaneEnabled(6,r->value); break;
case 6: SetPlaneEnabled(7,r->value); break;
case 7: SetPlaneEnabled(8,r->value); break;
case 8: SetPlaneEnabled(10,r->value); break;
case 9:{
 RECT b,c;
 SetPlaneEnabled(11,r->value);
 if(r->value==0){g_debugMenuOpen=0;WindowClearText(g_debugWindow);WindowClose(&g_debugWindow);}
 else{g_debugMenuOpen=1;SetRect(&a,8,8,328,328);SetRect(&b,8,8,328,328);SetRect(&c,16,16,320,320);
 g_debugWindow=WindowOpen(11,a,b,c,0xc04040,6);DebugMenuDraw();}
 break;
}
case 10: DumpPlaylist(); break;
case 11: DumpSprites(r->value*20); break;
case 12: DumpSprBuffers(r->value*20); break;
case 13: DumpUnitSetsFrom(r->value*20); break;
case 14: DumpAnimeSetsFrom(r->value*20); break;
case 15: WindowEnumList(); break;
case 16: DumpTasks(); break;
case 29: case 30: {
 int kind = r->id==29 ? 5 : 6;
 void *f=((void*)fopen("UnitBG.DEF","r"));
 char name[256];name[0]=0;
 if(f){ClearSurface(kind,1);if(r->value==255) break;
 for(int i=0;i<=(int)r->value;++i) fscanf((FILE*)f," %s ",name);
 fclose((FILE*)f);
 if(LoadBg(name,kind,0)) DebugOutput1("LoadBG %s completed.\n",name); else DebugOutput1("Can't load '%s'!!\n",name);
 }else DebugOutput0("Can't open 'UnitBG.DEF'.\n");
 break;
}
case 31:
 SetRect(&a,0,0,639,479);
 if(r->value!=1)EndHandleVar(&D_005C5BF0);
 else D_005C5BF0=StartWave(a,0,8,4,4,5,100);
 break;
case 32:
 SetRect(&a,0,0,639,479);
 if(r->value!=1)EndHandleVar(&D_005C5BF4);
 else D_005C5BF4=StartWave(a,0,8,2,2,6,100);
 break;
case 34: {
 void* file=((void*)fopen("UnitAnm.DEF","r"));
 char name[256]; name[0]=0;
 if(file){
 for(int i=0;i<=(int)r->value;++i)fscanf((FILE*)file," %s ",name);
 fclose((FILE*)file);
 D_005C5BC8=LoadUnitSet(name);
 if(D_005C5BC8)DebugOutput1("LoadUnit: %s completed.\n",name);
 }else DebugOutput0("Can't open 'UnitAnm.DEF'.\n");
 break;
}
case 35:
 RemoveUnitVar(&D_005C5BD0);
 if(r->value!=255)D_005C5BD0=AddUnit(D_005C5BC8,r->value,400,200,7,1);
 break;
case 33: {
 void* file=((void*)fopen("UnitAnm.DEF","r"));
 char name[256];name[0]=0;
 if(file){fscanf((FILE*)file," %s ",name);fclose((FILE*)file);
 LoadSpxAt(name,r->value,D_0052ABC8,D_0052ABCC,7,D_0052ABC0);
 }else DebugOutput0("Can't open 'UnitAnm.DEF'.\n");
 break;
}

case 36: {
 void* file=((void*)fopen("UnitAnm.DEF","r"));char name[256];name[0]=0;
 if(file){for(int i=0;i<=(int)r->value;i++)fscanf((FILE*)file," %s ",name);
 fclose((FILE*)file);StopAnime(&D_005C5BD4);ReleaseSpriteSet(&D_005C5BCC);
 D_005C5BCC=LoadSpriteSet(name);
 if(D_005C5BCC){DebugOutput2("SetAnm:  Unit:%08x AnmNum:%d \n",GetAnimeUnitSet(D_005C5BCC),GetAnimeCount(D_005C5BCC));DebugOutput1("LoadAnm: %s completed.\n",name);}
 }else DebugOutput0("Can't open 'UnitAnm.DEF'.\n");
 break;
}
case 37:
 func_0040D950(0);D_005C5B9C=r->value;StopAnime(&D_005C5BD4);
 if(D_005C5B9C!=255){
 DebugOutput2("UnitAnmView: (%d,%d) ",D_0052ABC8,D_0052ABCC);DebugOutput1("AnmNo: %d \n",D_005C5B9C);
 D_005C5BD4=PlayAnimeEx(D_005C5BCC,D_005C5B9C,D_0052ABC8,D_0052ABCC,0,D_005C5B98,7,D_0052ABC0,D_005C5BA4);
 SetAnimeSpeed(D_005C5BD4,D_0052ABC4);SetAnimeRotation(D_005C5BD4,D_005C5BA0);
 }break;
case 38:D_0052ABC8=r->value;DebugOutput1("UnitAnmViewX: %d\n",D_0052ABC8);break;
case 39:D_0052ABCC=r->value;DebugOutput1("UnitAnmViewY: %d\n",D_0052ABCC);break;
case 42:D_0052ABC4=(r->value<<8)/50;SetAnimeSpeed(D_005C5BD4,D_0052ABC4);break;
case 43:D_005C5B98=r->value==1;SetAnimeLoop(D_005C5BD4,D_005C5B98);break;
case 44:D_0052ABC0=r->value==1;SetAnimeColorKey(D_005C5BD4,D_0052ABC0);break;
case 45:
 if(r->value==1)D_005C5BA4|=16;else D_005C5BA4&=~16;
 SetAnimeFlags(D_005C5BD4,D_005C5BA4);break;
case 46:
 if(r->value==1)D_005C5BA4|=32;else D_005C5BA4&=~32;
 SetAnimeFlags(D_005C5BD4,D_005C5BA4);break;
case 47:
 D_005C5BA0=(int)((double)(unsigned)(r->value<<8)*3.141592653589793)/180;
 SetAnimeRotation(D_005C5BD4,D_005C5BA0);break;
case 48: {
 AnimeDesc obj(0);
 StopAnime(&D_005C5BD4);
 if((unsigned)GetAnimeCount(D_005C5BCC)>(unsigned)D_005C5B9C){
 unsigned frame=r->value;
 if((unsigned)GetAnimeFrameCount(D_005C5BCC,D_005C5B9C)>frame){
 DebugOutput2("UnitAnmFrameView: (%d,%d) ",D_0052ABC8,D_0052ABCC);
 DebugOutput("AnmNo: %d CellNo:%d, Draw BankNo: %d Interval:%d\n",D_005C5B9C,r->value,GetAnimeFrameUnit(D_005C5BCC,D_005C5B9C,r->value),GetAnimeFrameDuration(D_005C5BCC,D_005C5B9C,r->value));
 obj.set=D_005C5BCC;obj.anime=D_005C5B9C;obj.frame=r->value;
 obj.x=D_0052ABC8;obj.y=D_0052ABCC;obj.plane=7;obj.colorKey=D_0052ABC0;
 obj.priority=0;obj.flags=0;obj.scaleX=65536;obj.scaleY=65536;obj.rotation=0;obj.zoom4=0;
 RemoveUnitVar(&D_005C5BF8);
 if(obj.frame!=255)D_005C5BF8=AddAnimeFrameUnit(&obj);
 }else DebugOutput2("UnitAnmFrameView: CellNo(%d <= %d) is too large\n",GetAnimeFrameCount(D_005C5BCC,D_005C5B9C),frame);
 }else DebugOutput2("UnitAnmFrameView: AnmNo(%d <= %d) is too large\n",GetAnimeCount(D_005C5BCC),D_005C5B9C);
 break;
}

case 49:DebugOutput1("Offset NC %d\n",r->value);break;
case 50:DebugOutput1("Change NC %d\n",r->value);break;
case 51: {
 unsigned group=DebugMenuGetValue(49),number=DebugMenuGetValue(50);
 if(group!=255)number+=group*100;
 char* name=(char*)::operator new(256);
 wsprintfA(name,"%s%s%d%s","sakura1\\nc\\","nc",number,".spr");
 if(r->value!=255){FreeBustup(1);
 if(group==0)LoadBustupAt(name,0,r->value,48,16,7);
 else if(group==255)LoadBustupAt(name,0,r->value,0,16,7);
 else LoadBustupAt(name,0,r->value,32,16,7);
 }else FreeBustup(1);break;
}
case 52:
 GetGameState()->picture=30;MacroLoadCharaAreas();MacroHitTest(GetCursorX(),GetCursorY());break;
case 53: {unsigned value=r->value;if(value>5)value=0;PutBustupTalkCell(value);break;}

case 54: {
 unsigned value=(unsigned short)r->value;
 if(value){FreeFace();ClearFaceArea(8,1);LoadAdvFaceOn(value,8,1);
 int* entries=(int*)::operator new(16);int* out=entries;*out++=1;*out++=2;*out++=1;*out=0;
 StartFaceBlink(8,entries,0,0,50);}break;
}
case 56: {
 unsigned value=r->value,high=value/10,low=value%10;
 unsigned number=high*100+low;*(short*)&D_005C5BE4=(high<<8)+low;
 DebugOutput1("scene = %x\n",D_005C5BE4&65535);
 char* name=(char*)::operator new(256);
 if(D_005C5BE0){::operator delete((void*)D_005C5BE0);D_005C5BE0=0;}
 wsprintfA(name,"%s%.04d%s","Macro\\",number,"tbl.bin");
 DebugOutput1("MacroLoad Text Filename %s\n",name);int file=FileOpenRead(name);
 if(file==-1){::operator delete((void*)name);break;}
 {unsigned len=(unsigned)FileGetSize(file);D_005C5BE0=(int)::operator new((len>>1)*2);
 FileRead(file,D_005C5BE0,(len>>1)*2);FileClose(file);}
 ::operator delete((void*)name);break;
}
case 57: {
 if(!D_005C5BE0){DebugOutput0("MessageTable is not Load\n");break;}
 unsigned index=((unsigned int)(short)r->value&65535u);DebugOutput1("DataNo = %d\n",index);
 int* record=(int*)::operator new(12);
 if(!DebugMenuFindMessage(record,index)){DebugOutput2("MessageData not Found!:0x%x %d\n",index,index);::operator delete((void*)record);break;}
 func_0040D950(0);
 DebugOutput1("%s\n",record[0]);DebugOutput1("%x\n",record[1]);DebugOutput1("%s\n",record[2]);
 StopBustupTalk(1);VoiceStop();ClearMessageWindow();PrintMessage(record[0],record[2]);
 if(record[1]==-1)StartBustupTalk(1,record[2],0);else StartBustupTalk(1,record[2],1);
 if(record[1]!=-1){VoiceStop();char* name=(char*)::operator new(256);memset(name,0,256);
 wsprintfA(name,"%s%s%.04d%s","sakura1\\voice\\","",record[1],".wav");
 DebugOutput1("Voice = %s\n",name);VoicePlay(name);::operator delete((void*)name);}
 ::operator delete((void*)record);break;
}
case 58: {
 if(!r->value)break;
 int* record=(int*)::operator new(12);memset(record,0,12);
 if(!LoadLipSyncDef(record)){DebugOutput0("MessageData not Found!\n");if(record[0])::operator delete((void*)record[0]);if(record[2])::operator delete((void*)record[2]);::operator delete((void*)record);break;}
 else {
 func_0040D950(0);
 DebugOutput1("%s\n",record[0]);DebugOutput1("%x\n",record[1]);DebugOutput1("%s\n",record[2]);
 StopBustupTalk(1);VoiceStop();ClearMessageWindow();PrintMessage(record[0],record[2]);
 if(record[1]==-1)StartBustupTalk(1,record[2],0);else StartBustupTalk(1,record[2],1);
 if(record[1]!=-1){VoiceStop();char* name=(char*)::operator new(256);memset(name,0,256);
 wsprintfA(name,"%s%s%.04d%s","sakura1\\voice\\","",record[1],".wav");
 DebugOutput1("Voice = %s\n",name);VoicePlay(name);::operator delete((void*)name);}
 }
 if(record[0])::operator delete((void*)record[0]);
 if(record[2])::operator delete((void*)record[2]);
 ::operator delete((void*)record);break;
}
case 55:
 if(r->value==1){DebugOutput0("MessageWindow ON\n");ShowMessageWindow();}
 else{DebugOutput0("MessageWindow OFF\n");DestroyMessageWindow();}break;
case 59:if(r->value==1)StartIconSeq();else EndIconSeq();break;
case 60:if(r->value!=255)MacroSetCursorIcon((short)r->value);else MacroSetCursorIcon(99);break;
case 17:if(r->value==1)MacroSetStepMode(1);else MacroSetStepMode(0);break;
case 18:if(r->value==1)MacroSetTrace(1);else MacroSetTrace(0);break;
case 19:MacroSetStepDone(0);break;
case 21: {
 if(r->value==254)DebugOutput1("Scene = %.04x\n",GetGameState()->scene);
 else if(r->value==255)EndAdvScript();
 else{unsigned high=r->value/10,low=r->value%10;GetGameState()->scene=(high<<8)+low;RestartAdv();
 func_0040D950(0);}
 break;
}
case 20:if(r->value==1)MacroReturn();break;
case 22:{
 DebugOutput0("     00  01  02  03  04  05  06  07  08  09  0A  0B  0C  0D  0E  0F\n");
 for(unsigned row=0;row<16;row++){DebugOutput1("%.01X0 ",row);
 unsigned col=row*16;int count=16;do{DebugOutput1("%.04x",(unsigned short)MacroGetVarA(col));++col;}while(--count);
 DebugOutput0("\n");}
 break;
}
case 23: {
 unsigned index=DebugMenuGetValue(22);
 if(index<256){MacroSetVarA(index,(short)r->value);DebugOutput2("Set VarA[%.03d] = %.03d\n",index,r->value);}break;
}
case 24:{
 DebugOutput0("    00   01   02   03   04   05   06   07   08   09\n");
 for(unsigned row=0,index=0;index<100;row++){DebugOutput1("%.01X0 ",row);
 for(int col=0;col<10;col++,index++)DebugOutput1("%.04x ",(unsigned short)MacroGetVarP(index));
 DebugOutput0("\n");}break;
}
case 25: {
 unsigned index=DebugMenuGetValue(24);
 if(index<100){MacroSetVarP(index,(short)r->value);DebugOutput2("Set VarP[%.03d] = %.03d\n",index,r->value);}break;
}
case 26: {
 func_0040D950(0);unsigned stage=((unsigned int)(short)r->value&65535u);DebugOutput1("SLG START MAP:%02d\n",stage);
 short stages[27]={0x102,0x204,0x308,0x303,0x304,0x402,0x502,0x606,0x700,0x701,0,0x802,0,0x806,0x902,0,0x904,0xa01,0xa02,0xa03};
 GetGameState()->scene=stages[stage];SlgEndAdvTasks();break;
}
case 27:
 func_0040D950(0);GetSystemData()->slgStage=r->value;SlgStartStage(GeneralManeger);break;
case 28:
 if(r->value==0){MapEndPapet();MapClose();}
 else{GetGameState()->fukagawa=1;GetGameState()->fukaLevel=4;}break;
case 61:
 if(!r->value){CGameTask* p=FindTask("CSakuraIcat::Icat_SvCnt");if(p)p->proc=0;   /* (ends the eyecatch's task) */}
 else{func_0040D950(0);MacroSetVarP(40,0x8011);MacroSetVarP(20,0x8000);MacroSetVarP(21,0x8011);MacroSetVarP(31,0x8005);MacroSetVarP(83,2);
 GetGameState()->scene=0x501;GetSystemData()->savedBeforeSlg=1;StartEyecatchMenu();}break;
case 62:func_0040D950(0);StartLips("\216\251\225\252\202\315\224C\226\261\222\206\202\305\202\267\201\254$$\202\273\202\352\202\346\202\350\214N\202\314\202\261\202\306\202\252\222m\202\350\202\275\202\242\202\310$$\202\304\202\267\202\306",r->value*2);break;
case 80:func_0040D950(0);StartMinigameTask(r->value,0);break;
case 81:
 func_0040D950(0);
 switch(r->value){
 case 0:OptionSetFlags(0);OptionOpen(0);break;
 case 1:StartMovieTest(0);break;
 case 2:StartSoundTest(0);break;
 case 3:StartPicTest(0);break;
 }break;
case 82:if(r->value<=8){func_0040D950(0);StartCautionSeq(0,r->value);}break;
case 83:func_0040D950(0);EndingOpen(0,r->value);break;

case 84: {
 unsigned flags=r->value;DebugOutput0("SYSTEM FLAG SET\n");
 if(flags&1){GetSystemData()->skipMovie=1;DebugOutput1("bit%.02d Skip MOVIE\t      TRUE\n",0);}else{GetSystemData()->skipMovie=0;DebugOutput1("bit%.02d Skip MOVIE\t      FALSE\n",0);}
 if(flags&2){GetSystemData()->skipSlg=1;DebugOutput1("bit%.02d Skip SLG\t          TRUE\n",1);}else{GetSystemData()->skipSlg=0;DebugOutput1("bit%.02d Skip SLG\t          FALSE\n",1);}
 if(flags&4){GetSystemData()->skipMinigame=1;DebugOutput1("bit%.02d Skip MiniGame\t      TRUE\n",2);}else{GetSystemData()->skipMinigame=0;DebugOutput1("bit%.02d Skip MiniGame  \t  FALSE\n",2);}
 if(flags&8){SetVramDirectUse(1);DebugOutput1("bit%.02d VramToVramDirectUse ENABLE\n",3);}else{SetVramDirectUse(0);DebugOutput1("bit%.02d VramToVramDirectUse DISABLE\n",3);}
 if(flags&16){GetSystemData()->cesaMode=1;DebugOutput1("bit%.02d CESA Mode           TRUE\n",4);}else{GetSystemData()->cesaMode=0;DebugOutput1("bit%.02d CESA Mode\t          FALSE\n",4);}
 if(flags&32){BackIsFlipOn();DebugOutput1("bit%.02d Flip: Direct\n",5);}else{BackIsFlipOff();DebugOutput1("bit%.02d Flip: One Cussion\n",5);}break;
}
case 63:func_0040D950(0);StartBattleAction((D_005C5BA8<<24)+r->value);DebugOutput0("Battle Noraml Action Task Start\n");break;
case 64:func_0040D950(0);StartBattleAction((D_005C5BA8<<24)+r->value+0x20000);DebugOutput0("Battle Critical Action Task Start\n");break;
case 65:func_0040D950(0);StartBattleAction((D_005C5BA8<<24)+r->value+0x10000);DebugOutput0("Battle Special Action Task Start\n");break;
case 66:func_0040D950(0);StartBattleAction((D_005C5BA8<<24)+r->value+0x50000);DebugOutput0("Battle Gattai Action Task Start\n");break;
case 67:D_005C5BA8=r->value;DebugOutput1("Battle Attack Action DirSet %d\n",D_005C5BA8);break;
case 68:
 SlgDebugShowMap(0,0);if(r->value!=255){func_0040D950(0);SlgDebugShowMap(1,r->value);}else DebugOutput0("SlsMapViewDelete\n");break;
case 69:
 SlgFreePlanes();if(r->value!=255){func_0040D950(0);SlgLoadMapTab(r->value);}else DebugOutput0("SlsMapLoadDelete\n");break;
case 70:SlgShowPlane(3,r->value);break;
case 71:SlgShowPlane(0,r->value);break;
case 72:SlgShowPlane(2,r->value);break;
case 73:SlgShowPlane(1,r->value);break;
case 74:D_00AEAF50=r->value;break;
case 75:func_0040D950(0);SlgRestoreFlowerUnits();break;
case 79:func_0040D950(0);SlgDebugDestroyZako(1);break;
case 76:if(r->value==1){func_0040D950(0);SlgDebugRotateAnime(D_005C5BD4,1);}else{SlgDebugRotateAnime(D_005C5BD4,0);DebugOutput0("RotateAnm Stop\n");}break;
case 77:if(r->value!=65535)SlgPlayVoice(r->value);else VoiceStop();break;
case 78:if(r->value!=65535)SlgPlaySe(r->value);else SeStop();break;
case 85: {
 unsigned value=r->value;
 if(value>=38)DebugOutput0("Request No too Large\n");
 else if(value){char* name=(char*)::operator new(256);
 wsprintfA(name,"%s%s%s","sakura1\\bgm\\",D_0052ABD0[value-1],".wav");
 DebugOutput1("Debug BGM Load %s\n",name);
 if(!BgmPlay(name))DebugOutput0("File Not Found\n");
 ::operator delete((void*)name);
 }else BgmStop();break;
}
case 86:DebugOutput1("%d\n",BgmGetVolume());break;
case 87:func_0040D950(0);break;
case 88: {
 unsigned value=r->value;if(value>100)value=100;
 int param=DebugMenuGetValue(87);DebugOutput2("SetBGMVolume Vol:%d Rate:%d\n",value,param);BgmSetVolume(value,param);break;
}
case 89: {
 unsigned value=r->value;
 if(value<65534){char* name=(char*)::operator new(256);
 wsprintfA(name,"%s%s%.04d%s","sakura1\\voice\\","",value,".wav");
 DebugOutput1("Debug Voice Load %s\n",name);VoiceStop();
 if(!VoicePlay(name))DebugOutput0("File Not Found\n");::operator delete((void*)name);
 }else if(value==65535)VoiceStop();break;
}
case 90: {
 unsigned value=r->value;
 if(value!=65535){char* name=(char*)::operator new(256);
 wsprintfA(name,"%s%s%.04d%s","sakura1\\se\\","SE",value,".wav");
 DebugOutput1("Debug SE Load %s\n",name);SeStop();
 if(!SePlay(name))DebugOutput0("File Not Found\n");::operator delete((void*)name);
 }else SeStop();break;
}
case 91: {
 unsigned value=r->value;
 if(value!=65535){char* name=(char*)::operator new(256);
 wsprintfA(name,"%s%s%.05d%s","sakura1\\se\\","ADP",value,".wav");
 DebugOutput1("Debug SE Load %s\n",name);SeStop();
 if(!SePlay(name))DebugOutput0("File Not Found\n");::operator delete((void*)name);
 }else SeStop();break;
}
case 92:
 {unsigned short key=(unsigned char)r->value;key<<=8;if(key!=255)LoadSoundEffects();else SeRemoveStatic();break;}
case 93:SePlayStatic(r->value);break;
case 94:SeStopStatic(r->value);break;

}
 }
}

int DebugMenuFindMessage(int* out,unsigned id){

unsigned short ByteSwap16(unsigned short);
unsigned short* p=(unsigned short*)D_005C5BE0;unsigned short* base=p;
unsigned short count=ByteSwap16(p[0]);
unsigned short offset=ByteSwap16(p[1]);
unsigned short i=1;
for(;i<count;++i){p+=2;if(id==ByteSwap16(p[0]))goto found;}
return 0;
found:
p=base+ByteSwap16(p[1])+count;
out[0]=(int)(p+2);
if(!p[0]){out[1]=-1;out[2]=0;return 1;}
if(p[0]==65535)out[1]=0;
else out[1]=ByteSwap16(p[0]);
if(((unsigned)D_005C5BE4&0xff00)>=0x800)out[1]+=1000;
out[2]=(int)(base+ByteSwap16(p[1])+offset);
return 1;
}

/* reads LipSync.DEF (the lips' test text, from the debug menu) */
int LoadLipSyncDef(LipSyncDef* def)
{
  int ParseLipSyncDef(unsigned char* src, LipSyncDef* def);
  int h = FileOpenRead("LipSync.DEF");
  if (h == -1) return 0;
  unsigned size = FileGetSize(h);
  unsigned char* text = (unsigned char*)::operator new(size + 1);
  FileRead(h, text, size);
  FileClose(h);
  ParseLipSyncDef(text, def);
  ::operator delete(text);
  if (def->number == 0) def->number = -1;
  if (def->number == 0xffff) def->number = 0;
  return 1;
}


/* LipSync.DEF: ";" comment lines, the text up to "\E" (its line ends made "$$"), a number, a name */
int ParseLipSyncDef(unsigned char*src,LipSyncDef*out){
unsigned char*p=src;while(*p==';'){while(*p++!='\n');}
unsigned n=0;while(memcmp(p+n,"\\E",2))++n;
src=p;out->text=(char*)::operator new((n+2)/2*2);memset(out->text,0,n+2);memcpy(out->text,p,n);
unsigned j=0;char*rep=(char*)::operator new(3);lstrcpy(rep,"$$");
for(unsigned i=0;i<n;++i){if(*src!='\n'){out->text[j++]=*src;}else{--j;*(short*)(out->text+j)=*(short*)rep;j+=2;}++src;}
::operator delete(rep);
p+=n;while(*p!='\n')++p;++p;while(*p==';'){while(*p++!='\n');}
unsigned len=0;while(p[len]!='\n')++len;out->number=0;--len;for(;len;--len){out->number=out->number*10+*p++-'0';}
p+=2;len=0;if(*p!=';'){while(p[len]!='\n')++len;--len;out->name=(char*)::operator new(len+2);memset(out->name,0,len+2);memcpy(out->name,p,len);}
return 1;}
