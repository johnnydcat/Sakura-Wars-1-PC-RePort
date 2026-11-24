/* 13 functions from 0x00461F00 to 0x00465570: one original object (its .data from 0x54266C, no strings; its .bss from 0x89A428).
 * The minigames' shared front screen (RunMinigameFrontScreen: the title and menu, the records, the how-to-play pages; each
 * minigame's step function runs it first, every frame) and the sprite blitters (hand-written assembly), unrelated
 * but in the same object. Minigame register 0 is the minigame (0-7), and registers 18 + 3 * game ... are its three
 * records. */
#include "common.h"

/* Its data, in the order the game has it. */
int g_helpPageTitle[12] = {8, 10, 11, 9, 3, 4, 5, 2, 6, 7, 1, 0};   /* a how-to-play page's title (image 0xA0 + this) */
int D_0054269C[12] = {15, 10, 8, 6, 3, 3, 6, 1, 6, 6, 1, 1};   /* a page's number shown on sprite 0xCE (unclear) */
int g_helpPageLines[12][10] = {                                     /* a page's lines' images (0: none) */
    {1, 9, 29, 41, 45, 0, 0, 0, 0, 0}, {1, 9, 29, 45, 0, 0, 0, 0, 0, 0}, {9, 29, 41, 45, 0, 0, 0, 0, 0, 0},
    {1, 29, 45, 0, 0, 0, 0, 0, 0, 0}, {29, 33, 0, 0, 0, 0, 0, 0, 0, 0}, {9, 33, 0, 0, 0, 0, 0, 0, 0, 0},
    {25, 37, 21, 0, 0, 0, 0, 0, 0, 0}, {5, 13, 17, 30, 42, 0, 0, 0, 0, 0}, {2, 6, 10, 0, 0, 0, 0, 0, 0, 0},
    {22, 34, 38, 0, 0, 0, 0, 0, 0, 0}, {10, 18, 26, 34, 43, 0, 0, 0, 0, 0}, {7, 15, 19, 23, 27, 31, 39, 44, 47, 48}};
int g_helpPagePicture[13] = {19, 20, 21, 22, 26, 27, 25, 29, 23, 24, 28, 30, 18};   /* a page's picture (image 300 + this) */
int g_minigameLowerIsBetter[8] = {0, 1, 0, 0, 0, 0, 1, 0};   /* per minigame: 1 if its records are times (the lower the better) */
int g_minigameFirstRecords[8][3] = {{0, 0, 0}, {1200, 1500, 1800}, {3000, 2000, 1000}, {80, 70, 60}, {20, 15, 10},
                        {300, 200, 100}, {3600, 5400, 7200}, {80, 70, 60}};   /* per minigame: its first records */
int g_minigameTitlePos[8][2] = {{0, 0}, {0, 0}, {32, 16}, {0, 0}, {0, 0}, {-8, 0}, {0, 0}, {0, 0}};   /* per title: where
                                                                                             * sprite 0xD1 goes */
int g_minigameMenuPos[8][2] = {{0, 0}, {96, 16}, {80, 16}, {96, 16}, {96, 16}, {104, 16}, {96, 16}, {96, 16}};   /* per
                                                                       * minigame: where sprite 200 goes */
int g_minigame7Titles[6] = {2, 1, 3, 6, 5, 4};   /* minigame 7's title by its register 12 (1-6) */

int D_0089A428 = 0;     /* set by the menu's item 2: a 1800-frame time limit runs (unclear) */
int D_0089A42C = 0;     /* the how-to-play page shown (in step 10006 a sprite's value: unclear) */
int g_frontResult = 0;     /* what RunMinigameFrontScreen returns */
int g_frontLoop = 0;     /* the steps' loop counter */
int g_frontStep = 0;     /* RunMinigameFrontScreen's step (-1: start again) */
int D_0089A43C = 0;       /* (nothing refers to it by its address) */
int g_frontFrameDone = 0;     /* 1: this frame's work is done */
int g_frontWait = 0;     /* frames to wait */
int g_frontTimerScroll = 0;     /* the scrolling of sprite 200's image while the time limit runs */
int g_frontTimeLeft = 0;     /* the time left, in frames */
int D_0089A450 = 0;       /* (nothing refers to it by its address) */
int D_0089A454 = 0;     /* (only cleared: unclear) */
int g_frontPlayState = 0;     /* 0: not played yet, 1: played, 2: its score recorded (MinigameRecordScore) */
int D_0089A45C = 0;     /* (only cleared: unclear) */
int g_blitColor = 0;     /* the blitters': the colour of blend mode 0x70000 */
int g_blitDestSkip = 0;     /* the destination's step from a row's last pixel to the next row's first, in bytes */
int g_blitAlpha = 0;     /* the alpha (0-256) */
int g_blitSrcSkip = 0;     /* the source's step */
int D_0089A470 = 0;       /* (nothing refers to it by its address) */
int g_blitColorKey = 0;     /* the colour key */

/* The front screen, a frame at a time (mode 2: from the start). Returns what the minigame does this frame: 0 run,
 * 1 wait (the screen is up), 2 start again (the menu's item 1, or the time is up), 3 end (item 3). The menu's items:
 * 0 play, 2 play against the time limit, 4 the records back to their first values, 5 how to play. */
int RunMinigameFrontScreen(int mode) {
int GetMinigameRegister(...),SetMinigameRegister(...),MgSetFade(...),MgGetFade(...),MgGetString(...),MgPlayVoiceFile(...),MgIsVoiceOn(...),MgCheckKey(...),MgEndVoice(...),MgSetCursorObject(...),MgSetObjectWithZ(...),MgGetSnapshotBlend(...),MgTakeKey(...),GetMinigameRecord(...),ResetMinigameRecords(...),MgFreezeBehind2(...),MgPlaySound(...),MgGetMenuSelection(...),MgCloseMenu(...),SlideMinigameTitleOut(...),ShowMinigameFrontPage(...),MgUnfreeze2(...),MgSetObjectAnime(...),MgEndBgm(...),MgEndSe(...),MgOpenMenu(...),SlideMinigameTitleIn(...),MgTestObjectFlag(...),MgGetObjectAnime(...),MgClearAll(...);
if(GetMinigameRegister(3)>1)return 0;
if(mode==2)g_frontStep=-1;
g_frontFrameDone=0;
do {
switch(g_frontStep){
case -1:    /* the start: the records set to their first values if there are none */
D_0089A45C=0;g_frontPlayState=0;g_frontResult=0;D_0089A428=0;g_frontTimerScroll=0;g_frontTimeLeft=1800;D_0089A454=0;
SetMinigameRegister(9,0);if(!GetMinigameRecord(0))ResetMinigameRecords();
case 0:case 10000:g_frontStep=10001;
case 10001:
if(g_frontResult==1){g_frontStep=10002;break;}
if(GetMinigameRegister(0)==3)g_frontTimeLeft=1800;
g_frontWait=1;g_frontStep=10003;
case 10003:    /* the minigame runs (0 returned): its time limit, the keys that stop it */
if(g_frontWait--){g_frontFrameDone=1;break;}
if(D_0089A428){
g_frontTimerScroll-=4;if(g_frontTimerScroll<0)g_frontTimerScroll=896;
MgSetObjectWithZ(200,g_frontTimerScroll-256,432,8,453,0);
if(--g_frontTimeLeft<0){g_frontStep=10004;break;}
}
if(MgGetSnapshotBlend()==256){
if(!g_frontPlayState && MgGetFade()==128)g_frontResult=1;
if(MgGetFade()==256){
if(g_frontPlayState==2)g_frontResult=1;
if(MgTakeKey(512)){if(!D_0089A428)g_frontResult=1;else g_frontTimeLeft=0;}
}}
g_frontStep=10001;break;
case 10002:
MgSetFade(256,0);
if(!GetMinigameRegister(9)){MgFreezeBehind2(128,16);g_frontStep=10005;break;}
MgSetFade(256,0);g_frontFrameDone=1;g_frontStep=10006;break;
case 10011:    /* the menu: an item chosen */
if(!MgCheckKey(1)){g_frontFrameDone=1;break;}
MgPlaySound("sakura3\\se\\system01.wav");
if(MgGetMenuSelection()==3){MgCloseMenu();g_frontStep=10012;break;}
if(MgGetMenuSelection()==1){MgCloseMenu();g_frontStep=10004;break;}
if(MgGetMenuSelection()==4){ResetMinigameRecords();g_frontStep=10010;break;}
if(MgGetMenuSelection()==2)D_0089A428=1;
if(MgGetMenuSelection()==5){g_frontStep=10013;break;}
SlideMinigameTitleOut();g_frontWait=28;g_frontStep=10014;
case 10014:    /* the title slides away, then the minigame starts */
if(g_frontWait--){g_frontFrameDone=1;break;}
MgUnfreeze2();
for(g_frontLoop=0;g_frontLoop<45;g_frontLoop++)MgSetObjectAnime(g_frontLoop+200,0);
g_frontResult=0;g_frontPlayState=1;g_frontStep=10000;break;
case 10015:
if(MgGetFade()>0)goto fade;
MgEndBgm();MgEndVoice();MgEndSe();g_frontResult=3;g_frontStep=10000;break;
case 10016:
if(MgGetFade()>0)goto fade;
MgEndVoice();MgEndSe();g_frontResult=2;g_frontStep=10000;break;
case 10013:    /* the how-to-play pages: key 1 turns the page, key 2 goes back to the menu */
D_0089A42C=0;MgCloseMenu();ShowMinigameFrontPage(-D_0089A42C);
case 10017:
g_frontWait=1;g_frontStep=10019;
case 10019:
if(g_frontWait--){g_frontFrameDone=1;break;}
if(MgTakeKey(1)){D_0089A42C=(D_0089A42C+1)%12;ShowMinigameFrontPage(-D_0089A42C);next17:g_frontStep=10017;break;}
if(MgTakeKey(2)){g_frontStep=10018;break;}
goto next17;
case 10018:
for(g_frontLoop=0;g_frontLoop<10;g_frontLoop++)MgSetObjectAnime(g_frontLoop+230,0);
MgOpenMenu(201,474);ShowMinigameFrontPage(GetMinigameRegister(0));g_frontStep=10010;break;
case 10006:
if(MgGetFade()>0)goto fade;
for(g_frontLoop=1;g_frontLoop<512;g_frontLoop++)if(MgTestObjectFlag(g_frontLoop,0x40000000))break;
if(g_frontLoop!=512)D_0089A42C=MgGetObjectAnime(g_frontLoop);
MgClearAll();MgSetObjectWithZ(210,0,0,256,479,0);MgSetFade(0,0);g_frontFrameDone=1;g_frontStep=10007;break;
case 10007:    /* fading in */
if(MgGetFade()<256){MgSetFade(MgGetFade()+8,0);g_frontFrameDone=1;break;}
MgPlayVoiceFile(MgGetString(200));g_frontStep=10008;
case 10008:
if(MgIsVoiceOn() && !MgCheckKey(1)){g_frontFrameDone=1;break;}
MgEndVoice();if(g_frontLoop!=512)MgSetCursorObject(g_frontLoop,D_0089A42C);
g_frontStep=10005;
case 10005:    /* the title slides in */
SlideMinigameTitleIn();g_frontWait=26;g_frontStep=10009;goto timer9;
case 10004:
g_frontResult=1;MgSetFade(256,0);g_frontFrameDone=1;g_frontStep=10016;break;
case 10009:timer9:
if(g_frontWait--){g_frontFrameDone=1;break;}
case 10010:g_frontFrameDone=1;g_frontStep=10011;break;
case 10012:
g_frontResult=1;MgSetFade(256,0);g_frontFrameDone=1;g_frontStep=10015;break;
fade:MgSetFade(MgGetFade()-8,0);g_frontFrameDone=1;goto result;    /* fading out */
}
}while(!g_frontFrameDone);
result:return g_frontResult;
}

