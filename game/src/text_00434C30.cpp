/* 28 functions from 0x00434C30 to 0x00437650: the logos, the opening and the title (include/title.h; its global
   object's initialiser at 0x434C30 first). */
#include "common.h"
#include <windows.h>
#include <stdlib.h>
#include "string.h"
#include "task.h"
#include "gamestate.h"
#include "title.h"
struct MenuRect { int left,top,right,bottom; };

/* The title's data, in the order the game has it (.data from 0x53C5C8, .bss from 0x60A070). */
int g_karaokeX[18] = {80, 104, 96, 88, 104, 104, 96, 88, 72, 112, 88, 80, 104, 88, 104, 96, 104, 0};   /* each lyrics
                                                                    picture's x, in 2-pixel units (ShowKaraoke) */
int D_0053C610 = 255;        /* (nothing refers to it by its address) */
/* the opening song's lyrics pictures (karaoke.spr's units): when (in 60ths of a second; two songs of 16 cues, the
   third disc's movie's from 16 on) and which picture; ShowKaraoke shows an entry's time with the entry before's
   picture (255: none) */
int g_karaokeCues[64] = {
    1200, 0, 1410, 1, 1612, 2, 1800, 3, 2010, 4, 2220, 5, 2416, 6, 2610, 7, 2872, 8, 3270, 9, 3510, 10, 3670, 8, 4070, 9, 4304, 10, 4620, 255, 0, 255, 1200, 11, 1410, 12, 1612, 13, 1800, 3, 2010, 14, 2220, 15, 2416, 16, 2610, 7, 2872, 8, 3270, 9, 3510, 10, 3670, 8, 4070, 9, 4304, 10, 4620, 255, 4620, 255
};
int g_titleLogoAnimes[11] = {1, 2, 3, 4, 5, 6, 6, 6, 7, 8, 9};   /* the logo's animation, a frame every 4
                                                                    (TitleLogoAnime) */
int* g_waveSprites = 0;      /* the logo cut into lines, a sprite each (TitleLogoWave) */
int D_0060A074 = 0;          /* (TitleLogoAnime: how many of its three sounds it has played) */
int g_introTick = 0;         /* TitleIntro's start, in milliseconds */
int g_waveLines = 0;         /* how many lines */
unsigned char g_savedPlanes[124] = {0};   /* the planes' flags before the title (SavePlaneFlags) */
int g_savedClearBack = 0;
int g_titleFade = 0;         /* the screen fade's handle (TitleShowLogo) */
int D_0060A104 = 0;          /* (nothing refers to it by its address) */
int g_titleResult = 0;       /* GetTitleResult's */
char *g_titleLines[9] = {0};   /* the menu's lines, by TITLE_ (the $E constructor func_00434C40 makes them) */
int g_titleTimer = 0;
int g_titleSlide = 0;        /* the handle of a window's slide (StartWindowMotion), 0 when it's over */
int D_0060A138 = 0;          /* (only cleared) */
int g_logoWindow = 0;        /* the title's logo, tl_rogo0.spr (WindowOpen's windows) */
int g_menuWindow = 0;        /* the menu's, op_win.spr */
int g_karaokeSprites = 0;    /* karaoke.spr */
unsigned g_karaokeCue = 0;   /* the cues shown so far */
int g_movieTick = 0;         /* the opening movie's start, in milliseconds */
/* one structure (DrawHanaWipe reads its fields as an object's: the order of its loads says so; it starts at
   0x60A150, as a structure is 8-aligned): the song's first cue in g_karaokeCues (ShowKaraoke), and the flower wipe
   (sakura1\system\hana.bin: runs of pixels, alternately skipped and filled, each line ended by 255; 45 frames): its
   step, its data, where it is in it, its colour, its timer */
struct TitleShared { int song; unsigned hanaStep; unsigned char *hana; int hanaPos; int hanaColor; int hanaTimer; };
TitleShared g_titleShared = {0};
int* g_waveDraws = 0;        /* the line sprites' draw entries (PutSprite) */
int D_0060A16C = 0;          /* (TitleWaitStart keeps the title's step there; nothing reads it) */
int D_0060A170[2] = {0};   /* (nothing refers to it by its address) */

/* The runtime calls func_00434C30 at startup: the initialiser of the title's global object (func_00434C40
   builds it, func_00434D10 registers func_00434D20, which frees it, with atexit). As for the debug menu's
   (text_0040D410), the compiler's four functions are written out as functions and their entry in the
   initialisers' list too. */
void func_00434C30();
#pragma data_seg(".CRT$XCU")
void (*D_00529068)() = func_00434C30;
#pragma data_seg()



int WindowClose(void (*callback)(void));
int GetFont24(void);
unsigned WindowDrawSpriteText(int,int,char*,int,int,int,unsigned,unsigned);
int StartWindowMotion(int,int,int,int,int,int,int,int,int);
int SetHandleAutoClear(int*);
int PlaySoundEffect(int);
int IsButtonPressed(int);
void func_00434C40();
void func_00434D10();
void func_00434C30() { func_00434C40(); func_00434D10(); }

/* The menu's lines. (The loop counts bytes from g_titleResult, the global before them: the original's inlined
   constructor, steering.) */
