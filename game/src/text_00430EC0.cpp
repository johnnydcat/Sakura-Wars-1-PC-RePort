/* 47 functions from 0x00430EC0 to 0x00434C30: the extras (CSakuraOmake: the movie test, the galleries; its global object's initialiser at 0x430EC0 first). */
#include "common.h"
#include "string.h"
#include <windows.h>
#include <stdlib.h>
#include "layout.h"
#include "task.h"
#include "gamestate.h"
#include <string.h>
void func_00430ED0();
void func_00430F80();
void func_00430F90(void);
void EndMinigame();
int GetMinigameRegister(int);


int DebugTrace0(const char*);
void MovieTest(CGameTask* task);
void MapSlideFloor();
short MapOtherStairsTeito(int);
short MapOtherStairsFukagawa(int);
void StopAnime(int*);
int PlayAnime(int,int,int,int,int,int,int);

/* The extras' global object (0x609AF8; .data has its strings): its constructor (func_00430ED0, the compiler's $E
   function) clears it, its destructor (func_00430F90) frees the lists of names. */
struct CSakuraOmake {
    int font;                       /* +0x000 the extras' font (CreateOmakeFont) */
    int sprites;                    /* +0x004 the menu's window (omkmov_w.spr, omksnd_w.spr ...) */
    int itemIcons;                  /* +0x008 buroicon.spr: the pictures' icons */
    int exitSprites;                /* +0x00C exit_w.spr */
    int window;                     /* +0x010 the menu's window (a message window) */
    int discWindow;                 /* +0x014 "insert CD N" (AskDisc) */
    int fade;                       /* +0x018 the window fading in or out */
    int itemBlits[8];               /* +0x01C the pictures' icons on the window */
    int cursorBlit;                 /* +0x03C the picture gallery's cursor */
    int picture;                    /* +0x040 the picture shown (a sprite) */
    int pictureSprite;              /* +0x044 its sprite on the screen ("PicTest") */
    int pictureFade;                /* +0x048 */
    char *movieTitles[56];          /* +0x04C the movie test's lines (7 a page; "" an empty line) */
    char *movieFiles[56];           /* +0x12C Movie\NAME.mpg */
    int movieDiscs[56];             /* +0x20C the CD each movie is on */
    char *soundTitles[40];          /* +0x2EC the sound test's lines */
    char *soundFiles[40];           /* +0x38C sakura1\bgm\NAME.wav */
    char *itemNames[40];            /* +0x42C the picture gallery's ("EXIT", or " ? " for one not seen yet) */
    char *itemFiles[16];            /* +0x4CC sakura1\item\NAME.spr, for a picture seen */
    int pad_50C[27];
};
LAYOUT_CHECK(CSakuraOmake, sizeof(CSakuraOmake) == 0x578 && OFFSET_IS(CSakuraOmake, movieTitles, 0x4C) &&
             OFFSET_IS(CSakuraOmake, soundFiles, 0x38C) && OFFSET_IS(CSakuraOmake, itemFiles, 0x4CC));
CSakuraOmake g_omake = {0};

/* The extras' task data: MovieTest's, SoundTest's and PicTest's task->data (16 bytes: the step) ... */
struct OmakeStep {
    unsigned char pad_00;
    unsigned char step;             /* +0x01 */
    unsigned char pad_02[14];
};
LAYOUT_CHECK(OmakeStep, sizeof(OmakeStep) == 0x10);

/* ... and their task->data2 (28 bytes): the list shown, a page at a time (OmakeClearList clears it). */
struct OmakeList {
    unsigned char page;             /* +0x00 */
    unsigned char line;             /* +0x01 the line the cursor is on */
    unsigned char lastPage;         /* +0x02 */
    unsigned char lastLine;         /* +0x03 the lines a page has, less one */
    unsigned char discStep;         /* +0x04 AskDisc's step ("insert CD N") */
    unsigned char field_05;         /* +0x05 (cleared) */
    unsigned char field_06[3];      /* +0x06 (cleared) */
    unsigned char result;           /* +0x09 the input's: 1 chosen, 2 back */
    unsigned char pad_0A[2];
    int onLine;                     /* +0x0C 1: the cursor is on a line (drawn red, chosen by OK) */
    int redrawText;                 /* +0x10 1: draw the lines again */
    int redrawWindow;               /* +0x14 1: draw the window again (another page) */
    int recheck;                    /* +0x18 1: test the mouse even if it hasn't moved */
};
LAYOUT_CHECK(OmakeList, sizeof(OmakeList) == 0x1C && OFFSET_IS(OmakeList, result, 9) && OFFSET_IS(OmakeList, recheck, 0x18));

/* The runtime calls func_00430EC0 at startup: the initialiser of the extras' global object (func_00430ED0 builds
   it, func_00430F80 registers its destructor with atexit). As for the debug menu's (text_0040D410), the
   compiler's four functions are written out as functions and their entry in the initialisers' list too. */
void func_00430EC0();
#pragma data_seg(".CRT$XCU")
void (*D_00529064)() = func_00430EC0;
#pragma data_seg()

void func_00430EC0() { func_00430ED0();func_00430F80(); }

void func_00430ED0() {
 g_omake.font=0;g_omake.exitSprites=0;g_omake.sprites=0;g_omake.itemIcons=0;g_omake.window=0;g_omake.discWindow=0;g_omake.fade=0;
 memset(g_omake.itemBlits,0,32);
 g_omake.cursorBlit=0;g_omake.picture=0;g_omake.pictureSprite=0;g_omake.pictureFade=0;
 /* the lists (their pairs of arrays) cleared by one byte count from the object's start, as the inlined
    constructor did with its constant this (steering) */
#define OMAKE_SLOT(i) (*(int*)((char*)&g_omake+(i)))
 int i=OFFSET_OF(CSakuraOmake,movieFiles);do { OMAKE_SLOT(i-sizeof(g_omake.movieTitles))=0;OMAKE_SLOT(i)=0;i+=4; }while(i<(int)OFFSET_OF(CSakuraOmake,movieDiscs));
 i=OFFSET_OF(CSakuraOmake,soundFiles);do { OMAKE_SLOT(i-sizeof(g_omake.soundTitles))=0;OMAKE_SLOT(i)=0;i+=4; }while(i<(int)OFFSET_OF(CSakuraOmake,itemNames));
 i=OFFSET_OF(CSakuraOmake,itemFiles);do { OMAKE_SLOT(i-sizeof(g_omake.itemNames))=0;OMAKE_SLOT(i)=0;i+=4; }while(i<(int)OFFSET_OF(CSakuraOmake,pad_50C));
#undef OMAKE_SLOT
}

void func_00430F80(void) { atexit((void (__cdecl*)(void))func_00430F90); }

void func_00430F90(void)
{
  int FreeMovieList(...);
  int FreeSoundList(...);
  int FreeItemList(...);
  int DeleteOmakeFont(...);
  FreeMovieList();
  FreeSoundList();
  FreeItemList();
  DeleteOmakeFont();
  return;
}

void StartMovieTest(CGameTask* owner) {
 void* p=::operator new(16); memset(p,0,16);
 void* q=::operator new(28); memset(q,0,28);
 DebugTrace0("SetTask CSakuraOmake::MovieTest\n"); StartTask(owner,MovieTest,"CSakuraOmake::MovieTest",p,q);
}


extern "C" int (__stdcall *_imp__lstrcmpA)(LPCSTR,LPCSTR);   /* kernel32's lstrcmpA, as the import table holds it */





int WindowClose(void (*callback)(void));