/* A minigame's end, with its score: records it if it is one of the three best (not while the time limit runs). */
int MinigameRecordScore(int score)
{
  int GetMinigameRegister(...);
  int InsertMinigameRecord(...);
  int SetMinigameRegister(...);

  if (D_0089A428 != 0) {
    g_frontTimeLeft = 0;
    return 1;
  }
  if (GetMinigameRegister(3) == 1) {
    InsertMinigameRecord(score);
    g_frontPlayState = 2;
    if (GetMinigameRegister(9) == 0) {
      SetMinigameRegister(2,0);
      return 1;
    }
    SetMinigameRegister(2,1);
  }
  return 1;
}

/* Shows a page of the front screen: page > 0 the minigame's title and menu (as it stands: not played yet, played,
 * or its score recorded), page <= 0 how-to-play page -page; then the three records. */
int ShowMinigameFrontPage(int page)
{
  int MgSetObjectWithZ(...),MgSetObjectParent(...),MgSetObjectNumber(...),MgAddMenuItem(...),MgPlaySound(...),GetMinigameRegister(...),MgSetObjectAnime(...),ShowMinigameRecords(...);
  int variant,recordImage,title,i;

  variant = 0;
  recordImage = 0x1e8;
  title = page;
  if (page == 7) {
    variant = GetMinigameRegister(0xc);
    variant = variant + -1;
    if ((variant < 0) || (5 < variant)) {
      variant = 0;
    }
    title = g_minigame7Titles[variant];
  }
  i = 0;
  do {
    MgSetObjectAnime(i + 0xc9,0);
    i = i + 1;
  } while (i < 5);
  i = 0;
  do {
    MgSetObjectAnime(i + 0xd6,0);
    i = i + 1;
  } while (i < 3);
  i = 0;
  do {
    MgSetObjectAnime(i + 0xda,0);
    i = i + 1;
  } while (i < 3);
  if (page <= 0) {
    int y;
    int step;
    int x;
    page = -page;
    recordImage = 0x104;
    MgSetObjectWithZ(200,100,0x18,8,g_helpPageTitle[page] + 0xa0,0);
    MgSetObjectParent(200,0xf0);
    MgSetObjectWithZ(0xd1,0x140,0x18,8,0xb1,0);
    MgSetObjectParent(0xd1,0xf0);
    MgSetObjectWithZ(0xce,0x100,0x18,8,400,0x80);
    MgSetObjectParent(0xce,0xf0);
    MgSetObjectNumber(0xce,D_0054269C[page],2);
    MgSetObjectWithZ(0xc9,0x20,0x20,8,g_helpPagePicture[page] + 300,0);
    MgSetObjectParent(0xc9,0xf1);
    y = 0xe0;
    step = 0x30;
    for (x = 0; x < 10; x++) {
      if (g_helpPageLines[page][x] != 0) {
        y = y - 0x18;
      }
    }
    if (y < 0) {
      step = 0x26;
      y = 0x1e;
    }
    for (x = 0; x < 10; x++) {
      MgSetObjectWithZ(x+0xe6,y,0x58,8,g_helpPageLines[page][x],0);
      MgSetObjectParent(x+0xe6,0xf0);
      y = y + step;
    }
  }
  else if (g_frontPlayState == 0) {
    MgSetObjectWithZ(0xd1,g_minigameTitlePos[title][0],
                   g_minigameTitlePos[title][1],8,variant + 0x1a4,0);
    MgSetObjectParent(0xd1,0xf1);
    MgSetObjectWithZ(200,g_minigameMenuPos[page][0],
                   g_minigameMenuPos[page][1],8,0x1c6,0);
    MgSetObjectParent(200,0xf0);
    MgSetObjectWithZ(0xce,0x10,0x50,8,GetMinigameRegister(3) + 0x1dd,0);
    MgSetObjectParent(0xce,0xf0);
    MgSetObjectWithZ(0xca,0xa0,0x10,8,0x1d0,0);
    MgSetObjectParent(0xca,0xf1);
    MgAddMenuItem(0,0xca);
    MgSetObjectWithZ(0xcb,0xa0,0x30,8,0x1ca,0);
    MgSetObjectParent(0xcb,0xf1);
    MgAddMenuItem(2,0xcb);
    if (page == 4) {
      MgSetObjectWithZ(0xcc,0xa0,0x50,8,0x1d3,0);
      MgSetObjectParent(0xcc,0xf1);
      MgAddMenuItem(5,0xcc);
    }
  }
  else if (g_frontPlayState == 1) {
    MgPlaySound("sakura3\\se\\system02.wav");
    MgSetObjectWithZ(0xd1,g_minigameTitlePos[title][0],
                   g_minigameTitlePos[title][1],8,variant + 0x1a4,0);
    MgSetObjectParent(0xd1,0xf1);
    MgSetObjectWithZ(200,g_minigameMenuPos[page][0],
                   g_minigameMenuPos[page][1],8,0x1c6,0);
    MgSetObjectParent(200,0xf0);
    MgSetObjectWithZ(0xce,0x10,0x50,8,GetMinigameRegister(3) + 0x1dd,0);
    MgSetObjectParent(0xce,0xf0);
    MgSetObjectWithZ(0xca,0xa0,0x10,8,0x1cf,0);
    MgSetObjectParent(0xca,0xf1);
    MgAddMenuItem(0,0xca);
    if (GetMinigameRegister(3) == 0) {
      MgSetObjectWithZ(0xcd,0xa0,0x30,8,0x1ca,0);
      MgSetObjectParent(0xcd,0xf1);
      MgSetObjectWithZ(0xcb,0xb9,0x30,8,0x1db,0);
      MgSetObjectParent(0xcb,0xf1);
      if (page == 4) {
        MgSetObjectWithZ(0xcc,0xa0,0x50,8,0x1d3,0);
        MgSetObjectParent(0xcc,0xf1);
        MgAddMenuItem(5,0xcc);
      }
    }
    else {
      MgSetObjectWithZ(0xcb,0xa0,0x30,8,0x1cb,0);
      MgSetObjectParent(0xcb,0xf1);
      MgAddMenuItem(1,0xcb);
      if (page == 4) {
        MgSetObjectWithZ(0xcc,0xa0,0x50,8,0x1d3,0);
        MgSetObjectParent(0xcc,0xf1);
        MgAddMenuItem(5,0xcc);
        MgSetObjectWithZ(0xcd,0xa0,0x70,8,0x1cd,0);
        MgSetObjectParent(0xcd,0xf1);
        MgAddMenuItem(3,0xcd);
      }
      else {
        MgSetObjectWithZ(0xcc,0xa0,0x50,8,0x1cd,0);
        MgSetObjectParent(0xcc,0xf1);
        MgAddMenuItem(3,0xcc);
      }
    }
  }
  else {
    MgPlaySound("sakura3\\se\\system03.wav");
    MgSetObjectWithZ(0xd1,g_minigameTitlePos[title][0],
                   g_minigameTitlePos[title][1],8,variant + 0x1a4,0);
    MgSetObjectParent(0xd1,0xf1);
    MgSetObjectWithZ(200,0x90,0x10,8,0x1dc,0);
    MgSetObjectParent(200,0xf0);
    MgSetObjectWithZ(0xce,0x10,0x50,8,0x1d4,0);
    MgSetObjectParent(0xce,0xf0);
    MgSetObjectWithZ(0xcf,0x10,0x70,8,0x1d5,0);
    MgSetObjectParent(0xcf,0xf0);
    MgSetObjectWithZ(0xd0,0x10,0x90,8,0x1d6,0);
    MgSetObjectParent(0xd0,0xf0);
    MgSetObjectWithZ(0xca,0xa0,0x10,8,0x1cb,0);
    MgSetObjectParent(0xca,0xf1);
    MgAddMenuItem(1,0xca);
    MgSetObjectWithZ(0xcb,0xa0,0x30,8,0x1cd,0);
    MgSetObjectParent(0xcb,0xf1);
    MgAddMenuItem(3,0xcb);
    MgSetObjectWithZ(0xcc,0xa0,0x50,8,0x1ce,0);
    MgSetObjectParent(0xcc,0xf1);
    MgAddMenuItem(4,0xcc);
    ShowMinigameRecords();
  }
  MgSetObjectWithZ(0xd6,0x10,0x10,8,0x1e4,0);
  MgSetObjectParent(0xd6,0xf2);
  MgSetObjectWithZ(0xda,0x30,0x10,8,recordImage,0);
  MgSetObjectParent(0xda,0xf2);
  MgSetObjectWithZ(0xd7,0x10,0x30,8,0x1e6,0);
  MgSetObjectParent(0xd7,0xf2);
  MgSetObjectWithZ(0xdb,0x30,0x30,8,recordImage + 1,0);
  MgSetObjectParent(0xdb,0xf2);
  MgSetObjectWithZ(0xd8,0x10,0x50,8,0x1e7,0);
  MgSetObjectParent(0xd8,0xf2);
  MgSetObjectWithZ(0xdc,0x30,0x50,8,recordImage + 2,0);
  MgSetObjectParent(0xdc,0xf2);
  MgSetObjectWithZ(0xd9,0x10,0x70,8,0x1e3,0);
  MgSetObjectParent(0xd9,0xf2);
  MgSetObjectWithZ(0xdd,0x30,0x70,8,recordImage + 3,0);
  MgSetObjectParent(0xdd,0xf2);
  return 1;
}

/* The title slides in (its three sprites moved from off the screen), with the menu. */
int SlideMinigameTitleIn(void)
{
int MgSaveMenu(...),MgOpenMenu(...),GetMinigameRegister(...),ShowMinigameFrontPage(...),MgSetObjectWithZ(...),MgMoveObject(...),MgSetObjectFlag(...);
MgSaveMenu();
MgOpenMenu(0xc9,0x1da);
ShowMinigameFrontPage(GetMinigameRegister(0));
MgSetObjectWithZ(0xf0,0x60,-336,8,0x1c2,0);
MgSetObjectWithZ(0xf1,0x30,0x290,8,0x1c3,0);
MgSetObjectWithZ(0xf2,0x180,0x290,8,0x1c4,0);
MgMoveObject(0xf0,0x60,0x30,0x100);
MgSetObjectFlag(0xf0,0x100000,1);
MgMoveObject(0xf1,0x30,0x110,0x100);
MgSetObjectFlag(0xf1,0x100000,1);
MgMoveObject(0xf2,0x180,0x110,0x100);
MgSetObjectFlag(0xf2,0x100000,1);
return 1;
}