void func_00434C40() {
 for(int i=4;i<40;i+=4) { void* p=(void*)::operator new(128); *(void**)((char*)&g_titleResult+i)=p; memset(p,0,128); }
 char* (__stdcall *copy)(char*,const char*)=lstrcpy;
copy(g_titleLines[TITLE_START],"    \215\305\217\211\202\251\202\347    ");
copy(g_titleLines[TITLE_OPTION],"   \203I\203v\203V\203\207\203\223   ");
copy(g_titleLines[TITLE_LOAD],"\203Z\201[\203u\202\314\221\261\202\253\202\251\202\347");
copy(g_titleLines[TITLE_RESUME]," \222\206\222f\202\314\221\261\202\253\202\251\202\347 ");
copy(g_titleLines[TITLE_LONG_DAY]," \222\351\214\200\202\314\222\267\202\242\210\352\223\372 ");
copy(g_titleLines[TITLE_CESA_GAME],"\203T\203N\203\211\221\345\220\355\223\301\225\312\224\305");
copy(g_titleLines[TITLE_CESA_MINIGAME],"\203~\203j\203Q\201[\203\200\201E\211\324\216D");
 g_titleTimer=0;
 D_0060A138=0;
 g_titleSlide=0;
 g_logoWindow=0;
 g_menuWindow=0;
 g_karaokeSprites=0;
 g_karaokeCue=0;
 g_titleShared.hana=0;
 g_titleShared.hanaPos=0;
 g_titleShared.hanaTimer=0;
}

void func_00434D20(void);
void func_00434D10(void) { atexit((void (__cdecl*)(void))func_00434D20); }

/* (frees the first five lines only, as the game does) */
void func_00434D20(){for(int i=4;i<24;i+=4)::operator delete((void*)(*(int*)((char*)&g_titleResult+i)));if(g_titleShared.hana)::operator delete((void*)g_titleShared.hana);}

void StartSegaLogo(CGameTask* owner){int StartTask(...);int SegaLogoMain(...);LogoState *s=(LogoState*)::operator new(16);memset(s,0,16);s->kind=1;StartTask(owner,SegaLogoMain,"CSakuraGeneral::SegaLogoMain",s,0);}

void StartStaffLogo(CGameTask* owner){int StartTask(...);int SegaLogoMain(...);LogoState *s=(LogoState*)::operator new(16);memset(s,0,16);s->kind=2;StartTask(owner,SegaLogoMain,"CSakuraGeneral::SegaLogoMain",s,0);}


int IsLogoDone() { return FindTask("CSakuraGeneral::SegaLogoMain")==0; }

/* The logos: SEGA's, Red's movie (Redlogo.mpg), the staff's (mstaff.spr), the mini Sakura (minisaku.spr), then the
   background the title fades in on (sis_bg2.spr; sis_bg3.spr on the third disc). The skip button held shows each
   picture for no time; OK-or-shift ends the logos (but not Red's movie: that it stops). The CESA version shows
   SEGA's logo only. */
void SegaLogoMain(CGameTask* task){
int ComposePlanes(...),LoadPicture(...),StartCrossFade(...),CreateTimer(...),IsCrossFadeDone(...),RestartTimer(...),StartScreenFadeMs(...),IsScreenFadeDone(...),ClearSurface(...),SetRedraw(...),PlayMovieFullScreen(...),MovieGetState(...),MovieEnd(...),IsButtonHeld(...),SetGeneralMode(...);
unsigned GetTimerElapsed(int,int,int);unsigned char FileFindCd(int),GetGeneralMode();
LogoState* s=(LogoState*)task->data;
switch(s->step){
case 0:switch(s->kind){case 2:s->step=4;break;default:s->step=1;}if(GetSystemData()->cesaMode)s->step=1;break;
case 1:ComposePlanes(8,9);LoadPicture("sakura1\\system\\segalogo.spr",0,0,0,4);StartCrossFade(8,62);g_titleTimer=CreateTimer();s->wait=210;++s->step;break;
case 2:if(IsCrossFadeDone()&&GetTimerElapsed(g_titleTimer,0,0)>=s->wait){RestartTimer(g_titleTimer);s->step=GetSystemData()->cesaMode?9:100;}break;
case 3:if(!IsCrossFadeDone()||GetTimerElapsed(g_titleTimer,0,0)<s->wait)break;GetTimerElapsed(g_titleTimer,0,1);
case 103:s->step=5;break;
case 100:StartScreenFadeMs(0,256,992);++s->step;break;
case 101:if(IsScreenFadeDone()){ClearSurface(4,0);SetRedraw(0,1);PlayMovieFullScreen("movie\\Redlogo.mpg");StartScreenFadeMs(256,0,0);++s->step;}break;
case 102:if(!MovieGetState()){SetRedraw(0,0);SetRedraw(14,1);StartScreenFadeMs(0,256,992);++s->step;}else if(IsButtonPressed(1)||IsButtonPressed(3))MovieEnd();break;
case 4:s->step=200;break;
case 200:ComposePlanes(8,9);LoadPicture("sakura1\\system\\segalogo.spr",0,0,0,4);StartCrossFade(8,62);g_titleTimer=CreateTimer();s->wait=210;if(IsButtonHeld(2)){s->wait=0;++s->step;break;}goto increment;
case 201:if(IsCrossFadeDone()&&GetTimerElapsed(g_titleTimer,0,0)>=s->wait)++s->step;break;
case 204:RestartTimer(g_titleTimer);ComposePlanes(8,9);LoadPicture("sakura1\\system\\mstaff.spr",0,0,0,4);StartCrossFade(8,62);s->wait=150;if(IsButtonHeld(2))s->wait=0;s->step=8;break;
case 5:ComposePlanes(8,9);LoadPicture("sakura1\\system\\mstaff.spr",0,0,0,4);StartCrossFade(8,62);g_titleTimer=CreateTimer();s->wait=150;++s->step;break;
case 6:if(IsScreenFadeDone()){StartScreenFadeMs(256,0,0);goto increment;}break;
case 7:case 203:if(IsCrossFadeDone())++s->step;break;
case 8:if(IsCrossFadeDone()&&GetTimerElapsed(g_titleTimer,0,0)>=s->wait){RestartTimer(g_titleTimer);ComposePlanes(8,9);LoadPicture("sakura1\\system\\minisaku.spr",0,0,0,4);StartCrossFade(8,62);s->wait=150;if(IsButtonHeld(2))s->wait=0;++s->step;}break;
case 9:if(IsCrossFadeDone()&&GetTimerElapsed(g_titleTimer,0,0)>=s->wait){GetTimerElapsed(g_titleTimer,0,1);++s->step;}break;
case 10:case 202:ComposePlanes(8,9);ClearSurface(4,0);StartCrossFade(8,62);increment:++s->step;break;
case 11:if(IsCrossFadeDone()){ComposePlanes(8,9);if(FileFindCd(0)!=3)LoadPicture("sakura1\\system\\sis_bg2.spr",0,0,0,4);else LoadPicture("sakura1\\system\\sis_bg3.spr",0,0,0,4);StartCrossFade(8,62);++s->step;}break;
case 12:if(IsCrossFadeDone())s->step=14;break;
case 13:++s->step;break;
case 14:if(GetGeneralMode()==2||GetGeneralMode()==16){SetGeneralMode(5);task->proc=0;}break;
}
if(IsButtonPressed(3)&&(GetGeneralMode()==2||GetGeneralMode()==16)&&!MovieGetState()){SetGeneralMode(3);task->proc=0;}
}