void MovieTest(CGameTask* task) {
int ClearSurface(int,int);void MovieTestLoadSprites();void MovieTestFreeSprites();void MovieTestOpenWindow();void MovieTestCloseWindow();void MovieTestDraw(OmakeList*);unsigned char MovieTestInput(OmakeList*);int PlaySoundEffect(...);int IsButtonPressed(...);int DebugTrace0(const char*);
int ComposePlanes(...);int SetPlaneEnabled(...);int LoadPicture(...);int StartCrossFade(...);int IsCrossFadeDone(...);int OmakeClearList(...);int CreateOmakeFont(...);int LoadMovieList(...);int StartWindowMotion(...);int SetHandleAutoClear(...);int DebugTrace1(...);int StopMovie(...);int SeStopStatic(...);int BgmStop(...);RECT* GetMovieWindowRect(RECT*);int ClearSurfaceRect(...);int StartCrossFadeRect(...);int FileExists(...);int DebugTrace2(...);int SetRedraw(...);int PlayMovieInWindow(...);int MovieGetState(...);int BltScreen(...);int MovieEnd(...);int AskDisc(...);int FreeMovieList(...);int DeleteOmakeFont(...);

char buf[256];RECT r,t,u;
OmakeStep* p=(OmakeStep*)task->data;OmakeList* q=(OmakeList*)task->data2;
switch(p->step){
case 0:ComposePlanes(8,9);ClearSurface(4,0);ClearSurface(8,1);SetPlaneEnabled(4,1);SetPlaneEnabled(8,1);wsprintfA(buf,"%s%s%s","sakura1\\WALL\\","omake1",".spr");LoadPicture(buf,0,0,0,4);StartCrossFade(8,62);++p->step;return;
case 2:OmakeClearList(q);q->page=0;q->line=0;q->lastPage=6;q->lastLine=7;q->field_05=0;q->discStep=0;CreateOmakeFont();LoadMovieList();MovieTestLoadSprites();++p->step;return;
case 3:q->onLine=1;q->redrawText=1;q->redrawWindow=1;MovieTestOpenWindow();MovieTestDraw(q);g_omake.fade=StartWindowMotion(g_omake.window,0,100,12,0,100,12,1,33);SetHandleAutoClear(&g_omake.fade);PlaySoundEffect(1);++p->step;return;
case 4:if(!g_omake.fade)++p->step;return;
case 5:MovieTestInput(q);MovieTestDraw(q);switch(q->result){case 1:DebugTrace1("Play Movie %s\n",g_omake.movieFiles[(q->lastLine+1)*q->page+q->line]);p->step=20;return;case 2:p->step=80;return;}return;
case 20:case 80:if(StopMovie())++p->step;return;
case 21:g_omake.fade=StartWindowMotion(g_omake.window,100,0,12,100,0,12,1,33);SetHandleAutoClear(&g_omake.fade);PlaySoundEffect(2);++p->step;return;
case 22:if(!g_omake.fade){MovieTestCloseWindow();++p->step;}break;
case 23:p->step=30;return;
case 30:if(GetSystemData()->skipMovie==1){p->step=5;return;}goto increment;
case 31:SeStopStatic(-1);BgmStop();r=*GetMovieWindowRect(&t);ComposePlanes(8,9);ClearSurfaceRect(8,r,0);ClearSurface(13,1);ClearSurfaceRect(13,r,0);StartCrossFadeRect(8,62,r);++p->step;return;
case 33:{char *path=(char*)::operator new(256);int index=(q->lastLine+1)*q->page+q->line;wsprintfA(path,"%s%s%s","Movie\\",g_omake.movieFiles[index],".mpg");if(!FileExists(path)){DebugTrace2("%s is not Found Please Insert CD%d\n",path,g_omake.movieDiscs[index]);::operator delete((void*)path);ClearSurface(8,1);p->step=40;return;}SetRedraw(0,1);PlayMovieInWindow(path);::operator delete((void*)path);++p->step;return;}
case 34:if(!MovieGetState()){r=*GetMovieWindowRect(&u);ClearSurfaceRect(8,r,1);BltScreen(13,8,1);ComposePlanes(8,9);ClearSurfaceRect(8,r,1);StartCrossFadeRect(8,62,r);SetRedraw(0,0);SetRedraw(14,1);goto increment;}if(IsButtonPressed(1)||IsButtonPressed(3))MovieEnd();return;
case 35:if(IsCrossFadeDone())p->step=3;return;
case 40:q->discStep=0;++p->step;return;
case 41:switch(AskDisc(q)){case 0:break;case 1:p->step=30;break;default:p->step=3;break;}return;
case 81:++p->step;return;
case 82:p->step=90;return;
case 90:g_omake.fade=StartWindowMotion(g_omake.window,100,0,12,100,0,12,1,33);SetHandleAutoClear(&g_omake.fade);PlaySoundEffect(2);++p->step;return;
case 91:if(!g_omake.fade){MovieTestCloseWindow();++p->step;}return;
case 92:ComposePlanes(8,9);ClearSurface(4,0);StartCrossFade(8,62);++p->step;return;
case 1:case 32:case 93:if(IsCrossFadeDone())++p->step;return;
case 94:FreeMovieList();MovieTestFreeSprites();DeleteOmakeFont();++p->step;
case 95:DebugTrace0("MovieTestSeq Terminated\n");task->proc=0;
}
return;
increment:
++p->step;
}

int IsMovieTestDone() { return FindTask("CSakuraOmake::MovieTest")==0; }

void MovieTestLoadSprites(void)
{
  int MovieTestFreeSprites(...);
  
  int LoadSpriteSet(...);
  
  
  
  MovieTestFreeSprites();
  g_omake.sprites = LoadSpriteSet("sakura1\\system\\omkmov_w.spr");
  g_omake.exitSprites = LoadSpriteSet("sakura1\\system\\exit_w.spr");
  return;
}

void MovieTestFreeSprites(void)
{
  
  int ReleaseSpriteSet(...);
  
  int ReleaseSpriteSet(...);
  if (g_omake.sprites != 0) {
    ReleaseSpriteSet(&g_omake.sprites);
  }
  if (g_omake.exitSprites != 0) {
    ReleaseSpriteSet(&g_omake.exitSprites);
  }
  return;
}

void MovieTestOpenWindow() {
int WindowOpen(...);
RECT a,b,c;
if(!g_omake.window) {
SetRect(&a,70,52,570,428);
SetRect(&b,86,92,554,388);
SetRect(&c,86,92,554,388);
g_omake.window=WindowOpen(8,a,b,c,0xf0f0f0,0);
}
}

void MovieTestCloseWindow(void) { WindowClose((void (*)())&g_omake.window); }

void MovieTestDraw(OmakeList* p) {
 int WindowClearSpriteText(...); int ClearSurface(...); int GetAnimeUnitSet(...); int GetUnitSetSprId(...); int DrawSpriteOn(...); int WindowBltToSprite(...); int GetOmakeFont(void); unsigned WindowDrawSpriteText(int,int,char*,int,int,int,unsigned,unsigned);
  
 RECT rect;
 if (p->redrawWindow!=0) {
 WindowClearSpriteText(g_omake.window,0);
 ClearSurface(12,1);
 int surface=GetUnitSetSprId(GetAnimeUnitSet(g_omake.sprites),p->page);
 DrawSpriteOn(surface,0,0,12,1);
 SetRect(&rect,0,0,500,376);
 WindowBltToSprite(g_omake.window,1,rect,rect,12,1);
 p->redrawWindow=0;
 }
 if (p->redrawText!=0) {
 for (int i=0;i<=(int)p->lastLine;i++) {
 int index=(p->lastLine+1)*p->page+i;
 WindowDrawSpriteText(g_omake.window,0,g_omake.movieTitles[index],12,i*34+12,GetOmakeFont(),0xf0f0f,0xc0c0c0);
 }
 if (p->onLine) {
 int index=(p->lastLine+1)*p->page+p->line;
 int selected=p->line;
 WindowDrawSpriteText(g_omake.window,0,g_omake.movieTitles[index],12,selected*34+12,GetOmakeFont(),0x4040F0,0xc0c0c0);
 }
 p->redrawText=0;
 }
}

