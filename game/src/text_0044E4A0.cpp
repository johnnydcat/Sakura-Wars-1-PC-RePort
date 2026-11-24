/* 1 function from 0x0044E4A0 to 0x0044FAA0: mg_koi, the koi-koi minigame's procedure. */
#include "common.h"
#include "minigame.h"

/* mg_koi's data, in the order the game has it (.data from 0x53DA74: its tables, the sound effects' names, then
   its strings; .bss from 0x675304). */
/* Three settings the player turns on and off (minigame register 5: their bits). */
int g_koiOptions[3] = {1,0,0};
int g_koiGames[7] = {9,10,4,11,12,13,14};   /* the minigames it starts (MgCallMinigame): mg_airis, mg_kanna, mg_hana, ... (the first three in turn as demos) */
int D_0053DA9C[8] = {15,1,4,6,2,5,0,3};
int D_0053DABC[7] = {5,1,3,4,2,0,6};
/* The menu's six cards' animations (+3: the card's back as it turns). */
int g_koiMenuCards[6] = {1,41,9,45,29,33};
int D_0053DAF0[12] = {0,1,2,3,7,8,4,10,5,6,9,11};
int D_0053DB20[24] = {12,13,14,15,16,16,15,17,15,15,17,17,-96,-96,-64,-64,-64,-64,-64,-64,-64,-64,-64,-64};
/* The cards of each scoring set (yaku) the rules' pages show (0: none), and the sets' names' images. */
int g_koiYakuCards[13][5] = {
  {1,9,29,41,45},
  {1,9,29,45,0},
  {9,29,41,45,0},
  {1,29,45,0,0},
  {29,33,0,0,0},
  {9,33,0,0,0},
  {25,37,21,0,0},
  {5,13,17,30,42},
  {2,6,10,0,0},
  {22,34,38,0,0},
  {10,18,26,34,43},
  {7,15,19,23,27},
  {0,0,0,0,0}
};
int D_0053DC84[5] = {31,39,44,47,48};
int g_koiYakuNames[13] = {19,20,21,22,26,27,25,29,23,24,28,30,18};
int D_0053DCCC[3] = {2,0,1};
int g_koiCardYaw = -1;      /* the chosen card's turn (0..255; -1 not turning) */
char *g_koiSounds[6] = {"sakura3\\se\\system00.wav", "sakura3\\se\\system01.wav", "sakura3\\se\\system02.wav", "sakura3\\se\\system03.wav", "sakura3\\se\\hana10.wav", 0};
int g_koiCounter = 0;       /* the steps' loop counter, the fade, the demo's wait */
int g_koiDemo = 0;          /* the demo (g_koiGames) played next */
int g_koiRowX = 0;          /* where a set's cards are shown */
int D_00675310 = 0;         /* (cleared at the start, never read: unclear) */
int g_koiReturnStep = 0;    /* the step to go on with when a called minigame returns */
int g_koiPageNext = 0;      /* the step after the rules' page */
int g_koiYield = 0;
int g_koiCardAnime = 0;     /* the animation the turning card gets half way (0: done) */
int D_00675324 = 0; /* (nothing refers to it by its address) */
int g_koiStep = 0;
int g_koiChoice = 0;        /* the menu's selection */
int g_koiRowY = 0;
int g_koiTimer = 0;         /* a step's wait, in frames */

/* mg_koi's procedure: a title with demos of three games in turn, then a menu of cards: the games, the
   rules' pages, the settings (g_koiOptions). */