void StartOpeningMovie(CGameTask* owner) {
    void OpeningMovieSeq(...);
    int StartTaskWithBuffer(...);
    StartTaskWithBuffer(owner, (int)OpeningMovieSeq, (int)"CSakuraGeneral::OpeningMovieSeq");
}


int IsOpeningMovieDone() { return FindTask("CSakuraGeneral::OpeningMovieSeq")==0; }

/* The opening movie (Movie000.mpg; the third disc's Movie100.mpg), with the song's lyrics (ShowKaraoke, its
   callback) under it; cancel or OK-or-shift stops it. */
void OpeningMovieSeq(CGameTask* task) {
 int FileFindCd(...),ReleaseUnitSetVar(...),LoadUnitSet(...),ComposePlanes(...),ClearSurface(...),BltScreen(...),SetRedraw(...),IsButtonPressed(...),MovieEnd(...),MovieGetState(...),IsCrossFadeDone(...),SetGeneralMode(...),MovieSetMode(...),MovieSetFrameCallback(...),PlayMovieInWindow(...);
 RECT GetMovieWindowRect();
 int ClearSurfaceRect(int,RECT,int);
 void StartCrossFadeRect(int,int,RECT);

 void ShowKaraoke(...);
 RECT r;
 OpeningState* s=(OpeningState*)task->data;
 switch(s->step) {
 case 0:
  s->disc=(unsigned char)FileFindCd(0);
  ++s->step;
  return;
 case 1:
  if(g_karaokeSprites) ReleaseUnitSetVar(&g_karaokeSprites);
  g_karaokeSprites=LoadUnitSet("sakura1\\system\\karaoke.spr");
  ++s->step;
  return;
 case 2:
  r=GetMovieWindowRect();
  ComposePlanes(8,9);
  ClearSurfaceRect(8,r,0);
  ClearSurface(0xd,1);
  ClearSurfaceRect(0xd,r,0);
  StartCrossFadeRect(8,0x3e,r);
  ++s->step;
  return;
 case 3:
  if(IsCrossFadeDone()) ++s->step;
  return;
 case 4: {
  char* name;
  SetRedraw(0,1);
  name=(char*)::operator new(0x100);
  if(s->disc!=3){wsprintfA(name,"%s%s000%s","Movie\\","Movie",".mpg");g_titleShared.song=0;}
  else {wsprintfA(name,"%s%s100%s","Movie\\","Movie",".mpg");g_titleShared.song=0x10;}
  MovieSetMode(2);
  MovieSetFrameCallback(&ShowKaraoke);
  PlayMovieInWindow(name);
  ::operator delete((void*)name);
  g_karaokeCue=0;
  g_movieTick=((unsigned int (__stdcall*)())GetTickCount)();
  ++s->step;
  return;
 }
 case 5:
  if(IsButtonPressed(1)||IsButtonPressed(3)) MovieEnd();
  if(MovieGetState()) return;
  r=GetMovieWindowRect();
  ClearSurfaceRect(8,r,1);
  BltScreen(0xd,8,1);
  ComposePlanes(8,9);
  ClearSurfaceRect(8,r,1);
  StartCrossFadeRect(8,0x3e,r);
  SetRedraw(0,0);
  SetRedraw(0xe,1);
  ++s->step;
  return;
 case 6:
  if(IsCrossFadeDone()){SetGeneralMode(3);++s->step;}
  return;
 case 7:
  if(g_karaokeSprites) ReleaseUnitSetVar(&g_karaokeSprites);
  task->proc=0;
  return;
 }
}

void StartTitle(CGameTask* owner) {
int StartTask(...),NewTitleMain(...);
void*state=(void*)::operator new(16);memset(state,0,16);
void*work=(void*)::operator new(116);memset(work,0,116);
StartTask(owner,NewTitleMain,"CSakuraOpen::NewTitleMain",state,work);g_titleResult=0;
}

int GetTitleResult(void) {
    return g_titleResult;
}





int LoadSpriteSet(...);
int CreateTimer(...);
int GetTimerElapsed(...);
int ComposePlanes(...);
int ClearSurface(...);
int LoadPicture(...);
int StartCrossFade(...);
int IsCrossFadeDone(...);
int GetClearBack(...);
int SetClearBack(...);
int SavePlaneFlags(...);
int SetPlaneEnabled(...);
int TitleLogoAnime(...);
int DrawHanaWipe(...);
int TitleShowLogo(...);
int TitleWaitStart(...);
int OpenTitleMenu(...);
int WindowScale(...);
int StartWindowMotion(...);
int SetHandleAutoClear(...);
int TitleMenu(...);
int WindowClose(...);
int WindowOpen(...);
int WindowBltToSprite(...);
int BupOpenMenu(...);
int BupIsMenuClosed(...);
int BupWasLoaded(...);
int BupClearLoaded(...);
int OptionSetFlags(...);
int OptionOpen(...);
int OptionIsClosed(...);
int BgmSetVolume(...);
int BgmFadeDone(...);
int BgmStop(...);
int SeStopStatic(...);
int ReleaseSpriteSet(...);