int MovieTestHitTest(...);
int IsButtonPressed(...);
int PlaySoundEffect(...);



unsigned char MovieTestInput(OmakeList* p) {
p->result=0;
MovieTestHitTest(p);
if(IsButtonPressed(1)) return p->result=2;
if(IsButtonPressed(0)) { if(p->onLine) { PlaySoundEffect(4);
p->result=p->line==p->lastLine ? 2 : 1;
} return p->result;
}
int i;
int pressed=IsButtonPressed(5);
int (__stdcall *compare)(const char*,const char*)=_imp__lstrcmpA;
if(pressed) {
for(i=0;i<=(int)p->lastLine;i++) { if(p->line>0) --p->line;
else p->line=p->lastLine;
if(compare(g_omake.movieTitles[(p->lastLine+1)*p->page+p->line],"")) break;
}
if(i<p->lastLine) { PlaySoundEffect(3);
p->onLine=1;
p->redrawText=1;
}
} else if(IsButtonPressed(6)) {
for(i=0;i<=(int)p->lastLine;i++) { if(p->line<p->lastLine) ++p->line;
else p->line=0;
if(compare(g_omake.movieTitles[(p->lastLine+1)*p->page+p->line],"")) break;
}
if(i<p->lastLine) { PlaySoundEffect(3);
p->onLine=1;
p->redrawText=1;
}
}
if(IsButtonPressed(7)) {
if(p->page>0) { PlaySoundEffect(3);
--p->page;
p->onLine=1;
p->redrawText=1;
p->redrawWindow=1;
}
for(i=0;i<=(int)p->lastLine;i++) { if(compare(g_omake.movieTitles[(p->lastLine+1)*p->page+p->line],"")) break;
if(p->line>0) --p->line;
else p->line=p->lastLine;
}
} else if(IsButtonPressed(8)) {
if(p->page<p->lastPage) { PlaySoundEffect(3);
++p->page;
p->onLine=1;
p->redrawText=1;
p->redrawWindow=1;
}
for(i=0;i<=(int)p->lastLine;i++) { if(compare(g_omake.movieTitles[(p->lastLine+1)*p->page+p->line],"")) break;
if(p->line<p->lastLine) ++p->line;
else p->line=0;
}
} return p->result;
}

int GetCursorX();
int GetCursorY();
int GetLastCursorX();
int GetLastCursorY();
int IsInRect(int,int,RECT);
int ClearSurface(int,int);

int MovieTestHitTest(OmakeList* p) {
 int x=GetCursorX(); int y=GetCursorY(); RECT r;
 if(IsButtonPressed(0) && !p->onLine) {
 for(int i=0;i<=p->lastPage;i++) {
 SetRect(&r,i*68+70,52,i*68+138,84);
 if(IsInRect(x,y,r)) {PlaySoundEffect(4); p->page=i; p->redrawWindow=1; p->redrawText=1; return 1;}
 }}
 if(!p->recheck && x==GetLastCursorX() && y==GetLastCursorY()) return 0;
 p->recheck=0; unsigned char old=p->line; int active=p->onLine; p->onLine=0;
 ClearSurface(8,1);
 for(int i=0;i<=p->lastLine;i++) {
 int n=i>=0?((int (__stdcall*)(const char*))lstrlen)(g_omake.movieTitles[(p->lastPage+2)*p->page+i]):((int (__stdcall*)(const char*))lstrlen)(g_omake.movieTitles[(p->lastPage+2)*p->page+i]);
 if(n>0) {
 SetRect(&r,98,i*34+104,n*16+98,i*34+138);
 if(IsInRect(x,y,r)) {p->line=i; p->onLine=1;break;}
 }}
 if(p->line!=old || p->onLine!=active) {PlaySoundEffect(3);p->redrawText=1;}
 return 1;
}
int DebugTrace0(const char*);
void SoundTest(CGameTask* task);

void StartSoundTest(CGameTask* owner) {
 void* p=::operator new(16); memset(p,0,16);
 void* q=::operator new(28); memset(q,0,28);
 DebugTrace0("SetTask CSakuraOmake::SoundTest\n"); StartTask(owner,SoundTest,"CSakuraOmake::SoundTest",p,q);
}








int WindowClose(void (*callback)(void));

void SoundTestLoadSprites();
void SoundTestFreeSprites();
void SoundTestCloseWindow();
unsigned char SoundTestInput(OmakeList*);
void SoundTest(CGameTask* task){int ComposePlanes(...);int ClearSurface(...);int SetPlaneEnabled(...);int LoadPicture(...);int StartCrossFade(...);int IsCrossFadeDone(...);int OmakeClearList(...);int CreateOmakeFont(...);int LoadSoundList(...);int SoundTestOpenWindow(...);int SoundTestDraw(...);int StartWindowMotion(...);int SetHandleAutoClear(...);int PlaySoundEffect(...);int BgmSetVolume(...);int BgmFadeDone(...);int BgmStop(...);int BgmPlay(...);int DebugTrace1(...);int FreeSoundList(...);int DeleteOmakeFont(...);int DebugTrace0(...);
char buf[256];OmakeStep* p=(OmakeStep*)task->data;OmakeList* q=(OmakeList*)task->data2;
switch(p->step){
case 0:ComposePlanes(8,9);ClearSurface(4,0);ClearSurface(8,1);SetPlaneEnabled(4,1);SetPlaneEnabled(8,1);wsprintfA(buf,"%s%s%s","sakura1\\WALL\\","omake3",".spr");LoadPicture(buf,0,0,0,4);StartCrossFade(8,62);++p->step;return;
case 2:OmakeClearList(q);q->page=0;q->line=0;q->lastPage=4;q->lastLine=7;q->field_05=0;q->discStep=0;CreateOmakeFont();LoadSoundList();SoundTestLoadSprites();++p->step;return;
case 3:q->onLine=1;q->redrawText=1;q->redrawWindow=1;SoundTestOpenWindow();SoundTestDraw(q);g_omake.fade=StartWindowMotion(g_omake.window,0,100,12,0,100,12,1,33);SetHandleAutoClear(&g_omake.fade);PlaySoundEffect(1);++p->step;return;
case 4:if(!g_omake.fade)++p->step;return;
case 5:SoundTestInput(q);SoundTestDraw(q);switch(q->result){case 1:p->step=20;break;case 2:p->step=80;break;}return;
case 22:{char *path=(char*)::operator new(256);wsprintfA(path,"%s%s%s","sakura1\\bgm\\",g_omake.soundFiles[(q->lastLine+1)*q->page+q->line],".wav");if(!BgmPlay(path))DebugTrace1("CSakuraOmake::SoundTest File Not Found %s\n",path);::operator delete((void*)path);++p->step;return;}
case 23:q->recheck=1;p->step=5;return;
case 20:case 80:BgmSetVolume(0,60);++p->step;return;
case 21:case 81:if(BgmFadeDone()){BgmSetVolume(100,0);BgmStop();++p->step;}return;
case 82:p->step=90;return;
case 90:g_omake.fade=StartWindowMotion(g_omake.window,100,0,12,100,0,12,1,33);SetHandleAutoClear(&g_omake.fade);PlaySoundEffect(2);++p->step;return;
case 91:if(!g_omake.fade){SoundTestCloseWindow();++p->step;}return;
case 92:ComposePlanes(8,9);ClearSurface(4,0);StartCrossFade(8,62);++p->step;return;
case 1:case 93:if(IsCrossFadeDone())++p->step;return;
case 94:FreeSoundList();SoundTestFreeSprites();DeleteOmakeFont();++p->step;
case 95:DebugTrace0("SoundTestSeq Terminated\n");task->proc=0;
}}