/* The title slides away (its three sprites off the screen), the menu closed. */
int SlideMinigameTitleOut(){int MgMoveObject(...);int MgSetObjectFlag(...);int MgCloseMenu(...);int MgRestoreMenu(...);
MgMoveObject(0xf0,0x60,-0x150,0x100);MgSetObjectFlag(0xf0,0x200000,1);
MgMoveObject(0xf1,-0x150,0x110,0x100);MgSetObjectFlag(0xf1,0x200000,1);
MgMoveObject(0xf2,0x300,0x110,0x100);MgSetObjectFlag(0xf2,0x200000,1);
MgCloseMenu();MgRestoreMenu();return 1;}

int GetMinigameRecord(int rank);

/* Shows the minigame's three records (a time or a score: MgSetObjectValue or MgSetObjectNumber). */
int ShowMinigameRecords(void)
{
  int GetMinigameRegister(...), MgSetObjectWithZ(...), MgSetObjectNumber(...), MgSetObjectValue(...), MgSetObjectParent(...);

  int game = GetMinigameRegister(0);
  int sprite = 0xd3;
  int y = 0x50;
  do {
    if (g_minigameLowerIsBetter[game] == 0) {
      MgSetObjectWithZ(sprite, 0x100, y, 8, 400, 0x80);
      MgSetObjectNumber(sprite, GetMinigameRecord(sprite - 0xd3), 5);
    } else {
      MgSetObjectWithZ(sprite, 0xa0, y, 8, 400, 0x20000);
      MgSetObjectValue(sprite, GetMinigameRecord(sprite - 0xd3));
    }
    MgSetObjectParent(sprite, 0xf0);
    y += 0x20;
    sprite++;
  } while (sprite - 0xd3 < 3);
  return 1;
}

/* Puts a score among the minigame's three records if it beats one (the lower the better for times), the ones below
 * moving down. */
int InsertMinigameRecord(int score){int GetMinigameRegister(...);int SetMinigameRegister(...);int game=GetMinigameRegister(0);int reg=game*3+18;int n;
if(g_minigameLowerIsBetter[game]==0){for(n=3;n;n--,reg++){if(score>GetMinigameRegister(reg)){int old=GetMinigameRegister(reg);SetMinigameRegister(reg,score);score=old;}}return 1;}
for(n=3;n;n--,reg++){if(score<GetMinigameRegister(reg)){int old=GetMinigameRegister(reg);SetMinigameRegister(reg,score);score=old;}}return 1;}

/* The minigame's record rank (0-2). */
int GetMinigameRecord(int rank)
{
  int GetMinigameRegister(...);

  return GetMinigameRegister(rank + (GetMinigameRegister(0) + 6) * 3);
}

/* The minigame's records set to their first values, and shown. */
int ResetMinigameRecords(void)
{
  int GetMinigameRegister(...);
  int SetMinigameRegister(...);
  int ShowMinigameRecords(...);
  int game = GetMinigameRegister(0);
  int rank;
  for (rank = 0; rank < 3; rank++)
    SetMinigameRegister(game * 3 + 0x12 + rank, g_minigameFirstRecords[game][rank]);
  ShowMinigameRecords();
  return 1;
}

/* A sprite blitter (hand-written assembly in the game; its code as an __asm body): copies a width x height
 * rectangle of 16-bit 5-6-5 pixels from src to dest, with a colour key: its pixels are left out, blending as mode says (BlendPixels chooses
 * among the four by the screen's format and the key). Its parameters, on the stack: +0x08 dest, +0x0C destPitch,
 * +0x10 destX, +0x14 destY, +0x18 width, +0x1C height, +0x20 src, +0x24 srcPitch, +0x28 srcX, +0x2C srcY, +0x30
 * the width again, +0x34 the height again (never read), +0x38 alpha (0-256), +0x3C mode, +0x40 colorKey, +0x44 color.
 * The modes (as the code reads; the names are descriptions): 0 alpha blend (src * alpha + dest * (256 - alpha);
 * 128 halves each), 0x10000 add src * alpha to dest (saturated), 0x20000 src * alpha alone, 0x30000 src brightened
 * by alpha in all three channels, 0x40000/0x50000/0x60000 the same in red/green/blue only, 0x70000 src blended
 * with color by alpha, 0x80000 dest halved under src's pixels (a shadow; nothing if alpha is 128), 0x90000 src's
 * pixels copied in a checkerboard (every other one, a row's first one alternating). */