int GetGameTime(),PlaySoundEffect(...),GetUnitSprId(...),GetSpriteSize(...),DrawSpriteOn(...),GetSurface(...),NewSpriteFromSurface(...),PutSprite(...),SlgSin(...),SetSprBufPos(...),SetRedraw(...);
void FreeLogoWave();

/* The title's first part: an animation zooming in (TitleTurnIntroAnime), twice, with sounds 29 and 30. */
void TitleIntro(CGameTask* task) {
unsigned int SkipTitleIntro(TitleState*,TitleWork*); void TitleTurnIntroAnime(TitleWork*,short); int GetGameTime(); int PlaySoundEffect(...); int PlayAnimeEx(...); int StopAnime(...);
TitleWork *w=(TitleWork*)task->data2; TitleState* s=(TitleState*)task->data;
int state=SkipTitleIntro(s,w); if(state)return;
state=(state&~255)|w->step;
switch(state) {
case 2: {
int now=GetGameTime(); int elapsed=now>=g_introTick ? GetGameTime()-g_introTick:GetGameTime()-g_introTick;
if(elapsed*60/1000>=60) {w->counter=0;w->step=0;++s->step;} break;}
case 0: PlaySoundEffect(29);w->counter=0;++w->step;w->anime=PlayAnimeEx(w->sprites,0,248,231,2047,0,4,1,0);g_introTick=GetGameTime();
case 1: TitleTurnIntroAnime(w,128-w->level);
{int now=GetGameTime(); int elapsed=now>=g_introTick ? GetGameTime()-g_introTick:GetGameTime()-g_introTick;
w->ulevel=(elapsed*60/1000)*4;}
if(w->ulevel>128) {StopAnime(&w->anime);w->anime=PlayAnimeEx(w->sprites,0,248,231,2047,0,4,1,0);++w->step;g_introTick=GetGameTime();PlaySoundEffect(30);} break;
}
}

/* The intro's animation turned (TurnAnime) by v*804/256 (0..402, for v 0..128) and plane 4 redrawn. */
void TitleTurnIntroAnime(TitleWork* w, short v) {
 int TurnAnime(...); int SetRedraw(...);
 TurnAnime(w->anime, (v*804)/256, 256, 512);
 SetRedraw(4,1);
}

/* OK-or-shift skips the title's animations: to step 50 (TitleShowLogo). */
unsigned SkipTitleIntro(TitleState* s, TitleWork* w)
{
  int IsButtonPressed(...);
  if (IsButtonPressed(3)) {
    w->counter = 0;
    w->step = 0;
    s->step = 50;
    return 1;
  }
  return 0;
}

/* The title, by its steps: 10 the intro, 20 the logo's wave, 30 its animation, 40 the flower wipe, 50 the logo
   shown and the music, 51 "press start", 52.. the menu, 79 its choice (g_titleResult), 100 the save menu, 110 the
   options, 200 the music fading out. */