int IsSoundTestDone() { return FindTask("CSakuraOmake::SoundTest")==0; }

void SoundTestLoadSprites(void)
{
  int SoundTestFreeSprites(...);
  
  int LoadSpriteSet(...);
  
  SoundTestFreeSprites();
  g_omake.sprites = LoadSpriteSet("sakura1\\system\\omksnd_w.spr");
  return;
}

void SoundTestFreeSprites(void)
{
  
  int ReleaseSpriteSet(...);
  if (g_omake.sprites != 0) {
    ReleaseSpriteSet(&g_omake.sprites);
  }
  return;
}

void SoundTestOpenWindow() {
int WindowOpen(...);
RECT a,b,c;
if(!g_omake.window) {
SetRect(&a,80,52,560,428);
SetRect(&b,96,92,544,388);
SetRect(&c,96,92,544,388);
g_omake.window=WindowOpen(8,a,b,c,0xf0f0f0,0);
}
}

void SoundTestCloseWindow(void) { WindowClose((void (*)(void))&g_omake.window); }

void SoundTestDraw(OmakeList* p) {
 int WindowClearSpriteText(...); int ClearSurface(...); int GetAnimeUnitSet(...); int GetUnitSetSprId(...); int DrawSpriteOn(...); int WindowBltToSprite(...); int GetOmakeFont(void); unsigned WindowDrawSpriteText(int,int,char*,int,int,int,unsigned,unsigned);
  
 RECT rect;
 
 if (p->redrawWindow!=0) {
 WindowClearSpriteText(g_omake.window,0);
 ClearSurface(12,1);
 int surface=GetUnitSetSprId(GetAnimeUnitSet(g_omake.sprites),p->page+7);
 DrawSpriteOn(surface,0,0,12,1);
 SetRect(&rect,0,0,480,376);
 WindowBltToSprite(g_omake.window,1,rect,rect,12,1);
 p->redrawWindow=0;
 }
 if (p->redrawText!=0) {
 for (int i=0;i<=(int)p->lastLine;i++) {
 int index=(p->lastLine+1)*p->page+i;
 WindowDrawSpriteText(g_omake.window,0,g_omake.soundTitles[index],12,i*34+12,GetOmakeFont(),0xf0f0f,0xc0c0c0);
 }
 if (p->onLine) {
 int index=(p->lastLine+1)*p->page+p->line;
 int selected=p->line;
 WindowDrawSpriteText(g_omake.window,0,g_omake.soundTitles[index],12,selected*34+12,GetOmakeFont(),0x4040F0,0xc0c0c0);
 }
 p->redrawText=0;
 }
}

int SoundTestHitTest(...);
int IsButtonPressed(...);
int PlaySoundEffect(...);


unsigned char SoundTestInput(OmakeList* p) {
p->result=0;
SoundTestHitTest(p);
if(IsButtonPressed(1)) return p->result=2;
if(IsButtonPressed(0)) { if(p->onLine) { PlaySoundEffect(4);
p->result=p->line==p->lastLine ? 2 : 1;
} return p->result;
}
int i;
int pressed=IsButtonPressed(5);
int (__stdcall *compare)(const char*,const char*)=_imp__lstrcmpA;
if(pressed) {
for(i=0;i<=(int)p->lastLine;i++) { if(p->line>0) --p->line;
else p->line=p->lastLine;
if(compare(g_omake.soundTitles[(p->lastLine+1)*p->page+p->line],"")) break;
}
if(i<p->lastLine) { PlaySoundEffect(3);
p->onLine=1;
p->redrawText=1;
}
} else if(IsButtonPressed(6)) {
for(i=0;i<=(int)p->lastLine;i++) { if(p->line<p->lastLine) ++p->line;
else p->line=0;
if(compare(g_omake.soundTitles[(p->lastLine+1)*p->page+p->line],"")) break;
}
if(i<p->lastLine) { PlaySoundEffect(3);
p->onLine=1;
p->redrawText=1;
}
}
if(IsButtonPressed(7)) {
if(p->page>0) { PlaySoundEffect(3);
--p->page;
p->onLine=1;
p->redrawText=1;
p->redrawWindow=1;
}
for(i=0;i<=(int)p->lastLine;i++) { if(compare(g_omake.soundTitles[(p->lastLine+1)*p->page+p->line],"")) break;
if(p->line>0) --p->line;
else p->line=p->lastLine;
}
} else if(IsButtonPressed(8)) {
if(p->page<p->lastPage) { PlaySoundEffect(3);
++p->page;
p->onLine=1;
p->redrawText=1;
p->redrawWindow=1;
}
for(i=0;i<=(int)p->lastLine;i++) { if(compare(g_omake.soundTitles[(p->lastLine+1)*p->page+p->line],"")) break;
if(p->line<p->lastLine) ++p->line;
else p->line=0;
}
} return p->result;
}

int GetCursorX();
int GetCursorY();
int GetLastCursorX();
int GetLastCursorY();
int IsInRect(int,int,RECT);

int SoundTestHitTest(OmakeList* p) {
 int x=GetCursorX(); int y=GetCursorY(); RECT r;
 if(IsButtonPressed(0) && !p->onLine) {
 for(int i=0;i<=p->lastPage;i++) {
 SetRect(&r,i*80+80,52,i*80+160,84);
 if(IsInRect(x,y,r)) {PlaySoundEffect(4); p->page=i; p->redrawWindow=1; p->redrawText=1; return 1;}
 }}
 if(!p->recheck && x==GetLastCursorX() && y==GetLastCursorY()) return 0;
 p->recheck=0; unsigned char old=p->line; int active=p->onLine; p->onLine=0;
 for(int i=0;i<=p->lastLine;i++) {
 int n=i>=0?((int (__stdcall*)(const char*))lstrlen)(g_omake.soundTitles[(p->lastLine+1)*p->page+i]):((int (__stdcall*)(const char*))lstrlen)(g_omake.soundTitles[(p->lastLine+1)*p->page+i]);
 if(n>0) {
 SetRect(&r,108,i*34+104,n*16+108,i*34+138);
 if(IsInRect(x,y,r)) {p->line=i; p->onLine=1;break;}
 }}
 if(p->line!=old || p->onLine!=active) {PlaySoundEffect(3);p->redrawText=1;}
 return 1;
}
int DebugTrace0(const char*);
void PicTest(CGameTask* task);

void StartPicTest(CGameTask* owner) {
 void* p=::operator new(16); memset(p,0,16);
 void* q=::operator new(28); memset(q,0,28);
 DebugTrace0("SetTask CSakuraOmake::PicTest\n"); StartTask(owner,PicTest,"CSakuraOmake::PicTest",p,q);
}





void PicTestLoadSprites(); void PicTestFreeSprites(); void PicTestOpenWindow(OmakeList*); void PicTestDraw(OmakeList*); void PicTestCloseWindow(); unsigned char PicTestInput(OmakeList*);



/* g_omake.window..g_omake.cursorBlit: the menu's text window, its slide, and the list of eight items with their count */
int WindowClose(void (*callback)(void));