__declspec(naked) void BlitKeyed565()
{
__asm {
  push ebp
  mov ebp, esp
  push ecx
  push ebx
  push esi
  push edi
  mov eax, dword ptr [ebp + 0x38]   ; alpha
  and eax, 0xffff
  mov dword ptr [g_blitAlpha], eax
  mov ecx, dword ptr [ebp + 0x40]   ; colorKey
  and ecx, 0xffff
  mov dword ptr [g_blitColorKey], ecx
  mov edx, dword ptr [ebp + 0x44]   ; color
  and edx, 0xffff
  mov dword ptr [g_blitColor], edx
  mov eax, dword ptr [ebp + 0x30]   ; width (again)
  shl eax, 1
  mov ecx, dword ptr [ebp + 0x24]   ; srcPitch
  sub ecx, eax
  mov dword ptr [g_blitSrcSkip], ecx
  mov edx, dword ptr [ebp + 0x18]   ; width
  shl edx, 1
  mov eax, dword ptr [ebp + 0xc]   ; destPitch
  sub eax, edx
  mov dword ptr [g_blitDestSkip], eax
  mov ecx, dword ptr [ebp + 0x28]   ; srcX
  mov edx, dword ptr [ebp + 0x20]   ; src
  lea eax, [edx + ecx*2]
  mov ecx, dword ptr [ebp + 0x24]   ; srcPitch
  imul ecx, dword ptr [ebp + 0x2c]   ; srcY
  add eax, ecx
  mov dword ptr [ebp + 0x20], eax   ; src
  mov edx, dword ptr [ebp + 0x10]   ; destX
  mov eax, dword ptr [ebp + 8]   ; dest
  lea ecx, [eax + edx*2]
  mov edx, dword ptr [ebp + 0xc]   ; destPitch
  imul edx, dword ptr [ebp + 0x14]   ; destY
  add ecx, edx
  mov dword ptr [ebp + 8], ecx   ; dest
  mov eax, dword ptr [ebp + 0x3c]   ; mode
  mov dword ptr [ebp - 4], eax   ; mode
  cmp dword ptr [ebp - 4], 0x50000   ; mode
  jg L4632f4
  cmp dword ptr [ebp - 4], 0x50000   ; mode
  je L463804
  cmp dword ptr [ebp - 4], 0x20000   ; mode
  jg L4632d5
  cmp dword ptr [ebp - 4], 0x20000   ; mode
  je L4634de
  cmp dword ptr [ebp - 4], 0   ; mode
  je L463972
  cmp dword ptr [ebp - 4], 0x10000   ; mode
  je L46333b
  jmp L463b27
L4632d5:
  cmp dword ptr [ebp - 4], 0x30000   ; mode
  je L4635c5
  cmp dword ptr [ebp - 4], 0x40000   ; mode
  je L46377f
  jmp L463b27
L4632f4:
  cmp dword ptr [ebp - 4], 0x80000   ; mode
  jg L463329
  cmp dword ptr [ebp - 4], 0x80000   ; mode
  je L463aca
  cmp dword ptr [ebp - 4], 0x60000   ; mode
  je L463889
  cmp dword ptr [ebp - 4], 0x70000   ; mode
  je L463695
  jmp L463b27
L463329:
  cmp dword ptr [ebp - 4], 0x90000   ; mode
  je L46390b
  jmp L463b27
L46333b:
  cmp dword ptr [g_blitAlpha], 0x100
  je L46342b
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L46336a:
  push ebx
  push edx
L46336c:
  mov ax, word ptr [esi]
  cmp ax, cx
  je L4633fd
  push ecx
  push edx
  push edi
  mov dx, word ptr [edi]
  mov edi, eax
  shl edx, 8
  mov ecx, edx
  and eax, 0xf800
  imul eax, ebp
  and eax, 0xf80000
  and ecx, 0xf80000
  add eax, ecx
  cmp eax, 0xf80000
  jbe L4633a6
  mov eax, 0xf80000
L4633a6:
  mov ebx, eax
  mov eax, edi
  mov ecx, edx
  and eax, 0x7e0
  imul eax, ebp
  and eax, 0x7e000
  and ecx, 0x7e000
  add eax, ecx
  cmp eax, 0x7e000
  jbe L4633cd
  mov eax, 0x7e000
L4633cd:
  or ebx, eax
  mov eax, edi
  mov ecx, edx
  and eax, 0x1f
  imul eax, ebp
  and eax, 0x1f00
  and ecx, 0x1f00
  add eax, ecx
  cmp eax, 0x1f00
  jbe L4633f2
  mov eax, 0x1f00
L4633f2:
  or ebx, eax
  shr ebx, 8
  pop edi
  mov word ptr [edi], bx
  pop edx
  pop ecx
L4633fd:
  add esi, 2
  add edi, 2
  dec edx
  jne L46336c
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L46336a
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L4634d9
L46342b:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L46344a:
  push ebx
  push edx
L46344c:
  mov ax, word ptr [esi]
  cmp ax, cx
  je L4634b4
  push ecx
  push edx
  mov dx, word ptr [edi]
  mov ecx, edx
  and eax, 0xf800
  and ecx, 0xf800
  add eax, ecx
  cmp eax, 0xf800
  jbe L463474
  mov eax, 0xf800
L463474:
  mov ebx, eax
  mov ax, word ptr [esi]
  mov ecx, edx
  and eax, 0x7e0
  and ecx, 0x7e0
  add eax, ecx
  cmp eax, 0x7e0
  jbe L463494
  mov eax, 0x7e0
L463494:
  or ebx, eax
  mov ax, word ptr [esi]
  mov ecx, edx
  and eax, 0x1f
  and ecx, 0x1f
  add eax, ecx
  cmp eax, 0x1f
  jbe L4634ad
  mov eax, 0x1f
L4634ad:
  or ebx, eax
  mov word ptr [edi], bx
  pop edx
  pop ecx
L4634b4:
  add esi, 2
  add edi, 2
  dec edx
  jne L46344c
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L46344a
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
L4634d9:
  jmp L463b27
L4634de:
  cmp dword ptr [g_blitAlpha], 0x80
  je L463572
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L46350d:
  push ebx
  push edx
L46350f:
  mov ax, word ptr [esi]
  cmp ax, cx
  je L46354f
  push ecx
  mov ebx, eax
  mov ecx, eax
  and eax, 0xf800
  and ebx, 0x7e0
  and ecx, 0x1f
  imul eax, ebp
  imul ebx, ebp
  imul ecx, ebp
  and eax, 0xf80000
  and ebx, 0x7e000
  and ecx, 0x1f00
  or eax, ebx
  or eax, ecx
  shr eax, 8
  mov word ptr [edi], ax
  pop ecx
L46354f:
  add esi, 2
  add edi, 2
  dec edx
  jne L46350f
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L46350d
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L4635c0
L463572:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
L46358b:
  mov ebp, edx
L46358d:
  mov ax, word ptr [esi]
  cmp ax, cx
  je L46359f
  shr eax, 1
  and eax, 0x7bef
  mov word ptr [edi], ax
L46359f:
  add esi, 2
  add edi, 2
  dec edx
  jne L46358d
  mov edx, ebp
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L46358b
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
L4635c0:
  jmp L463b27
L4635c5:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L4635e4:
  push ebx
  push edx
L4635e6:
  mov ax, word ptr [esi]
  cmp ax, cx
  je L463667
  push ecx
  push edx
  shl eax, 8
  mov edx, eax
  and eax, 0x1f00
  mov ecx, ebp
  imul ecx, ecx, 0x1f
  and ecx, 0x1f00
  add eax, ecx
  cmp eax, 0x1f00
  jbe L463613
  mov eax, 0x1f00
L463613:
  mov ebx, eax
  mov eax, edx
  and eax, 0x7e000
  mov ecx, ebp
  imul ecx, ecx, 0x7e0
  and ecx, 0x7e000
  add eax, ecx
  cmp eax, 0x7e000
  jbe L463638
  mov eax, 0x7e000
L463638:
  or ebx, eax
  mov eax, edx
  and eax, 0xf80000
  mov ecx, ebp
  imul ecx, ecx, 0xf800
  and ecx, 0xf80000
  add eax, ecx
  cmp eax, 0xf80000
  jbe L46365d
  mov eax, 0xf80000
L46365d:
  or ebx, eax
  shr ebx, 8
  mov word ptr [edi], bx
  pop edx
  pop ecx
L463667:
  add esi, 2
  add edi, 2
  dec edx
  jne L4635e6
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L4635e4
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L463b27
L463695:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov eax, dword ptr [g_blitColor]
  mov ebp, dword ptr [g_blitAlpha]
  shl eax, 0x10
  or ebp, eax
L4636be:
  push ebx
  push edx
L4636c0:
  mov ax, word ptr [esi]
  cmp ax, cx
  je L463751
  push ecx
  mov bx, ax
  mov cx, ax
  and eax, 0xf800
  and ebx, 0x7e0
  and ecx, 0x1f
  imul eax, ebp
  imul ebx, ebp
  imul ecx, ebp
  and eax, 0xf80000
  and ebx, 0x7e000
  and ecx, 0x1f00
  or ecx, eax
  or ecx, ebx
  push ecx
  neg bp
  add bp, 0x100
  mov eax, ebp
  shr eax, 0x10
  mov bx, ax
  mov cx, ax
  and eax, 0xf800
  and ebx, 0x7e0
  and ecx, 0x1f
  imul eax, ebp
  imul ebx, ebp
  imul ecx, ebp
  and eax, 0xf80000
  and ebx, 0x7e000
  and ecx, 0x1f00
  or ecx, eax
  or ecx, ebx
  pop eax
  add eax, ecx
  shr eax, 8
  mov word ptr [edi], ax
  neg bp
  add bp, 0x100
  pop ecx
L463751:
  add esi, 2
  add edi, 2
  dec edx
  jne L4636c0
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L4636be
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L463b27
L46377f:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L46379e:
  push ebx
  push edx
L4637a0:
  mov ax, word ptr [esi]
  cmp ax, cx
  je L4637de
  push ecx
  mov ebx, eax
  and ebx, 0x7ff
  shl eax, 8
  and eax, 0xf80000
  mov ecx, ebp
  imul ecx, ecx, 0xf800
  and ecx, 0xf80000
  add eax, ecx
  cmp eax, 0xf80000
  jbe L4637d5
  mov eax, 0xf80000
L4637d5:
  shr eax, 8
  or eax, ebx
  mov word ptr [edi], ax
  pop ecx
L4637de:
  add esi, 2
  add edi, 2
  dec edx
  jne L4637a0
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L46379e
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L463b27
L463804:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L463823:
  push ebx
  push edx
L463825:
  mov ax, word ptr [esi]
  cmp ax, cx
  je L463863
  push ecx
  mov ebx, eax
  and ebx, 0xf81f
  shl eax, 8
  and eax, 0x7e000
  mov ecx, ebp
  imul ecx, ecx, 0x7e0
  and ecx, 0x7e000
  add eax, ecx
  cmp eax, 0x7e000
  jbe L46385a
  mov eax, 0x7e000
L46385a:
  shr eax, 8
  or eax, ebx
  mov word ptr [edi], ax
  pop ecx
L463863:
  add esi, 2
  add edi, 2
  dec edx
  jne L463825
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L463823
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L463b27
L463889:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L4638a8:
  push ebx
  push edx
L4638aa:
  mov ax, word ptr [esi]
  cmp ax, cx
  je L4638e5
  push ecx
  mov ebx, eax
  and ebx, 0xffe0
  shl eax, 8
  and eax, 0x1f00
  mov ecx, ebp
  imul ecx, ecx, 0x1f
  and ecx, 0x1f00
  add eax, ecx
  cmp eax, 0x1f00
  jbe L4638dc
  mov eax, 0x1f00
L4638dc:
  shr eax, 8
  or eax, ebx
  mov word ptr [edi], ax
  pop ecx
L4638e5:
  add esi, 2
  add edi, 2
  dec edx
  jne L4638aa
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L4638a8
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L463b27
L46390b:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
L463924:
  push edx
  mov eax, ebx
  and eax, 1
  sub edx, eax
  shl eax, 1
  add esi, eax
  add edi, eax
  mov ebp, edx
  and ebp, 1
  shl ebp, 1
  inc edx
  shr edx, 1
  je L463952
L46393e:
  mov ax, word ptr [esi]
  cmp ax, cx
  je L463949
  mov word ptr [edi], ax
L463949:
  add esi, 4
  add edi, 4
  dec edx
  jne L46393e
L463952:
  pop edx
  sub esi, ebp
  sub edi, ebp
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L463924
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L463b27
L463972:
  cmp dword ptr [g_blitAlpha], 0x80
  je L463a68
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L4639a1:
  push ebx
  push edx
L4639a3:
  mov ax, word ptr [esi]
  cmp ax, cx
  je L463a3d
  mov bx, word ptr [edi]
  cmp bx, ax
  je L463a3d
  push ecx
  push ebx
  mov bx, ax
  mov cx, ax
  and eax, 0xf800
  and ebx, 0x7e0
  and ecx, 0x1f
  imul eax, ebp
  imul ebx, ebp
  imul ecx, ebp
  and eax, 0xf80000
  and ebx, 0x7e000
  and ecx, 0x1f00
  or ecx, eax
  or ecx, ebx
  neg ebp
  add ebp, 0x100
  pop ebx
  push ecx
  mov ax, bx
  mov cx, ax
  and eax, 0xf800
  and ebx, 0x7e0
  and ecx, 0x1f
  imul eax, ebp
  imul ebx, ebp
  imul ecx, ebp
  and eax, 0xf80000
  and ebx, 0x7e000
  and ecx, 0x1f00
  or ecx, eax
  or ecx, ebx
  neg ebp
  add ebp, 0x100
  pop eax
  add eax, ecx
  shr eax, 8
  mov word ptr [edi], ax
  pop ecx
L463a3d:
  add esi, 2
  add edi, 2
  dec edx
  jne L4639a3
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L4639a1
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L463ac8
L463a68:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
L463a81:
  push ebx
  push edx
L463a83:
  mov ax, word ptr [esi]
  cmp ax, cx
  je L463aa7
  mov bx, word ptr [edi]
  cmp ax, bx
  je L463aa7
  shr eax, 1
  shr ebx, 1
  and eax, 0x7bef
  and ebx, 0x7bef
  add eax, ebx
  mov word ptr [edi], ax
L463aa7:
  add esi, 2
  add edi, 2
  dec edx
  jne L463a83
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L463a81
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
L463ac8:
  jmp L463b27
L463aca:
  cmp dword ptr [g_blitAlpha], 0x80
  je L463b27
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
L463aef:
  push ebx
  push edx
L463af1:
  mov ax, word ptr [esi]
  cmp ax, cx
  je L463b06
  mov ax, word ptr [edi]
  shr eax, 1
  and eax, 0x7bef
  mov word ptr [edi], ax
L463b06:
  add esi, 2
  add edi, 2
  dec edx
  jne L463af1
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L463aef
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
L463b27:
  pop edi
  pop esi
  pop ebx
  mov esp, ebp
  pop ebp
  ret
}
}

/* A sprite blitter (hand-written assembly in the game; its code as an __asm body): copies a width x height
 * rectangle of 16-bit 5-6-5 pixels from src to dest, without the colour key (two modes still test it), blending as mode says (BlendPixels chooses
 * among the four by the screen's format and the key). Its parameters, on the stack: +0x08 dest, +0x0C destPitch,
 * +0x10 destX, +0x14 destY, +0x18 width, +0x1C height, +0x20 src, +0x24 srcPitch, +0x28 srcX, +0x2C srcY, +0x30
 * the width again, +0x34 the height again (never read), +0x38 alpha (0-256), +0x3C mode, +0x40 colorKey, +0x44 color.
 * The modes (as the code reads; the names are descriptions): 0 alpha blend (src * alpha + dest * (256 - alpha);
 * 128 halves each), 0x10000 add src * alpha to dest (saturated), 0x20000 src * alpha alone, 0x30000 src brightened
 * by alpha in all three channels, 0x40000/0x50000/0x60000 the same in red/green/blue only, 0x70000 src blended
 * with color by alpha, 0x80000 dest halved under src's pixels (a shadow; nothing if alpha is 128), 0x90000 src's
 * pixels copied in a checkerboard (every other one, a row's first one alternating). */