void TitleLogoWave(TitleState*,TitleWork*);
void NewTitleMain(CGameTask* task) {
 MenuRect r1,r2,r3,r4;
 TitleState *s=(TitleState*)task->data; TitleWork *w=(TitleWork*)task->data2;
 switch(s->step) {
 case 0:
 w->x=0;w->y=0;w->field_1C=256;w->field_20=256;
 w->field_01=0;w->ax=0;w->ay=0;w->step=0;w->counter=0;w->field_50=0;w->field_52=0;
 w->sprites=LoadSpriteSet("sakura1\\system\\title.spr");w->anime=0;w->unit=0;
 g_titleTimer=CreateTimer();s->field_04=0;++s->step;break;
 case 1:
 if((unsigned)GetTimerElapsed(g_titleTimer,0,0)<60)break;
 GetTimerElapsed(g_titleTimer,0,1);ComposePlanes(8,9);ClearSurface(4,0);
 LoadPicture("sakura1\\system\\tl_bg0.spr",0,0,0,4);StartCrossFade(8,62);
 w->startTick=GetGameTime();++s->step;break;
 case 2:
 if(IsCrossFadeDone()){g_savedClearBack=GetClearBack();SetClearBack(0);SavePlaneFlags(&g_savedPlanes);
 SetPlaneEnabled(4,1);SetPlaneEnabled(5,0);SetPlaneEnabled(6,0);SetPlaneEnabled(7,0);SetPlaneEnabled(8,0);++s->step;}break;
 case 3:
 if(SkipTitleIntro(s,w))break;
 if((GetGameTime()>=w->startTick?GetGameTime()-w->startTick:GetGameTime()-w->startTick)*60/1000>=30){w->counter=0;s->step=10;}break;
 case 10:TitleIntro(task);break;
 case 11:s->step=20;break;
 case 20:TitleLogoWave(s,w);break;
 case 21:w->step=0;w->counter=0;s->step=30;
 case 30:TitleLogoAnime(s,w);break;
 case 31:if(!SkipTitleIntro(s,w)){g_titleShared.hanaStep=-1;s->step=40;}break;
 case 40:if(DrawHanaWipe())s->step=41;if(SkipTitleIntro(s,w))s->step=41;break;
 case 41:if(g_titleShared.hana){::operator delete((void*)g_titleShared.hana);g_titleShared.hana=0;}
 if(!SkipTitleIntro(s,w)){s->step=50;w->step=0;}break;
 case 50:TitleShowLogo(task);break;
 case 51:TitleWaitStart(task);break;
 case 52:
 if(g_logoWindow)break;
 if(GetSystemData()->cesaMode){s->choice=TITLE_CESA_GAME;w->lastItem=0;w->item=0;OpenTitleMenu(w,0);WindowScale(g_menuWindow,100,100);w->step=0;s->step=53;}
 else{OpenTitleMenu(w,0);w->step=0;w->counter=0;w->x=0;w->y=0;++s->step;}break;
 case 53:g_titleSlide=StartWindowMotion(g_menuWindow,0,100,12,0,100,12,1,33);SetHandleAutoClear(&g_titleSlide);w->lastItem=0;w->item=0;s->step=60;break;
 case 60:if(!g_titleSlide){w->step=0;w->item=0;w->lastItem=1;++s->step;}break;
 case 61:TitleMenu(task);break;
 case 62:w->x=0;w->y=0;w->field_1C=0;w->field_20=0;++s->step;break;
 case 63:s->step=60;break;
 case 80:g_titleSlide=StartWindowMotion(g_menuWindow,100,0,12,100,0,12,1,33);SetHandleAutoClear(&g_titleSlide);s->step=79;break;
 case 79:
 if(g_titleSlide)break;WindowClose(&g_menuWindow);
 switch(s->choice){
 case TITLE_START:g_titleResult=TITLE_RESULT_NEW_GAME;s->step=200;break;
 case TITLE_RESUME:case 5:g_titleResult=TITLE_RESULT_2;s->step=200;break;
 case TITLE_LOAD:s->step=100;break;
 case TITLE_LONG_DAY:g_titleResult=TITLE_RESULT_LONG_DAY;s->step=200;break;
 case TITLE_CESA_GAME:g_titleResult=TITLE_RESULT_CESA;s->step=200;break;
 case TITLE_CESA_MINIGAME:g_titleResult=TITLE_RESULT_MINIGAME;s->step=200;break;
 case TITLE_OPTION:s->step=110;break;
 case TITLE_NONE:default:g_titleResult=TITLE_RESULT_LOGO;s->step=200;break;
 }break;
 case 81:g_titleResult=TITLE_RESULT_LOGO;ComposePlanes(8,9);ClearSurface(4,0);WindowClose(&g_logoWindow);StartCrossFade(8,62);++s->step;break;
 case 82:if(IsCrossFadeDone())s->step=200;break;
 case 90:g_titleSlide=StartWindowMotion(g_menuWindow,100,0,12,100,0,12,1,33);SetHandleAutoClear(&g_titleSlide);++s->step;break;
 case 91:if(!g_titleSlide){WindowClose(&g_menuWindow);++s->step;}break;
 case 92:++s->step;break;
 case 93:
 if(g_logoWindow)break;
 ((int(__stdcall*)(void*,int,int,int,int))SetRect)(&r1,0,0,640,480);
 ((int(__stdcall*)(void*,int,int,int,int))SetRect)(&r2,0,0,640,480);
 ((int(__stdcall*)(void*,int,int,int,int))SetRect)(&r3,0,0,640,480);
 g_logoWindow=WindowOpen(8,r1,r2,r3,0xffff00,0);
 ClearSurface(12,1);LoadPicture("sakura1\\system\\tl_rogo0.spr",0,0,0,12);
 ((int(__stdcall*)(void*,int,int,int,int))SetRect)(&r4,0,0,640,480);
 WindowBltToSprite(g_logoWindow,1,r4,r4,12,1);
 g_titleSlide=StartWindowMotion(g_logoWindow,0,100,12,0,100,12,1,33);
 SetHandleAutoClear(&g_titleSlide);++s->step;break;
 case 94:if(!g_titleSlide){w->counter=0;w->field_1C=256;w->field_20=256;w->step=0;s->step=51;}break;
 case 100:BupOpenMenu(task,0);++s->step;break;
 case 101:if(!BupIsMenuClosed())break;if(BupWasLoaded()){s->step=200;BupClearLoaded();}else s->step=52;break;
 case 110:OptionSetFlags(272);OptionOpen(task);++s->step;break;
 case 111:if(OptionIsClosed())s->step=52;break;
 case 200:BgmSetVolume(0,20);++s->step;break;
 case 201:if(BgmFadeDone()){BgmSetVolume(100,0);BgmStop();++s->step;}break;
 case 202:SeStopStatic(-1);task->proc=0;ReleaseSpriteSet(&w->sprites);break;
 }
}

/* The logo (title.spr's unit 4) cut into lines, a sprite each, thrown in from the left and waving to rest (each
   line's x shifted by a sine of its y; SlgSin), for as many frames as w->frames says. (The volatile copy of
   s, the parameters reused as GetSpriteSize's outputs and the pragma are the original's code as it compiles:
   steering.) */
#pragma optimize("t",on)
void TitleLogoWave(TitleState* s,TitleWork* w) {
int func_00436680(...);
int rect[4];
TitleWork *p=w;
TitleState* q=*(TitleState* volatile*)&s;
if(SkipTitleIntro(q,p))return;
{
switch(p->step) {
case 0: {
p->x=0xfe8d2000;p->y=0x1428000;
p->vx=0;p->vy=0;p->ax=0;p->ay=0;p->counter=0;
func_00436680(0,0);
int image=GetUnitSprId(p->sprites,4);
GetSpriteSize(image,&s,&w);
g_waveLines=(int)w;
g_waveSprites=(int*)::operator new(g_waveLines*4);
g_waveDraws=(int*)::operator new(g_waveLines*4);
DrawSpriteOn(image,0,0,12,0);
for(int i=0;i<g_waveLines;++i) {
((int (__stdcall*)(void*,int,int,int,int))SetRect)(rect,0,i,(int)s,i+1);
g_waveSprites[i]=NewSpriteFromSurface(284,i+14,GetSurface(12),rect,0);
g_waveDraws[i]=PutSprite("B",g_waveSprites[i],-(p->x>>16),-(p->y>>16),4,1,0,0);
}
++p->step;return;}
case 1: {
PlaySoundEffect(31);
p->startX=p->x;int savedY=p->y;
p->vx=0x5c000;p->ax=-2944;
p->vy=-0x50000;p->ay=2560;p->frames=128;
p->startY=savedY;p->startVx=p->vx;p->startVy=p->vy;
p->startTick=GetGameTime();++p->step;}
case 2: {
int elapsed=(GetGameTime()>=p->startTick?GetGameTime()-p->startTick:GetGameTime()-p->startTick)*60/1000;
p->x=p->startX;p->y=p->startY;p->vx=p->startVx;p->vy=p->startVy;
if(elapsed>0){int i=elapsed;do {
p->x+=p->vx;p->y+=p->vy;
p->vx+=p->ax;p->vy+=p->ay;
}while(--i); }
if(p->frames<elapsed){p->frames=0;p->startTick=GetGameTime();++p->step;return;}
int amp=(p->frames-elapsed)/2;func_00436680(0,amp);
int angle=(p->y>>16)*4;
for(int j=0;j<g_waveLines;angle-=4,++j) {
int wave=SlgSin(angle&511)*amp*6;
SetSprBufPos(g_waveDraws[j],-((p->x>>16)+(wave>>16)),-(p->y>>16));
}
SetRedraw(4,1);return;}
case 3:
if((GetGameTime()>=p->startTick?GetGameTime()-p->startTick:GetGameTime()-p->startTick)*60/1000>=20){++q->step;FreeLogoWave();}
}
}
}
#pragma optimize("",on)
void func_00436680(void) {
}