void PicTest(CGameTask* task){
int ComposePlanes(...),ClearSurface(...),SetPlaneEnabled(...),LoadPicture(...),StartCrossFade(...),IsCrossFadeDone(...),OmakeClearList(...),CreateOmakeFont(...),LoadItemList(...),StartWindowMotion(...),SetHandleAutoClear(...),PlaySoundEffect(...),FreeSpriteVar(...),GetSurface(...),NewSpriteFromSurface(...),PutSprite(...),ShrinkSpriteBounds(...),SetRedraw(...),StartSpriteMotion(...),RemoveSprBufVarChecked(...),WindowRemoveAllSpr(...),FreeItemList(...),DeleteOmakeFont(...),DebugTrace0(...);
OmakeStep* p=(OmakeStep*)task->data;OmakeList* q=(OmakeList*)task->data2;
RECT rect;char buf[256];
switch(p->step){
case 0:ComposePlanes(8,9);ClearSurface(4,0);ClearSurface(8,1);SetPlaneEnabled(4,1);SetPlaneEnabled(8,1);wsprintfA(buf,"%s%s%s","sakura1\\WALL\\","omake2",".spr");LoadPicture(buf,0,0,0,4);StartCrossFade(8,62);++p->step;return;
case 2:OmakeClearList(q);q->page=0;q->line=0;q->lastPage=1;q->lastLine=7;q->field_05=0;q->discStep=0;CreateOmakeFont();LoadItemList();PicTestLoadSprites();++p->step;return;
case 3:q->onLine=1;q->redrawText=1;q->redrawWindow=1;PicTestOpenWindow(q);g_omake.fade=StartWindowMotion(g_omake.window,0,100,12,0,100,12,1,33);SetHandleAutoClear(&g_omake.fade);PlaySoundEffect(1);++p->step;return;
case 4:if(!g_omake.fade){PicTestDraw(q);++p->step;}return;
case 5:PicTestInput(q);PicTestDraw(q);switch(q->result){case 1:p->step=20;break;case 2:p->step=80;break;}return;
case 20:if(!g_omake.pictureSprite){p->step=30;return;}++p->step;return;
case 21:g_omake.pictureFade=StartSpriteMotion(g_omake.picture,100,0,12,100,0,12,1,33);SetHandleAutoClear(&g_omake.pictureFade);PlaySoundEffect(2);++p->step;return;
case 23:FreeSpriteVar(&g_omake.picture);p->step=30;return;
case 30:
wsprintfA(buf,"%s%s%s","sakura1\\item\\",(const char*)g_omake.itemFiles[(q->lastLine+1)*q->page+q->line],".spr");
ClearSurface(12,1);LoadPicture(buf,0,0,0,12);
((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&rect,0,0,360,380);
g_omake.picture=NewSpriteFromSurface(256,32,GetSurface(12),&rect,0);++p->step;return;
case 31:g_omake.pictureSprite=PutSprite("PicTest",g_omake.picture,0,0,8,1,0,0);ShrinkSpriteBounds(g_omake.picture,0,0);SetRedraw(14,1);++p->step;return;
case 32:g_omake.pictureFade=StartSpriteMotion(g_omake.picture,0,100,12,0,100,12,1,33);SetHandleAutoClear(&g_omake.pictureFade);PlaySoundEffect(1);++p->step;return;
case 33:if(g_omake.pictureFade == 0)p->step=5;return;
case 80:if(!g_omake.pictureSprite){p->step=90;return;}++p->step;return;
case 81:g_omake.pictureFade=StartSpriteMotion(g_omake.picture,100,0,12,100,0,12,1,33);SetHandleAutoClear(&g_omake.pictureFade);PlaySoundEffect(2);++p->step;return;
case 22:case 82:if(!g_omake.pictureFade){if(g_omake.pictureSprite)RemoveSprBufVarChecked(&g_omake.pictureSprite);++p->step;}return;
case 83:FreeSpriteVar(&g_omake.picture);p->step=90;return;
case 90:{WindowRemoveAllSpr(g_omake.window);g_omake.cursorBlit=0;memset(g_omake.itemBlits,0,sizeof(g_omake.itemBlits));
g_omake.fade=StartWindowMotion(g_omake.window,100,0,12,100,0,12,1,33);SetHandleAutoClear(&g_omake.fade);PlaySoundEffect(2);++p->step;return;
}case 91:if(!g_omake.fade){PicTestCloseWindow();++p->step;}return;
case 92:ComposePlanes(8,9);ClearSurface(4,0);StartCrossFade(8,62);++p->step;return;
case 1:case 93:if(IsCrossFadeDone())++p->step;return;
case 94:FreeItemList();PicTestFreeSprites();DeleteOmakeFont();++p->step;
case 95:DebugTrace0("PicTestSeq Terminated\n");task->proc=0;
}}

/* func_00432F00 was the byte index table of PicTest's switch, not a function */

int IsPicTestDone() { return FindTask("CSakuraOmake::PicTest")==0; }

void PicTestLoadSprites(void)
{
  int PicTestFreeSprites(...);
  
  int LoadSpriteSet(...);
  
  
  
  PicTestFreeSprites();
  g_omake.sprites = LoadSpriteSet("sakura1\\system\\buro_w.spr");
  g_omake.itemIcons = LoadSpriteSet("sakura1\\item\\buroicon.spr");
  return;
}

void PicTestFreeSprites() {  int RemoveSprBufVarChecked(...); int FreeSpriteVar(...); int ReleaseSpriteSet(...); if(g_omake.pictureSprite) RemoveSprBufVarChecked(&g_omake.pictureSprite); FreeSpriteVar(&g_omake.picture); if(g_omake.sprites) ReleaseSpriteSet(&g_omake.sprites); if(g_omake.itemIcons) ReleaseSpriteSet(&g_omake.itemIcons); }

void PicTestOpenWindow(OmakeList* p) {

int WindowClearSpriteText(...),ClearSurface(...),GetAnimeUnitSet(...); int WindowOpen(...),GetUnitSetSprId(...),DrawSpriteOn(...),WindowBltToSprite(...);
RECT a,b,c,d;
if(!g_omake.window){
SetRect(&a,32,32,240,416);
SetRect(&b,48,72,224,400);
SetRect(&c,56,80,216,392);
g_omake.window=WindowOpen(8,a,b,c,0xf0f0f0,0);
WindowClearSpriteText(g_omake.window,0);
ClearSurface(12,1);
int image=GetUnitSetSprId(GetAnimeUnitSet(g_omake.sprites),p->page);
DrawSpriteOn(image,0,0,12,1);
SetRect(&d,0,0,208,384);
WindowBltToSprite(g_omake.window,1,d,d,12,1);
}
}

void PicTestCloseWindow(void) { WindowClose((void(*)())&g_omake.window); }

void PicTestDraw(OmakeList* p){


int WindowClearSpriteText(...),ClearSurface(...),GetAnimeUnitSet(...),GetUnitSetSprId(...),DrawSpriteOn(...),WindowBltToSprite(...),WindowRemoveSpr(...),WindowPutSpr(...),WindowPutSprEx(...);int GetOmakeFont(void);unsigned WindowDrawSpriteText(int,int,char*,int,int,int,unsigned,unsigned);
RECT rect;
int ids[16]={1,2,3,4,5,6,0,0,7,8,9,10,11,12,13,0};
if(p->redrawWindow){
WindowClearSpriteText(g_omake.window,0);ClearSurface(12,1);
int image=GetUnitSetSprId(GetAnimeUnitSet(g_omake.sprites),p->page);
DrawSpriteOn(image,0,0,12,1);
((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&rect,0,0,208,384);
WindowBltToSprite(g_omake.window,1,rect,rect,12,1);
int i=0;int* item=g_omake.itemBlits;
do{
int index=(p->lastLine+1)*p->page+i;
if(*item){WindowRemoveSpr(g_omake.window,*item);*item=0;}
if(g_omake.itemFiles[index]){
image=GetUnitSetSprId(GetAnimeUnitSet(g_omake.itemIcons),ids[index]);
*item=WindowPutSpr(g_omake.window,image,(i%2)*72+32,(i/2)*72+56,0,1);
}
++item;++i;
}while((int)item<(int)&g_omake.cursorBlit);
p->redrawWindow=0;
}
if(p->redrawText){
for(int i=0;i<=p->lastLine;++i){
int index=(p->lastLine+1)*p->page+i;
if(g_omake.itemNames[index])WindowDrawSpriteText(g_omake.window,0,(char*)g_omake.itemNames[index],(i%2)*72+12,(i/2)*72+28,GetOmakeFont(),0xf0f0f,0xc0c0c0);
}
if(g_omake.cursorBlit){WindowRemoveSpr(g_omake.window,g_omake.cursorBlit);g_omake.cursorBlit=0;}
if(p->onLine){
int selected=p->line;
int index=(p->lastLine+1)*p->page+selected;
if(!g_omake.itemFiles[index]&&!g_omake.itemNames[index]){
WindowRemoveSpr(g_omake.window,g_omake.cursorBlit);g_omake.cursorBlit=0;p->redrawText=0;return;
}
int image=GetUnitSetSprId(GetAnimeUnitSet(g_omake.itemIcons),0);
g_omake.cursorBlit=WindowPutSprEx(g_omake.window,image,(selected%2)*72+32,(selected/2)*72+56,0,1,0x7ff,0);
}
p->redrawText=0;
}
}

unsigned char PicTestInput(OmakeList* p){
 int PicTestHitTest(...),IsButtonPressed(...),PlaySoundEffect(...);
 
 PicTestHitTest(p);p->result=0;
 if(IsButtonPressed(1)){return p->result=2;}
 if(IsButtonPressed(0)){
 if(p->onLine){if(p->line==p->lastLine){PlaySoundEffect(4);p->result=2;}
 else if(g_omake.itemFiles[(p->lastLine+1)*p->page+p->line]){PlaySoundEffect(4);p->result=1;}}
 return p->result;}
 if(IsButtonPressed(5)){int i;for(i=0;i<=(p->lastLine/2);++i){if(p->line>1)p->line-=2;else p->line=p->line%2+(p->lastLine/2*2);int idx=(p->lastLine+1)*p->page+p->line;if(g_omake.itemNames[idx]||g_omake.itemFiles[idx])break;}if(i<p->lastLine){PlaySoundEffect(3);p->onLine=1;p->redrawText=1;}}
 else if(IsButtonPressed(6)){int i;for(i=0;i<=(p->lastLine/2);++i){if(p->line<p->lastLine-1)p->line+=2;else p->line=p->line%2;int idx=(p->lastLine+1)*p->page+p->line;if(g_omake.itemNames[idx]||g_omake.itemFiles[idx])break;}if(i<p->lastLine){PlaySoundEffect(3);p->onLine=1;p->redrawText=1;}}
 if(IsButtonPressed(7)){
 if(p->line%2>0){PlaySoundEffect(3);p->onLine=1;--p->line;p->redrawText=1;}
 else if(p->page>0){PlaySoundEffect(3);--p->page;++p->line;p->onLine=1;p->redrawText=1;p->redrawWindow=1;}
 for(int i=0;i<=(p->lastLine/2);++i){int idx=(p->lastLine+1)*p->page+p->line;if(g_omake.itemNames[idx]||g_omake.itemFiles[idx])break;if(p->line>1)p->line-=2;else p->line=p->line%2+(p->lastLine/2*2);}
 }else if(IsButtonPressed(8)){
 if(p->line%2<1){PlaySoundEffect(3);p->onLine=1;++p->line;p->redrawText=1;}
 else if(p->page<p->lastPage){PlaySoundEffect(3);++p->page;--p->line;p->onLine=1;p->redrawText=1;p->redrawWindow=1;}
 for(int i=0;i<=(p->lastLine/2);++i){int idx=(p->lastLine+1)*p->page+p->line;if(g_omake.itemNames[idx]||g_omake.itemFiles[idx])break;if(p->line<p->lastLine-1)p->line+=2;else p->line=p->line%2;}
 }
 return p->result;}



int IsInRect(int,int,RECT);




int PicTestHitTest(OmakeList* p) {
int GetCursorX(),GetCursorY(),GetLastCursorX(),GetLastCursorY(),IsButtonPressed(int),PlaySoundEffect(int);
RECT r;
int x=GetCursorX();
int y=GetCursorY();
if(IsButtonPressed(0) && !p->onLine) {
for(int i=0;i<=p->lastPage;i++) {
SetRect(&r,32+i*80,32,112+i*80,64);
if(IsInRect(x,y,r)) {PlaySoundEffect(4);p->page=i;p->redrawWindow=1;p->redrawText=1;return 1;}
}}
if(!p->recheck && x==GetLastCursorX() && y==GetLastCursorY())return 0;
p->recheck=0;
unsigned char old=p->line;
int active=p->onLine;
p->onLine=0;
for(int i=0;i<=p->lastLine;i++) {
int row=i/2*72,col=i%2*72;
SetRect(&r,col+64,row+88,col+136,row+160);
if(IsInRect(x,y,r)) {p->line=i;p->onLine=1;break;}
}
if(p->line!=old || p->onLine!=active) {PlaySoundEffect(3);p->redrawText=1;}
return 1;
}

void OmakeClearList(OmakeList* list)
{
  list->page = 0;
  list->line = 0;
  list->lastPage = 0;
  list->lastLine = 0;
  list->discStep = 0;
  list->field_05 = 0;
  list->field_06[0] = 0;
  list->field_06[1] = 0;
  list->field_06[2] = 0;
  list->onLine = 1;
  list->redrawText = 0;
  list->redrawWindow = 0;
  list->recheck = 0;
  return;
}
void FreeMovieList();
void LoadMovieList(){








struct E{char*a;char*b;int n;};
E t[56]={
{"\203v\203\215\203\215\201[\203O","MOVIE001",1},{"\202\263\202\255\202\347\202\306\202\267\202\335\202\352\202\314\203P\203\223\203J","MOVIE002",1},{"\211\324\221g\201A\217o\214\202\201I","MOVIE003",1},{"\216\200\223V\211\244\223o\217\352","MOVIE006",1},{"\203X\203e\201[\203W\223|\211\363","MOVIE007",1},{"\202\240\202\342\202\337\223o\217\352","MOVIE008",1},{"\203}\203\212\203A\202\314\211\337\213\216","MOVIE010",1},{"\202d\202w\202h\202s","",0},
{"\343\304\214~\212\333\201A\226C\214\202\201I\201i\226\351\201j","MOVIE012",1},{"\343\304\214~\212\333\201A\226C\214\202\201I\201i\222\213\201j","MOVIE015",2},{"\203A\203C\203\212\203X\202\314\226\262","MOVIE013",2},{"\203A\203C\203\212\203X\213~\217o","MOVIE014",2},{"\203~\203\215\203N\202\314\202\275\202\255\202\347\202\335","MOVIE016",2},{"\202\263\202\255\202\347\202\314\227\315\201A\224\255\223\256","MOVIE017",2},{"\201u\230Z\224j\220\257\215~\226\202\220w\201v\224\255\223\256\201I","MOVIE019",2},{"\202d\202w\202h\202s","",0},
{"\223V\212C\202\314\215\305\212\372","MOVIE021",2},{"\203I\201[\203v\203j\203\223\203O\202P","MOVIE000",1},{"\227\354\216q\227\315\203\214\201[\203_\201[","MOVIE020",2},{"\202Q\230b\227\\\215\220","MOVIE023",1},{"\202R\230b\227\\\215\220","MOVIE024",1},{"\202S\230b\227\\\215\220","MOVIE025",1},{"\202T\230b\227\\\215\220","MOVIE026",2},{"\202d\202w\202h\202s","",0},
{"\202U\230b\227\\\215\220","MOVIE027",2},{"\202V\230b\227\\\215\220","MOVIE028",2},{"\202W\230b\227\\\215\220","MOVIE029",2},{"\214\365\225\220\201A\217o\223\256\201I","MOVIE018",2},{"\222e\212\333\227\361\216\324\201E\215\214\227\213\215\206\201A\224\255\220i","MOVIE004",1},{"\343\304\214~\212\333\201A\224\255\220i","MOVIE009",1},{"\343\304\214~\212\333\201A\226\351\212\324\224\255\220i","MOVIE030",1},{"\202d\202w\202h\202s","",0},
{"\220_\225\220\201A\217o\223\256","MOVIE102",2},{"\202\263\202\255\202\347\202\306\203f\201[\203g","MOVIE101",2},{"\202\240\202\342\202\337\225\317\220g","MOVIE103",3},{"\220\271\226\202\217\351\225\202\217\343","MOVIE104",3},{"\213\363\222\206\220\355\212\315\203~\203J\203T\201A\224\255\220i\201I","MOVIE106",3},{"\203~\203J\203T\223\301\215U","MOVIE107",3},{"\203T\203^\203\223\202\314\215\305\214\343","MOVIE108",3},{"\202d\202w\202h\202s","",0},
{"\221\345\222c\211~","MOVIE109",3},{"\203G\203s\203\215\201[\203O\201@\202\263\202\255\202\347","MOVIE110",3},{"\203G\203s\203\215\201[\203O\201@\202\267\202\335\202\352","MOVIE111",3},{"\203G\203s\203\215\201[\203O\201@\203}\203\212\203A","MOVIE112",3},{"\203G\203s\203\215\201[\203O\201@\215g\227\226","MOVIE113",3},{"\203G\203s\203\215\201[\203O\201@\203A\203C\203\212\203X","MOVIE114",3},{"\203G\203s\203\215\201[\203O\201@\203J\203\223\203i","MOVIE115",3},{"\202d\202w\202h\202s","",0},
{"\203I\201[\203v\203j\203\223\203O\202Q","MOVIE100",3},{"\202X\230b\227\\\215\220","MOVIE116",2},{"\215\305\217I\230b\227\\\215\220","MOVIE117",3},{"\343\304\214~\212\333\201A\224\255\220i","MOVIE105",3},{"","",0},{"","",0},{"","",0},{"\202d\202w\202h\202s","",0}};
FreeMovieList();
int i=0;
do{char*s=t[i].a;if(s){char*d=(char*)::operator new(lstrlen(s)+1);g_omake.movieTitles[i]=d;lstrcpy(d,s);}
s=t[i].b;if(s){char*d=(char*)::operator new(lstrlen(s)+1);g_omake.movieFiles[i]=d;lstrcpy(d,s);}
g_omake.movieDiscs[i]=t[i].n;++i;}while(i<56);
unsigned int f=GetSystemData()->endingsSeen;   /* the endings' movies only once seen */
if(!(f&1))((char*(__stdcall*)(char*,const char*))lstrcpy)(g_omake.movieTitles[41],"");
if(!(f&2))((char*(__stdcall*)(char*,const char*))lstrcpy)(g_omake.movieTitles[42],"");
if(!(f&4))((char*(__stdcall*)(char*,const char*))lstrcpy)(g_omake.movieTitles[44],"");
if(!(f&8))((char*(__stdcall*)(char*,const char*))lstrcpy)(g_omake.movieTitles[45],"");
if(!(f&0x10))((char*(__stdcall*)(char*,const char*))lstrcpy)(g_omake.movieTitles[46],"");
if(!(f&0x20))((char*(__stdcall*)(char*,const char*))lstrcpy)(g_omake.movieTitles[43],"");
}

/* Frees the movie test's names. */
void FreeMovieList() {
 int i=0;
 do { if(g_omake.movieTitles[i]) {::operator delete(g_omake.movieTitles[i]);g_omake.movieTitles[i]=0;}
 if(g_omake.movieFiles[i]) {::operator delete(g_omake.movieFiles[i]);g_omake.movieFiles[i]=0;} ++i;
 } while(i<56);
}

void LoadSoundList(){
void FreeSoundList();


char* names[40][2]={
{"\236\372\201I\222\351\215\221\211\330\214\202\222c","sm01"},{"\211\324\215\347\202\255\211\263\217\227","sm02"},{"\202\306\202\253\202\337\202\253","sm03"},{"\222\276\226\331\202\314\203j\203q\203\212\203X\203g","sm04"},{"\217o\214\202\201I\201@\222\351\215\221\211\330\214\202\222c","sm05"},{"\211\344\202\347\201A\215\225\224V\221\203\211\357","sm06"},{"\221\302\223V\216g","sm07"},{"\202d\202w\202h\202s",""},
{"\216\236\202\315\226Y\213p\202\314\222\206\202\311\201c\201c","sm08"},{"\202\331\202\314\202\332\202\314\222\351\214\200\220\266\212\210","sm09"},{"\202\335\202\361\202\310\202\305\215\354\202\353\202\244\226\276\202\351\202\242\222\351\223s","sm10"},{"\215\354\220\355\211\357\213c","sm12"},{"\202\252\202\361\202\316\202\352\201I\201@\222\351\215\221\211\330\214\202\222c","sm13"},{"\222\351\223s\202\314\202\275\202\337\202\311\201c\201c","sm14"},{"\215\305\214\343\202\314\220\355\202\242","sm15"},{"\202d\202w\202h\202s",""},
{"\203~\203j\203Q\201[\203\200\201E\202\267\202\335\202\352","sumire"},{"\203~\203j\203Q\201[\203\200\201E\215g\227\226","kohran"},{"\203~\203j\203Q\201[\203\200\201E\203A\203C\203\212\203X","iris"},{"\203~\203j\203Q\201[\203\200\201E\202\263\202\255\202\347","sakura"},{"\203~\203j\203Q\201[\203\200\201E\203J\203\223\203i","kanna"},{"\203~\203j\203Q\201[\203\200\201E\203}\203\212\203A","maria"},{"\203~\203j\203Q\201[\203\200\201E\202\335\202\361\202\310","minigame"},{"\202d\202w\202h\202s",""},
{"\220\355\202\242\202\314\203e\201[\203}\202P","sm16"},{"\220\355\202\242\202\314\203e\201[\203}\202Q","sm17"},{"\217\237\227\230\202\314\203e\201[\203}","sm18"},{"\224s\226k\202\314\203e\201[\203}","sm19"},{"\227F\217\356\202\314\203e\201[\203}","sm22"},{"\225\312\202\352\202\314\203e\201[\203}","sm23"},{"\202\250\217\316\202\242\202\314\203e\201[\203}","sm24"},{"\202d\202w\202h\202s",""},
{"\202\250\220\263\214\216\202\314\203e\201[\203}","sm25"},{"\210\243\217D\202\314\203e\201[\203}","sm26"},{"\223{\202\350\202\314\203e\201[\203}","sm27"},{"\212\354\202\321\202\314\203e\201[\203}","sm28"},{"\220\242\213I\226\226\202\314\216O\213R\216m","sm29"},{"\211A\226d\203h\203\215\203h\203\215","sm30"},{"\211\324\215\347\202\255\211\263\217\227\201E\203G\203\223\203f\203B\203\223\203O","otome"},{"\202d\202w\202h\202s",""}};
FreeSoundList();
char** p=g_omake.soundFiles;char** np=&names[0][1];
do{
char* name=np[-1];
if(name){
char* q=(char*)::operator new(lstrlen(name)+1);
p[-40]=q;lstrcpy(q,name);   /* (p[-40]: soundTitles' entry, as the game's one pointer for both) */
}
name=(*(char** volatile*)&np)[0];
if(name){
char* q=(char*)::operator new(lstrlen(name)+1);
*p=q;lstrcpy(q,name);
}
char** next=np+2;
++p;np=next;
}while((int)p<(int)g_omake.itemNames);
}


/* Frees the sound test's names. */
void FreeSoundList() {
 int i=0;
 do { if(g_omake.soundTitles[i]) {::operator delete(g_omake.soundTitles[i]);g_omake.soundTitles[i]=0;}
 if(g_omake.soundFiles[i]) {::operator delete(g_omake.soundFiles[i]);g_omake.soundFiles[i]=0;} ++i;
 } while(i<40);
}

void LoadItemList(){
void FreeItemList();

char* names[16][2]={
{" \201H ","buro01"},{" \201H ","buro02"},{" \201H ","buro03"},{" \201H ","buro04"},{" \201H ","buro05"},{" \201H ","buro06"},{"",""},{"EXIT",""},
{" \201H ","buro07"},{" \201H ","buro08"},{" \201H ","buro09"},{" \201H ","buro10"},{" \201H ","buro11"},{" \201H ","buro12"},{" \201H ","buro13"},{"EXIT",""}};
int ids[16]={0,2,5,1,4,3,7,7,16,18,21,17,20,19,22,7};
FreeItemList();
for(int i=0;i<16;i++){
char* name=names[i][0];
if(((int(__stdcall*)(const char*,const char*))lstrcmp)(name,"")!=0){
int id=ids[i];
if(id==7||!(GetSystemData()->field_54&(1<<id))){
char* p=(char*)::operator new(((int(__stdcall*)(const char*))lstrlen)(name)+1);
g_omake.itemNames[i]=p;((char*(__stdcall*)(char*,const char*))lstrcpy)(p,name);
}}
name=names[i][1];
if(((int(__stdcall*)(const char*,const char*))lstrcmp)(name,"")!=0){
int id=ids[i];
if(id!=7&&(GetSystemData()->field_54&(1<<id))){
char* p=(char*)::operator new(((int(__stdcall*)(const char*))lstrlen)(name)+1);
g_omake.itemFiles[i]=p;((char*(__stdcall*)(char*,const char*))lstrcpy)(p,name);
}}
}
}


/* Frees the picture gallery's names. */
void FreeItemList() {
 int i=0;
 do { if(g_omake.itemNames[i]) {::operator delete(g_omake.itemNames[i]);g_omake.itemNames[i]=0;}
 if(g_omake.itemFiles[i]) {::operator delete(g_omake.itemFiles[i]);g_omake.itemFiles[i]=0;} ++i;
 } while(i<16);
}



static inline void advance_00434DF0(unsigned char* state) { ++state[1]; }

void DeleteOmakeFont();
struct FontDesc { int height,width,escapement,orientation,weight; unsigned char italic,underline,strikeout,charset,outprecision,clipprecision,quality,pitch; char face[32]; };



void CreateOmakeFont() {
FontDesc f;DeleteOmakeFont();
f.escapement=0;f.orientation=0;f.italic=0;f.underline=0;f.strikeout=0;f.outprecision=0;f.clipprecision=0;f.quality=0;
f.height=32;f.width=16;f.weight=500;f.charset=128;f.pitch=49;
lstrcpy(f.face,"\202l\202r \203S\203V\203b\203N");g_omake.font=((int (__stdcall*)(const FontDesc*))CreateFontIndirectA)(&f);
}

void DeleteOmakeFont(){if(g_omake.font){((int (__stdcall*)(int))DeleteObject)(g_omake.font);g_omake.font=0;}}

int GetOmakeFont(void) {
    
    return g_omake.font;
}

void OpenDiscWindow() {

int WindowOpen(...),GetAnimeUnitSet(...),GetUnitSetSprId(...),DrawSpriteOn(...),WindowBltToSprite(...);
RECT a,b,c,d;
if(!g_omake.discWindow){
SetRect(&a,64,216,576,264);
SetRect(&b,72,224,568,256);
SetRect(&c,72,224,568,256);
g_omake.discWindow=WindowOpen(8,a,b,c,0xf0f0f0,0);
}
int image=GetUnitSetSprId(GetAnimeUnitSet(g_omake.exitSprites),0);
DrawSpriteOn(image,0,0,12,0);
SetRect(&d,0,0,512,48);
WindowBltToSprite(g_omake.discWindow,1,d,d,12,1);
}


int WindowClose(void (*callback)(void));
void CloseDiscWindow(void) { WindowClose((void (*)(void))&g_omake.discWindow); }

void OpenDiscWindow();
int GetFont24(void);
unsigned WindowDrawSpriteText(int,int,char*,int,int,int,unsigned,unsigned);
int StartWindowMotion(int,int,int,int,int,int,int,int,int);
int SetHandleAutoClear(int*);
int PlaySoundEffect(int);
int IsButtonPressed(int);
void CloseDiscWindow();




int AskDisc(OmakeList* p) {
 int result=0;
 switch(p->discStep) {
 case 0: {
  OpenDiscWindow();
  char* buf=(char*)::operator new(0x100);
  int v=g_omake.movieDiscs[(p->lastLine+1)*p->page+p->line];
  switch(v) {
  case 1: wsprintfA(buf,"\201u\203T\203N\203\211\221\345\220\355\201v\202b\202c\210\353 \202\360\223\374\202\352\202\304\202\255\202\276\202\263\202\242"); break;
  case 2: wsprintfA(buf,"\201u\203T\203N\203\211\221\345\220\355\201v\202b\202c\223\363 \202\360\223\374\202\352\202\304\202\255\202\276\202\263\202\242"); break;
  case 3: wsprintfA(buf,"\201u\203T\203N\203\211\221\345\220\355\201v\202b\202c\216Q \202\360\223\374\202\352\202\304\202\255\202\276\202\263\202\242"); break;
  default: wsprintfA(buf," "); break;
  }
  WindowDrawSpriteText(g_omake.discWindow,0,buf,8,3,GetFont24(),0x4040F0,0xc0c0c0);
  ::operator delete((void*)buf);
  g_omake.fade=StartWindowMotion(g_omake.discWindow,0,0x64,0xc,0x64,0x64,0xc,1,0x21);
  SetHandleAutoClear(&g_omake.fade);
  PlaySoundEffect(1);
  ++p->discStep;
  break;
 }
 case 1:
  if(!g_omake.fade) ++p->discStep;
  break;
 case 2:
  if(IsButtonPressed(0)) { p->discStep=10; break; }
  if(IsButtonPressed(1)) { p->discStep=0x14; break; }
  break;
 case 10: case 20:
  g_omake.fade=StartWindowMotion(g_omake.discWindow,0x64,0,0xc,0x64,0x64,0xc,1,0x21);
  SetHandleAutoClear(&g_omake.fade);
  PlaySoundEffect(2);
  ++p->discStep;
  break;
 case 11: case 21:
  if(!g_omake.fade) { ++p->discStep; CloseDiscWindow(); }
  break;
 case 12: result=1; break;
 case 22: result=2; break;
 default: result=0x63; break;
 }
 return result;
}