int MgKoiProc(int mode)
{
  int MgSetSoundList(...);
  int MgCheckKey(...);
  int  MgEndBgm(...), EndMinigame(...);
  int i;

  if (mode == 2) g_koiStep = -1;
  g_koiYield = 0;
  while (!g_koiYield) {
    switch (g_koiStep) {
    case -1:
      D_00675310 = 0;
      MgSetCursorObject(199, 0x1ef);
      MgSetSoundList(g_koiSounds);
      g_koiStep = 0;
    case 0:
      g_koiCardYaw = -1;
      if (GetMinigameRegister(1)) { g_koiStep = g_koiReturnStep; break; }
      g_koiOptions[0] = 1;
      g_koiOptions[1] = 0;
      g_koiOptions[2] = 0;
      g_koiDemo = 0;
      g_koiStep = 10000;
    case 10000:
      g_koiDemo = g_koiDemo % 3;
      MgSetObjectWithZ(1, 0, 0, 0x300, 0x37, 0);
      MgPlayBgm("sakura1\\bgm\\sm01.wav");
      MgSetFade(0, 0);
      g_koiStep = 10001;
      g_koiYield = 1;
      break;
    case 10001:
      if (MgGetFade() < 0x100) { MgSetFade(MgGetFade() + 8, 0); g_koiYield = 1; break; }
      MgSetObjectWithZ(3, 0x88, 0xe0, 0x100, 0xfa, 0);
      g_koiCounter = 0;
      g_koiStep = 10002;
    case 10002:
      if (g_koiCounter >= 900) { g_koiStep = 10003; break; }
      if (MgTakeKey(1)) { g_koiStep = 10004; break; }
      g_koiTimer = 1;
      g_koiStep = 10005;
    case 10005:
      if (g_koiTimer--) { g_koiYield = 1; break; }
      g_koiCounter++;
      g_koiStep = 10002;
      break;
    case 10003:
      MgSetFade(0x100, 0);
      g_koiStep = 10006;
      g_koiYield = 1;
      break;
    case 10004:
      MgSetObjectAnime(3, 0);
      g_koiCounter = 0x100;
      g_koiStep = 10008;
    step_10008:
      MgSetFade(g_koiCounter, 0);
      g_koiTimer = 1;
      g_koiStep = 10010;
    case 10010:
      if (g_koiTimer--) { g_koiYield = 1; break; }
      g_koiCounter -= 8;
      g_koiStep = 10008;
      break;
    case 10006:
      if (MgGetFade() > 0) { MgSetFade(MgGetFade() - 8, 0); g_koiYield = 1; break; }
      SetMinigameRegister(8, 0x708);
      SetMinigameRegister(4, g_koiDemo * 2 + 8);
      g_koiReturnStep = 10007;
      MgCallMinigame(g_koiGames[g_koiDemo], 4);
      g_koiYield = 1;
      break;
    case 10007:
      g_koiDemo = (g_koiDemo + 1) % 3;
      g_koiStep = 10000;
      break;
    case 10008:
      if (g_koiCounter < 0x80) { g_koiStep = 10009; break; }
      goto step_10008;
    case 10009:
      MgSetFade(0x100, 0);
      MgFreezeBehind(0x80, 0x300);
      g_koiStep = 10011;
    case 10011:
      SetMinigameRegister(5, g_koiOptions[0] + g_koiOptions[1] * 2 + g_koiOptions[2] * 4);
      MgSetObjectWithZ(2, 0, 0x1e0, 0x200, 0, 0);
      if (GetMinigameRegister(0x11) == 0) {
        MgSetObjectWithZ(0x11, 0, 0x10, 0x200, 0x3d, 0);
      } else {
        MgSetObjectWithZ(0x11, 0, 0x10, 0x200, 0x3e, 0);
      }
      MgSetObjectParent(0x11, 2);
      MgSetObjectWithZ(0x32, 0x40, 0x30, 0x200, 0x3c, 0);
      MgSetObjectParent(0x32, 2);
      MgOpenMenu(0x31, 0x38);
      for (g_koiCounter = 0; g_koiCounter < 6; g_koiCounter++) {
        MgSetHitBox(g_koiCounter + 0x1e, (g_koiCounter & 1) * 0x100 + 0x40, (g_koiCounter / 2) * 0x60 + 0x30, 0x200, 0x100, 0x60);
        MgSetObjectParent(g_koiCounter + 0x1e, 2);
        if (g_koiCounter != 5 || GetMinigameRegister(0x11))
          MgAddMenuItem(g_koiCounter, g_koiCounter + 0x1e);
        MgSetObjectWithZ(g_koiCounter + 0xb, (g_koiCounter & 1) * 0x100 + 0x58, (g_koiCounter / 2) * 0x60 + 0x38, 0x200, g_koiMenuCards[g_koiCounter], 0);
        MgSetObjectParent(g_koiCounter + 0xb, 2);
      }
      MgSetObjectWithZ(10, 0x50, 0x158, 0x200, 0x33, 0x10);
      MgSetObjectParent(10, 2);
      MgSetObjectRoll(10, 0);
      g_koiCardYaw = 0;
      MgSetMenuLocked(1);
      MgMoveObject(2, 0, 0, 0x100);
      MgSetObjectFlag(2, 0x100000, 1);
      g_koiStep = 10012;
    case 10012:
      if (MgIsObjectMoving(2) == 0) {
        MgSetMenuLocked(0);
        g_koiStep = 10013;
      }
      g_koiYield = 1;
      break;
    case 10013:
      if (!MgCheckKey(1)) { g_koiYield = 1; break; }
      MgSetMenuLocked(1);
      MgPlaySound("sakura3\\se\\system01.wav");
      g_koiChoice = MgGetMenuSelection();
      g_koiCardAnime = g_koiMenuCards[g_koiChoice] + 3;
    case 10014:
      if (g_koiCardAnime == 0 && g_koiCardYaw == 0) { g_koiStep = 10015; break; }
      g_koiTimer = 1;
      g_koiStep = 10016;
    case 10016:
      if (g_koiTimer--) { g_koiYield = 1; break; }
      g_koiStep = 10014;
      break;
    case 10015:
      g_koiCardYaw = -1;
      MgSetObjectYaw(10, 0);
      g_koiTimer = 0xf;
      g_koiStep = 10017;
    case 10017:
      if (g_koiTimer--) { g_koiYield = 1; break; }
      MgSetObjectParent(10, 0);
      MgSetObjectZ(10, 0x100);
      MgSetObjectFlag(10, 8, 1);
      MgMoveObjectZ(10, MgGetObjectX(g_koiChoice + 0xb) + 0xc0, 0x78, 0x80, 0x80);
      g_koiStep = 10018;
    case 10018:
      if (MgIsObjectMoving(10)) { g_koiYield = 1; break; }
      MgSetObjectFlag(10, 0x10, 1);
      MgSetObjectRoll(10, 0x18);
      MgMoveObjectZ(10, MgGetObjectX(g_koiChoice + 0xb) + 4, MgGetObjectY(g_koiChoice + 0xb) + 4, 0x100, 0x180);
      g_koiStep = 10019;
    case 10019:
      if (MgIsObjectMoving(10)) { g_koiYield = 1; break; }
      MgSetObjectFlag(10, 8, 0);
      MgSetObjectParent(10, 2);
      MgPlaySound("sakura3\\se\\hana10.wav");
      if (g_koiChoice == 0) { g_koiStep = 10020; break; }
      if (g_koiChoice == 1) { g_koiStep = 10021; break; }
      if (g_koiChoice == 2) { g_koiStep = 10022; break; }
      MgMoveObject(2, 0, 0x1e0, 0x100);
      MgSetObjectFlag(2, 0x200000, 1);
      g_koiStep = 10023;
    case 10023:
      if (MgIsObjectMoving(2)) { g_koiYield = 1; break; }
      MgCloseMenu();
      for (g_koiCounter = 0; g_koiCounter < 0x3c; g_koiCounter++)
        MgSetObjectAnime(g_koiCounter + 10, 0);
      if (g_koiChoice == 3) { g_koiStep = 10024; break; }
      if (g_koiChoice == 4) { g_koiStep = 10025; break; }
      if (g_koiChoice == 5) { g_koiStep = 10026; break; }
      g_koiStep = 10021;
    case 10021:
      MgSetFade(0x100, 0);
      g_koiStep = 10027;
      g_koiYield = 1;
      break;
    case 10022:
      g_koiDemo = 2;
      MgSetFade(0x100, 0);
      g_koiStep = 10035;
      g_koiYield = 1;
      break;
    case 10020:
      MgSetFade(0x100, 0);
      g_koiStep = 10037;
      g_koiYield = 1;
      break;
    case 10024:
      MgOpenMenu(0x31, 0x3b);
      for (g_koiCounter = 0; g_koiCounter < 0xc; g_koiCounter++) {
        MgSetObjectWithZ(g_koiCounter + 10, 0x30, (g_koiCounter - 0x1d) * 0x20, 0x200, D_0053DAF0[g_koiCounter] + 200, 0);
        MgSetObjectParent(g_koiCounter + 10, 2);
        MgSetObjectWithZ(g_koiCounter + 0x1e, g_koiMenuCards[g_koiCounter + 0x1e] + 0x110, (g_koiCounter - 0x1d) * 0x20, 0x200, D_0053DB20[g_koiCounter] + 200, 0);
        MgSetObjectParent(g_koiCounter + 0x1e, 2);
        MgSetObjectWithZ(g_koiCounter + 0x32, 0x20, (g_koiCounter - 0x1d) * 0x20, 0x200, 0xef, 0);
        MgSetObjectParent(g_koiCounter + 0x32, 2);
        MgAddMenuItem(g_koiCounter, g_koiCounter + 0x32);
      }
      MgSetObjectWithZ(g_koiCounter + 10, 0x30, (g_koiCounter - 0x1d) * 0x20, 0x200, 0xda, 0);
      MgSetObjectParent(g_koiCounter + 10, 2);
      MgSetObjectWithZ(g_koiCounter + 0x32, 0x20, (g_koiCounter - 0x1d) * 0x20, 0x200, 0xef, 0);
      MgSetObjectParent(g_koiCounter + 0x32, 2);
      MgAddMenuItem(g_koiCounter, g_koiCounter + 0x32);
      MgSetObjectWithZ(0x3f, 0x140, -0x380, 0x200, 0xed, 0);
      MgSetObjectParent(0x3f, 2);
      MgSetObjectWithZ(0x40, 0x140, -0x2a0, 0x200, 0xee, 0);
      MgSetObjectParent(0x40, 2);
      g_koiCounter = -1;
      g_koiStep = 10029;
      g_koiPageNext = 10028;
      break;
    case 10028:
      MgSetMenuLocked(1);
      MgMoveObject(2, 0, 0x3c0, 0x100);
      MgSetObjectFlag(2, 0x100000, 1);
      g_koiStep = 10030;
    case 10030:
      if (MgIsObjectMoving(2)) { g_koiYield = 1; break; }
      MgSetMenuLocked(0);
    case 10031:
      g_koiTimer = 1;
      g_koiStep = 10032;
    case 10032:
      if (g_koiTimer--) { g_koiYield = 1; break; }
      g_koiStep = 10029;
      g_koiPageNext = 10033;
      break;
    case 10033:
      if (MgTakeKey(1) != 1 || MgGetMenuSelection() != 0xc) { g_koiStep = 10031; break; }
      MgSetMenuLocked(1);
      MgMoveObject(2, 0, 0x1e0, 0x100);
      MgSetObjectFlag(2, 0x200000, 1);
      g_koiStep = 10034;
    case 10034:
      if (MgIsObjectMoving(2)) { g_koiYield = 1; break; }
      MgCloseMenu();
      for (g_koiCounter = 0; g_koiCounter < 0x3c; g_koiCounter++)
        MgSetObjectAnime(g_koiCounter + 10, 0);
      g_koiStep = 10011;
      break;
    case 10029:
      g_koiChoice = MgGetMenuSelection();
      if (g_koiChoice == g_koiCounter) { g_koiStep = g_koiPageNext; break; }
      g_koiRowX = 0x1d0;
      g_koiRowY = -0x348;
      for (i = 0; i < 5; i++)
        if (g_koiYakuCards[g_koiChoice][i]) g_koiRowX -= 0x18;
      if (g_koiChoice == 0xb) g_koiRowY = -0x370;
      for (g_koiCounter = 0; g_koiCounter < 5; g_koiCounter++) {
        MgSetObjectWithZ(g_koiCounter + 0x18, g_koiCounter * 0x30 + g_koiRowX, g_koiRowY, 0x200, g_koiYakuCards[g_koiChoice][g_koiCounter], 0);
        MgSetObjectParent(g_koiCounter + 0x18, 2);
        if (g_koiChoice == 0xb) {
          MgSetObjectWithZ(g_koiCounter + 0x2c, g_koiCounter * 0x30 + g_koiRowX, g_koiRowY + 0x50, 0x200, D_0053DC84[g_koiCounter], 0);
          MgSetObjectParent(g_koiCounter + 0x2c, 2);
        } else {
          MgSetObjectAnime(g_koiCounter + 0x2c, 0);
        }
      }
      g_koiCounter = MgGetMenuSelection();
      MgSetObjectWithZ(0x1d, 0x150, -0x290, 0x200, g_koiYakuNames[g_koiChoice] + 200, 0);
      MgSetObjectParent(0x1d, 2);
      g_koiStep = g_koiPageNext;
      break;
    case 10039:
      if (GetMinigameRegister(1) == 2) { g_koiStep = 10000; break; }
      g_koiDemo++;
      if (g_koiDemo < 8) { g_koiStep = 10038; break; }
      SetMinigameRegister(0x11, 1);
      g_koiStep = 10000;
      break;
    case 10026:
      g_koiChoice = 0;
      MgOpenMenu(0x31, 0);
      MgSetObjectWithZ(8, 0, 0, 0, 0x3a, 0x40);
      for (g_koiCounter = 0; g_koiCounter < 8; g_koiCounter++) {
        MgSetObjectWithZ(g_koiCounter + 10, (g_koiCounter & 3) * 0x90 + 0x20, (g_koiCounter / 4) * 0xc0 - 0x390, 0x200, D_0053DA9C[g_koiCounter] * 4 + 100, 0);
        MgSetObjectParent(g_koiCounter + 10, 2);
        MgAddMenuItem(g_koiCounter, g_koiCounter + 10);
        if (g_koiCounter != g_koiChoice) MgSetObjectLink(g_koiCounter + 10, 8);
      }
      MgSetObjectAnime(10, 0x8e);
      MgSetMenuLocked(1);
      MgMoveObject(2, 0, 0x3c0, 0x100);
      MgSetObjectFlag(2, 0x100000, 1);
      g_koiStep = 10040;
    case 10040:
      if (MgIsObjectMoving(2)) { g_koiYield = 1; break; }
      MgSetMenuLocked(0);
      g_koiStep = 10041;
    case 10041:
      if (g_koiChoice != MgGetMenuSelection()) {
        g_koiChoice = MgGetMenuSelection();
        for (g_koiCounter = 0; g_koiCounter < 8; g_koiCounter++) {
          if (g_koiCounter == g_koiChoice) {
            MgSetObjectLink(g_koiCounter + 10, 0);
            if (g_koiCounter > 0) MgSetObjectAnime(g_koiCounter + 10, D_0053DA9C[g_koiCounter] * 4 + 0x65);
          } else {
            MgSetObjectLink(g_koiCounter + 10, 8);
            if (g_koiCounter > 0) MgSetObjectAnime(g_koiCounter + 10, D_0053DA9C[g_koiCounter] * 4 + 100);
          }
        }
      }
      if (MgTakeKey(1)) { g_koiStep = 10042; break; }
      g_koiTimer = 1;
      g_koiStep = 10043;
    case 10043:
      if (g_koiTimer--) { g_koiYield = 1; break; }
      g_koiStep = 10041;
      break;
    case 10036:
    case 10048:
      g_koiStep = 10000;
      break;
    case 10042:
      if (g_koiChoice != 0) { g_koiStep = 10044; break; }
      MgSetMenuLocked(1);
      MgMoveObject(2, 0, 0x1e0, 0x100);
      MgSetObjectFlag(2, 0x200000, 1);
      g_koiStep = 10045;
    case 10045:
      if (MgIsObjectMoving(2)) { g_koiYield = 1; break; }
      MgCloseMenu();
      for (g_koiCounter = 0; g_koiCounter < 0x3c; g_koiCounter++)
        MgSetObjectAnime(g_koiCounter + 10, 0);
      g_koiStep = 10011;
      break;
    case 10051:
      if (!MgCheckKey(1)) { g_koiYield = 1; break; }
      g_koiCounter = MgGetMenuSelection();
      if (g_koiCounter < 3) {
        g_koiOptions[g_koiCounter] ^= 1;
        MgPlaySound("sakura3\\se\\system01.wav");
      }
      if (g_koiCounter < 9) { g_koiStep = 10050; break; }
      MgSetMenuLocked(1);
      MgMoveObject(2, 0, 0x1e0, 0x100);
      MgSetObjectFlag(2, 0x200000, 1);
      g_koiStep = 10052;
    case 10052:
      if (MgIsObjectMoving(2)) { g_koiYield = 1; break; }
      MgCloseMenu();
      for (g_koiCounter = 0; g_koiCounter < 0x3c; g_koiCounter++)
        MgSetObjectAnime(g_koiCounter + 10, 0);
      g_koiStep = 10011;
      break;
    case 10027:
      if (MgGetFade() > 0) { MgSetFade(MgGetFade() - 8, 0); g_koiYield = 1; break; }
      MgEndBgm();
      EndMinigame();
      g_koiYield = 1;
      break;
    case 10035:
      if (MgGetFade() > 0) { MgSetFade(MgGetFade() - 8, 0); g_koiYield = 1; break; }
      SetMinigameRegister(4, g_koiDemo * 2 + 8);
      g_koiReturnStep = 10036;
      MgCallMinigame(g_koiGames[g_koiDemo], 3);
      g_koiYield = 1;
      break;
    case 10037:
      if (MgGetFade() > 0) { MgSetFade(MgGetFade() - 8, 0); g_koiYield = 1; break; }
      g_koiDemo = 0;
      SetMinigameRegister(6, 5);
      g_koiStep = 10038;
    case 10038:
      SetMinigameRegister(7, D_0053DABC[g_koiDemo]);
      SetMinigameRegister(4, g_koiDemo * 2 + 8);
      SetMinigameRegister(10, 0);
      if (g_koiDemo == 7) SetMinigameRegister(4, 1);
      g_koiReturnStep = 10039;
      MgCallMinigame(g_koiGames[g_koiDemo], 2);
      g_koiYield = 1;
      break;
    case 10044:
      MgPlaySound("sakura3\\se\\system01.wav");
      g_koiDemo = g_koiChoice - 1;
      for (g_koiCounter = 1; g_koiCounter < 8; g_koiCounter++) {
        if (g_koiCounter == g_koiChoice) MgSetObjectAnime(g_koiCounter + 10, D_0053DA9C[g_koiCounter] * 4 + 0x66);
        else MgSetObjectAnime(g_koiCounter + 10, D_0053DA9C[g_koiCounter] * 4 + 0x67);
      }
      g_koiTimer = 0x3c;
      g_koiStep = 10046;
    case 10046:
      if (g_koiTimer--) { g_koiYield = 1; break; }
      MgSetFade(0x100, 0);
      g_koiStep = 10047;
      g_koiYield = 1;
      break;
    case 10047:
      if (MgGetFade() > 0) { MgSetFade(MgGetFade() - 8, 0); g_koiYield = 1; break; }
      SetMinigameRegister(6, -1);
      SetMinigameRegister(7, D_0053DABC[g_koiDemo]);
      SetMinigameRegister(4, g_koiDemo * 2 + 8);
      g_koiReturnStep = 10048;
      MgCallMinigame(g_koiGames[g_koiDemo], 2);
      g_koiYield = 1;
      break;
    case 10025:
      MgOpenMenu(0x31, 0x39);
      for (g_koiCounter = 0; g_koiCounter < 3; g_koiCounter++) {
        MgSetObjectWithZ(g_koiCounter + 10, 0x50, g_koiCounter * 0x40 - 0x368, 0x200, D_0053DCCC[g_koiCounter] + 0x46, 0);
        MgSetObjectParent(g_koiCounter + 10, 2);
        MgSetObjectWithZ(g_koiCounter + 0xd, 0x200, g_koiCounter * 0x40 - 0x370, 0x200, 0x4c - g_koiOptions[g_koiCounter], 0);
        MgSetObjectParent(g_koiCounter + 0xd, 2);
        MgSetObjectWithZ(g_koiCounter + 0x32, 0x40, g_koiCounter * 0x40 - 0x370, 0x200, 0x4f, 0);
        MgSetObjectParent(g_koiCounter + 0x32, 2);
        MgAddMenuItem(g_koiCounter, g_koiCounter + 0x32);
      }
      g_koiCounter++;
      MgSetObjectWithZ(0x10, 0x50, g_koiCounter * 0x40 - 0x368, 0x200, 0x4a, 0);
      MgSetObjectParent(0x10, 2);
      MgSetObjectWithZ(0x38, 0x40, g_koiCounter * 0x40 - 0x370, 0x200, 0x4f, 0);
      MgSetObjectParent(0x38, 2);
      MgAddMenuItem(9, 0x38);
      MgSetMenuLocked(1);
      MgMoveObject(2, 0, 0x3c0, 0x100);
      MgSetObjectFlag(2, 0x100000, 1);
      g_koiStep = 10049;
    case 10049:
      if (MgIsObjectMoving(2)) { g_koiYield = 1; break; }
      MgSetMenuLocked(0);
      g_koiStep = 10050;
    case 10050:
      for (g_koiCounter = 0; g_koiCounter < 3; g_koiCounter++)
        MgSetObjectAnime(g_koiCounter + 0xd, 0x4c - g_koiOptions[g_koiCounter]);
      g_koiStep = 10051;
      g_koiYield = 1;
      break;
    }
  }
  if (g_koiCardYaw >= 0) {
    g_koiCardYaw = (g_koiCardYaw + 4) & 0xff;
    MgSetObjectYaw(10, g_koiCardYaw);
    if (g_koiCardYaw == 0xc0) {
      if (g_koiCardAnime == 0) {
        MgSetObjectAnime(10, 0x33);
      } else {
        MgSetObjectAnime(10, g_koiCardAnime);
        g_koiCardAnime = 0;
      }
    } else if (g_koiCardYaw == 0x40) {
      if (g_koiCardAnime == 0) {
        MgSetObjectAnime(10, 0x31);
      } else {
        MgSetObjectAnime(10, g_koiCardAnime);
        g_koiCardAnime = 0;
        g_koiCardYaw = 0xc0;
      }
    }
  }
  return 1;
}