void FreeLogoWave(void) {
 int RemoveSprBufVar(...); int FreeSpriteVar(...);
 for(int i=0;i<g_waveLines;i++) {
 RemoveSprBufVar(&g_waveDraws[i]);
 FreeSpriteVar(&g_waveSprites[i]);
 }
 g_waveLines=0;
 if(g_waveDraws){::operator delete((void*)g_waveDraws);g_waveDraws=0;}
 if(g_waveSprites){::operator delete((void*)g_waveSprites);g_waveSprites=0;}
}



#include "common.h"
#include <windows.h>
#include <ddraw.h>
#include <stdlib.h>

#include "string.h"


void func_00437660();
void func_004376D0();
/* The logo's animation (g_titleLogoAnimes, a frame every 4), with sound 32 at its frames 0, 3 and 8. */
void TitleLogoAnime(TitleState* s,TitleWork* w){
int SkipTitleIntro(...),StopAnime(...),GetAnimeFrameUnit(...),GetAnimeUnitSet(...),AddUnit(...),SetRedraw(...),GetGameTime(...),RemoveUnitVar(...),PlaySoundEffect(...);

if(SkipTitleIntro(s,w))return;
switch(w->step){
case 0:{w->counter=0;D_0060A074=0;StopAnime(&w->anime);int v=GetAnimeFrameUnit(w->sprites,g_titleLogoAnimes[0],0);w->unit=AddUnit(GetAnimeUnitSet(w->sprites),v,0,0,4,1);SetRedraw(4,1);w->startTick=GetGameTime();++w->step;if(!D_0060A074){PlaySoundEffect(32);++D_0060A074;}return;}
case 1:{int t=GetGameTime()>=w->startTick?GetGameTime()-w->startTick:GetGameTime()-w->startTick;unsigned n=(t*60/1000)/4;
if(n>=10){n=10;w->startTick=GetGameTime();++w->step;}if(n<=w->ucounter)return;
if(D_0060A074==1){if(n<3)goto draw;PlaySoundEffect(32);++D_0060A074;}if(D_0060A074==2&&n>=8){PlaySoundEffect(32);++D_0060A074;}
draw:w->ucounter=n;int v=GetAnimeFrameUnit(w->sprites,g_titleLogoAnimes[n],0);RemoveUnitVar(&w->unit);w->unit=AddUnit(GetAnimeUnitSet(w->sprites),v,0,0,4,1);SetRedraw(4,1);return;}
case 2:{int t=GetGameTime()>=w->startTick?GetGameTime()-w->startTick:GetGameTime()-w->startTick;if(t*60/1000>=24){w->counter=0;w->step=0;++s->step;}return;}
}
}

/* The animations over: the planes back as they were, the music (sm01.wav), and the logo (tl_rogo0.spr) fading
   in. */
void TitleShowLogo(CGameTask* task){
int SetClearBack(...),RestorePlaneFlags(...),ClearSurface(...),RemoveUnitVar(...),StopAnime(...),FreeLogoWave(...),BgmPlay(...),SetPlaneEnabled(...),ComposePlanes(...),WindowOpen(...),LoadPicture(...),WindowBltToSprite(...),StartScreenFade(...),SetHandleAutoClear(...);

RECT a,b,c,d;
TitleState* s=(TitleState*)task->data;TitleWork* w=(TitleWork*)task->data2;
switch(w->step){
case 0:SetClearBack(g_savedClearBack);RestorePlaneFlags(&g_savedPlanes);ClearSurface(5,1);ClearSurface(6,1);ClearSurface(7,1);g_titleFade=0;++w->step;return;
case 1:if(!g_titleFade){RemoveUnitVar(&w->unit);StopAnime(&w->anime);FreeLogoWave();++w->step;}return;
case 2:{char* name=(char*)::operator new(256);wsprintfA(name,"%s%s%s","sakura1\\bgm\\","sm01",".wav");BgmPlay(name);::operator delete((void*)name);++w->step;return;}
case 3:SetPlaneEnabled(8,1);ComposePlanes(8,9);ClearSurface(8,1);
if(!g_logoWindow){
int (__stdcall* setRect)(void*,int,int,int,int)=(int(__stdcall*)(void*,int,int,int,int))SetRect;
setRect(&a,0,0,640,480);setRect(&b,0,0,640,480);setRect(&c,0,0,640,480);
g_logoWindow=WindowOpen(8,a,b,c,0xffff00,0);ClearSurface(12,1);
LoadPicture("sakura1\\system\\tl_rogo0.spr",0,0,0,12);
setRect(&d,0,0,640,480);
WindowBltToSprite(g_logoWindow,1,d,d,12,1);
g_titleFade=StartScreenFade(256,0,64,1);SetHandleAutoClear(&g_titleFade);++w->step;
}return;
case 4:if(!g_titleFade){w->step=0;++s->step;}
}
}