__declspec(naked) void Blit565()
{
__asm {
  push ebp
  mov ebp, esp
  push ecx
  push ebx
  push esi
  push edi
  mov eax, dword ptr [ebp + 0x38]   ; alpha
  and eax, 0xffff
  mov dword ptr [g_blitAlpha], eax
  mov ecx, dword ptr [ebp + 0x40]   ; colorKey
  and ecx, 0xffff
  mov dword ptr [g_blitColorKey], ecx
  mov edx, dword ptr [ebp + 0x44]   ; color
  and edx, 0xffff
  mov dword ptr [g_blitColor], edx
  mov eax, dword ptr [ebp + 0x30]   ; width (again)
  shl eax, 1
  mov ecx, dword ptr [ebp + 0x24]   ; srcPitch
  sub ecx, eax
  mov dword ptr [g_blitSrcSkip], ecx
  mov edx, dword ptr [ebp + 0x18]   ; width
  shl edx, 1
  mov eax, dword ptr [ebp + 0xc]   ; destPitch
  sub eax, edx
  mov dword ptr [g_blitDestSkip], eax
  mov ecx, dword ptr [ebp + 0x28]   ; srcX
  mov edx, dword ptr [ebp + 0x20]   ; src
  lea eax, [edx + ecx*2]
  mov ecx, dword ptr [ebp + 0x24]   ; srcPitch
  imul ecx, dword ptr [ebp + 0x2c]   ; srcY
  add eax, ecx
  mov dword ptr [ebp + 0x20], eax   ; src
  mov edx, dword ptr [ebp + 0x10]   ; destX
  mov eax, dword ptr [ebp + 8]   ; dest
  lea ecx, [eax + edx*2]
  mov edx, dword ptr [ebp + 0xc]   ; destPitch
  imul edx, dword ptr [ebp + 0x14]   ; destY
  add ecx, edx
  mov dword ptr [ebp + 8], ecx   ; dest
  mov eax, dword ptr [ebp + 0x3c]   ; mode
  mov dword ptr [ebp - 4], eax   ; mode
  cmp dword ptr [ebp - 4], 0x50000   ; mode
  jg L463c14
  cmp dword ptr [ebp - 4], 0x50000   ; mode
  je L4640bb
  cmp dword ptr [ebp - 4], 0x20000   ; mode
  jg L463bf5
  cmp dword ptr [ebp - 4], 0x20000   ; mode
  je L463ddc
  cmp dword ptr [ebp - 4], 0   ; mode
  je L464204
  cmp dword ptr [ebp - 4], 0x10000   ; mode
  je L463c5b
  jmp L4643b7
L463bf5:
  cmp dword ptr [ebp - 4], 0x30000   ; mode
  je L463ea7
  cmp dword ptr [ebp - 4], 0x40000   ; mode
  je L464043
  jmp L4643b7
L463c14:
  cmp dword ptr [ebp - 4], 0x80000   ; mode
  jg L463c49
  cmp dword ptr [ebp - 4], 0x80000   ; mode
  je L464365
  cmp dword ptr [ebp - 4], 0x60000   ; mode
  je L464133
  cmp dword ptr [ebp - 4], 0x70000   ; mode
  je L463f6a
  jmp L4643b7
L463c49:
  cmp dword ptr [ebp - 4], 0x90000   ; mode
  je L4641a8
  jmp L4643b7
L463c5b:
  cmp dword ptr [g_blitAlpha], 0x100
  je L463d3a
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L463c84:
  push ebx
  push edx
L463c86:
  mov ax, word ptr [esi]
  push edx
  push edi
  mov dx, word ptr [edi]
  mov edi, eax
  shl edx, 8
  mov ecx, edx
  and eax, 0xf800
  imul eax, ebp
  and eax, 0xf80000
  and ecx, 0xf80000
  add eax, ecx
  cmp eax, 0xf80000
  jbe L463cb6
  mov eax, 0xf80000
L463cb6:
  mov ebx, eax
  mov eax, edi
  mov ecx, edx
  and eax, 0x7e0
  imul eax, ebp
  and eax, 0x7e000
  and ecx, 0x7e000
  add eax, ecx
  cmp eax, 0x7e000
  jbe L463cdd
  mov eax, 0x7e000
L463cdd:
  or ebx, eax
  mov eax, edi
  mov ecx, edx
  and eax, 0x1f
  imul eax, ebp
  and eax, 0x1f00
  and ecx, 0x1f00
  add eax, ecx
  cmp eax, 0x1f00
  jbe L463d02
  mov eax, 0x1f00
L463d02:
  or ebx, eax
  shr ebx, 8
  pop edi
  mov word ptr [edi], bx
  pop edx
  add esi, 2
  add edi, 2
  dec edx
  jne L463c86
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L463c84
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L463dd7
L463d3a:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L463d53:
  push ebx
  push edx
L463d55:
  mov ax, word ptr [esi]
  push edx
  mov dx, word ptr [edi]
  mov ecx, edx
  and eax, 0xf800
  and ecx, 0xf800
  add eax, ecx
  cmp eax, 0xf800
  jbe L463d77
  mov eax, 0xf800
L463d77:
  mov ebx, eax
  mov ax, word ptr [esi]
  mov ecx, edx
  and eax, 0x7e0
  and ecx, 0x7e0
  add eax, ecx
  cmp eax, 0x7e0
  jbe L463d97
  mov eax, 0x7e0
L463d97:
  or ebx, eax
  mov ax, word ptr [esi]
  mov ecx, edx
  and eax, 0x1f
  and ecx, 0x1f
  add eax, ecx
  cmp eax, 0x1f
  jbe L463db0
  mov eax, 0x1f
L463db0:
  or ebx, eax
  mov word ptr [edi], bx
  pop edx
  add esi, 2
  add edi, 2
  dec edx
  jne L463d55
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L463d53
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
L463dd7:
  jmp L4643b7
L463ddc:
  cmp dword ptr [g_blitAlpha], 0x80
  je L463e5f
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L463e01:
  push ebx
  push edx
L463e03:
  mov ax, word ptr [esi]
  mov ebx, eax
  mov ecx, eax
  and eax, 0xf800
  and ebx, 0x7e0
  and ecx, 0x1f
  imul eax, ebp
  imul ebx, ebp
  imul ecx, ebp
  and eax, 0xf80000
  and ebx, 0x7e000
  and ecx, 0x1f00
  or eax, ebx
  or eax, ecx
  shr eax, 8
  mov word ptr [edi], ax
  add esi, 2
  add edi, 2
  dec edx
  jne L463e03
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L463e01
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L463ea2
L463e5f:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
L463e72:
  mov ebp, edx
L463e74:
  mov ax, word ptr [esi]
  shr eax, 1
  and eax, 0x7bef
  mov word ptr [edi], ax
  add esi, 2
  add edi, 2
  dec edx
  jne L463e74
  mov edx, ebp
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L463e72
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
L463ea2:
  jmp L4643b7
L463ea7:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L463ec0:
  push ebx
  push edx
L463ec2:
  mov ax, word ptr [esi]
  push edx
  shl eax, 8
  mov edx, eax
  and eax, 0x1f00
  mov ecx, ebp
  imul ecx, ecx, 0x1f
  and ecx, 0x1f00
  add eax, ecx
  cmp eax, 0x1f00
  jbe L463ee9
  mov eax, 0x1f00
L463ee9:
  mov ebx, eax
  mov eax, edx
  and eax, 0x7e000
  mov ecx, ebp
  imul ecx, ecx, 0x7e0
  and ecx, 0x7e000
  add eax, ecx
  cmp eax, 0x7e000
  jbe L463f0e
  mov eax, 0x7e000
L463f0e:
  or ebx, eax
  mov eax, edx
  and eax, 0xf80000
  mov ecx, ebp
  imul ecx, ecx, 0xf800
  and ecx, 0xf80000
  add eax, ecx
  cmp eax, 0xf80000
  jbe L463f33
  mov eax, 0xf80000
L463f33:
  or ebx, eax
  shr ebx, 8
  mov word ptr [edi], bx
  pop edx
  add esi, 2
  add edi, 2
  dec edx
  jne L463ec2
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L463ec0
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L4643b7
L463f6a:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov eax, dword ptr [g_blitColor]
  mov ebp, dword ptr [g_blitAlpha]
  shl eax, 0x10
  or ebp, eax
L463f8d:
  push ebx
  push edx
L463f8f:
  mov ax, word ptr [esi]
  mov bx, ax
  mov cx, ax
  and eax, 0xf800
  and ebx, 0x7e0
  and ecx, 0x1f
  imul eax, ebp
  imul ebx, ebp
  imul ecx, ebp
  and eax, 0xf80000
  and ebx, 0x7e000
  and ecx, 0x1f00
  or ecx, eax
  or ecx, ebx
  push ecx
  neg bp
  add bp, 0x100
  mov eax, ebp
  shr eax, 0x10
  mov bx, ax
  mov cx, ax
  and eax, 0xf800
  and ebx, 0x7e0
  and ecx, 0x1f
  imul eax, ebp
  imul ebx, ebp
  imul ecx, ebp
  and eax, 0xf80000
  and ebx, 0x7e000
  and ecx, 0x1f00
  or ecx, eax
  or ecx, ebx
  pop eax
  add eax, ecx
  shr eax, 8
  mov word ptr [edi], ax
  neg bp
  add bp, 0x100
  add esi, 2
  add edi, 2
  dec edx
  jne L463f8f
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L463f8d
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L4643b7
L464043:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L46405c:
  push ebx
  push edx
L46405e:
  mov ax, word ptr [esi]
  mov ebx, eax
  and ebx, 0x7ff
  shl eax, 8
  and eax, 0xf80000
  mov ecx, ebp
  imul ecx, ecx, 0xf800
  and ecx, 0xf80000
  add eax, ecx
  cmp eax, 0xf80000
  jbe L46408d
  mov eax, 0xf80000
L46408d:
  shr eax, 8
  or eax, ebx
  mov word ptr [edi], ax
  add esi, 2
  add edi, 2
  dec edx
  jne L46405e
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L46405c
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L4643b7
L4640bb:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L4640d4:
  push ebx
  push edx
L4640d6:
  mov ax, word ptr [esi]
  mov ebx, eax
  and ebx, 0xf81f
  shl eax, 8
  and eax, 0x7e000
  mov ecx, ebp
  imul ecx, ecx, 0x7e0
  and ecx, 0x7e000
  add eax, ecx
  cmp eax, 0x7e000
  jbe L464105
  mov eax, 0x7e000
L464105:
  shr eax, 8
  or eax, ebx
  mov word ptr [edi], ax
  add esi, 2
  add edi, 2
  dec edx
  jne L4640d6
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L4640d4
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L4643b7
L464133:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L46414c:
  push ebx
  push edx
L46414e:
  mov ax, word ptr [esi]
  mov ebx, eax
  and ebx, 0xffe0
  shl eax, 8
  and eax, 0x1f00
  mov ecx, ebp
  imul ecx, ecx, 0x1f
  and ecx, 0x1f00
  add eax, ecx
  cmp eax, 0x1f00
  jbe L46417a
  mov eax, 0x1f00
L46417a:
  shr eax, 8
  or eax, ebx
  mov word ptr [edi], ax
  add esi, 2
  add edi, 2
  dec edx
  jne L46414e
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L46414c
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L4643b7
L4641a8:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
L4641bb:
  push edx
  mov eax, ebx
  and eax, 1
  sub edx, eax
  shl eax, 1
  add esi, eax
  add edi, eax
  mov ebp, edx
  and ebp, 1
  shl ebp, 1
  inc edx
  shr edx, 1
  je L4641e4
L4641d5:
  mov ax, word ptr [esi]
  mov word ptr [edi], ax
  add esi, 4
  add edi, 4
  dec edx
  jne L4641d5
L4641e4:
  pop edx
  sub esi, ebp
  sub edi, ebp
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L4641bb
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L4643b7
L464204:
  cmp dword ptr [g_blitAlpha], 0x80
  je L4642fe
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L464233:
  push ebx
  push edx
L464235:
  mov ax, word ptr [esi]
  cmp ax, cx
  jne L464245
  mov word ptr [edi], ax
  jmp L4642d3
L464245:
  mov bx, word ptr [edi]
  cmp bx, ax
  je L4642d3
  push ecx
  push ebx
  mov bx, ax
  mov cx, ax
  and eax, 0xf800
  and ebx, 0x7e0
  and ecx, 0x1f
  imul eax, ebp
  imul ebx, ebp
  imul ecx, ebp
  and eax, 0xf80000
  and ebx, 0x7e000
  and ecx, 0x1f00
  or ecx, eax
  or ecx, ebx
  neg ebp
  add ebp, 0x100
  pop ebx
  push ecx
  mov ax, bx
  mov cx, ax
  and eax, 0xf800
  and ebx, 0x7e0
  and ecx, 0x1f
  imul eax, ebp
  imul ebx, ebp
  imul ecx, ebp
  and eax, 0xf80000
  and ebx, 0x7e000
  and ecx, 0x1f00
  or ecx, eax
  or ecx, ebx
  neg ebp
  add ebp, 0x100
  pop eax
  add eax, ecx
  shr eax, 8
  mov word ptr [edi], ax
  pop ecx
L4642d3:
  add esi, 2
  add edi, 2
  dec edx
  jne L464235
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L464233
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L464363
L4642fe:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
L464317:
  push ebx
  push edx
L464319:
  mov ax, word ptr [esi]
  cmp ax, cx
  jne L464326
  mov word ptr [edi], ax
  jmp L464342
L464326:
  mov bx, word ptr [edi]
  cmp ax, bx
  je L464342
  shr eax, 1
  shr ebx, 1
  and eax, 0x7bef
  and ebx, 0x7bef
  add eax, ebx
  mov word ptr [edi], ax
L464342:
  add esi, 2
  add edi, 2
  dec edx
  jne L464319
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L464317
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
L464363:
  jmp L4643b7
L464365:
  cmp dword ptr [g_blitAlpha], 0x80
  je L4643b7
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
L464384:
  push ebx
  push edx
L464386:
  mov ax, word ptr [esi]
  mov ax, word ptr [edi]
  shr eax, 1
  and eax, 0x7bef
  mov word ptr [edi], ax
  add esi, 2
  add edi, 2
  dec edx
  jne L464386
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L464384
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
L4643b7:
  pop edi
  pop esi
  pop ebx
  mov esp, ebp
  pop ebp
  ret
}
}

