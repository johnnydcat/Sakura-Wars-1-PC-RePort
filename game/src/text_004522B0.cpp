/* 1 function from 0x004522B0 to 0x00453680: mg_slot, the slot machine minigame's procedure. */
#include "common.h"
#include "minigame.h"
#include <windows.h>
#include <stdlib.h>

/* mg_slot's data, in the order the game has it (.rdata from 0x51E220: its constant tables; .data from 0x53F94C: the
   reels, the voices and the sound effects' names, then its strings; .bss from 0x676414). */
/* The six people's order (their animations: +100) beside the reels. */
const int g_slotPeople[7] = {0,3,1,4,2,5,0};
/* The points: three of a symbol (by symbol); else each reel's symbol's; plus one for a pair; plus luck (by
   person, 8 each, chosen at random); a person's are kept within -10..10. */
const int g_slotTriplePoints[6] = {10,9,9,5,5,0};
const int g_slotReel1Points[6] = {2,2,2,-2,-2,0};
const int g_slotReel2Points[6] = {2,2,2,-2,-2,0};
const int g_slotReel3Points[5] = {2,2,2,0,-2};
const int g_slotLuck[48] = {1,1,0,0,0,0,-1,-1,2,1,1,1,0,-1,-1,-1,2,1,1,1,0,0,0,-1,1,0,0,-1,-1,-1,-2,-2,1,1,0,0,0,0,-1,-1,2,2,1,1,1,0,0,-1};
/* By rank (g_slotRank): the animation of the result's picture (+0x46). */
const int g_slotRankAnimes[4] = {2,1,3,4};
/* The three reels: their positions (64 a symbol), their speeds and their 16 symbols each (0..4). */
int g_slotReelPos[3] = {32,32,32};
int g_slotReelSpeed[3] = {4,5,6};
int g_slotReels[48] = {1,4,0,3,2,1,3,4,0,2,3,1,2,0,4,3,4,1,0,2,3,4,1,2,3,0,4,2,0,3,1,2,3,2,0,4,1,3,0,4,3,1,2,4,1,3,0,2};
char *D_0053FA24 = "sakura3\\voice\\2084.wav";   /* (nothing refers to it by its address) */
/* The voices: three of a symbol's (by symbol), the other results' (two by rank). */
char *g_slotTripleVoices[5] = {"sakura3\\voice\\2443.wav", "sakura3\\voice\\2444.wav", "sakura3\\voice\\2445.wav", "sakura3\\voice\\2446.wav", "sakura3\\voice\\2447.wav"};
char *g_slotRankVoices[8] = {"sakura3\\voice\\2450.wav", "sakura3\\voice\\2451.wav", "sakura3\\voice\\2448.wav", "sakura3\\voice\\2449.wav", "sakura3\\voice\\2452.wav", "sakura3\\voice\\2453.wav", "sakura3\\voice\\2454.wav", "sakura3\\voice\\2455.wav"};
char *g_slotSounds[8] = {"sakura3\\se\\system00.wav", "sakura3\\se\\system01.wav", "sakura3\\se\\system02.wav", "sakura3\\se\\system03.wav", "sakura3\\se\\slot07.wav", "sakura3\\se\\slot08.wav", "sakura3\\se\\slot09.wav", 0};
int g_slotTimer = 0;   /* a step's wait, in frames */
int g_slotChanges[6] = {0};   /* the six people's points of the last spin (objects 1..6) */
int g_slotStep = 0;
int g_slotLine[4] = {0};   /* [1..3] the symbols in the line (0 unused) */
int g_slotSpinTime = 0;   /* frames the reels have spun (0x708: they stop by themselves) */
int D_00676448 = 0; /* (nothing refers to it by its address) */
int g_slotScore = 0;   /* the total points (object 14) */
int D_00676450 = 0; /* (nothing refers to it by its address) */
int g_slotYield = 0;
int D_00676458 = 0;   /* (cleared at the start, never read: unclear) */
int g_slotVoice = 0;   /* the result's voice (a file name) */
int g_slotSymbol = 0;   /* (a symbol: scratch) */
int D_00676464 = 0; /* (nothing refers to it by its address) */
int g_slotWin = 0;   /* the points still to add to g_slotScore */
int g_slotPanelNext = 0;   /* the step after the panel's turn */
int g_slotBlink = 0;   /* frames the stop buttons blink */
int g_slotReelState[3] = {0};   /* 0 spinning, 1 stopping, 2 stopped */
int g_slotPlays = 0;   /* the spins left (object 13) */
int g_slotPoints = 0;   /* a person's points (scratch) */
int g_slotRank = 0;   /* the result: 0..3 */
int g_slotCounter = 0;   /* the steps' loop counter, the panel's angle */