/* "Press start" (title.spr's animation 12) until OK-or-shift (sound 35; the logo slides away, then the menu), or
   1200 frames (TITLE_NONE: back to the logos). */
void TitleWaitStart(CGameTask* task){

int CreateTimer(...),PlayAnime(...),GetTimerElapsed(...),StopAnime(...),IsButtonPressed(...),RestartTimer(...),PlaySoundEffect(...),StartWindowMotion(...),SetHandleAutoClear(...),WindowClose(...),DebugTrace0(...);
TitleState *s=(TitleState*)task->data;TitleWork *w=(TitleWork*)task->data2;
switch(w->step){
case 0:D_0060A16C=s->step;s->field_04=0;s->timeout=1200;g_titleTimer=CreateTimer();w->anime=PlayAnime(w->sprites,12,0,0,1,8,1);++w->step;
case 1:if(s->timeout<(unsigned)GetTimerElapsed(g_titleTimer,0,0)){StopAnime(&w->anime);GetTimerElapsed(g_titleTimer,0,1);s->field_04=0;s->choice=TITLE_NONE;s->step=81;return;}
if(IsButtonPressed(3)){StopAnime(&w->anime);RestartTimer(g_titleTimer);PlaySoundEffect(35);w->lastItem=0;w->item=0;++w->step;return;}break;
case 2:if((unsigned)GetTimerElapsed(g_titleTimer,0,0)>60){GetTimerElapsed(g_titleTimer,0,1);g_titleSlide=StartWindowMotion(g_logoWindow,100,0,12,100,0,12,1,33);SetHandleAutoClear(&g_titleSlide);++w->step;return;}break;
case 3:w->field_1C-=32;w->field_20-=32;if(!g_titleSlide){w->y=0;w->field_1C=0;w->field_20=0;w->counter=0;w->step=0;if(!GetSystemData()->cesaMode)PlaySoundEffect(35);if(WindowClose(&g_logoWindow)){DebugTrace0("SUCCESS\n");++s->step;return;}DebugTrace0("FALSE\n");}
}
}

/* The menu's lines: "from the start", "continue from a save" (unless SystemData's field_4C bit 0), "the long day
   at the theatre" (once the ending is seen: endingsSeen bit 7), "option" (not in the CESA version, which has its own
   two lines); then its window (op_win.spr). */
void OpenTitleMenu(TitleWork* w){
int WindowOpen(...),ClearSurface(...),LoadSpx(...),WindowBltToSprite(...),WindowScale(...);
RECT a,b,c,d;
SystemData* sys=GetSystemData();
for(int i=0;i<5;i++){w->items[i].field_0=0;w->items[i].shown=0;w->items[i].line=0;w->items[i].slot=0;}
if(sys->cesaMode){w->items[0].shown=1;w->items[0].slot=0;w->items[0].line=TITLE_CESA_GAME;w->items[0].lit=0;w->items[1].shown=1;w->items[1].slot=1;w->items[1].line=TITLE_CESA_MINIGAME;w->items[1].lit=0;}
else{w->items[0].shown=1;w->items[0].slot=0;w->items[0].line=TITLE_START;w->items[0].lit=0;if(!(sys->field_4C&1)){w->items[1].shown=1;w->items[1].slot=1;w->items[1].line=TITLE_LOAD;w->items[1].lit=0;}if(sys->endingsSeen&128){w->items[2].shown=1;w->items[2].slot=2;w->items[2].line=TITLE_LONG_DAY;w->items[2].lit=0;}if(!sys->cesaMode){w->items[3].shown=1;w->items[3].slot=3;w->items[3].line=TITLE_OPTION;w->items[3].lit=0;}}
if(!g_menuWindow){
((int(__stdcall*)(void*,int,int,int,int))SetRect)(&a,112,88,528,392);
((int(__stdcall*)(void*,int,int,int,int))SetRect)(&b,168,152,472,344);
((int(__stdcall*)(void*,int,int,int,int))SetRect)(&c,184,160,472,336);
g_menuWindow=WindowOpen(8,a,b,c,0xffff00,0);}
ClearSurface(12,1);LoadSpx("sakura1\\system\\op_win.spr",0,12,0);
((int(__stdcall*)(void*,int,int,int,int))SetRect)(&d,0,0,416,304);
WindowBltToSprite(g_menuWindow,1,d,d,12,1);WindowScale(g_menuWindow,0,0);
}

/* The lines shown, 40 pixels apart; the highlighted one in another colour. (It walks the lines by their lit
   member, as the game's code does.) */
void DrawTitleMenu(TitleWork* w) {
int GetFont32Bold(void); int WindowDrawSpriteText(...);
short *lit=&w->items[0].lit; int y=0;
do { if(((TitleItem*)((char*)lit-4))->shown) {
unsigned colour=((unsigned short)(*lit-1)?0xffcece1f:0)+0x4040F0;
WindowDrawSpriteText(g_menuWindow,0,g_titleLines[((TitleItem*)((char*)lit-4))->line],8,y,GetFont32Bold(),colour,0xc0c0c0);
} y+=40;lit+=3; }while(y<200); }

/* The menu: the mouse or up and down choose a line, OK or OK-or-shift takes it (sound 2), cancel goes back to the
   logo (sound 36); 7200 frames with nothing: TITLE_NONE. */