/* A sprite blitter (hand-written assembly in the game; its code as an __asm body): copies a width x height
 * rectangle of 16-bit 5-5-5 pixels from src to dest, with a colour key: its pixels are left out, blending as mode says (BlendPixels chooses
 * among the four by the screen's format and the key). Its parameters, on the stack: +0x08 dest, +0x0C destPitch,
 * +0x10 destX, +0x14 destY, +0x18 width, +0x1C height, +0x20 src, +0x24 srcPitch, +0x28 srcX, +0x2C srcY, +0x30
 * the width again, +0x34 the height again (never read), +0x38 alpha (0-256), +0x3C mode, +0x40 colorKey, +0x44 color.
 * The modes (as the code reads; the names are descriptions): 0 alpha blend (src * alpha + dest * (256 - alpha);
 * 128 halves each), 0x10000 add src * alpha to dest (saturated), 0x20000 src * alpha alone, 0x30000 src brightened
 * by alpha in all three channels, 0x40000/0x50000/0x60000 the same in red/green/blue only, 0x70000 src blended
 * with color by alpha, 0x80000 dest halved under src's pixels (a shadow; nothing if alpha is 128), 0x90000 src's
 * pixels copied in a checkerboard (every other one, a row's first one alternating). */
__declspec(naked) void BlitKeyed555()
{
__asm {
  push ebp
  mov ebp, esp
  push ecx
  push ebx
  push esi
  push edi
  mov eax, dword ptr [ebp + 0x38]   ; alpha
  and eax, 0xffff
  mov dword ptr [g_blitAlpha], eax
  mov ecx, dword ptr [ebp + 0x40]   ; colorKey
  and ecx, 0xffff
  mov dword ptr [g_blitColorKey], ecx
  mov edx, dword ptr [ebp + 0x44]   ; color
  and edx, 0xffff
  mov dword ptr [g_blitColor], edx
  mov eax, dword ptr [ebp + 0x30]   ; width (again)
  shl eax, 1
  mov ecx, dword ptr [ebp + 0x24]   ; srcPitch
  sub ecx, eax
  mov dword ptr [g_blitSrcSkip], ecx
  mov edx, dword ptr [ebp + 0x18]   ; width
  shl edx, 1
  mov eax, dword ptr [ebp + 0xc]   ; destPitch
  sub eax, edx
  mov dword ptr [g_blitDestSkip], eax
  mov ecx, dword ptr [ebp + 0x28]   ; srcX
  mov edx, dword ptr [ebp + 0x20]   ; src
  lea eax, [edx + ecx*2]
  mov ecx, dword ptr [ebp + 0x24]   ; srcPitch
  imul ecx, dword ptr [ebp + 0x2c]   ; srcY
  add eax, ecx
  mov dword ptr [ebp + 0x20], eax   ; src
  mov edx, dword ptr [ebp + 0x10]   ; destX
  mov eax, dword ptr [ebp + 8]   ; dest
  lea ecx, [eax + edx*2]
  mov edx, dword ptr [ebp + 0xc]   ; destPitch
  imul edx, dword ptr [ebp + 0x14]   ; destY
  add ecx, edx
  mov dword ptr [ebp + 8], ecx   ; dest
  mov eax, dword ptr [ebp + 0x3c]   ; mode
  mov dword ptr [ebp - 4], eax   ; mode
  cmp dword ptr [ebp - 4], 0x50000   ; mode
  jg L4644a4
  cmp dword ptr [ebp - 4], 0x50000   ; mode
  je L4649b4
  cmp dword ptr [ebp - 4], 0x20000   ; mode
  jg L464485
  cmp dword ptr [ebp - 4], 0x20000   ; mode
  je L46468e
  cmp dword ptr [ebp - 4], 0   ; mode
  je L464b22
  cmp dword ptr [ebp - 4], 0x10000   ; mode
  je L4644eb
  jmp L464cd7
L464485:
  cmp dword ptr [ebp - 4], 0x30000   ; mode
  je L464775
  cmp dword ptr [ebp - 4], 0x40000   ; mode
  je L46492f
  jmp L464cd7
L4644a4:
  cmp dword ptr [ebp - 4], 0x80000   ; mode
  jg L4644d9
  cmp dword ptr [ebp - 4], 0x80000   ; mode
  je L464c7a
  cmp dword ptr [ebp - 4], 0x60000   ; mode
  je L464a39
  cmp dword ptr [ebp - 4], 0x70000   ; mode
  je L464845
  jmp L464cd7
L4644d9:
  cmp dword ptr [ebp - 4], 0x90000   ; mode
  je L464abb
  jmp L464cd7
L4644eb:
  cmp dword ptr [g_blitAlpha], 0x100
  je L4645db
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L46451a:
  push ebx
  push edx
L46451c:
  mov ax, word ptr [esi]
  cmp ax, cx
  je L4645ad
  push ecx
  push edx
  push edi
  mov dx, word ptr [edi]
  mov edi, eax
  shl edx, 8
  mov ecx, edx
  and eax, 0x7c00
  imul eax, ebp
  and eax, 0x7c0000
  and ecx, 0x7c0000
  add eax, ecx
  cmp eax, 0x7c0000
  jbe L464556
  mov eax, 0x7c0000
L464556:
  mov ebx, eax
  mov eax, edi
  mov ecx, edx
  and eax, 0x3e0
  imul eax, ebp
  and eax, 0x3e000
  and ecx, 0x3e000
  add eax, ecx
  cmp eax, 0x3e000
  jbe L46457d
  mov eax, 0x3e000
L46457d:
  or ebx, eax
  mov eax, edi
  mov ecx, edx
  and eax, 0x1f
  imul eax, ebp
  and eax, 0x1f00
  and ecx, 0x1f00
  add eax, ecx
  cmp eax, 0x1f00
  jbe L4645a2
  mov eax, 0x1f00
L4645a2:
  or ebx, eax
  shr ebx, 8
  pop edi
  mov word ptr [edi], bx
  pop edx
  pop ecx
L4645ad:
  add esi, 2
  add edi, 2
  dec edx
  jne L46451c
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L46451a
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L464689
L4645db:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L4645fa:
  push ebx
  push edx
L4645fc:
  mov ax, word ptr [esi]
  cmp ax, cx
  je L464664
  push ecx
  push edx
  mov dx, word ptr [edi]
  mov ecx, edx
  and eax, 0x7c00
  and ecx, 0x7c00
  add eax, ecx
  cmp eax, 0x7c00
  jbe L464624
  mov eax, 0x7c00
L464624:
  mov ebx, eax
  mov ax, word ptr [esi]
  mov ecx, edx
  and eax, 0x3e0
  and ecx, 0x3e0
  add eax, ecx
  cmp eax, 0x3e0
  jbe L464644
  mov eax, 0x3e0
L464644:
  or ebx, eax
  mov ax, word ptr [esi]
  mov ecx, edx
  and eax, 0x1f
  and ecx, 0x1f
  add eax, ecx
  cmp eax, 0x1f
  jbe L46465d
  mov eax, 0x1f
L46465d:
  or ebx, eax
  mov word ptr [edi], bx
  pop edx
  pop ecx
L464664:
  add esi, 2
  add edi, 2
  dec edx
  jne L4645fc
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L4645fa
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
L464689:
  jmp L464cd7
L46468e:
  cmp dword ptr [g_blitAlpha], 0x80
  je L464722
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L4646bd:
  push ebx
  push edx
L4646bf:
  mov ax, word ptr [esi]
  cmp ax, cx
  je L4646ff
  push ecx
  mov ebx, eax
  mov ecx, eax
  and eax, 0x7c00
  and ebx, 0x3e0
  and ecx, 0x1f
  imul eax, ebp
  imul ebx, ebp
  imul ecx, ebp
  and eax, 0x7c0000
  and ebx, 0x3e000
  and ecx, 0x1f00
  or eax, ebx
  or eax, ecx
  shr eax, 8
  mov word ptr [edi], ax
  pop ecx
L4646ff:
  add esi, 2
  add edi, 2
  dec edx
  jne L4646bf
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L4646bd
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L464770
L464722:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
L46473b:
  mov ebp, edx
L46473d:
  mov ax, word ptr [esi]
  cmp ax, cx
  je L46474f
  shr eax, 1
  and eax, 0x3def
  mov word ptr [edi], ax
L46474f:
  add esi, 2
  add edi, 2
  dec edx
  jne L46473d
  mov edx, ebp
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L46473b
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
L464770:
  jmp L464cd7
L464775:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L464794:
  push ebx
  push edx
L464796:
  mov ax, word ptr [esi]
  cmp ax, cx
  je L464817
  push ecx
  push edx
  shl eax, 8
  mov edx, eax
  and eax, 0x1f00
  mov ecx, ebp
  imul ecx, ecx, 0x1f
  and ecx, 0x1f00
  add eax, ecx
  cmp eax, 0x1f00
  jbe L4647c3
  mov eax, 0x1f00
L4647c3:
  mov ebx, eax
  mov eax, edx
  and eax, 0x3e000
  mov ecx, ebp
  imul ecx, ecx, 0x3e0
  and ecx, 0x3e000
  add eax, ecx
  cmp eax, 0x3e000
  jbe L4647e8
  mov eax, 0x3e000
L4647e8:
  or ebx, eax
  mov eax, edx
  and eax, 0x7c0000
  mov ecx, ebp
  imul ecx, ecx, 0x7c00
  and ecx, 0x7c0000
  add eax, ecx
  cmp eax, 0x7c0000
  jbe L46480d
  mov eax, 0x7c0000
L46480d:
  or ebx, eax
  shr ebx, 8
  mov word ptr [edi], bx
  pop edx
  pop ecx
L464817:
  add esi, 2
  add edi, 2
  dec edx
  jne L464796
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L464794
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L464cd7
L464845:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov eax, dword ptr [g_blitColor]
  mov ebp, dword ptr [g_blitAlpha]
  shl eax, 0x10
  or ebp, eax
L46486e:
  push ebx
  push edx
L464870:
  mov ax, word ptr [esi]
  cmp ax, cx
  je L464901
  push ecx
  mov bx, ax
  mov cx, ax
  and eax, 0x7c00
  and ebx, 0x3e0
  and ecx, 0x1f
  imul eax, ebp
  imul ebx, ebp
  imul ecx, ebp
  and eax, 0x7c0000
  and ebx, 0x3e000
  and ecx, 0x1f00
  or ecx, eax
  or ecx, ebx
  push ecx
  neg bp
  add bp, 0x100
  mov eax, ebp
  shr eax, 0x10
  mov bx, ax
  mov cx, ax
  and eax, 0x7c00
  and ebx, 0x3e0
  and ecx, 0x1f
  imul eax, ebp
  imul ebx, ebp
  imul ecx, ebp
  and eax, 0x7c0000
  and ebx, 0x3e000
  and ecx, 0x1f00
  or ecx, eax
  or ecx, ebx
  pop eax
  add eax, ecx
  shr eax, 8
  mov word ptr [edi], ax
  neg bp
  add bp, 0x100
  pop ecx
L464901:
  add esi, 2
  add edi, 2
  dec edx
  jne L464870
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L46486e
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L464cd7
L46492f:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L46494e:
  push ebx
  push edx
L464950:
  mov ax, word ptr [esi]
  cmp ax, cx
  je L46498e
  push ecx
  mov ebx, eax
  and ebx, 0x3ff
  shl eax, 8
  and eax, 0x7c0000
  mov ecx, ebp
  imul ecx, ecx, 0x7c00
  and ecx, 0x7c0000
  add eax, ecx
  cmp eax, 0x7c0000
  jbe L464985
  mov eax, 0x7c0000
L464985:
  shr eax, 8
  or eax, ebx
  mov word ptr [edi], ax
  pop ecx
L46498e:
  add esi, 2
  add edi, 2
  dec edx
  jne L464950
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L46494e
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L464cd7
L4649b4:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L4649d3:
  push ebx
  push edx
L4649d5:
  mov ax, word ptr [esi]
  cmp ax, cx
  je L464a13
  push ecx
  mov ebx, eax
  and ebx, 0x7c1f
  shl eax, 8
  and eax, 0x3e000
  mov ecx, ebp
  imul ecx, ecx, 0x3e0
  and ecx, 0x3e000
  add eax, ecx
  cmp eax, 0x3e000
  jbe L464a0a
  mov eax, 0x3e000
L464a0a:
  shr eax, 8
  or eax, ebx
  mov word ptr [edi], ax
  pop ecx
L464a13:
  add esi, 2
  add edi, 2
  dec edx
  jne L4649d5
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L4649d3
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L464cd7
L464a39:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L464a58:
  push ebx
  push edx
L464a5a:
  mov ax, word ptr [esi]
  cmp ax, cx
  je L464a95
  push ecx
  mov ebx, eax
  and ebx, 0x7fe0
  shl eax, 8
  and eax, 0x1f00
  mov ecx, ebp
  imul ecx, ecx, 0x1f
  and ecx, 0x1f00
  add eax, ecx
  cmp eax, 0x1f00
  jbe L464a8c
  mov eax, 0x1f00
L464a8c:
  shr eax, 8
  or eax, ebx
  mov word ptr [edi], ax
  pop ecx
L464a95:
  add esi, 2
  add edi, 2
  dec edx
  jne L464a5a
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L464a58
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L464cd7
L464abb:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
L464ad4:
  push edx
  mov eax, ebx
  and eax, 1
  sub edx, eax
  shl eax, 1
  add esi, eax
  add edi, eax
  mov ebp, edx
  and ebp, 1
  shl ebp, 1
  inc edx
  shr edx, 1
  je L464b02
L464aee:
  mov ax, word ptr [esi]
  cmp ax, cx
  je L464af9
  mov word ptr [edi], ax
L464af9:
  add esi, 4
  add edi, 4
  dec edx
  jne L464aee
L464b02:
  pop edx
  sub esi, ebp
  sub edi, ebp
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L464ad4
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L464cd7
L464b22:
  cmp dword ptr [g_blitAlpha], 0x80
  je L464c18
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L464b51:
  push ebx
  push edx
L464b53:
  mov ax, word ptr [esi]
  cmp ax, cx
  je L464bed
  mov bx, word ptr [edi]
  cmp bx, ax
  je L464bed
  push ecx
  push ebx
  mov bx, ax
  mov cx, ax
  and eax, 0x7c00
  and ebx, 0x3e0
  and ecx, 0x1f
  imul eax, ebp
  imul ebx, ebp
  imul ecx, ebp
  and eax, 0x7c0000
  and ebx, 0x3e000
  and ecx, 0x1f00
  or ecx, eax
  or ecx, ebx
  neg ebp
  add ebp, 0x100
  pop ebx
  push ecx
  mov ax, bx
  mov cx, ax
  and eax, 0x7c00
  and ebx, 0x3e0
  and ecx, 0x1f
  imul eax, ebp
  imul ebx, ebp
  imul ecx, ebp
  and eax, 0x7c0000
  and ebx, 0x3e000
  and ecx, 0x1f00
  or ecx, eax
  or ecx, ebx
  neg ebp
  add ebp, 0x100
  pop eax
  add eax, ecx
  shr eax, 8
  mov word ptr [edi], ax
  pop ecx
L464bed:
  add esi, 2
  add edi, 2
  dec edx
  jne L464b53
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L464b51
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L464c78
L464c18:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
L464c31:
  push ebx
  push edx
L464c33:
  mov ax, word ptr [esi]
  cmp ax, cx
  je L464c57
  mov bx, word ptr [edi]
  cmp ax, bx
  je L464c57
  shr eax, 1
  shr ebx, 1
  and eax, 0x3def
  and ebx, 0x3def
  add eax, ebx
  mov word ptr [edi], ax
L464c57:
  add esi, 2
  add edi, 2
  dec edx
  jne L464c33
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L464c31
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
L464c78:
  jmp L464cd7
L464c7a:
  cmp dword ptr [g_blitAlpha], 0x80
  je L464cd7
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
L464c9f:
  push ebx
  push edx
L464ca1:
  mov ax, word ptr [esi]
  cmp ax, cx
  je L464cb6
  mov ax, word ptr [edi]
  shr eax, 1
  and eax, 0x3def
  mov word ptr [edi], ax
L464cb6:
  add esi, 2
  add edi, 2
  dec edx
  jne L464ca1
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L464c9f
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
L464cd7:
  pop edi
  pop esi
  pop ebx
  mov esp, ebp
  pop ebp
  ret
}
}