int RunMinigameFrontScreen(...);
int EndMinigame(...);
int MgPlayVoiceFile(...);
int MgSetSoundList(...);
int MgCheckKey(...);
int MgKeyHeld(...);
int MinigameRecordScore(...);
int MgEndBgm(...);

int MgIsVoiceOn(...);
int MgEndVoice(...);

#pragma intrinsic(abs)
/* mg_slot's procedure (to Iris's music): ten spins; each stops its three reels (the arrow keys, a click on a
   reel's button, or by itself) and gives the six people points by the line's symbols; the total is the score. */
int MgSlotProc(int mode)
{
  int i, j, a, b, col, row, base, x;
  int k;
  char *s;
  int front=RunMinigameFrontScreen(mode);
  switch (front) {
  case 1:
    return front;
  case 2:
    RunMinigameFrontScreen(2);
    g_slotStep = -1;
    break;
  case 3:
    EndMinigame();
early_return:
    return 1;
  default: goto other_mode;
  }
  if (0) { other_mode:
    if(mode==2) g_slotStep=-1;
  }
  g_slotYield = 0;
  do {
    switch (g_slotStep) {
    case -1:
      D_00676458 = 0;
      MgClearAll();
      MgSetCursorObject(199, 0x1ef);
      MgSetSoundList(g_slotSounds);
      MgSetClearScreen(1);
      g_slotStep = 0;
    case 0:
      g_slotScore = 0;
      g_slotPlays = 10;
      g_slotSpinTime = 0;
      g_slotBlink = 0;
      MgSetObjectWithZ(0x23,0x30,0x10,0x100,1,0);
      MgSetObjectWithZ(0x24,0,0x10,0x300,2,0);
      MgSetObjectWithZ(0x25,0x1e0,0x10,0x300,3,0);
      MgSetObjectWithZ(0x26,0,400,0x300,4,0);
      MgSetObjectWithZ(0x27,0,0,0x2fe,6,0);
      MgSetObjectSurface(0x27,1);
      MgSetObjectWithZ(0xd,0xa0,0x7f,0x2fd,0x1e,0x80);
      MgSetObjectNumber(0xd,g_slotPlays,2);
      MgSetObjectSurface(0xd,1);
      MgSetObjectWithZ(0xe,0x150,0x7f,0x2fd,0x1e,0x80);
      MgSetObjectNumber(0xe,g_slotScore,4);
      MgSetObjectSurface(0xe,1);
      for (g_slotCounter = 0; g_slotCounter < 3; g_slotCounter++) {
        MgSetObjectWithZ(g_slotCounter + 1,0x50,g_slotCounter * 0x90 + 0x60,0x100,0x1e,0x80);
        MgSetObjectParent(g_slotCounter + 1,0x24);
        MgSetObjectNumber(g_slotCounter + 1,g_slotChanges[g_slotCounter],3);
        MgSetObjectWithZ(g_slotCounter + 7,0x40,g_slotCounter * 0x90 + 1,0x100,g_slotPeople[g_slotCounter] + 100,0);
        MgSetObjectParent(g_slotCounter + 7,0x24);
        MgSetObjectFlag(g_slotCounter + 7,0x40,1);
      }
      for (g_slotCounter=3; g_slotCounter < 6; g_slotCounter++) {
        MgSetObjectWithZ(g_slotCounter + 1,0x20,g_slotCounter * 0x90 - 0x150,0x100,0x1e,0x80);
        MgSetObjectParent(g_slotCounter + 1,0x25);
        MgSetObjectNumber(g_slotCounter + 1,g_slotChanges[g_slotCounter],3);
        MgSetObjectWithZ(g_slotCounter + 7,0x10,g_slotCounter * 0x90 - 0x1af,0x100,g_slotPeople[g_slotCounter] + 100,0);
        MgSetObjectParent(g_slotCounter + 7,0x25);
        MgSetObjectFlag(g_slotCounter + 7,0x40,1);
      }
      for (g_slotCounter = 0; g_slotCounter < 3; g_slotCounter++) {
        g_slotReelState[g_slotCounter] = 2;
        g_slotSymbol = g_slotReelPos[g_slotCounter] / 64;
        for (g_slotPoints = 0; g_slotPoints < 3; g_slotPoints++) {
          MgSetObjectWithZ(g_slotCounter * 3 + 0x14 + g_slotPoints, g_slotCounter * 0x88 + 0x60,
                        g_slotReelPos[g_slotCounter] % 64 + 0xa0 + g_slotPoints * 0x40, 0x2ff,
                        g_slotReels[(g_slotSymbol - g_slotPoints + 2) % 16 + g_slotCounter * 16] + g_slotCounter * 5 + 10, 0);
          MgSetObjectSurface(g_slotCounter * 3 + 0x14 + g_slotPoints, 1);
        }
      }
      MgSetObjectWithZ(0x22,0xe0,0x20,0x2ff,0,0);
      MgSetObjectWithZ(0x20,0xe0,0x20,0x2ff,0,0);
      MgSetObjectWithZ(0x21,0xe0,0x20,0x2ff,0,0);
      MgSetObjectWithZ(0x1f,0xe0,0x20,0x2ff,0,0);
      MgSetObjectWithZ(0x1e,0x180,0x20,0x2ff,0,0);
      for (g_slotCounter = 0; g_slotCounter < 3; g_slotCounter++) {
        MgSetObjectWithZ(g_slotCounter + 0xf,g_slotCounter * 0x90 + 0x40,0x170,0x301,5,0);
        MgSetObjectSurface(g_slotCounter + 0xf,1);
      }
      MgPlayBgm("sakura1\\bgm\\iris.wav");
      MgSetFade(0,0);
      g_slotStep = 10000;
      g_slotYield = 1;
      break;
    case 10000:
      if (MgGetFade() < 0x100) {
        MgSetFade(MgGetFade() + 8, 0);
        g_slotYield = 1;
        break;
      }
      MgPlayVoiceFile("sakura3\\voice\\2442.wav");
    case 10001:
      g_slotStep = 10002;
      g_slotYield = 1;
      break;
    case 10002:
      if (MgCheckKey(1) == 0) { g_slotYield = 1; break; }
      for (g_slotCounter = 0; g_slotCounter < 3; g_slotCounter++) {
        MgSetObjectFlag(g_slotCounter + 0xf,0x40,0);
        g_slotReelState[g_slotCounter] = 0;
      }
      for (g_slotCounter = 0; g_slotCounter < 6; g_slotCounter++)
        MgSetObjectFlag(g_slotCounter + 1,0x40,1);
      g_slotPlays--;
      MgSetObjectNumber(0xd,g_slotPlays,2);
      MgPlaySound("sakura3\\se\\slot07.wav");
      g_slotSpinTime = 0;
      g_slotBlink = 0x60;
      g_slotStep = 10003;
    case 10003:
      if (++g_slotSpinTime >= 0x708) {
        int *p;
        for (p = g_slotReelState; (int)p < (int)&g_slotReelState[3]; p++)
          if (*p == 0) *p = 1;
      }
      for (g_slotCounter = 0; g_slotCounter < 3; g_slotCounter++) {
        if (g_slotReelState[g_slotCounter] == 1) {
          a = g_slotReelPos[g_slotCounter];
          if ((a + 0x20) / 64 != (g_slotReelSpeed[g_slotCounter] + a + 0x20) / 64) {
            g_slotReelState[g_slotCounter] = 2;
            g_slotReelPos[g_slotCounter] = a - (a + 0x20) % 64 + 0x40;
            MgPlaySound("sakura3\\se\\slot08.wav");
          }
        }
      }
      g_slotTimer = 1;
      g_slotStep = 10004;
    case 10004:
      if (g_slotTimer-- != 0) { g_slotYield = 1; break; }
      if ((g_slotReelState[0] & g_slotReelState[1] & g_slotReelState[2]) == 2) {
        g_slotStep = 10005;
      } else if (MgKeyHeld(0x13) && MgKeyHeld(0x17) && MgKeyHeld(0x1f)) {
        g_slotStep = 10006;
      } else if (g_slotReelState[0] == 0 && MgTakeKey(0x80) == 1) {
        g_slotReelState[0] = 1; g_slotBlink = 0; g_slotStep = 10003;
      } else if (g_slotReelState[1] == 0 && (MgTakeKey(0x20) == 1 || MgTakeKey(0x40) == 1)) {
        g_slotReelState[1] = 1; g_slotBlink = 0; g_slotStep = 10003;
      } else if (g_slotReelState[2] == 0 && MgTakeKey(0x100) == 1) {
        g_slotReelState[2] = 1; g_slotBlink = 0; g_slotStep = 10003;
      } else if (MgCheckKey(1) != 1) {
        g_slotStep = 10003;
      } else {
        for (g_slotCounter = 0; g_slotCounter < 3; g_slotCounter++) {
          if (g_slotReelState[g_slotCounter] == 0 &&
              MgObjectHitsPixel(g_slotCounter + 0xf, MgGetMouseX() - 0x30, MgGetMouseY() - 0x10) == 1) {
            g_slotReelState[g_slotCounter] = 1;
            g_slotBlink = 0;
          }
        }
        g_slotStep = 10003;
      }
      break;
    case 10006:
      MgSetObjectAnime(0x22,0x5f);
      g_slotStep = 10008;
      g_slotPanelNext = 10007;
      break;
    case 10005:
      for (g_slotCounter = 0; g_slotCounter < 3; g_slotCounter++)
        g_slotLine[g_slotCounter + 1] = g_slotReels[(g_slotReelPos[g_slotCounter] / 64 + 1) % 16 + g_slotCounter * 16];
      g_slotTimer = 0x1e;
      g_slotStep = 10012;
    evaluate:
      if (g_slotTimer-- != 0) { g_slotYield = 1; break; }
      g_slotCounter = g_slotLine[1];
      if (g_slotLine[1] == g_slotLine[2] && g_slotLine[1] == g_slotLine[3]) {
        g_slotRank = g_slotLine[1] + 1 <= 3 ? 1 : 3;
        g_slotVoice = (int)g_slotTripleVoices[g_slotLine[1]];
        MgSetObjectAnime(0x22, g_slotLine[1] + 0x5a);
      } else {
        goto unequal;
    case 10007:
      MgPlayVoiceFile("sakura3\\voice\\2084.wav");
      g_slotStep = 10009;
    case 10009:
      if (MgIsVoiceOn() && MgCheckKey(1) == 0) { g_slotYield = 1; break; }
      MgEndVoice();
      g_slotStep = 10011;
      g_slotPanelNext = 10010;
      break;
    case 10010:
      MgSetObjectAnime(0x22,0);
      g_slotStep = 10003;
      break;
      unequal:
        g_slotRank = 0;
        if (g_slotLine[1] + 1 >= 4) g_slotRank = 1;
        if (g_slotLine[2] + 1 >= 4) g_slotRank++;
        if (g_slotRank == 1) g_slotRank = 3;
        else if (g_slotRank == 0 && g_slotLine[3] + 1 < 4) g_slotRank = 1;
        g_slotVoice = (int)g_slotRankVoices[((rand() >> 8) & 1) + g_slotRank * 2];
        MgSetObjectAnime(0x22, g_slotLine[1] + 0x32);
        MgSetObjectAnime(0x20, g_slotLine[2] + 0x37);
        MgSetObjectAnime(0x21, g_slotLine[3] + 0x3c);
        MgSetObjectAnime(0x1f, g_slotRank + 0x41);
      }
      for (g_slotCounter = 0; g_slotCounter < 6; g_slotCounter++)
        MgSetObjectFlag(g_slotCounter + 7,0x40,0);
      g_slotPanelNext = 10013;
      g_slotStep = 10008;
      break;
    case 10012: goto evaluate;

    case 10013:
      MgMoveObject(0x23,-0x222,0x10,0x30);
      MgMoveObject(0x24,-0x32,0x10,0x30);
      MgMoveObject(0x25,0x212,0x10,0x30);
      g_slotStep = 10014;
    case 10014:
      if (MgAreObjectsStill() == 0) { g_slotYield = 1; break; }
      MgPlayVoiceFile(g_slotVoice);
      MgSetObjectAnime(0x1e,0x46);
      MgSetObjectThenAnime(0x1e,g_slotRankAnimes[g_slotRank] + 0x46);
      g_slotTimer = 0x3c;
      g_slotStep = 10015;
    case 10015:
      if (g_slotTimer-- != 0) { g_slotYield = 1; break; }
      g_slotWin = 0;
      g_slotCounter = 0;
      g_slotStep = 10016;
    case 10016:
      if (g_slotCounter >= 6) { g_slotStep = 10017; break; }
      MgPlaySound("sakura3\\se\\system00.wav");
      g_slotSymbol = g_slotLine[1];
      if (g_slotLine[1] == g_slotLine[2] && g_slotLine[1] == g_slotLine[3])
        g_slotPoints = g_slotTriplePoints[g_slotLine[1]];
      else
        g_slotPoints = g_slotReel1Points[g_slotLine[1]] + g_slotReel2Points[g_slotLine[2]] + g_slotReel3Points[g_slotLine[3]];
      if (g_slotLine[1] == g_slotLine[2] || g_slotLine[1] == g_slotLine[3] || g_slotLine[2] == g_slotLine[3])
        g_slotPoints++;
      g_slotPoints += g_slotLuck[(rand() & 7) + g_slotCounter * 8];
      if (g_slotPoints > 10) g_slotPoints=10;
      else if(g_slotPoints < -10) g_slotPoints=-10;
      x=g_slotPoints;
      g_slotChanges[g_slotCounter] = x;
      g_slotWin += x;
      MgSetObjectNumber(g_slotCounter + 1, x, 3);
      MgSetObjectFlag(g_slotCounter + 1, 0x40, 0);
      g_slotTimer = 8;
      g_slotStep = 10018;
    case 10018:
      if (g_slotTimer-- != 0) { g_slotYield = 1; break; }
      g_slotCounter++;
      g_slotStep = 10016;
      break;
    case 10008:
      MgPlaySound("sakura3\\se\\slot09.wav");
      MgSetObjectFlag(0x23,0x210,1);
      g_slotCounter = 0x100;
      g_slotStep = 10029;
    slide_out:
      MgSetObjectYaw(0x23,g_slotCounter);
      g_slotTimer = 1;
      g_slotStep = 10031;
    case 10031:
      if (g_slotTimer-- != 0) { g_slotYield = 1; break; }
      g_slotCounter -= 4;
      g_slotStep = 10029;
      break;
    case 10011:
      MgSetObjectX(0x23,0x30);
      MgSetObjectFlag(0x23,0x210,1);
      g_slotCounter = 0x80;
      g_slotStep = 10032;
    slide_in:
      MgSetObjectYaw(0x23,g_slotCounter);
      g_slotTimer = 1;
      g_slotStep = 10034;
    case 10034:
      if (g_slotTimer-- != 0) { g_slotYield = 1; break; }
      g_slotCounter += 4;
      g_slotStep = 10032;
      break;
    case 10017:
      g_slotTimer = 0x78;
      g_slotStep = 10020;
      g_slotYield = 1;
      break;
    case 10020:
      if (g_slotTimer-- != 0 && MgCheckKey(1) == 0) { g_slotYield = 1; break; }
      MgMoveObject(0x23,-0x1f0,0x10,0x30);
      MgMoveObject(0x24,0,0x10,0x30);
      MgMoveObject(0x25,0x1e0,0x10,0x30);
      g_slotStep = 10021;
    case 10021:
      if (MgAreObjectsStill() == 0) { g_slotYield = 1; break; }
      g_slotStep = 10011;
      g_slotPanelNext = 10022;
      break;
    case 10022:
      MgSetObjectAnime(0x22,0);
      MgSetObjectAnime(0x20,0);
      MgSetObjectAnime(0x21,0);
      MgSetObjectAnime(0x1f,0);
      MgSetObjectAnime(0x1e,0);
      for (g_slotCounter = 0; g_slotCounter < 6; g_slotCounter++)
        MgSetObjectFlag(g_slotCounter + 7,0x40,1);
      g_slotTimer = 0x1e;
      g_slotStep = 10023;
    case 10023:
      if (g_slotTimer-- != 0) { g_slotYield = 1; break; }
      if (g_slotWin + g_slotScore > 999) g_slotWin = 999 - g_slotScore;
      else if (g_slotWin + g_slotScore < -999) g_slotWin = -999 - g_slotScore;
      g_slotStep = 10024;
    case 10024:
      if (g_slotWin == 0) { g_slotStep = 10025; break; }
      MgPlaySound("sakura3\\se\\system00.wav");
      g_slotCounter = (abs(g_slotWin) > 1) + 1;
      if (g_slotWin < 0) g_slotCounter = -g_slotCounter;
      g_slotScore += g_slotCounter;
      g_slotWin -= g_slotCounter;
      MgSetObjectNumber(0xe,g_slotScore,4);
      g_slotTimer = 3;
      g_slotStep = 10026;
    case 10026:
      if (g_slotTimer-- != 0) { g_slotYield = 1; break; }
      g_slotStep = 10024;
      break;
    case 10025:
      if (g_slotPlays > 0) { g_slotStep = 10001; break; }
      if (GetMinigameRegister(3) == 0) {
        if (g_slotScore >= 0x96) MgPlayVoiceFile("sakura3\\voice\\2456.wav");
        else if (g_slotScore >= 100) MgPlayVoiceFile("sakura3\\voice\\2451.wav");
        else if (g_slotScore >= 0x32) MgPlayVoiceFile("sakura3\\voice\\2458.wav");
        else MgPlayVoiceFile("sakura3\\voice\\2459.wav");
      } else {
        if (g_slotScore >= 300) MgPlayVoiceFile("sakura3\\voice\\2456.wav");
        else if (g_slotScore >= 200) MgPlayVoiceFile("sakura3\\voice\\2451.wav");
        else if (g_slotScore >= 100) MgPlayVoiceFile("sakura3\\voice\\2458.wav");
        else MgPlayVoiceFile("sakura3\\voice\\2459.wav");
      }
      g_slotStep = 10027;
    case 10027:
      if (MgIsVoiceOn() == 0 || MgCheckKey(1) != 0) {
        MgEndVoice();
        if(g_slotScore>=0x96) SetMinigameRegister(2,2);
        else if(g_slotScore>=0x32) SetMinigameRegister(2,1);
        else SetMinigameRegister(2,0);
        if (g_slotScore >= 300) SetMinigameRegister(9,1);
        MinigameRecordScore(g_slotScore);
        MgSetFade(0x100,0);
        g_slotStep = 10028;
      }
      g_slotYield = 1;
      break;
    case 10028:
      if (MgGetFade() > 0) {
        MgSetFade(MgGetFade() - 8, 0);
      } else {
        MgEndBgm();
        EndMinigame();
      }
      g_slotYield = 1;
      break;
    case 10029:
      if (g_slotCounter <= 0x80) { g_slotStep = 10030; break; }
      goto slide_out;
    case 10030:
      MgSetObjectFlag(0x23,0x210,0);
      MgSetObjectX(0x23,-0x1f0);
      g_slotStep = g_slotPanelNext;
      break;
    case 10032:
      if (g_slotCounter >= 0x100) { g_slotStep = 10033; break; }
      goto slide_in;
    case 10033:
      MgSetObjectFlag(0x23,0x210,0);
      MgPlaySound("sakura3\\se\\slot09.wav");
      g_slotStep = g_slotPanelNext;
      break;
    }
  } while (g_slotYield == 0);
  for (i = 0; i < 3; i++) {
    if (g_slotReelState[i] != 2) g_slotReelPos[i] += g_slotReelSpeed[i];
    b = g_slotReelPos[i] / 64;
    for (j = 0; j < 3; j++)
      MgSetObjectWithZ(i * 3 + 0x14 + j, i * 0x88 + 0x60, g_slotReelPos[i] % 64 + 0xa0 + j * 0x40, 0x2ff,
                    g_slotReels[(b - j + 2) % 16 + i * 16] + i * 5 + 10, 0);
  }
  if (g_slotBlink != 0) {
  for (i = 0; i < 3; i++) MgSetObjectZ(i + 0xf, 0x301);
  if (((g_slotBlink / 4) & 1) == 0) {
    if (g_slotBlink / 8 > 3) {
      for (i = 0; i < 3; i++)
        if ((g_slotBlink / 8 + i) % 3 == 0) MgSetObjectZ(i + 0xf, 0x2fd);
      g_slotBlink--;
      goto done;
    }
    for (i = 0; i < 3; i++) MgSetObjectZ(i + 0xf, 0x2fd);
  }
  g_slotBlink--;
  goto done;
  }
  else {
    for (i = 0; i < 3; i++)
      if (g_slotReelState[i] == 0) MgSetObjectZ(i+0xf,0x2fd); else MgSetObjectZ(i+0xf,0x301);
    goto done;
  }
done: return 1;
}

/* func_00453610 was a jump table of the function before it, not a function */

/* func_00453630 was a jump table of the function before it, not a function */