void TitleMenu(CGameTask* task){
int CreateTimer(...),ShowMouseCursor(...),IsButtonPressed(...),PlaySoundEffect(...),GetTimerElapsed(...),RestartTimer(...),GetCursorX(...),GetCursorY(...),GetLastCursorX(...),GetLastCursorY(...),IsInRect(...),HideMouseCursor(...);
RECT WindowGetTextRect(int);

RECT rect,temp;
TitleState* s=(TitleState*)task->data;TitleWork* w=(TitleWork*)task->data2;
switch(w->step){
case 0:s->timeout=0x1c20;g_titleTimer=CreateTimer();ShowMouseCursor();++w->step;return;
case 1:{
if(IsButtonPressed(1)){PlaySoundEffect(0x24);GetTimerElapsed(g_titleTimer,0,1);w->step=10;return;}
if(w->items[w->item].lit==1&&(IsButtonPressed(0)||IsButtonPressed(3))){GetTimerElapsed(g_titleTimer,0,1);w->step=2;return;}
int x=GetCursorX(),y=GetCursorY();
if(x!=GetLastCursorX()||y!=GetLastCursorY()){
RestartTimer(g_titleTimer);int i;
for(i=0;i<5;i++){if(w->items[i].shown){temp=WindowGetTextRect(g_menuWindow);rect.left=temp.left;rect.top=temp.top+i*40-4;rect.right=temp.right;rect.bottom=temp.top+i*40+36;if(IsInRect(x,y,rect))w->item=(unsigned char)i;}}
}
if(IsButtonPressed(6)){int i=w->item+1;if(i>=5)i=0;while(!w->items[i].shown){if(i>=5)i=0;else ++i;}w->item=(unsigned char)i;}
if(IsButtonPressed(5)){int i=w->item-1;if(i<0)i=4;while(!w->items[i].shown){if(i<0)i=4;else --i;}w->item=(unsigned char)i;}
if(w->lastItem!=w->item){RestartTimer(g_titleTimer);PlaySoundEffect(3);w->items[w->item].lit=1;w->items[w->lastItem].lit=0;DrawTitleMenu(w);}
w->lastItem=w->item;if(w->step==1&&(unsigned short)s->timeout<(unsigned)GetTimerElapsed(g_titleTimer,0,0)){GetTimerElapsed(g_titleTimer,0,1);w->step=9;}return;}
case 2:{unsigned char c=w->items[w->item].line;s->choice=c;s->step=80;PlaySoundEffect(2);return;}
case 9:HideMouseCursor();s->choice=TITLE_NONE;s->step=80;return;
case 10:HideMouseCursor();s->step=90;return;
}}

/* The opening movie's callback: at each cue's time, the lyrics' line under the movie gives way to the next
   picture. */
void ShowKaraoke(){
float MovieGetPosition();int BltSurface(...),GetUnitSetSprId(...),DrawSpriteOn(...);
RECT r;
double t=MovieGetPosition()*1000.0;
unsigned n=(unsigned)(g_karaokeCues[(g_karaokeCue+g_titleShared.song)*2]*1000)/60;
if(t>n&&g_karaokeCue<16){
++g_karaokeCue;
((int(__stdcall*)(void*,int,int,int,int))SetRect)(&r,0x21,0x151,0x260,0x1e0);
BltSurface(4,r,1,r,0);
int x=g_karaokeCues[(g_karaokeCue+g_titleShared.song)*2-1];
if(x!=0xff)DrawSpriteOn(GetUnitSetSprId(g_karaokeSprites,x),g_karaokeX[x]*2,0x180,1,1);
}
}

/* The flower wipe: each frame (every 3 more of its timer's) one more picture of hana.bin's drawn on plane 8, run by
   run; 1 when it's over. */
#pragma optimize("a", off)
int DrawHanaWipe(){

int GetSurface(...),FileOpenRead(...),FileGetSize(...),FileRead(...),FileClose(...),ColorToPixel(...),CreateTimer(...),GetTimerElapsed(...),SetPlaneEnabled(...),ClearSurface(...),SetRedraw(...);
int* surface=(int*)GetSurface(8);
unsigned desc[27];
if(g_titleShared.hanaStep==-1u){
g_titleShared.hanaPos=0;int file=FileOpenRead("sakura1\\system\\hana.bin");
if(file){int size=FileGetSize(file);g_titleShared.hana=(unsigned char*)::operator new(size+1);memset(g_titleShared.hana,255,size+1);FileRead(file,g_titleShared.hana,size);FileClose(file);g_titleShared.hanaColor=ColorToPixel(7,0xe6e6ff);g_titleShared.hanaTimer=CreateTimer();g_titleShared.hanaStep=0;return 0;}
}else{
if(g_titleShared.hanaStep>=45){if(g_titleShared.hana){::operator delete((void*)g_titleShared.hana);g_titleShared.hana=0;}GetTimerElapsed(g_titleShared.hanaTimer,0,1);}
else{
if((unsigned)GetTimerElapsed(g_titleShared.hanaTimer,0,0)>=g_titleShared.hanaStep*3){
++g_titleShared.hanaStep;SetPlaneEnabled(8,1);ClearSurface(8,1);memset(desc,0,sizeof(desc));desc[0]=108;
((IDirectDrawSurface*)surface)->Lock((LPRECT)0,(LPDDSURFACEDESC)desc,1,(HANDLE)0);
unsigned char* pixels=(unsigned char*)desc[9];
for(int y=0;y<480;y++){
int x=0;unsigned char fill=0;
if(g_titleShared.hana[g_titleShared.hanaPos]==255)break;
while(x<640){
if(g_titleShared.hana[g_titleShared.hanaPos]==255)break;
if(fill){for(int i=0;i<g_titleShared.hana[g_titleShared.hanaPos];i++)*(unsigned short*)(pixels+y*desc[4]+(x+i)*2)=(unsigned short)g_titleShared.hanaColor;fill=0;}else fill=255;
x+=g_titleShared.hana[g_titleShared.hanaPos];++g_titleShared.hanaPos;
}
}
++g_titleShared.hanaPos;
((IDirectDrawSurface*)surface)->Unlock((LPVOID)0);SetRedraw(8,1);
}
return 0;
}
}return 1;
}
#pragma optimize("", on)