/* A sprite blitter (hand-written assembly in the game; its code as an __asm body): copies a width x height
 * rectangle of 16-bit 5-5-5 pixels from src to dest, without the colour key (two modes still test it), blending as mode says (BlendPixels chooses
 * among the four by the screen's format and the key). Its parameters, on the stack: +0x08 dest, +0x0C destPitch,
 * +0x10 destX, +0x14 destY, +0x18 width, +0x1C height, +0x20 src, +0x24 srcPitch, +0x28 srcX, +0x2C srcY, +0x30
 * the width again, +0x34 the height again (never read), +0x38 alpha (0-256), +0x3C mode, +0x40 colorKey, +0x44 color.
 * The modes (as the code reads; the names are descriptions): 0 alpha blend (src * alpha + dest * (256 - alpha);
 * 128 halves each), 0x10000 add src * alpha to dest (saturated), 0x20000 src * alpha alone, 0x30000 src brightened
 * by alpha in all three channels, 0x40000/0x50000/0x60000 the same in red/green/blue only, 0x70000 src blended
 * with color by alpha, 0x80000 dest halved under src's pixels (a shadow; nothing if alpha is 128), 0x90000 src's
 * pixels copied in a checkerboard (every other one, a row's first one alternating). */
__declspec(naked) void Blit555()
{
__asm {
  push ebp
  mov ebp, esp
  push ecx
  push ebx
  push esi
  push edi
  mov eax, dword ptr [ebp + 0x38]   ; alpha
  and eax, 0xffff
  mov dword ptr [g_blitAlpha], eax
  mov ecx, dword ptr [ebp + 0x40]   ; colorKey
  and ecx, 0xffff
  mov dword ptr [g_blitColorKey], ecx
  mov edx, dword ptr [ebp + 0x44]   ; color
  and edx, 0xffff
  mov dword ptr [g_blitColor], edx
  mov eax, dword ptr [ebp + 0x30]   ; width (again)
  shl eax, 1
  mov ecx, dword ptr [ebp + 0x24]   ; srcPitch
  sub ecx, eax
  mov dword ptr [g_blitSrcSkip], ecx
  mov edx, dword ptr [ebp + 0x18]   ; width
  shl edx, 1
  mov eax, dword ptr [ebp + 0xc]   ; destPitch
  sub eax, edx
  mov dword ptr [g_blitDestSkip], eax
  mov ecx, dword ptr [ebp + 0x28]   ; srcX
  mov edx, dword ptr [ebp + 0x20]   ; src
  lea eax, [edx + ecx*2]
  mov ecx, dword ptr [ebp + 0x24]   ; srcPitch
  imul ecx, dword ptr [ebp + 0x2c]   ; srcY
  add eax, ecx
  mov dword ptr [ebp + 0x20], eax   ; src
  mov edx, dword ptr [ebp + 0x10]   ; destX
  mov eax, dword ptr [ebp + 8]   ; dest
  lea ecx, [eax + edx*2]
  mov edx, dword ptr [ebp + 0xc]   ; destPitch
  imul edx, dword ptr [ebp + 0x14]   ; destY
  add ecx, edx
  mov dword ptr [ebp + 8], ecx   ; dest
  mov eax, dword ptr [ebp + 0x3c]   ; mode
  mov dword ptr [ebp - 4], eax   ; mode
  cmp dword ptr [ebp - 4], 0x50000   ; mode
  jg L464dc4
  cmp dword ptr [ebp - 4], 0x50000   ; mode
  je L46526b
  cmp dword ptr [ebp - 4], 0x20000   ; mode
  jg L464da5
  cmp dword ptr [ebp - 4], 0x20000   ; mode
  je L464f8c
  cmp dword ptr [ebp - 4], 0   ; mode
  je L4653b4
  cmp dword ptr [ebp - 4], 0x10000   ; mode
  je L464e0b
  jmp L465567
L464da5:
  cmp dword ptr [ebp - 4], 0x30000   ; mode
  je L465057
  cmp dword ptr [ebp - 4], 0x40000   ; mode
  je L4651f3
  jmp L465567
L464dc4:
  cmp dword ptr [ebp - 4], 0x80000   ; mode
  jg L464df9
  cmp dword ptr [ebp - 4], 0x80000   ; mode
  je L465515
  cmp dword ptr [ebp - 4], 0x60000   ; mode
  je L4652e3
  cmp dword ptr [ebp - 4], 0x70000   ; mode
  je L46511a
  jmp L465567
L464df9:
  cmp dword ptr [ebp - 4], 0x90000   ; mode
  je L465358
  jmp L465567
L464e0b:
  cmp dword ptr [g_blitAlpha], 0x100
  je L464eea
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L464e34:
  push ebx
  push edx
L464e36:
  mov ax, word ptr [esi]
  push edx
  push edi
  mov dx, word ptr [edi]
  mov edi, eax
  shl edx, 8
  mov ecx, edx
  and eax, 0x7c00
  imul eax, ebp
  and eax, 0x7c0000
  and ecx, 0x7c0000
  add eax, ecx
  cmp eax, 0x7c0000
  jbe L464e66
  mov eax, 0x7c0000
L464e66:
  mov ebx, eax
  mov eax, edi
  mov ecx, edx
  and eax, 0x3e0
  imul eax, ebp
  and eax, 0x3e000
  and ecx, 0x3e000
  add eax, ecx
  cmp eax, 0x3e000
  jbe L464e8d
  mov eax, 0x3e000
L464e8d:
  or ebx, eax
  mov eax, edi
  mov ecx, edx
  and eax, 0x1f
  imul eax, ebp
  and eax, 0x1f00
  and ecx, 0x1f00
  add eax, ecx
  cmp eax, 0x1f00
  jbe L464eb2
  mov eax, 0x1f00
L464eb2:
  or ebx, eax
  shr ebx, 8
  pop edi
  mov word ptr [edi], bx
  pop edx
  add esi, 2
  add edi, 2
  dec edx
  jne L464e36
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L464e34
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L464f87
L464eea:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L464f03:
  push ebx
  push edx
L464f05:
  mov ax, word ptr [esi]
  push edx
  mov dx, word ptr [edi]
  mov ecx, edx
  and eax, 0x7c00
  and ecx, 0x7c00
  add eax, ecx
  cmp eax, 0x7c00
  jbe L464f27
  mov eax, 0x7c00
L464f27:
  mov ebx, eax
  mov ax, word ptr [esi]
  mov ecx, edx
  and eax, 0x3e0
  and ecx, 0x3e0
  add eax, ecx
  cmp eax, 0x3e0
  jbe L464f47
  mov eax, 0x3e0
L464f47:
  or ebx, eax
  mov ax, word ptr [esi]
  mov ecx, edx
  and eax, 0x1f
  and ecx, 0x1f
  add eax, ecx
  cmp eax, 0x1f
  jbe L464f60
  mov eax, 0x1f
L464f60:
  or ebx, eax
  mov word ptr [edi], bx
  pop edx
  add esi, 2
  add edi, 2
  dec edx
  jne L464f05
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L464f03
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
L464f87:
  jmp L465567
L464f8c:
  cmp dword ptr [g_blitAlpha], 0x80
  je L46500f
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L464fb1:
  push ebx
  push edx
L464fb3:
  mov ax, word ptr [esi]
  mov ebx, eax
  mov ecx, eax
  and eax, 0x7c00
  and ebx, 0x3e0
  and ecx, 0x1f
  imul eax, ebp
  imul ebx, ebp
  imul ecx, ebp
  and eax, 0x7c0000
  and ebx, 0x3e000
  and ecx, 0x1f00
  or eax, ebx
  or eax, ecx
  shr eax, 8
  mov word ptr [edi], ax
  add esi, 2
  add edi, 2
  dec edx
  jne L464fb3
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L464fb1
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L465052
L46500f:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
L465022:
  mov ebp, edx
L465024:
  mov ax, word ptr [esi]
  shr eax, 1
  and eax, 0x3def
  mov word ptr [edi], ax
  add esi, 2
  add edi, 2
  dec edx
  jne L465024
  mov edx, ebp
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L465022
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
L465052:
  jmp L465567
L465057:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L465070:
  push ebx
  push edx
L465072:
  mov ax, word ptr [esi]
  push edx
  shl eax, 8
  mov edx, eax
  and eax, 0x1f00
  mov ecx, ebp
  imul ecx, ecx, 0x1f
  and ecx, 0x1f00
  add eax, ecx
  cmp eax, 0x1f00
  jbe L465099
  mov eax, 0x1f00
L465099:
  mov ebx, eax
  mov eax, edx
  and eax, 0x3e000
  mov ecx, ebp
  imul ecx, ecx, 0x3e0
  and ecx, 0x3e000
  add eax, ecx
  cmp eax, 0x3e000
  jbe L4650be
  mov eax, 0x3e000
L4650be:
  or ebx, eax
  mov eax, edx
  and eax, 0x7c0000
  mov ecx, ebp
  imul ecx, ecx, 0x7c00
  and ecx, 0x7c0000
  add eax, ecx
  cmp eax, 0x7c0000
  jbe L4650e3
  mov eax, 0x7c0000
L4650e3:
  or ebx, eax
  shr ebx, 8
  mov word ptr [edi], bx
  pop edx
  add esi, 2
  add edi, 2
  dec edx
  jne L465072
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L465070
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L465567
L46511a:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov eax, dword ptr [g_blitColor]
  mov ebp, dword ptr [g_blitAlpha]
  shl eax, 0x10
  or ebp, eax
L46513d:
  push ebx
  push edx
L46513f:
  mov ax, word ptr [esi]
  mov bx, ax
  mov cx, ax
  and eax, 0x7c00
  and ebx, 0x3e0
  and ecx, 0x1f
  imul eax, ebp
  imul ebx, ebp
  imul ecx, ebp
  and eax, 0x7c0000
  and ebx, 0x3e000
  and ecx, 0x1f00
  or ecx, eax
  or ecx, ebx
  push ecx
  neg bp
  add bp, 0x100
  mov eax, ebp
  shr eax, 0x10
  mov bx, ax
  mov cx, ax
  and eax, 0x7c00
  and ebx, 0x3e0
  and ecx, 0x1f
  imul eax, ebp
  imul ebx, ebp
  imul ecx, ebp
  and eax, 0x7c0000
  and ebx, 0x3e000
  and ecx, 0x1f00
  or ecx, eax
  or ecx, ebx
  pop eax
  add eax, ecx
  shr eax, 8
  mov word ptr [edi], ax
  neg bp
  add bp, 0x100
  add esi, 2
  add edi, 2
  dec edx
  jne L46513f
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L46513d
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L465567
L4651f3:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L46520c:
  push ebx
  push edx
L46520e:
  mov ax, word ptr [esi]
  mov ebx, eax
  and ebx, 0x3ff
  shl eax, 8
  and eax, 0x7c0000
  mov ecx, ebp
  imul ecx, ecx, 0x7c00
  and ecx, 0x7c0000
  add eax, ecx
  cmp eax, 0x7c0000
  jbe L46523d
  mov eax, 0x7c0000
L46523d:
  shr eax, 8
  or eax, ebx
  mov word ptr [edi], ax
  add esi, 2
  add edi, 2
  dec edx
  jne L46520e
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L46520c
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L465567
L46526b:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L465284:
  push ebx
  push edx
L465286:
  mov ax, word ptr [esi]
  mov ebx, eax
  and ebx, 0x7c1f
  shl eax, 8
  and eax, 0x3e000
  mov ecx, ebp
  imul ecx, ecx, 0x3e0
  and ecx, 0x3e000
  add eax, ecx
  cmp eax, 0x3e000
  jbe L4652b5
  mov eax, 0x3e000
L4652b5:
  shr eax, 8
  or eax, ebx
  mov word ptr [edi], ax
  add esi, 2
  add edi, 2
  dec edx
  jne L465286
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L465284
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L465567
L4652e3:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L4652fc:
  push ebx
  push edx
L4652fe:
  mov ax, word ptr [esi]
  mov ebx, eax
  and ebx, 0x7fe0
  shl eax, 8
  and eax, 0x1f00
  mov ecx, ebp
  imul ecx, ecx, 0x1f
  and ecx, 0x1f00
  add eax, ecx
  cmp eax, 0x1f00
  jbe L46532a
  mov eax, 0x1f00
L46532a:
  shr eax, 8
  or eax, ebx
  mov word ptr [edi], ax
  add esi, 2
  add edi, 2
  dec edx
  jne L4652fe
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L4652fc
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L465567
L465358:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
L46536b:
  push edx
  mov eax, ebx
  and eax, 1
  sub edx, eax
  shl eax, 1
  add esi, eax
  add edi, eax
  mov ebp, edx
  and ebp, 1
  shl ebp, 1
  inc edx
  shr edx, 1
  je L465394
L465385:
  mov ax, word ptr [esi]
  mov word ptr [edi], ax
  add esi, 4
  add edi, 4
  dec edx
  jne L465385
L465394:
  pop edx
  sub esi, ebp
  sub edi, ebp
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L46536b
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L465567
L4653b4:
  cmp dword ptr [g_blitAlpha], 0x80
  je L4654ae
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
  mov ebp, dword ptr [g_blitAlpha]
L4653e3:
  push ebx
  push edx
L4653e5:
  mov ax, word ptr [esi]
  cmp ax, cx
  jne L4653f5
  mov word ptr [edi], ax
  jmp L465483
L4653f5:
  mov bx, word ptr [edi]
  cmp bx, ax
  je L465483
  push ecx
  push ebx
  mov bx, ax
  mov cx, ax
  and eax, 0x7c00
  and ebx, 0x3e0
  and ecx, 0x1f
  imul eax, ebp
  imul ebx, ebp
  imul ecx, ebp
  and eax, 0x7c0000
  and ebx, 0x3e000
  and ecx, 0x1f00
  or ecx, eax
  or ecx, ebx
  neg ebp
  add ebp, 0x100
  pop ebx
  push ecx
  mov ax, bx
  mov cx, ax
  and eax, 0x7c00
  and ebx, 0x3e0
  and ecx, 0x1f
  imul eax, ebp
  imul ebx, ebp
  imul ecx, ebp
  and eax, 0x7c0000
  and ebx, 0x3e000
  and ecx, 0x1f00
  or ecx, eax
  or ecx, ebx
  neg ebp
  add ebp, 0x100
  pop eax
  add eax, ecx
  shr eax, 8
  mov word ptr [edi], ax
  pop ecx
L465483:
  add esi, 2
  add edi, 2
  dec edx
  jne L4653e5
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L4653e3
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
  jmp L465513
L4654ae:
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov ecx, dword ptr [g_blitColorKey]
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
L4654c7:
  push ebx
  push edx
L4654c9:
  mov ax, word ptr [esi]
  cmp ax, cx
  jne L4654d6
  mov word ptr [edi], ax
  jmp L4654f2
L4654d6:
  mov bx, word ptr [edi]
  cmp ax, bx
  je L4654f2
  shr eax, 1
  shr ebx, 1
  and eax, 0x3def
  and ebx, 0x3def
  add eax, ebx
  mov word ptr [edi], ax
L4654f2:
  add esi, 2
  add edi, 2
  dec edx
  jne L4654c9
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L4654c7
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
L465513:
  jmp L465567
L465515:
  cmp dword ptr [g_blitAlpha], 0x80
  je L465567
  push eax
  push ebx
  push ecx
  push edx
  push esi
  push edi
  push ebp
  mov ebx, dword ptr [ebp + 0x1c]   ; height
  mov edx, dword ptr [ebp + 0x18]   ; width
  mov esi, dword ptr [ebp + 0x20]   ; src
  mov edi, dword ptr [ebp + 8]   ; dest
L465534:
  push ebx
  push edx
L465536:
  mov ax, word ptr [esi]
  mov ax, word ptr [edi]
  shr eax, 1
  and eax, 0x3def
  mov word ptr [edi], ax
  add esi, 2
  add edi, 2
  dec edx
  jne L465536
  pop edx
  pop ebx
  add esi, dword ptr [g_blitSrcSkip]
  add edi, dword ptr [g_blitDestSkip]
  dec ebx
  jne L465534
  pop ebp
  pop edi
  pop esi
  pop edx
  pop ecx
  pop ebx
  pop eax
L465567:
  pop edi
  pop esi
  pop ebx
  mov esp, ebp
  pop ebp
  ret
}
}
