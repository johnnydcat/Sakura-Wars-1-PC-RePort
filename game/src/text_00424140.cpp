/* 107 functions from 0x00424140 to 0x0042CFB0: the macro interpreter (CSakuraMacro, include/macro.h: the adventure's
   scripts, their commands' tasks, the stacks and the variables; its global object's initialiser at 0x424140 first). */
#include "common.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "task.h"
#include "display.h"
#include "anime.h"
#include "input.h"
#include "gamestate.h"
#include "trace.h"
#include "map.h"
#define MACRO_OWN_FILE
#include "macro.h"

/* The other subsystems' functions this file calls (not yet in their headers). */
unsigned short ByteSwap16(unsigned short value);
/* The game's C called ByteSwap16 and MacroReadValue in many places without a prototype, as returning an int: those
   callers use the result unextended, and need these spellings. */
#define ByteSwap16Int(x) (((int (*)(unsigned short))ByteSwap16)(x))
#define MacroReadValueInt() (((int (*)(...))MacroReadValue)())
int ComposePlane(...);
void DeleteFont24();
void DeleteFont32();
void DeleteFont32Bold();
int DestroyMessageWindow(void);
int FreeSpriteVar(...);
int GetMainWindow();
int IsCrossFadeDone();
MapAreas* LoadHitAreas(const char* name);
int LoadPicture(char *, int, int, int, int);
int LoadSpriteSet(const char* name);
int NewSpriteFromSurface(...);
int ReleaseSpriteSet(int* set);
int ResetAdvPlanes();
int ShowMessageWindow();
int StartCrossFade(int plane, int frames);
int StartPlaneScroll(...);
int StartScreenFade(...);
int StopAnime(int* handle);
int StartSpriteMotion(...);
int BltScreen(...);
int ShrinkSpriteBounds(...);
int PutSprite(...);
int RemoveSprBufVarChecked(int* entry);
int MovieGetState(...);
int MovieEnd(...);
int BgmPlay(...);
int BgmIsStopped(...);
int BgmStop(...);
int BgmSetVolume(...);
int BgmFadeDone(...);
int VoicePlay(...);
int VoiceStop();
int SePlay(...);
int SeStop(...);
int SeSetVolume(...);
int SeStopStatic(...);
int FileOpenRead(char*);
int FileClose(int);
unsigned FileGetSize(int);
int FileRead(int,void*,unsigned);
int RequestQuit(...);
int EndAdvScript(void);
int SetAdvRequest(int);
int SetAdvMinigame(...);
int TraceAlbumStart(unsigned short);
int TraceAlbumEnd(unsigned short);
int LoadBg(...);
int LoadFace(...);
int FreeFace(...);
int StartWindowFaceBlink(...);
int FillFaceArea(int);
int LoadBustupAt(char*,int,int,unsigned short,int,int);
int PauseBustup(...);
int ResumeBustup(...);
int GetBustupWidth(int);
int GetBustupHeight(int);
int FreeBustup(...);
int RedrawMessageWindow();
int PrintMessage(...);
int PrintMessageText(...);
int EndMessageText();
int IsMessageTextDone(...);
int ClearMessageWindow(void);
int StartLipsChoice(...);
int ShowShadeBg(...);
int HideShadeBg();
int StartScreenFadeMs(int,int,int);
int IsScreenFadeDone(void);
int IsVoicePlaying(...);
int StartBustupTalk(...);
int StopBustupTalk(...);
int LoadWall(unsigned short,unsigned short);
int IsFaceClicked(...);
int PlayMovieInWindow(...);
int PlaySoundEffect(...);
int InitInstallPaths();
void ResetFullScreenPlanes(void);
int StartEyecatchMenu(...);
int IsEyecatchMenuRunning(...);
int SetIcon(...);
unsigned char GetIcon();
int LoadIconSprites();
void FreeIconSprites();
int StartIconSeq(...);
int EndIconSeq(...);
int ShowWaitIcon(...);
int HideWaitIcon(...);
int ShowMouseCursor();
int HideMouseCursor(...);
int GetLipsResult(...);
int IsLipsDone(...);
void func_0042CFC0();
void func_0042D0A0();
void func_0042D0B0(void);
int StartMovieTest(...);
int IsMovieTestDone(...);
int StartSoundTest(...);
int IsSoundTestDone(...);
int StartPicTest(...);
int IsPicTestDone(...);
int OptionOpen(...);
int OptionIsClosed(...);
int OptionSetFlags(...);
int PlayAnimeLooped(...);
int Random(...);

/* The macro interpreter's data, in the order the game has it (.data from 0x539F10: the music's names by number,
   then its strings; .bss from 0x607428). */
char *g_musicNames[41] = {   /* MUSIC's, by number from 1 (sakura1\bgm\NAME.wav) */
  "sm01","sm02","sm03","sm04","sm05","sm06","sm07","sm08","sm09","sm10","sm01","sm12","sm13","sm14","sm01","sm16","sm17","sm18","sm19","sm01","sm01","sm22","sm23","sm24","sm25","sm26","sm27","sm28","sm29","sm30","sumire","kohran","iris","sakura","minigame","maria","kanna","","","","sm01m"
};
/* The macro interpreter's global object (.bss from 0x607428). */
CSakuraMacro g_macro = {0};
void func_00424140();
void func_00424150(void);
void func_00424280(void);
void func_00424290(void);
void EndMacroTask(CGameTask* task);
unsigned short MacroGetVarA(int i);
unsigned short MacroReadValue();
int MacroPop();
int MacroPopCall();
int MacroLoadSprites();
void MacroFreeSprites();
int MacroLoadBgAnime();
void MacroFreeBgAnime(void);
void DecodeScene();
int MacroLoadNextScene();
int MacroLoad(unsigned scene);
void MacroResume(void);
void DecodeShiki();
void DecodeOnGoto();
void DecodeIf();
void DecodeElse();
void DecodeEndif(void);
void DecodeCopyVar(void);
int MacroGetMessage(MacroMessage* out, int id);
int MacroIsOptionRequested(void);
void MacroClearChara(void);
void MacroClearFace();
void DecodeTeffect(void);
void DecodeSe();
void DecodePcm();
void DecodeMapRoute(void);
void DecodeClickArea();
void DecodeClickAreaClear(void);
int MacroLoadCharaAreas(void);
int MacroLoadBgAreas(void);
int MacroLoadFgAreas(void);
void func_0042A630(void);
void DecodeFadeout(CGameTask* task);
void DecodeFadein(CGameTask* task);
void DecodeWhiteout(CGameTask* task);
void DecodeWhitein(CGameTask* task);
void DecodeBgtone(CGameTask* task);
void DecodeBgFadetone(CGameTask* task);
void MacroBackupVarA();
void MacroRestoreVarA();
void MacroLoadWall();
void LineScrollStop(void);
void FadeControlStop(void);
/* The runtime calls func_00424140 at startup: the initialiser of the macro interpreter's global object (func_00424150
   builds it, func_00424280 registers func_00424290, which frees it, with atexit). As for the debug menu's (text_0040D410),
   the compiler's four functions are written out as functions and their entry in the initialisers' list too. */

#pragma data_seg(".CRT$XCU")
void (*D_00529058)() = func_00424140;
#pragma data_seg()

void func_00424140() { func_00424150(); func_00424280(); }

/* The macro interpreter's global object's constructor. */
void func_00424150(void)
{
  g_macro.script = 0; g_macro.pc = 0; g_macro.text = 0; g_macro.textPos = 0; g_macro.message = 0;
  g_macro.charaAreas = 0; g_macro.bgAreas = 0; g_macro.fgAreas = 0;
  g_macro.charaAreasId = 0; g_macro.bgAreasId = 0; g_macro.fgAreasId = 0;
  g_macro.fadedOut = 0;
  g_macro.face = 0; g_macro.chara = 99; g_macro.charaFace = 0; g_macro.field_52 = 0; g_macro.cancelLock = 0;
  g_macro.bgOn = 0; g_macro.faceOn = 0; g_macro.charaOn = 0; g_macro.windowOn = 0; g_macro.itemShown = 0;
  g_macro.decoding = 0;
  memset(g_macro.stack, 0, sizeof(g_macro.stack)); g_macro.sp = 0;
  memset(g_macro.callStack, 0, sizeof(g_macro.callStack)); g_macro.callSp = 0;
  /* (steering: the game's loop counts the bytes of field_226C from the object's start, an inlined member
     constructor's constant `this`) */
  for (int i = (int)OFFSET_OF(CSakuraMacro, savedVarA); i < (int)OFFSET_OF(CSakuraMacro, clickAreas); i += 2) {
    *(short*)((char*)&g_macro + i - (OFFSET_OF(CSakuraMacro, savedVarA) - OFFSET_OF(CSakuraMacro, varA))) = 0;
    *(short*)((char*)&g_macro + i) = 0;
  }
  memset(g_macro.varP, 0, sizeof(g_macro.varP));
  g_macro.waitTimer = 0; g_macro.timer = 0; g_macro.bgScroll = 0; g_macro.fgScroll = 0;
  g_macro.itemSlide = 0; g_macro.fade = 0;
  g_macro.itemSprite = 0; g_macro.itemEntry = 0;
  g_macro.sceneTimer = 0; g_macro.bgAnimeSprites = 0; g_macro.bgAnime = 0;
}

void func_00424280(void) { atexit((void (__cdecl*)(void))func_00424290); }

/* Its destructor. */
void func_00424290(void)
{
  if (g_macro.script) { ::operator delete(g_macro.script); g_macro.script = 0; }
  if (g_macro.text) { ::operator delete(g_macro.text); g_macro.text = 0; }
  if (g_macro.charaAreas) { ::operator delete(g_macro.charaAreas); g_macro.charaAreas = 0; }
  if (g_macro.bgAreas) { ::operator delete(g_macro.bgAreas); g_macro.bgAreas = 0; }
  if (g_macro.fgAreas) { ::operator delete(g_macro.fgAreas); g_macro.fgAreas = 0; }
}

/* Starts a command's task, with a zeroed state unless one is given. */
int StartMacroTask(CGameTask* owner, void (*proc)(CGameTask*), const char* name, MacroTaskState* state)
{
  if (!state) { state = (MacroTaskState*)::operator new(sizeof(MacroTaskState)); memset(state, 0, sizeof(MacroTaskState)); }
  StartTask(owner, proc, name, state, 0);
  return 1;
}

/* Ends a command's task (the next RunTasks deletes it). */
void EndMacroTask(CGameTask* task) { task->proc = 0; }

/* The debug menu's switches. */
void MacroSetTrace(int on) { g_macro.trace = on; }
void MacroSetStepMode(int on) { g_macro.stepMode = on; }
void MacroSetStepDone(int done) { g_macro.stepDone = done; }

unsigned short MacroGetVarA(int i) { return g_macro.varA[i]; }
void MacroSetVarA(int i, unsigned short value) { g_macro.varA[i] = value; }
unsigned short MacroGetVarP(int i) { return g_macro.varP[i]; }
void MacroSetVarP(int i, unsigned short value) { g_macro.varP[i] = value; }

/* Copies the stacks and the variables to a save (out: 0x2210 bytes, after the GameState in dataN.sav). */
#pragma optimize("l", off)
void MacroSaveState(int* out) {
  /* (steering: the game's loops: the first one through a constant difference of the two pointers, the others up
     to the next member's address, without the loop optimisations) */
  int* q = out; int delta = (int)g_macro.stack - (int)q; int n = 1000;
  do { *q = *(int*)((int)q + delta); ++q; } while (--n);
  out[1000] = g_macro.sp;
  q = out + 1001;
  int* s = g_macro.callStack;
  do { ++s; *q = s[-1]; ++q; } while ((int)s < (int)&g_macro.callSp);
  short* r = (short*)(out + 2002);
  out[2001] = g_macro.callSp;
  short* t = (short*)g_macro.varA;
  do { short v = *t; ++t; *r = v; ++r; } while ((int)t < (int)g_macro.varP);
  r = (short*)(out + 2130);
  t = (short*)g_macro.varP;
  do { short v = *t; ++t; *r = v; ++r; } while ((int)t < (int)g_macro.savedVarA);
}
#pragma optimize("t", on)
/* Restores them from a save. */
void MacroLoadState(int* in) {
  int i;
  for (i = 0; i < 1000; i++) g_macro.stack[i] = in[i];
  g_macro.sp = in[1000];
  for (i = 0; i < 1000; i++) g_macro.callStack[i] = in[1001 + i];
  g_macro.callSp = in[2001];
  for (i = 0; i < 256; i++) g_macro.varA[i] = ((unsigned short*)(in + 2002))[i];
  for (i = 0; i < 100; i++) g_macro.varP[i] = ((unsigned short*)(in + 2130))[i];
}
#pragma optimize("", on)

/* Reads a command's argument: a variable's value, or the number in the next word. */
unsigned short MacroReadValue() {
  unsigned short v = ByteSwap16(*g_macro.pc++);
  switch ((unsigned char)(v >> 8)) {
  case 0x10: return g_macro.varA[v & 255];
  case 0x20: return g_macro.varP[v & 255];
  case 0x80: return ByteSwap16(*g_macro.pc++);
  }
  return v;
}

/* The value stack. */
void MacroPush(int value) {
  g_macro.stack[g_macro.sp] = value;
  if (g_macro.trace) DebugTrace2("MPush (0x%.08x) <- 0x%.08x\n", g_macro.sp, g_macro.stack[g_macro.sp]);
  if ((unsigned)++g_macro.sp >= 1000) g_macro.sp = 0;
}

int MacroPop() {
  if (g_macro.sp == 0) g_macro.sp = 1000; else --g_macro.sp;
  int value = g_macro.stack[g_macro.sp];
  if (g_macro.trace) DebugTrace2("MPop (0x%.08x) -> 0x%.08x\n", g_macro.sp, value);
  return value;
}

/* The call stack. */
void MacroPushCall(int value) {
  g_macro.callStack[g_macro.callSp] = value;
  if ((unsigned)++g_macro.callSp >= 1000) g_macro.callSp = 0;
}

int MacroPopCall() {
  if (g_macro.callSp == 0) g_macro.callSp = 1000; else --g_macro.callSp;
  return g_macro.callStack[g_macro.callSp];
}

/* Goes on at a word of the script. */
void MacroJump(unsigned short address)
{
  if (g_macro.trace) DebugTrace1("Jump Address to 0x%.08x\n", address << 1);
  g_macro.pc = g_macro.script + address;
}

/* Returns from a call (RETURN; the debug menu's "forced exit from the subroutine"). */
void MacroReturn() {
  g_macro.sp = MacroPopCall();
  g_macro.pc = (unsigned short*)MacroPopCall();
  g_macro.condition = MacroPop();
  DebugTrace1("Return to 0x%.08x\n", (g_macro.pc - g_macro.script) * 2);
}

/* The adventure's sprites (LoadIconSprites's) and the map's. */
int MacroLoadSprites() {  if (!LoadIconSprites()) return 0; return MapLoadSprites() != 0; }

void MacroFreeSprites() { FreeIconSprites(); MapFreeSprites(); }

/* The animated backgrounds of scenes 900 and 902. */
int MacroLoadBgAnime() {
  StopAnime(&g_macro.bgAnime); ReleaseSpriteSet(&g_macro.bgAnimeSprites);
  short scene = GetGameState()->scene;
  if (scene == 0x900) {
    char* name = (char*)::operator new(256); wsprintfA(name, "%s%s2093%s", "sakura1\\bg\\", "bg", ".spr");
    g_macro.bgAnimeSprites = LoadSpriteSet(name); ::operator delete(name); DebugTrace0("BG2093 Anime Load\n"); return 1;
  }
  if (scene == 0x902) {
    char* name = (char*)::operator new(256); wsprintfA(name, "%s%s2238%s", "sakura1\\bg\\", "bg", ".spr");
    g_macro.bgAnimeSprites = LoadSpriteSet(name); ::operator delete(name); DebugTrace0("BG2283 Anime Load\n"); return 1;
  }
  return 1;
}

void MacroFreeBgAnime(void) { StopAnime(&g_macro.bgAnime); ReleaseSpriteSet(&g_macro.bgAnimeSprites); }

void DecodeMacroend(CGameTask* task), DecodeClickwaitToy(CGameTask* task), DecodeEyecatch(CGameTask* task);
void DecodeScroll(CGameTask* task), DecodeFight(CGameTask* task), DecodeMusic(CGameTask* task), DecodePrint(CGameTask* task);
void DecodeTitle(CGameTask* task), DecodeBgon(CGameTask* task), DecodeFace(CGameTask* task), DecodeItem(CGameTask* task);
void DecodeMove(CGameTask* task), DecodeMinigame(CGameTask* task), DecodeDispmap(CGameTask* task), DecodeSelect(CGameTask* task);
void DecodeMovie(CGameTask* task), DecodeChara(CGameTask* task), DecodeBgpri(CGameTask* task), DecodeBgoff(CGameTask* task);
void DecodeWall(CGameTask* task), DecodeLips(CGameTask* task), DecodeWait(CGameTask* task), DecodeBg(CGameTask* task);
void DecodeGo(CGameTask* task), DecodeSpecial(CGameTask* task);

/* The interpreter's task ("CSakuraMacro::DecodeMacro", started by the adventure's GameMain mode): loads the scene's
   script, shows the planes, then decodes commands each frame until one starts a task of its own (decoding 0). */
void DecodeMacro(CGameTask* task)
{
  MacroTaskState* s = (MacroTaskState*)task->data;
  switch (s->step) {
  case 0:
    ComposePlanes(8, 9);
    DebugTrace0("Decode Macro Begin\n");
    g_macro.chara = 99;
    g_macro.face = 0;
    g_macro.decoding = 1;
    g_macro.bgOn = 0;
    SetPlaneEnabled(5, 0);
    SetPlaneEnabled(6, 0);
    HideShadeBg();
    g_macro.charaOn = 0;
    SetPlaneEnabled(7, 0);
    g_macro.itemShown = 0;
    GetGameState()->orderPlane5 = 3;
    GetGameState()->orderPlane6 = 2;
    {
      unsigned order6 = GetPlaneOrder(6);
      unsigned order5 = GetPlaneOrder(5);
      if (order5 < order6) SwapPlaneOrder(5, 6);
    }
    GetGameState()->field_1C = 0;
    GetGameState()->fukagawa = 0;
    GetGameState()->faceId = 0;
    GetGameState()->ncId = 0;
    MacroLoadSprites();
    g_macro.cancelLock = 0;
    if (GetGameState()->scene == 0x109) GetGameState()->minigame = 1;
    else GetGameState()->minigame = 0;
    if (GetGameState()->scene >= 0x400) GetGameState()->mapLevel = 2;
    if (GetGameState()->minigame && !GetGameState()->resume) {
      /* the minigames' scene: P[80..96] say what the player has seen and won */
      SystemData* system = GetSystemData();
      memset(&g_macro.varP[80], 0, 34);
      g_macro.varP[80] = system->lastEnding;
      g_macro.varP[81] = system->minigamesSeen & 1;
      g_macro.varP[82] = system->minigamesSeen >> 1 & 1;
      g_macro.varP[83] = system->minigamesSeen >> 2 & 1;
      g_macro.varP[84] = system->minigamesSeen >> 3 & 1;
      g_macro.varP[85] = system->minigamesSeen >> 4 & 1;
      g_macro.varP[86] = system->minigamesSeen >> 5 & 1;
      g_macro.varP[87] = system->minigamesSeen >> 6 & 1;
      g_macro.varP[88] = system->minigamesSeen >> 7;
      g_macro.varP[81] += system->field_5C & 1;
      g_macro.varP[82] += system->field_5C >> 1 & 1;
      g_macro.varP[83] += system->field_5C >> 2 & 1;
      g_macro.varP[84] += system->field_5C >> 3 & 1;
      g_macro.varP[85] += system->field_5C >> 4 & 1;
      g_macro.varP[86] += system->field_5C >> 5 & 1;
      g_macro.varP[87] += system->field_5C >> 6 & 1;
      g_macro.varP[91] = system->endingsSeen & 1;
      g_macro.varP[92] = (system->endingsSeen >> 1) & 1;
      g_macro.varP[93] = (system->endingsSeen >> 5) & 1;
      g_macro.varP[94] = (system->endingsSeen >> 4) & 1;
      g_macro.varP[95] = (system->endingsSeen >> 3) & 1;
      g_macro.varP[96] = (system->endingsSeen >> 2) & 1;
    }
    if (!GetGameState()->resume) {
      *(unsigned short*)&g_macro.wall = 0;
      if (!MacroLoadNextScene()) g_macro.decoding = 0;
    } else if (GetGameState()->minigame) {
      if (MacroLoad(0x109)) {
        if (!MacroLoad(GetGameState()->scene)) g_macro.decoding = 0;
      } else {
        g_macro.decoding = 0;
      }
    }
    if (!g_macro.script) return;
    if (GetGameState()->resume == 1) {
      GetGameState()->resume = 0;
      g_macro.pc = g_macro.script + GetGameState()->scriptPos;
    } else {
      g_macro.sp = 0;
      g_macro.callSp = 0;
    }
    g_macro.windowOn = 1;
    ClearSurface(4, 0);
    LoadWall(GetGameState()->scene, GetGameState()->night);
    MacroLoadBgAnime();
    StartCrossFade(8, 0x3e);
    s->step++;
    return;
  case 1:
    if (IsCrossFadeDone()) {
      ComposePlanes(8, 9);
      ShowMessageWindow();
      StartCrossFade(8, 0x3e);
      s->step++;
      return;
    }
    break;
  case 2:
    if (IsCrossFadeDone()) {
      if (GetGameState()->scene == 0x108) g_macro.sceneTimer = CreateTimer();
      s->step++;
      return;
    }
    break;
  case 3:
    if (g_macro.stepMode == 1 && g_macro.stepDone == 1) return;
    if (IsButtonPressed(3) && GetGameState()->scene == 0x107) {
      if (g_macro.itemEntry) { RemoveSprBufVarChecked(&g_macro.itemEntry); GetGameState()->field_1C = 0; }
      EndMessageText();
      VoiceStop();
      GetGameState()->forceSkip = 1;
    }
    if (GetGameState()->scene == 0x108 && g_macro.sceneTimer && GetTimerElapsed(g_macro.sceneTimer, 0, 0) > 7200) {
      if (g_macro.sceneTimer) { GetTimerElapsed(g_macro.sceneTimer, 0, 1); g_macro.sceneTimer = 0; }
      if (g_macro.itemEntry) { RemoveSprBufVarChecked(&g_macro.itemEntry); GetGameState()->field_1C = 0; }
      EndMessageText();
      VoiceStop();
      MapClose();
      GetGameState()->forceSkip = 1;
    }
    while (g_macro.decoding == 1) {
      if (GetGameState()->forceSkip) {
        if (GetGameState()->scene == 0x107) {
          g_macro.decoding = 0;
          StartMacroTask(task, DecodeMacroend, "CSakuraMacro::DecodeMacroend", 0);
          ResetAdvPlanes();
          GetGameState()->forceSkip = 0;
        }
        if (GetGameState()->scene == 0x108) {
          g_macro.decoding = 0;
          StartMacroTask(task, DecodeMacroend, "CSakuraMacro::DecodeMacroend", 0);
          ResetAdvPlanes();
          GetGameState()->forceSkip = 0;
        }
      } else if (GetGameState()->scene == 0x108 && g_macro.sceneTimer) {
        RestartTimer(g_macro.sceneTimer);
      }
      if (g_macro.trace) DebugTrace1("Decode Macro Address:%.08x\t", (g_macro.pc - g_macro.script) * 2);
      unsigned short code = *g_macro.pc;
      g_macro.pc++;
      unsigned word = ByteSwap16Int(code);
      unsigned char kind = (unsigned char)((unsigned short)word >> 8);
      if (g_macro.trace) DebugTrace2("Decode Macro %.02x %.02x\n", kind, word & 0xff);
      if (kind) {
        if (kind != 0x10 && kind != 0x20) {
          DebugTrace1("Data1 Decode Error:%x\n", kind);
          g_macro.decoding = 0;
          return;
        }
        DecodeShiki();   /* a variable: an assignment */
      }
      else {
        switch (word & 0xff) {
        case 0:
          DecodeOnGoto();
          break;
        case 1:
          DebugTrace0("BEGINCDREAD\n");
          break;
        case 2:
          DebugTrace0("ENDCDREAD\n");
          break;
        case 3:
          DebugTrace0("CLICKWAIT\n");
          g_macro.decoding = 0;
          StartMacroTask(task,DecodeClickwaitToy,"CSakuraMacro::DecodeClickwaitToy",0);
          break;
        case 4:
          DebugTrace0("ITEMUNSET\n");
          MacroReadValue();
          break;
        case 5:
          DecodeScene();
          break;
        case 6:
          DebugTrace0("MACROEND\n");
          g_macro.decoding = 0;
          StartMacroTask(task,DecodeMacroend,"CSakuraMacro::DecodeMacroend",0);
          break;
        case 7:
          DebugTrace0("BGEFFECT Not Installed\n");
          g_macro.decoding = 0;
          break;
        case 8:
          DecodeClickAreaClear();
          break;
        case 9:
          DebugTrace0("EYECATCH\n");
          g_macro.decoding = 0;
          StartMacroTask(task,DecodeEyecatch,"CSakuraMacro::DecodeEyecatch",0);
          break;
        case 10: case 11: case 0xf: case 0x14: case 0x18: case 0x1c: case 0x1d: case 0x30: case 0x37:
          break;
        case 0xc:
          DebugTrace0("MINIGAME\n");
          g_macro.decoding = 0;
          StartMacroTask(task,DecodeMinigame,"CSakuraMacro::DecodeMinigame",0);
          break;
        case 0xd:
          DebugTrace0("TEFFECT\n");
          g_macro.decoding = 0;
          DecodeTeffect();
          break;
        case 0xe:
          DebugTrace0("DISPMAP\n");
          g_macro.decoding = 0;
          StartMacroTask(task,DecodeDispmap,"CSakuraMacro::DecodeDispmap",0);
          break;
        case 0x10:
          DebugTrace0("SPANIME\n");
          MacroReadValue();
          MacroReadValue();
          break;
        case 0x11:
          DebugTrace0("SPECIAL\n");
          DecodeSpecial(task);
          break;
        case 0x12:
          DebugTrace0("BGTRANS\n");
          MacroReadValue();
          MacroReadValue();
          break;
        case 0x13:
          DebugTrace0("CDREAD\n");
          MacroReadValue();
          MacroReadValue();
          break;
        case 0x15:
          g_macro.sp = MacroPopCall();
          g_macro.pc = (unsigned short *)MacroPopCall();
          g_macro.condition = MacroPop();
          if (g_macro.trace != 0) {
            DebugTrace1("Return to 0x%.08x\n",(g_macro.pc - g_macro.script) * 2);
          }
          break;
        case 0x16:
          DebugTrace0("SCROLL\n");
          g_macro.decoding = 0;
          StartMacroTask(task,DecodeScroll,"CSakuraMacro::DecodeScroll",0);
          break;
        case 0x17:
          DebugTrace0("SELECT\n");
          g_macro.decoding = 0;
          StartMacroTask(task,DecodeSelect,"CSakuraMacro::DecodeSelect",0);
          break;
        case 0x19:
          DebugTrace0("MOVIE\n");
          g_macro.decoding = 0;
          StartMacroTask(task,DecodeMovie,"CSakuraMacro::DecodeMovie",0);
          break;
        case 0x1a:
          DebugTrace0("CHARA\n");
          g_macro.decoding = 0;
          StartMacroTask(task,DecodeChara,"CSakuraMacro::DecodeChara",0);
          break;
        case 0x1b:
          DecodeClickArea();
          break;
        case 0x1e:
          DecodeEndif();
          break;
        case 0x1f:
          DebugTrace0("FIGHT\n");
          g_macro.decoding = 0;
          StartMacroTask(task,DecodeFight,"CSakuraMacro::DecodeFight",0);
          break;
        case 0x20:
          MacroPush(g_macro.condition);
          MacroPushCall((int)(g_macro.pc + 1));
          MacroPushCall(g_macro.sp);
          MacroJump(ByteSwap16(*g_macro.pc));
          break;
        case 0x21:
          DebugTrace0("MUSIC\n");
          g_macro.decoding = 0;
          StartMacroTask(task,DecodeMusic,"CSakuraMacro::DecodeMusic",0);
          break;
        case 0x22:
          DebugTrace0("PRINT\n");
          g_macro.decoding = 0;
          StartMacroTask(task,DecodePrint,"CSakuraMacro::DecodePrint",0);
          break;
        case 0x23:
          DebugTrace0("TITLE\n");
          g_macro.decoding = 0;
          StartMacroTask(task,DecodeTitle,"CSakuraMacro::DecodeTitle",0);
          break;
        case 0x24:
          DecodeMapRoute();
          break;
        case 0x25:
          DebugTrace0("BGPRI\n");
          g_macro.decoding = 0;
          StartMacroTask(task,DecodeBgpri,"CSakuraMacro::DecodeBgpri",0);
          break;
        case 0x26:
          DebugTrace0("BGOFF\n");
          g_macro.decoding = 0;
          StartMacroTask(task,DecodeBgoff,"CSakuraMacro::DecodeBgoff",0);
          break;
        case 0x27:
          DecodeCopyVar();
          break;
        case 0x28:
          DebugTrace0("BGON\n");
          g_macro.decoding = 0;
          StartMacroTask(task,DecodeBgon,"CSakuraMacro::DecodeBgon",0);
          break;
        case 0x29:
          DecodeElse();
          break;
        case 0x2a:
          g_macro.decoding = 0;
          StartMacroTask(task,DecodeWall,"CSakuraMacro::DecodeWall",0);
          break;
        case 0x2b:
          DebugTrace0("FACE\n");
          g_macro.decoding = 0;
          StartMacroTask(task,DecodeFace,"CSakuraMacro::DecodeFace",0);
          break;
        case 0x2c:
          MacroJump(ByteSwap16(*g_macro.pc));
          break;
        case 0x2d:
          DebugTrace0("ITEM\n");
          g_macro.decoding = 0;
          StartMacroTask(task,DecodeItem,"CSakuraMacro::DecodeItem",0);
          break;
        case 0x2e:
          DebugTrace0("LIPS\n");
          g_macro.decoding = 0;
          StartMacroTask(task,DecodeLips,"CSakuraMacro::DecodeLips",0);
          break;
        case 0x2f:
          DebugTrace0("MOVE\n");
          g_macro.decoding = 0;
          StartMacroTask(task,DecodeMove,"CSakuraMacro::DecodeMove",0);
          break;
        case 0x31:
          DebugTrace0("WAIT\n");
          g_macro.decoding = 0;
          StartMacroTask(task,DecodeWait,"CSakuraMacro::DecodeWait",0);
          break;
        case 0x32:
          DebugTrace0("PCM\n");
          DecodePcm();
          break;
        case 0x33:
          DebugTrace0("BG\n");
          g_macro.decoding = 0;
          StartMacroTask(task,DecodeBg,"CSakuraMacro::DecodeBg",0);
          break;
        case 0x34:
          DebugTrace0("ED Not Installed\n");
          g_macro.decoding = 0;
          break;
        case 0x35:
          g_macro.decoding = 0;
          StartMacroTask(task,DecodeGo,"CSakuraMacro::DecodeGo",0);
          break;
        case 0x36:
          DecodeIf();
          break;
        case 0x38:
          DebugTrace0("SE\n");
          DecodeSe();
          break;
        default:
          DebugTrace1("Data2 Decode Error:%x\n",word & 0xff);
          g_macro.decoding = 0;
          return;
        }
      }
      if (g_macro.stepMode == 1) {
        g_macro.stepDone = 1;
        return;
      }
      if (g_macro.trace != 0) {
        return;
      }
    }
    return;
  }
  return;
}

/* (an empty function of the game's) */
void _func_00425734(void) {}

/* The script's end ("CSakuraMacro::DecodeMacroend"): keeps what the minigames' scene learnt (or the trust), clears
   the screen and goes back to GameMain (its mode 5). */
void DecodeMacroend(CGameTask* task)
{
  MacroTaskState* s = (MacroTaskState*)task->data;
  if (!IsTaskAlive(task->owner)) { EndMacroTask(task); return; }
  switch (s->step) {
  case 0:
    if (GetGameState()->minigame) {
      SystemData* system = GetSystemData();
      if (g_macro.varP[81] == 2) system->field_5C |= 1;
      if (g_macro.varP[82] == 2) system->field_5C |= 2;
      if (g_macro.varP[83] == 2) system->field_5C |= 4;
      if (g_macro.varP[84] == 2) system->field_5C |= 8;
      if (g_macro.varP[85] == 2) system->field_5C |= 0x10;
      if (g_macro.varP[86] == 2) system->field_5C |= 0x20;
      if (g_macro.varP[87] == 2) system->field_5C |= 0x40;
      if (g_macro.varP[88] == 1) system->minigamesSeen |= 0x80;
    } else func_0042A630();
    ComposePlanes(8, 9);
    MacroClearChara(); MacroClearFace();
    FillFaceArea(1); ClearMessageWindow(); DestroyMessageWindow(); HideShadeBg();
    g_macro.bgOn = g_macro.windowOn = 0;
    SetPlaneEnabled(8, 0);
    MacroFreeSprites(); MacroFreeBgAnime();
    StartCrossFade(8, 0x3e);
    s->step++;
    return;
  case 1:
    if (IsCrossFadeDone()) { StartScreenFadeMs(0, 0x100, 0xf80); s->step++; }
    return;
  case 2:
    if (IsScreenFadeDone()) { ResetFullScreenPlanes(); s->step++; }
    return;
  case 3:
    ClearSurface(4, 0); StartScreenFadeMs(0x100, 0, 0); MacroReadValue(); SetAdvRequest(5);
    s->step++;
    EndAdvScript();
    return;
  }
}

/* The scenes in the order they're played: a scene's next one, and whether it is at night. */
struct SceneLink { unsigned short from, to; unsigned char night; };

int MacroLoad(unsigned scene);

/* Command 5: goes on with another scene's script (its number in decimal: 109 is 0x109). */
void DecodeScene() {
  int value = (unsigned short)MacroReadValueInt();
  unsigned short chapter = value / 100, number = value % 100;
  unsigned short scene = (chapter << 8) + number;
  GetGameState()->scene = scene;
  int result = MacroLoad((chapter << 8) + number);
  if (!result) { g_macro.decoding = result; return; }
  MacroResume();
}

/* The scene after one (the same one if it has no next). */
unsigned short GetNextScene(unsigned short id) {
  SceneLink table[] = {
    {0,256,0},{256,257,0},{257,258,1},{258,259,1},{259,513,1},{518,514,1},{514,515,0},{515,516,0},
    {516,517,0},{517,769,1},{777,776,1},{776,770,0},{774,771,1},{775,771,1},{771,772,1},{772,773,0},
    {773,1024,1},{1024,1025,1},{1025,1026,1},{1026,1027,0},{1027,1281,1},{1284,1282,1},{1282,1283,0},{1283,1537,0},
    {1540,1541,1},{1541,1542,1},{1542,1543,1},{1543,1792,1},{1792,1793,0},{1793,1794,0},{1794,2049,0},{2050,2051,0},
    {2051,2052,0},{2052,2053,0},{2054,2055,0},{2055,2304,1},{2305,2306,1},{2306,2307,1},{2307,2308,1},{2308,2309,1},
    {2309,2561,0},{2561,2562,0},{2562,2563,0},{2563,2564,0},{265,265,0},{263,263,0},{264,264,0},{4095,4095,0}
  };
  int i = 0;
  while (table[i].from != 0xfff) { if (id == table[i].from) return table[i].to; ++i; }
  return id;
}

/* Loads the script of the scene after the GameState's (or the same one again after an aborted sequence). */
int MacroLoadNextScene() {
  SceneLink table[] = {
    {0,256,0},{256,257,0},{257,258,1},{258,259,1},{259,513,1},{518,514,1},{514,515,0},{515,516,0},
    {516,517,0},{517,769,1},{777,776,1},{776,770,0},{774,771,1},{775,771,1},{771,772,1},{772,773,0},
    {773,1024,1},{1024,1025,1},{1025,1026,1},{1026,1027,0},{1027,1281,1},{1284,1282,1},{1282,1283,0},{1283,1537,0},
    {1540,1541,1},{1541,1542,1},{1542,1543,1},{1543,1792,1},{1792,1793,0},{1793,1794,0},{1794,2049,0},{2050,2051,0},
    {2051,2052,0},{2052,2053,0},{2054,2055,0},{2055,2304,1},{2305,2306,1},{2306,2307,1},{2307,2308,1},{2308,2309,1},
    {2309,2561,0},{2561,2562,0},{2562,2563,0},{2563,2564,0},{265,265,0},{263,263,0},{264,264,0},{4095,4095,0}
  };
  int i = 0;
  unsigned short id = GetGameState()->scene;
  if (GetGameState()->aborted) { GetGameState()->aborted = 0; return MacroLoad(id); }
  while (table[i].from != 0xfff) {
    if (id == table[i].from) {
      unsigned short to = table[i].to;
      DebugTrace2("scene=%.04x next=%.04x\n", table[i].from, to);
      GetGameState()->scene = to;
      GetGameState()->night = table[i].night;
      return MacroLoad(to);
    }
    ++i;
  }
  return 0;
}

/* Loads a scene's script and its messages: Macro\SSSS.bin, Macro\SSSStbl.bin. */
int MacroLoad(unsigned scene) {
  unsigned chapter = scene >> 8, number = scene & 255;
  char* name = (char*)::operator new(256);
  wsprintfA(name, "%s%.02d%.02d%s", "Macro\\", chapter, number, ".bin ");
  DebugTrace1("MacroLoad Binary Filename %s\n", name);
  int file = FileOpenRead(name);
  if (file == -1) { ::operator delete(name); return 0; }
  unsigned size = FileGetSize(file);
  g_macro.script = (unsigned short*)::operator new(size / 2 * 2);
  FileRead(file, g_macro.script, size);
  FileClose(file);
  wsprintfA(name, "%s%.02d%.02d%s", "Macro\\", chapter, number, "tbl.bin");
  DebugTrace1("MacroLoad Text Filename %s\n", name);
  file = FileOpenRead(name);
  if (file == -1) { ::operator delete(name); return 0; }
  size = FileGetSize(file);
  g_macro.text = (unsigned short*)::operator new(size / 2 * 2);
  FileRead(file, g_macro.text, size / 2 * 2);
  FileClose(file);
  Port_EnglishTable(name, g_macro.text);   /* PORT: -english, the scene's English messages too */
  ::operator delete(name);
  g_macro.pc = g_macro.script;
  g_macro.textPos = g_macro.text;
  ShowMouseCursor();
  return 1;
}

/* Shows the planes again and goes on decoding (after a command that changed the scene). */
void MacroResume(void)
{
  SetPlaneEnabled(5, g_macro.bgOn);
  SetPlaneEnabled(6, g_macro.bgOn);
  SetPlaneEnabled(7, g_macro.charaOn);
  g_macro.decoding = 1;
}

/* An assignment (the word decoded was a variable, A[] or P[]): dest = operand (op operand)..., up to 0xFFFF; the
   operators (0x40..) are applied left to right. */
void DecodeShiki(){
  unsigned short dest, value, rhs; unsigned char op, state = 0; unsigned short token;
  --g_macro.pc; token = ByteSwap16(*g_macro.pc++);
  while (token != 0xffff) {
    switch ((unsigned char)(token >> 8) & 255) {
    case 0x10:
      if (state == 0) { dest = (unsigned char)token; state = 1; goto next; }
      if (state == 1) { value = g_macro.varA[token & 255]; goto ready; }
      if (state == 2) { rhs = g_macro.varA[token & 255]; goto calc; }
      break;
    case 0x20:
      if (state == 0) { dest = (unsigned char)token + 256; state = 1; goto next; }
      if (state == 1) { value = g_macro.varP[token & 255]; goto ready; }
      if (state == 2) { rhs = g_macro.varP[token & 255]; goto calc; }
      break;
    case 0x40: op = token; break;
    case 0x80:
      if (state == 1) { value = ByteSwap16(*g_macro.pc++); goto ready; }
      if (state == 2) { rhs = ByteSwap16(*g_macro.pc++); goto calc; }
      break;
    }
    if (state == 3) {
calc:
      switch (op) { case 1: value += rhs; break; case 2: value -= rhs; break; case 4: value *= rhs; break; case 3: if (rhs) value = value / rhs; break; }
ready:
      state = 2;
    }
next:
    token = ByteSwap16(*g_macro.pc++);
  }
  int trace = g_macro.trace;   /* (read before the store, as the game's code does) */
  if (dest < 256) g_macro.varA[dest] = value; else g_macro.varP[dest - 256] = value;
  if (trace) {
    DebugTrace0("DecodeShiki ");
    if (dest < 256) DebugTrace2("A[%.03d] = %d\n", dest, value); else DebugTrace2("P[%.03d] = %d\n", dest - 256, value);
  }
}

/* Command 0: ON n GOTO (0x2C) or ON n GOSUB (0x20) a table of addresses, ended by 0xFFFF. */
void DecodeOnGoto() {
  unsigned short c = *g_macro.pc++;
  short token = (short)ByteSwap16Int(c);
  if (token == 0x2c) {
    int i = (unsigned short)MacroReadValueInt();
    MacroJump(ByteSwap16Int(g_macro.pc[i]));
  } else if (token == 0x20) {
    int i = (unsigned short)MacroReadValueInt();
    int address = ByteSwap16Int(g_macro.pc[i]);
    c = *g_macro.pc++;
    token = (short)ByteSwap16Int(c);
    while (token != -1) { c = *g_macro.pc++; token = (short)ByteSwap16Int(c); }
    MacroPush(g_macro.condition);
    MacroPushCall((int)g_macro.pc);
    MacroPushCall(g_macro.sp);
    MacroJump(address);
  }
}

/* IF a op b, else to dest: the operators 0 ==, 5 <=, 6 >=, 7 !=, 8 <, 9 >. Pushes the condition it replaces (ENDIF
   pops it). */
void DecodeIf(){
  MacroPush(g_macro.condition);
  unsigned short t = *g_macro.pc++; int dest = ByteSwap16Int(t);
  unsigned short a = MacroReadValue();
  t = *g_macro.pc++; unsigned short op = ByteSwap16(t) & 255;
  unsigned short b = MacroReadValue(); int result;
  switch (op) {
  case 0: if (a == b) result = 1; else result = 0; break;
  case 5: if (a <= b) result = 1; else result = 0; break;
  case 6: if (a >= b) result = 1; else result = 0; break;
  case 7: if (a != b) result = 1; else result = 0; break;
  case 8: if (a < b) result = 1; else result = 0; break;
  case 9: if (a > b) result = 1; else result = 0; break;
  default: result = dest; break;
  }
  if (!result) { g_macro.condition = 0; MacroJump(dest); }
  else { g_macro.condition = 1; ++g_macro.pc; }
  if (g_macro.trace) {
    if (result == 1) DebugTrace3("DecodeIf %d %d %d = TRUE\n", a, b, op); else DebugTrace3("DecodeIf %d %d %d = FALSE\n", a, b, op);
  }
}

/* ELSE, to dest after a true IF; ELSE IF (0x36 follows) tests again. */
void DecodeElse() {
  unsigned short t = *g_macro.pc++;
  unsigned short dest = ByteSwap16(t);
  if (g_macro.condition == 1) { if (g_macro.trace) DebugTrace0("Skipped ELSE\n"); MacroJump(dest); return; }
  if (ByteSwap16(*g_macro.pc) == 0x36) {
    ++g_macro.pc;
    unsigned short a = MacroReadValue();
    t = *g_macro.pc++;
    unsigned short op = ByteSwap16(t) & 255;
    unsigned short b = MacroReadValue();
    switch (op) {
    case 0: if (a == b) g_macro.condition = 1; else g_macro.condition = 0; break;
    case 5: if (a <= b) g_macro.condition = 1; else g_macro.condition = 0; break;
    case 6: if (a >= b) g_macro.condition = 1; else g_macro.condition = 0; break;
    case 7: if (a != b) g_macro.condition = 1; else g_macro.condition = 0; break;
    case 8: if (a < b) g_macro.condition = 1; else g_macro.condition = 0; break;
    case 9: if (a > b) g_macro.condition = 1; else g_macro.condition = 0; break;
    }
    if (g_macro.condition == 0) MacroJump(dest); else ++g_macro.pc;
    if (g_macro.trace) {
      if (g_macro.condition == 1) DebugTrace3("DecodeElseIf %d %d %d = TRUE\n", a, b, op);
      else DebugTrace3("DecodeElseIf %d %d %d = FALSE\n", a, b, op);
    }
  } else ++g_macro.pc;
}

/* ENDIF: the condition of the IF around this one again. */
void DecodeEndif(void) { g_macro.condition = MacroPop(); }

/* A[b] = A[a]. */
void DecodeCopyVar(void) {
  unsigned a = MacroReadValue(); unsigned b = MacroReadValue();
  if (g_macro.trace) { DebugTrace4("A[%.03d](%d) <- A[%.03d](%d)\n", b, g_macro.varA[b], a, g_macro.varA[a]); g_macro.varA[b] = g_macro.varA[a]; return; }
  g_macro.varA[b] = g_macro.varA[a];
}

/* PRINT ("CSakuraMacro::DecodePrint"): shows a message (its voice too, unless the options turn voices off) and waits
   for the player; on the LIPS's cue it hands over to the choice (90..92), or shows the GameState's item first (100..109). */
void DecodePrint(CGameTask* task) {
  RECT rect; char name[256];
  MacroTaskState* s = (MacroTaskState*)task->data;
if(!IsTaskAlive(task->owner)) {EndMacroTask(task);return;}
switch(s->step){
case 0:++s->step;return;
case 1:{
unsigned short id=((int (*)())MacroReadValue)();   /* (an int, as the game's call) */
if(g_macro.trace)DebugTrace1("DataNo = %d\n",id);
MacroMessage* message=(MacroMessage*)::operator new(sizeof(MacroMessage));
if(!MacroGetMessage(message,id)){
DebugTrace2("MessageData not Found!:0x%x %d\n",id,id);s->step=99;::operator delete(message);return;
}
g_macro.message=message->text;ClearMessageWindow();PrintMessage(message->text,message->name);
if(g_macro.trace)DebugTrace2("FaceID=%d NCID = %d\n",(unsigned)GetGameState()->faceId,(unsigned)GetGameState()->ncId);
if(GetGameState()->faceId==GetGameState()->ncId){
if(message->voice!=-1&&!IsButtonPressed(2)&&!GetSystemData()->voiceOff)StartBustupTalk(1,message->name,1);
else StartBustupTalk(1,message->name,0);
}
if(message->voice!=-1&&!IsButtonHeld(2)&&!GetSystemData()->voiceOff){
VoiceStop();char *voice=(char*)::operator new(256);
for(int i=0;i<256;i++)voice[i]=0;
wsprintfA(voice,"%s%s%.04d%s","sakura1\\voice\\","",message->voice,".wav");
DebugTrace1("Voice = %s\n",voice);VoicePlay(voice);::operator delete(voice);
}
::operator delete(message);++s->step;return;
}
case 2:
if(IsMessageTextDone()!=1)return;
if(IsVoicePlaying()){++s->step;return;}
StopBustupTalk(1);++s->step;return;
case 3:
if(!IsVoicePlaying()){ShowWaitIcon();if(MacroIsOptionRequested()){s->step=90;return;}}
if((IsButtonHeld(2)||IsButtonPressed(1))&&IsVoicePlaying())VoiceStop();
else if(GetSystemData()->field_68==1||GetGameState()->forceSkip==1)VoiceStop();
else if(IsButtonPressed(0))PlaySoundEffect(4);
if(IsButtonPressed(0)||IsButtonPressed(1)||IsButtonHeld(2)||GetGameState()->forceSkip==1){
if(!IsVoicePlaying())++s->step;
}return;
case 4:
HideWaitIcon();StopBustupTalk(1);ClearMessageWindow();g_macro.message=0;g_macro.decoding=1;EndMacroTask(task);return;
case 90:
if(g_macro.itemShown){s->step=100;return;}++s->step;return;
case 91:
HideWaitIcon();ClearMessageWindow();OptionSetFlags(0);OptionOpen(task);++s->step;return;
case 92:
if(OptionIsClosed()){PrintMessageText(g_macro.message,0);s->step=3;}return;
case 100:
if(GetGameState()->field_1C>=200){++s->step;return;}
if(GetGameState()->field_1C<100)g_macro.itemSlide=StartSpriteMotion(g_macro.itemSprite,100,0,12,100,0,12,1,33);
else g_macro.itemSlide=StartSpriteMotion(g_macro.itemSprite,100,300,12,100,300,12,1,16);
SetHandleAutoClear(&g_macro.itemSlide);PlaySoundEffect(2);++s->step;return;
case 101:
if(g_macro.itemSlide)return;
if((int)s->item2>=256)DebugTrace1("Item SpriteBuffer Del: Item No %d is too large!\n",(int)s->item2);
if(g_macro.itemEntry)RemoveSprBufVarChecked(&g_macro.itemEntry);++s->step;return;
case 102:FreeSpriteVar(&g_macro.itemSprite);++s->step;return;
case 103:
g_macro.itemShown=0;HideWaitIcon();ClearMessageWindow();OptionSetFlags(0);OptionOpen(task);++s->step;return;
case 104:if(OptionIsClosed()){g_macro.itemShown=1;++s->step;}return;
case 105:
s->item=GetGameState()->field_1C;
wsprintfA(name,"%s%s%.02d%s","sakura1\\item\\","item",(int)s->item,".spr");
LoadPicture(name,0,0,0,12);
if((int)s->item>=256)DebugTrace1("Item Sprite Set: Item No %d is too large!\n",(int)s->item);
if(s->item<100){SetRect(&rect,0,0,224,224);g_macro.itemSprite=NewSpriteFromSurface(208,64,GetSurface(12),&rect,0);}
else {SetRect(&rect,0,0,640,480);g_macro.itemSprite=NewSpriteFromSurface(0,0,GetSurface(12),&rect,0);}
++s->step;return;
case 106:
if((int)s->item>=256)DebugTrace1("Item Sprite Put: Item No %d is too large!\n",(int)s->item);
if(g_macro.itemEntry)RemoveSprBufVarChecked(&g_macro.itemEntry);
g_macro.itemEntry=PutSprite("DecodePrint",g_macro.itemSprite,0,0,8,1,0,0);
if(s->item<200){ShrinkSpriteBounds(g_macro.itemSprite,0,0);SetRedraw(14,1);++s->step;}
else {SetRedraw(14,1);s->step=108;}return;
case 107:
if(s->item<100)g_macro.itemSlide=StartSpriteMotion(g_macro.itemSprite,0,100,12,0,100,12,1,33);
else g_macro.itemSlide=StartSpriteMotion(g_macro.itemSprite,0,100,12,0,100,12,1,33);
SetHandleAutoClear(&g_macro.itemSlide);PlaySoundEffect(1);++s->step;return;
case 108:if(!g_macro.itemSlide)++s->step;return;
case 109:PrintMessageText(g_macro.message,0);s->step=3;return;
}
}

/* Finds message id in the scene's messages (SSSStbl.bin: the count and the names' offset, then (id, position) pairs;
   at a position the voice (0: none, 0xFFFF: number 0), the name's offset, then the text). */
int MacroFindMessage(MacroMessage* out, int id){
  unsigned short* p = g_macro.text; unsigned short* base = p;
  unsigned short count = ByteSwap16(p[0]);
  unsigned short names = ByteSwap16(p[1]);
  unsigned short i = 1;
  for (; i < count; ++i) { p += 2; if (id == ByteSwap16(p[0])) goto found; }
  return 0;
found:
  p = base + ByteSwap16(p[1]) + count;
  out->text = p + 2;
  { const char* english = Port_EnglishMessage(base, id); if (english) out->text = (unsigned short*)english; }   /* PORT: -english, the message's English text */
  if (!p[0]) { out->voice = -1; out->name = 0; }
  else {
    if (p[0] == 0xffff) out->voice = 0;
    else out->voice = ByteSwap16(p[0]);
    out->name = base + ByteSwap16(p[1]) + names;
  }
  return 1;
}

/* The same, the voice's number as its file has it: from chapter 8 on, 1000 more. */
int MacroGetMessage(MacroMessage* out, int id) {
  if (MacroFindMessage(out, id)) {
    if (out->voice != -1) { if ((GetGameState()->scene & 0xff00) >= 0x800u) out->voice += 1000; }
    return 1;
  }
  return 0;
}

/* Whether the message waits no more: button 4, or the face's lips are done (unclear). */
/* The player asks for the option menu while a message waits: button 4, or a click on the face shown. */
int MacroIsOptionRequested(void) {    if(IsButtonPressed(4))return 1; if(!g_macro.face)return 0; return IsFaceClicked(); }

int StartCrossFadeRect(...);

/* BGON ("CSakuraMacro::DecodeBgon"): shows the backgrounds and the character, with a fade unless faded out. */
void DecodeBgon(CGameTask* task) {
 MacroTaskState* s = (MacroTaskState*)task->data; RECT r;
 if(!IsTaskAlive(task->owner)){EndMacroTask(task);return;}
 ((int (__stdcall *)(RECT*,int,int,int,int))SetRect)(&r,0x20,0x10,0x268,0x158);
 switch(s->step){
 case 0:
  if(g_macro.bgOn==1){g_macro.decoding=1;EndMacroTask(task);return;}
  if(g_macro.fadedOut==1){SetPlaneEnabled(5,1);SetPlaneEnabled(6,1);SetPlaneEnabled(7,1);ShowShadeBg();s->step=3;return;}
  s->count=0;s->frames=0;
  GetGameState()->cursorX=0x140;
  GetGameState()->cursorY=0xb0;
  PauseBustup();++s->step;return;
 case 1:
  ComposePlanes(4,9);
  SetPlaneEnabled(5,1);SetPlaneEnabled(6,1);SetPlaneEnabled(7,1);
  ShowShadeBg();
  if(g_macro.cancelLock!=1)StartCrossFadeRect(7,0x3e,r);
  ++s->step;return;
 case 2:
  if(IsCrossFadeDone()){ResumeBustup();++s->step;return;}
  break;

 case 3:
  g_macro.decoding=1;g_macro.bgOn=1;g_macro.charaOn=1;EndMacroTask(task);return;
 }
}

/* BGOFF: hides them. */
void DecodeBgoff(CGameTask* task) {
 MacroTaskState* s = (MacroTaskState*)task->data; RECT r;
 if(!IsTaskAlive(task->owner)){EndMacroTask(task);return;}
 ((int (__stdcall *)(RECT*,int,int,int,int))SetRect)(&r,0x20,0x10,0x268,0x158);
 switch(s->step){
 case 0:
  if(g_macro.bgOn==0){g_macro.decoding=1;EndMacroTask(task);return;}
  if(g_macro.fadedOut==1){SetPlaneEnabled(5,0);SetPlaneEnabled(6,0);SetPlaneEnabled(7,0);HideShadeBg();s->step=3;return;}
  s->flag=0;
  ++s->step;return;
 case 1:
  ComposePlanes(7,9);
  SetPlaneEnabled(5,0);SetPlaneEnabled(6,0);SetPlaneEnabled(7,0);
  HideShadeBg();
  if(g_macro.cancelLock!=1)StartCrossFadeRect(7,0x3e,r);
  ++s->step;return;
 case 2:
  if(IsCrossFadeDone()){++s->step;return;}
  break;
 case 3:
  g_macro.decoding=1;g_macro.bgOn=0;g_macro.charaOn=0;EndMacroTask(task);return;
 }
}

/* BGPRI n, keep: puts background n (0: plane 5's) in front. */
void DecodeBgpri(CGameTask* task) {
 MacroTaskState* s = (MacroTaskState*)task->data; RECT r;

 if(!IsTaskAlive(task->owner)){EndMacroTask(task);return;}
 ((int (__stdcall *)(RECT*,int,int,int,int))SetRect)(&r,0x20,0x10,0x260,0x150);
 switch(s->step){
 case 0:
  s->count=MacroReadValueInt();
  s->flag=MacroReadValueInt();
  if(g_macro.bgOn==1){
   if(s->flag)goto inc;
   if(s->count==0){
    GetGameState()->orderPlane5=3;
    GetGameState()->orderPlane6=2;
    if((unsigned)GetPlaneOrder(5)<(unsigned)GetPlaneOrder(6))SwapPlaneOrder(5,6);
   }else{
    GetGameState()->orderPlane5=2;
    GetGameState()->orderPlane6=3;
    if((unsigned)GetPlaneOrder(5)>(unsigned)GetPlaneOrder(6))SwapPlaneOrder(5,6);
   }
   SetRedraw(0xe,1);
   s->step=3;return;
  }
  if(s->count==0){
   GetGameState()->orderPlane5=3;
   GetGameState()->orderPlane6=2;
   if((unsigned)GetPlaneOrder(5)<(unsigned)GetPlaneOrder(6))SwapPlaneOrder(5,6);
   s->step=3;break;
  }else{
   GetGameState()->orderPlane5=2;
   GetGameState()->orderPlane6=3;
   if((unsigned)GetPlaneOrder(5)>(unsigned)GetPlaneOrder(6))SwapPlaneOrder(5,6);
   s->step=3;break;
  }
 case 1:
  if(g_macro.fadedOut==1){s->step=3;break;}
  if(s->count==0){
   if((unsigned)GetPlaneOrder(5)<(unsigned)GetPlaneOrder(6)){
   GetGameState()->orderPlane5=3;
   GetGameState()->orderPlane6=2;
   ComposePlanes(6,9);
   SwapPlaneOrder(5,6);
   if(g_macro.cancelLock!=1)StartCrossFadeRect(5,0x3e,r);
   goto inc;
   }
  }else{
   if((unsigned)GetPlaneOrder(5)>(unsigned)GetPlaneOrder(6)){
   GetGameState()->orderPlane5=2;
   GetGameState()->orderPlane6=3;
   ComposePlanes(5,9);
   SwapPlaneOrder(5,6);
   if(g_macro.cancelLock!=1)StartCrossFadeRect(6,0x3e,r);
   goto inc;
   }
  }
  s->step=3;break;
 inc:
  ++s->step;return;
 case 2:
  if(IsCrossFadeDone()){++s->step;return;}
  break;
 case 3:
  g_macro.decoding=1;EndMacroTask(task);return;
 }
}

/* BG n, plane, x, y ("CSakuraMacro::DecodeBg"): loads background n (bg%d.spr; 0: none) on plane 5 or 6, scrolled
   to (x, y) in 2-pixel units; its hit areas are loaded again when the click wait needs them. */
void DecodeBg(CGameTask* task) {
  int failed = 0;
  unsigned short* args;
  char* name;
  if (!IsTaskAlive(task->owner)) { EndMacroTask(task); return; }
  args = (unsigned short*)::operator new(8);
  args[0] = MacroReadValueInt(); args[1] = MacroReadValueInt(); args[2] = MacroReadValueInt(); args[3] = MacroReadValueInt();
  if (args[0]) {
    name = (char*)::operator new(0x100);
    wsprintfA(name, "%s%s%d%s", "sakura1\\bg\\", "bg", (int)args[0], ".spr");
    if (args[1] == 0) {
      if (g_macro.bgAreas && args[0] != g_macro.bgAreasId) { ::operator delete(g_macro.bgAreas); g_macro.bgAreas = 0; g_macro.bgAreasId = 0; }
      if (!LoadBg(name, 5, 0)) { DebugTrace1("CSakuraMacro::DecodeBg File Not Found %s\n", name); failed = 1; }
      else {
        GetGameState()->bgPlane5 = args[0];
        Plane* plane = GetPlane(5);
        plane->scrollX = args[2] * 2; if (plane->scrollX + plane->viewWidth > plane->width) plane->scrollX = plane->width - plane->viewWidth;
        plane->scrollY = args[3] * 2; if (plane->scrollY + plane->viewHeight > plane->height) plane->scrollY = plane->height - plane->viewHeight;
      }
    } else {
      if (g_macro.fgAreas && args[0] != g_macro.fgAreasId) { ::operator delete(g_macro.fgAreas); g_macro.fgAreas = 0; g_macro.fgAreasId = 0; }
      if (!LoadBg(name, 6, 0)) { DebugTrace1("CSakuraMacro::DecodeBg File Not Found %s\n", name); failed = 1; }
      else {
        GetGameState()->bgPlane6 = args[0];
        Plane* plane = GetPlane(6);
        plane->scrollX = args[2] * 2; if (plane->scrollX + plane->viewWidth > plane->width) plane->scrollX = plane->width - plane->viewWidth;
        plane->scrollY = args[3] * 2; if (plane->scrollY + plane->viewHeight > plane->height) plane->scrollY = plane->height - plane->viewHeight;
      }
    }
    ::operator delete(name);
  } else {
    if (args[1] == 0) {
      if (g_macro.bgAreas) { ::operator delete(g_macro.bgAreas); g_macro.bgAreas = 0; g_macro.bgAreasId = 0; }
      GetGameState()->bgPlane5 = 0;
      ClearSurface(5, 1);
    } else {
      if (g_macro.fgAreas) { ::operator delete(g_macro.fgAreas); g_macro.fgAreas = 0; g_macro.fgAreasId = 0; }
      GetGameState()->bgPlane6 = 0;
      ClearSurface(6, 1);
    }
  }
  ::operator delete(args);
  if (!failed) g_macro.decoding = 1;
  EndMacroTask(task);
}

/* WAIT frames ("CSakuraMacro::DecodeWait"). */
void DecodeWait(CGameTask* task) {
  MacroTaskState* s = (MacroTaskState*)task->data;
  g_macro.decoding = 0;
  switch (s->step) {
  case 2:
    EndMacroTask(task);
    g_macro.decoding = 1;
    if (g_macro.trace) { DebugTrace0("Decodewait Finish\n"); return; }
    return;
  case 1:
    if (GetTimerElapsed(g_macro.waitTimer, 0, 0) > s->value) {
      GetTimerElapsed(g_macro.waitTimer, 0, 1);
      s->step++;
      return;
    }
    return;
  case 0:
    s->value = MacroReadValueInt();
    g_macro.waitTimer = CreateTimer();
    s->step++;
    if (g_macro.trace) DebugTrace2("Decodewait Start %x->%x\n", s->value2, s->value);
    return;
  }
}

/* CHARA n, face, x ("CSakuraMacro::DecodeChara"): shows character n (nc%d.spr) with an expression at x, with
   a fade out and in; 0 takes it away. Its arguments are kept in the task's data2. */
void DecodeChara(CGameTask* task) {
  unsigned short *args=(unsigned short*)task->data2;
  char *st=(char*)task->data; MacroTaskState* s=(MacroTaskState*)st;
  char *buf;
  int r;
  RECT rc;
  if(!args){ volatile int *hp=(volatile int*)&st; args=(unsigned short*)*hp; }   /* (steering: the game re-reads the state's pointer from the stack) */
  if(!IsTaskAlive(task->owner)){EndMacroTask(task);return;}
  ((int (__stdcall *)(RECT*,int,int,int,int))SetRect)(&rc,0x20,0x10,0x260,0x150);
  switch(s->step){
  case 0:
    if(task->data2) ::operator delete(task->data2);
    args=(unsigned short*)::operator new(6);
    task->data2=args;
    args[0]=MacroReadValueInt(); args[1]=MacroReadValueInt(); args[2]=MacroReadValueInt(); MacroReadValueInt();
    GetGameState()->picture=args[0];
    if(g_macro.chara==args[0]&&g_macro.charaFace==args[1]){DebugTrace0("CHARA CANCELED\n");g_macro.decoding=1;EndMacroTask(task);return;}
    s->flag=0;
    if(g_macro.charaAreas&&args[0]!=g_macro.charaAreasId){::operator delete((void*)g_macro.charaAreas);g_macro.charaAreas=0;g_macro.charaAreasId=0;}
    if(g_macro.charaOn==0||g_macro.chara==args[0]||g_macro.chara==99||g_macro.chara==0||g_macro.cancelLock==1){
      s->count=0x1f; g_macro.charaOn=1;
      if(args[0]==0){FreeBustup(1);s->step=12;return;}
      s->step=2;return;
    }
    s->count=0;
    if(g_macro.charaOn==1||args[0]!=0){
      if(g_macro.fadedOut==1) FreeBustup(1);
      else {ComposePlanes(7,9);FreeBustup(1);StartCrossFadeRect(7,0x1f,rc);}
      DebugTrace0("CHARA FADEOUT\n");
    }
    ++s->step;goto endA;
  case 1:
    if(!IsCrossFadeDone())return;
    if(args[0]==0){s->step=12;return;}
    ++s->step;goto endA;
  case 2:
    FreeBustup(1);
    DebugTrace0("Remove Bustup\n");
    buf=(char*)::operator new(0x100);
    wsprintfA(buf,"%s%s%d%s","sakura1\\nc\\","nc",(int)args[0],".spr");
    ComposePlanes(7,9);
    if(g_macro.trace) DebugTrace3("LoadNC No:%d Face:%d x:%d\n",(int)args[0],(int)args[1],(int)args[2]);
    DebugTrace3("LoadNC No:%d Face:%d x:%d\n",(int)args[0],(int)args[1],(int)args[2]);
    r=LoadBustupAt(buf,0,args[1]-1,args[2],0,7);
    DebugTrace1("LoadNC End. NCLip=%d\n",r);
    if(r==-1){DebugTrace1("Error! %s Not Found\n",buf);GetGameState()->ncId=0;::operator delete((void*)buf);EndMacroTask(task);return;}
    GetGameState()->ncId=(char)r;
    ::operator delete((void*)buf);
    if(g_macro.bgOn==1&&(g_macro.charaOn==0||g_macro.chara!=args[0])){
      g_macro.charaOn=1;
      if(g_macro.fadedOut!=1&&g_macro.cancelLock!=1) StartCrossFadeRect(7,0x1f,rc);
      DebugTrace0("CHARA FADEIN\n");
      PauseBustup();
    }
    {char *q=st; q[0xc]=0x1e; ++q[1];}
    DebugTrace1("Create Chara End. CrossFadeEnd = %d\n",IsCrossFadeDone());
    return;
  case 3:
    if(!IsCrossFadeDone())return;
    if(g_macro.bgOn==1) ResumeBustup();
    ++s->step;return;
  case 4:
    g_macro.chara=args[0]; g_macro.charaFace=args[1];
    break;
  case 12:
    DebugTrace0("CLS Chara\n");
    g_macro.chara=args[0];
    if(g_macro.chara==99) g_macro.chara=0;
    g_macro.charaFace=args[1];
    GetGameState()->ncId=0;
    g_macro.charaOn=0;
    break;
  default:
    DebugTrace1("default:%d\n",s->step);
    return;
  }
  g_macro.decoding=1;EndMacroTask(task);
endA:;
}

/* Takes the character away. */
void MacroClearChara(void) { FreeBustup(1); g_macro.chara = 0; g_macro.charaFace = 0; GetGameState()->ncId = 0; g_macro.charaOn = 0; }

/* FACE n ("CSakuraMacro::DecodeFace"): the face beside the message window (0: none), faded in. */
void DecodeFace(CGameTask* task){
  int StartCrossFadeRect(int, int, RECT);
  int id; MacroTaskState* s = (MacroTaskState*)task->data; RECT r;
  if (!IsTaskAlive(task->owner)) { EndMacroTask(task); return; }
  ((int (__stdcall*)(void*, int, int, int, int))SetRect)(&r, 32, 354, 112, 450);
  switch (s->step) {
  case 0: {
    short face = MacroReadValueInt(); *(short*)&s->value2 = face;
    if ((!g_macro.faceOn && !face) || g_macro.face == face) { EndMacroTask(task); g_macro.decoding = 1; return; }
    if (!g_macro.faceOn) { g_macro.faceOn = 1; s->step = 2; return; }
    break;
  }
  case 1: ComposePlanes(8, 9); FreeFace(); FillFaceArea(1); ClearMessageWindow(); if (g_macro.cancelLock) goto advance; goto draw;
  case 2: if (!IsCrossFadeDone()) return; if (!*(short*)&s->value2) { s->step = 12; return; } break;
  case 3: {
    g_macro.face = *(short*)&s->value2; ComposePlanes(8, 9); ClearMessageWindow();
    id = LoadFace(*(unsigned int*)&g_macro.face & 65535);   /* (the word read as a dword, as the game's code does) */
    DebugTrace2("LoadFace No=%d FaceLip=%d\n", *(unsigned int*)&g_macro.face & 65535, id);
    if (id == -1) { s->step = 13; return; }
    GetGameState()->faceId = id;
    if (g_macro.cancelLock == 1) goto advance;
draw:
    StartCrossFadeRect(8, 15, r);
advance:
    ++s->step; return;
  }
  case 4: {
    if (!IsCrossFadeDone()) return;
    int* data = (int*)::operator new(16); int* next = data; *next++ = 1; *next++ = 2; *next++ = 1; *next = 0;
    StartWindowFaceBlink(data, 0, 0, 50); ++s->step; return;
  }
  case 12: g_macro.face = 0; GetGameState()->faceId = 0; g_macro.faceOn = 0; FreeFace(); break;
  case 5: case 13: g_macro.decoding = 1; EndMacroTask(task); return;
  default: DebugTrace1("default:%d\n", (unsigned)s->step); return;
  }
  ++s->step;
}

/* Takes the face away. */
void MacroClearFace() { g_macro.face = 0; GetGameState()->faceId = 0; g_macro.faceOn = 0; FreeFace(); }

/* MUSIC n ("CSakuraMacro::DecodeMusic"): fades the music out, then plays sakura1\bgm\ the n-th of g_musicNames
   (0: none). */
void DecodeMusic(CGameTask* task){
  unsigned short id; char* name;
  MacroTaskState* s = (MacroTaskState*)task->data;
  unsigned char step = s->step;
  switch (step) {
  case 0: case 9: ++s->step; return;
  case 1: BgmSetVolume(0, 60); ++s->step; return;
  case 2: if (BgmFadeDone()) { BgmSetVolume(100, 0); BgmStop(); ++s->step; } return;
  case 3: { short v = MacroReadValueInt(); *(short*)&s->value = v; if (!v) { s->step = 9; return; } goto next; }
  case 4: {
    id = s->value; name = (char*)::operator new(256);
    wsprintfA(name, "%s%s%s", "sakura1\\bgm\\", g_musicNames[id - 1], ".wav");
    if (!BgmPlay(name)) {
      DebugTrace2("CSakuraMacro::DecodeMusic File Not Found %s %d\n", name, (unsigned)id);
      ::operator delete(name); s->step = 9; return;
    }
    ::operator delete(name);
next:
    ++s->step; return;
  }
  case 5: s->step = 9; return;
  case 10: g_macro.decoding = 1; EndMacroTask(task);
  }
}

/* SCROLL's arguments. */
struct ScrollArgs {
  unsigned char plane;      /* 0: plane 5, else 6 */
  unsigned char direction;  /* 0..7, from the right counterclockwise (unclear which way is up) */
  unsigned char step;       /* in 2-pixel units */
  unsigned char interval;   /* in frames */
  unsigned short total;
  unsigned char wait;       /* 0: the script goes on while it scrolls */
  unsigned char pad_7;
};

/* SCROLL plane, direction, step, interval, total, wait ("CSakuraMacro::DecodeScroll"): scrolls a background in one
   of eight directions; A[1] is 0 while it scrolls. Its arguments are kept in the task's data2. */
void DecodeScroll(CGameTask* task){
ScrollArgs* old=(ScrollArgs*)task->data2;
MacroTaskState* s=(MacroTaskState*)task->data;
ScrollArgs* args=old;
if(!args)args=(ScrollArgs*)*(char* volatile*)&task;   /* (steering: the game re-reads the task's pointer from the stack) */
switch(s->step){
case 0:
if(old)::operator delete((void*)old);
args=(ScrollArgs*)::operator new(sizeof(ScrollArgs));task->data2=args;
args->plane=MacroReadValueInt();args->direction=MacroReadValueInt();args->step=MacroReadValueInt();args->interval=MacroReadValueInt();args->total=MacroReadValueInt();args->wait=MacroReadValueInt();
g_macro.varA[1]=0;s->count=0;if(!args->wait)g_macro.decoding=1;++s->step;return;
case 1:
if(++s->count>=10){
int x=0,y=0;
switch(args->direction){
case 0:x=args->step;break;
case 1:x=args->step;y=-x;break;
case 2:y=-args->step;break;
case 3:x=-args->step;y=x;break;
case 4:x=-args->step;break;
case 5:y=args->step;x=-y;break;
case 6:y=args->step;break;
case 7:x=args->step;y=x;break;
}
if(!args->plane){g_macro.bgScroll=StartPlaneScroll(5,y*2,x*2,(args->interval*1000)/60,(unsigned)args->total);SetHandleAutoClear(&g_macro.bgScroll);}
else{g_macro.fgScroll=StartPlaneScroll(6,y*2,x*2,(args->interval*1000)/60,(unsigned)args->total);SetHandleAutoClear(&g_macro.fgScroll);}
DebugTrace4("Scroll x=%d y=%d Interval=%d Total=%d\n",y,x,(args->interval*1000)/60,(unsigned)args->total);
++s->step;}return;
case 2:if(!args->plane){if(!g_macro.bgScroll){DebugTrace0("Scroll BG end\n");++s->step;}}else if(!g_macro.fgScroll){DebugTrace0("Scroll FG end\n");++s->step;}return;
case 3:if(args->wait==1)g_macro.decoding=1;g_macro.varA[1]=1;EndMacroTask(task);
}
}

/* TITLE ("CSakuraMacro::DecodeTitle"): the chapter's title picture and its jingle. */
void DecodeTitle(CGameTask* task) {
MacroTaskState* s=(MacroTaskState*)task->data;
switch(s->step) {
case 0: ComposePlanes(8,9);MacroClearChara();MacroClearFace();FillFaceArea(1);ClearMessageWindow();DestroyMessageWindow();
if(g_macro.windowOn==1)s->count=0;else s->count=1;
g_macro.windowOn=0;g_macro.bgOn=0;g_macro.charaOn=0;
SetPlaneEnabled(5,0);SetPlaneEnabled(6,0);SetPlaneEnabled(7,0);SetPlaneEnabled(8,0);HideShadeBg();StartCrossFade(8,62);HideMouseCursor();++s->step;return;
case 1:if(IsCrossFadeDone())++s->step;return;
case 2: {
ComposePlanes(8,9);SetPlaneEnabled(8,1);
unsigned id=((unsigned char*)&GetGameState()->scene)[1];   /* the chapter */
char* buf=(char*)::operator new(256);
wsprintfA(buf,"%s%s%d%s","sakura1\\TITLE\\","TITLE",(id&65535),".spr");
LoadPicture(buf,0,0,0,8);::operator delete((void*)buf);StartCrossFade(8,62);++s->step;return;}
case 3:if(IsCrossFadeDone()){
unsigned id=((unsigned char*)&GetGameState()->scene)[1];   /* the chapter */char* buf=(char*)::operator new(256);
if((unsigned short)id<8) wsprintfA(buf,"%s%s%d%s","sakura1\\system\\SE\\","intro",1,".wav"); else if((unsigned short)id!=10) wsprintfA(buf,"%s%s%d%s","sakura1\\system\\SE\\","intro",2,".wav"); else wsprintfA(buf,"%s%s%d%s","sakura1\\system\\SE\\","intro",3,".wav");
SePlay(buf);::operator delete((void*)buf);g_macro.timer=CreateTimer();++s->step;}return;
case 4:if(GetTimerElapsed(g_macro.timer,0,0)>360||IsButtonPressed(0)||IsButtonPressed(1)||IsButtonHeld(2)){GetTimerElapsed(g_macro.timer,0,1);++s->step;}return;
case 5:++s->step;return;
case 6:ComposePlanes(8,9);ClearSurface(8,1);StartCrossFade(8,62);++s->step;return;
case 7:if(IsCrossFadeDone()){if(!s->count)g_macro.windowOn=1;ComposePlanes(8,9);ShowMessageWindow();StartCrossFade(8,31);++s->step;}return;
case 8:if(IsCrossFadeDone()){ShowMouseCursor();++s->step;}return;
case 9:g_macro.decoding=1;EndMacroTask(task);return;
}
}

/* MOVIE n ("CSakuraMacro::DecodeMovie"): plays Movie\MovieNNN.mpg (from chapter 8 on, n + 100), unless the debug
   menu skips the movies; a button stops it. */
void DecodeMovie(CGameTask* task){
RECT GetMovieWindowRect();
int ClearSurfaceRect(int,RECT,int);
int StartCrossFadeRect(int,int,RECT);
RECT r;
MacroTaskState* s=(MacroTaskState*)task->data;
if(!IsTaskAlive(task->owner)){EndMacroTask(task);return;}
switch(s->step){
case 0:SeStopStatic(-1);BgmStop();VoiceStop();SeStop();HideMouseCursor();++s->step;return;
case 1:ClearSurface(13,1);++s->step;return;
case 3:{unsigned short id=MacroReadValueInt();
if((GetGameState()->scene&0xff00)>=0x800)id+=100;
char* buf=(char*)::operator new(256);
wsprintfA(buf,"%s%s%.03d%s","Movie\\","Movie",(unsigned)id,".mpg");
DebugTrace2("ANIMENO=%d Filename=%s\n",(unsigned)id,buf);
if(GetSystemData()->skipMovie!=1){SetRedraw(0,1);if(!PlayMovieInWindow(buf))DebugTrace1("ANIME File %s Cannot Open\n",buf);}
::operator delete((void*)buf);++s->step;return;}
case 4:++s->step;return;
case 5:if(!MovieGetState()){r=GetMovieWindowRect();
ClearSurfaceRect(8,r,1);BltScreen(13,8,1);ComposePlanes(8,9);ClearSurfaceRect(8,r,1);StartCrossFadeRect(8,62,r);SetRedraw(0,0);SetRedraw(14,1);++s->step;return;}
if(IsButtonPressed(1)||IsButtonPressed(3))MovieEnd();return;
case 2:case 6:if(IsCrossFadeDone())s->step++;break;
case 7:ShowMouseCursor();g_macro.decoding=1;EndMacroTask(task);return;
}
}

/* SELECT n ("CSakuraMacro::DecodeSelect"): a choice, message n's lines; A[0] its answer. */
void DecodeSelect(CGameTask* task){
  MacroTaskState* s = (MacroTaskState*)task->data;
  if (!IsTaskAlive(task->owner)) { EndMacroTask(task); return; }
  switch (s->step) {
  case 0: {
    unsigned short id = MacroReadValueInt();
    MacroMessage* message = (MacroMessage*)::operator new(sizeof(MacroMessage));
    MacroGetMessage(message, id);
    StartLipsChoice(message->text, 0);
    ::operator delete(message);
    ++s->step;
    break;
  }
  case 1:
    if (IsLipsDone() == 1) { g_macro.decoding = 1; g_macro.varA[0] = GetLipsResult(); EndMacroTask(task); }
    break;
  }
}

/* LIPS n, time ("CSakuraMacro::DecodeLips"): the LIPS, the timed choice; A[0] its answer. */
void DecodeLips(CGameTask* task){
  MacroTaskState* s = (MacroTaskState*)task->data;
  if (!IsTaskAlive(task->owner)) { EndMacroTask(task); return; }
  switch (s->step) {
  case 0: {
    unsigned short id = MacroReadValueInt();
    int time = MacroReadValueInt();
    MacroMessage* message = (MacroMessage*)::operator new(sizeof(MacroMessage));
    MacroGetMessage(message, id);
    StartLipsChoice(message->text, time);
    ::operator delete(message);
    ++s->step;
    break;
  }
  case 1: {
    unsigned int done = IsLipsDone();
    if (done == 1) { g_macro.decoding = done; g_macro.varA[0] = GetLipsResult(); EndMacroTask(task); }
    break;
  }
  }
}

/* TEFFECT a, b: the message window's effect (unclear), 10 or 11. */
void DecodeTeffect(void)
{
  MacroReadValueInt();
  short on = MacroReadValueInt();
  if (on == 1) { PlaySoundEffect(10); g_macro.decoding = 1; return; }
  PlaySoundEffect(0xb);
  g_macro.decoding = 1;
}

/* SE n: plays sakura1\se\SEnnnn.wav (0: stops it). */
void DecodeSe() {
  unsigned short id = MacroReadValueInt(); MacroReadValueInt(); MacroReadValueInt();
  if (id == 0) { SeStop(); return; }
  SeStop(); char* name = (char*)::operator new(256);
  wsprintfA(name, "%s%s%0.4d%s", "sakura1\\se\\", "SE", (unsigned int)id, ".wav");
  DebugTrace1("Play SE File = %s\n", name); SePlay(name); ::operator delete(name);
}

/* PCM n: plays the chapter's sakura1\se\ADPccnnn.wav. */
void DecodePcm() {
  unsigned short id = MacroReadValueInt(); MacroReadValueInt();
  unsigned char chapter = GetGameState()->scene >> 8;
  SeStop(); char* name = (char*)::operator new(256);
  wsprintfA(name, "%s%s%.02d%.03d%s", "sakura1\\se\\", "ADP", (unsigned int)chapter, (unsigned int)id, ".wav");
  DebugTrace1("Play PCM File = %s\n", name); SePlay(name); ::operator delete(name);
}


/* MOVE place, floor ("CSakuraMacro::DecodeMove"): the player chooses where Ogami goes on the map (MapOpen); A[0]
   the place chosen. */
void DecodeMove(CGameTask* task)
{
  MacroTaskState* s = (MacroTaskState*)task->data;
  if (IsTaskAlive(task->owner)) {
    if (GetGameState()->forceSkip == 0 || GetGameState()->scene != 0x108) {
      switch (s->step) {
      case 0:
        if (g_macro.windowOn == 0) { s->step = 2; return; }
        ComposePlanes(8, 9);
        SetPlaneEnabled(5, 0);
        SetPlaneEnabled(6, 0);
        SetPlaneEnabled(7, 0);
        SetPlaneEnabled(8, 0);
        MacroClearChara();
        MacroClearFace();
        FillFaceArea(1);
        ClearMessageWindow();
        DestroyMessageWindow();
        g_macro.windowOn = 0;
        g_macro.bgOn = 0;
        HideShadeBg();
        StartCrossFade(8, 0x3e);
        s->step++;
        return;
      case 1:
        if (IsCrossFadeDone()) s->step++;
        return;
      case 2: {
        if (g_macro.charaOn == 1) {
          GetGameState()->ncId = 0;
          g_macro.chara = 99;
          g_macro.charaOn = 0;
          FreeBustup(1);
        }
        int a = ((unsigned short (*)(...))MacroReadValue)();
        int b = ((unsigned short (*)(...))MacroReadValue)();
        DebugTrace2("Set MapSeq no:%d floor:%d\n", a, b);
        MapOpen((CGameTask*)task->owner, a, b);
        s->step++;
        return;
      }
      case 3:
        if (MapGetSeqState() == 4) { MapSetSeqState(7); s->step++; }
        return;
      case 4:
        if (MapGetSeqState() == 9) s->step++;
        return;
      case 5:
        g_macro.varA[0] = MapGetSeqData()->spot;
        break;
      default:
        return;
      }
    }
    g_macro.decoding = 1;
  }
  EndMacroTask(task);
}

/* DISPMAP place, floor ("CSakuraMacro::DecodeDispmap"): the same, the map only shown (its state 9 at once). */
void DecodeDispmap(CGameTask* task)
{
  MacroTaskState* s = (MacroTaskState*)task->data;
  if (IsTaskAlive(task->owner)) {
    if (GetGameState()->forceSkip == 0 || GetGameState()->scene != 0x108) {
      switch (s->step) {
      case 0:
        if (g_macro.windowOn == 0) { s->step = 2; return; }
        ComposePlanes(8, 9);
        SetPlaneEnabled(5, 0);
        SetPlaneEnabled(6, 0);
        SetPlaneEnabled(7, 0);
        SetPlaneEnabled(8, 0);
        MacroClearChara();
        MacroClearFace();
        FillFaceArea(1);
        ClearMessageWindow();
        DestroyMessageWindow();
        g_macro.windowOn = 0;
        g_macro.bgOn = 0;
        HideShadeBg();
        StartCrossFade(8, 0x3e);
        s->step++;
        return;
      case 1:
        if (IsCrossFadeDone()) s->step++;
        return;
      case 2: {
        if (g_macro.charaOn == 1) {
          g_macro.chara = 99;
          g_macro.charaOn = 0;
          FreeBustup(1);
        }
        int a = ((unsigned short (*)(...))MacroReadValue)();
        int b = ((unsigned short (*)(...))MacroReadValue)();
        DebugTrace2("Set MapSeq no:%d floor:%d\n", a, b);
        MapOpen((CGameTask*)task->owner, a, b);
        s->step++;
        return;
      }
      case 3:
        if (MapGetSeqState() == 4) { MapSetSeqState(9); s->step++; }
        return;
      case 4:
        g_macro.varA[0] = MapGetSeqData()->spot;
        break;
      default:
        return;
      }
    }
    g_macro.decoding = 1;
  }
  EndMacroTask(task);
}

/* GO place, mode ("CSakuraMacro::DecodeGo"): Ogami walks to a place on the open map, which then closes. */
void DecodeGo(CGameTask* task){
  MacroTaskState* s = (MacroTaskState*)task->data;
  if (!IsTaskAlive(task->owner)) { EndMacroTask(task); return; }
  switch (s->step) {
  case 0: {
    unsigned short v[1] = { MacroReadValue() }; MapGetSeqData()->destPlace = v[0];
    v[0] = MacroReadValue(); MapGetSeqData()->destMode = v[0];
    DebugTrace2("DecodeGo MapTargetNo = %d MapFlag = %d\n", MapGetSeqData()->destPlace, MapGetSeqData()->destMode);
    MapSetSeqState(16); ++s->step; break;
  }
  case 1:
    if (21 == MapGetSeqState()) {
      g_macro.decoding = 1; MapClose(); g_macro.bgOn = 0; g_macro.charaOn = 0;
      g_macro.windowOn = IsPlaneEnabled(8) != 0; g_macro.chara = 99; EndMacroTask(task);
    }
    break;
  }
}

/* Command 0x24 from, to: A[0] = the first place on the way through the theatre (MapFindPathTeito). */
void DecodeMapRoute(void) { int from = MacroReadValueInt(); int to = MacroReadValueInt(); g_macro.varA[0] = MapFindPathTeito(from, to); }

/* Command 0x1B n, address, cursor: hit area n of the click wait leads to address (n = 0 clears them all). */
void DecodeClickArea(){
  unsigned short n = MacroReadValueInt();
  if (!n) {
    MacroClickArea* area = g_macro.clickAreas; int i = 100;
    do { area->address = 0; area->cursor = 0; area++; } while (--i);
    ++g_macro.pc; MacroReadValueInt(); return;
  }
  unsigned short address = *g_macro.pc++;
  g_macro.clickAreas[n].address = ByteSwap16Int(address);
  switch ((unsigned short)MacroReadValueInt()) {
  case 0: g_macro.clickAreas[n].cursor = 0; return;
  case 1: g_macro.clickAreas[n].cursor = 3; return;
  case 2: g_macro.clickAreas[n].cursor = 6; return;
  case 3: g_macro.clickAreas[n].cursor = 9; return;
  case 4: g_macro.clickAreas[n].cursor = 15; return;
  case 5: g_macro.clickAreas[n].cursor = 21; return;
  case 6: g_macro.clickAreas[n].cursor = 18; return;
  case 7: g_macro.clickAreas[n].cursor = 12; return;
  }
}

/* Command 8 n: clears hit area n of the click wait (0: all of them). */
void DecodeClickAreaClear(void)
{
  unsigned short n = MacroReadValueInt();
  if (n == 0) {
    MacroClickArea* area = g_macro.clickAreas; int i = 100;
    do { area->address = 0; area->cursor = 0; area++; } while (--i);
    return;
  }
  g_macro.clickAreas[n].address = 0;
  g_macro.clickAreas[n].cursor = 0;
}

/* CLICKWAIT ("CSakuraMacro::DecodeClickwaitToy"): the player clicks a hit area of the character or the backgrounds;
   the script goes on at its address like a call (A[0] the area), RETURN comes back. */
void DecodeClickwaitToy(CGameTask* task){
  unsigned char MacroHitTest(unsigned short x, unsigned short y);
  void MacroSetCursorIcon(int cursor);
  MacroTaskState* s = (MacroTaskState*)task->data;
  if (!IsTaskAlive(task->owner)) { EndMacroTask(task); return; }
  switch (s->step) {
  case 0:
    StartIconSeq();
    MoveCursor(GetGameState()->cursorX, GetGameState()->cursorY);
    MacroSetCursorIcon(0); MacroPush(g_macro.condition); MacroPushCall((int)g_macro.pc); MacroPushCall(g_macro.sp);
    if (g_macro.charaOn == 1) MacroLoadCharaAreas();
    MacroLoadBgAreas(); MacroLoadFgAreas(); s->count = 0; ++s->step; break;
  case 1:
    if (s->count < 30) ++s->count;
    int x = GetCursorX(); int y = GetCursorY(); unsigned char area = MacroHitTest(x, y);
    if (IsButtonPressed(1)) { MacroHitTest(x, y); DebugTrace1("no=%d\n", area); return; }
    if (IsButtonPressed(0) && area && GetIcon() && s->count == 30) {
      g_macro.field_52 = 99; g_macro.varA[0] = area; EndIconSeq();
      MacroJump(g_macro.clickAreas[area].address); EndMacroTask(task);
      g_macro.decoding = 1; g_macro.clickX = x + 24; g_macro.clickY = y + 24;
      GetGameState()->cursorX = x; GetGameState()->cursorY = y;
    }
    break;
  }
}

/* The hit areas of the character shown (nc%02d.spr's), if not loaded yet. */
int MacroLoadCharaAreas(void) {
  unsigned short id = GetGameState()->picture;
  if (id != g_macro.charaAreasId) {
    if (g_macro.charaAreas) { ::operator delete(g_macro.charaAreas); g_macro.charaAreas = 0; }
    g_macro.charaAreasId = 0;
    if (id) {
      char* name = (char*)::operator new(256);
      wsprintfA(name, "%s%s%.02d%s", "sakura1\\nc\\", "nc", id, ".spr");
      g_macro.charaAreas = LoadHitAreas(name);
      if (!g_macro.charaAreas) { ::operator delete(name); return 0; }
      ::operator delete(name); g_macro.charaAreasId = id;
    }
  }
  return 1;
}

/* The background's on plane 5. */
int MacroLoadBgAreas(void) {
  unsigned short id = GetGameState()->bgPlane5;
  if (id != g_macro.bgAreasId) {
    if (g_macro.bgAreas) { ::operator delete(g_macro.bgAreas); g_macro.bgAreas = 0; }
    g_macro.bgAreasId = 0;
    if (id) {
      char* name = (char*)::operator new(256);
      wsprintfA(name, "%s%s%.02d%s", "sakura1\\bg\\", "bg", id, ".spr");
      g_macro.bgAreas = LoadHitAreas(name);
      if (!g_macro.bgAreas) { ::operator delete(name); return 0; }
      ::operator delete(name); g_macro.bgAreasId = id;
    }
  }
  return 1;
}

/* The background's on plane 6. */
int MacroLoadFgAreas(void) {
  unsigned short id = GetGameState()->bgPlane6;
  if (id != g_macro.fgAreasId) {
    if (g_macro.fgAreas) { ::operator delete(g_macro.fgAreas); g_macro.fgAreas = 0; }
    g_macro.fgAreasId = 0;
    if (id) {
      char* name = (char*)::operator new(256);
      wsprintfA(name, "%s%s%.02d%s", "sakura1\\bg\\", "bg", id, ".spr");
      g_macro.fgAreas = LoadHitAreas(name);
      if (!g_macro.fgAreas) { ::operator delete(name); return 0; }
      ::operator delete(name); g_macro.fgAreasId = id;
    }
  }
  return 1;
}

/* The hit area under the cursor at (x, y), for the click wait: the screen's edges (96..99; 95 if that area is set),
   the character's, then the backgrounds' from the front. 0: none, or none the script set. */
unsigned char MacroHitTest(unsigned short x, unsigned short y){
  unsigned char MacroHitTestAreas(MapAreas* areas, short x, short y);
  void MacroSetCursorIcon(short cursor);
  unsigned char id = 0;
  if (x < 32) id = 97;
  if (x > 608) id = 99;
  if (y < 16) id = 96;
  if (y > 336) id = 98;
  if (id && g_macro.clickAreas[95].cursor) id = 95;
  if (!id) {
    if (g_macro.charaOn == 1) id = MacroHitTestAreas(g_macro.charaAreas, GetBustupWidth(1) + 32, GetBustupHeight(1) + 16);
    if (!id) {
      if (GetPlaneOrder(5) > GetPlaneOrder(6)) {
        id = MacroHitTestAreas(g_macro.bgAreas, 32, 16); if (!id) id = MacroHitTestAreas(g_macro.fgAreas, 32, 16);
      } else {
        id = MacroHitTestAreas(g_macro.fgAreas, 32, 16); if (!id) id = MacroHitTestAreas(g_macro.bgAreas, 32, 16);
      }
    }
  }
  if (id && id < 100 && g_macro.clickAreas[id].cursor) MacroSetCursorIcon(g_macro.clickAreas[id].cursor);
  else { id = 0; MacroSetCursorIcon(0); }
  if (!GetIcon()) return 0;
  return id;   /* (steering: id, or 0 when GetIcon says so) */
}

#pragma optimize("a", on)
/* The highest hit area of a picture's (below 100) under the cursor, the picture at (x, y): its corners are big-endian,
   in 2-pixel units. */
unsigned char MacroHitTestAreas(MapAreas* areas,short x,short y){unsigned char* p=(unsigned char*)areas;if(!p)return 0;unsigned short n=*p++;unsigned char best=0;if(!n)return 0;unsigned short mx=GetCursorX(),my=GetCursorY();if(n>0){unsigned i=n;do{unsigned char v=*p++;unsigned short a=*p*256;p++;a+=*p;p++;unsigned short b=*p*256;p++;b+=*p;p++;unsigned short c=*p*256;p++;c+=*p;p++;unsigned short d=*p*256;p++;d+=*p;p++;a=x+a*2;b=y+b*2;c=x+c*2;d=y+d*2;if(a>c){unsigned short t=a;a=c;c=t;}if(b>d){unsigned short t=b;b=d;d=t;}if(mx>=a&&mx<=c&&my>=b&&my<=d&&best<v&&v<100)best=v;}while(--i);}return best;}
#pragma optimize("", on)
/* Sets the cursor's shape (SetIcon) over a hit area. */
void MacroSetCursorIcon(unsigned cursor)
{
  char mode = GetIcon();
  /* (both ways the same, as the game's code is: the modes' test is kept) */
  if (mode != 0 && mode != 3 && mode != 6 && mode != 9 && mode != 12 && mode != 15 && mode != 18 && mode != 21 && mode != 99) {
    SetIcon(cursor);
    return;
  }
  SetIcon(cursor);
}

/* ITEM n, m ("CSakuraMacro::DecodeItem"): shows item n (sakura1\item\itemNN.spr; from 100 full screen), sliding in;
   ITEM 0 slides it out again. */
void DecodeItem(CGameTask* task)
{
  char name[256];
  RECT rect;
  short item;
  MacroTaskState* s = (MacroTaskState*)task->data;
  if (!IsTaskAlive(task->owner)) {
    EndMacroTask(task);
    return;
  }
  switch (s->step) {
  case 0:
    item = MacroReadValueInt();
    if (item != 0) {
      GetGameState()->field_1C = item;
      s->item = (unsigned char)item;
      s->item2 = MacroReadValueInt();
      g_macro.itemShown = 1;
      s->step++;
    } else {
      MacroReadValueInt();
      if (g_macro.itemShown == 0) goto case9;
      s->step = 5;
    }
    DebugTrace1("lpTask->flag = %d\n", s->item);
    return;
  case 1:
    wsprintfA(name, "%s%s%.02d%s", "sakura1\\item\\", "item", s->item, ".spr");
    LoadPicture(name, 0, 0, 0, 0xc);
    if (s->item >= 0x100) DebugTrace1("Item Sprite Set: Item No %d is too large!\n", s->item);
    if (s->item < 100) {
      SetRect(&rect, 0, 0, 0xe0, 0xe0);
      g_macro.itemSprite = NewSpriteFromSurface(0xd0, 0x40, GetSurface(0xc), &rect, 0);
      s->step++;
      return;
    }
    SetRect(&rect, 0, 0, 0x280, 0x1e0);
    g_macro.itemSprite = NewSpriteFromSurface(0, 0, GetSurface(0xc), &rect, 0);
    s->step++;
    return;
  case 2:
    if (s->item >= 0x100) DebugTrace1("Item Sprite Put: Item No %d is too large!\n", s->item);
    if (g_macro.itemEntry != 0) RemoveSprBufVarChecked(&g_macro.itemEntry);
    g_macro.itemEntry = PutSprite("DecodeItem", g_macro.itemSprite, 0, 0, 8, 1, 0, 0);
    if (s->item < 200) {
      ShrinkSpriteBounds(g_macro.itemSprite, 0, 0);
      SetRedraw(0xe, 1);
      s->step++;
      return;
    }
    SetRedraw(0xe, 1);
    s->step = 4;
    return;
  case 3:
    if (s->item < 100)
      g_macro.itemSlide = StartSpriteMotion(g_macro.itemSprite, 0, 100, 0xc, 0, 100, 0xc, 1, 0x21);
    else
      g_macro.itemSlide = StartSpriteMotion(g_macro.itemSprite, 0, 100, 0xc, 0, 100, 0xc, 1, 0x21);
    SetHandleAutoClear(&g_macro.itemSlide);
    PlaySoundEffect(1);
    s->step++;
    return;
  case 4:
    if (g_macro.itemSlide != 0) return;
    s->step = 9;
    return;
  case 5:
    if (GetGameState()->field_1C < 200) {
      if (GetGameState()->field_1C < 100)
        g_macro.itemSlide = StartSpriteMotion(g_macro.itemSprite, 100, 0, 0xc, 100, 0, 0xc, 1, 0x21);
      else
        g_macro.itemSlide = StartSpriteMotion(g_macro.itemSprite, 100, 300, 0xc, 100, 300, 0xc, 1, 0x10);
      SetHandleAutoClear(&g_macro.itemSlide);
      PlaySoundEffect(2);
    }
    s->step++;
    return;
  case 6:
    if (g_macro.itemSlide != 0) return;
    if (s->item2 >= 0x100) DebugTrace1("Item SpriteBuffer Del: Item No %d is too large!\n", s->item2);
    if (g_macro.itemEntry != 0) RemoveSprBufVarChecked(&g_macro.itemEntry);
    g_macro.itemShown = 0;
    s->step++;
    return;
  case 7:
    FreeSpriteVar(&g_macro.itemSprite);
    s->step = 9;
    return;
  case 9:
  case9:
    EndMacroTask(task);
    g_macro.decoding = 1;
    return;
  }
}

/* WALL n ("CSakuraMacro::DecodeWall"): day (0) or night: the backgrounds redrawn for it, between fades. */
void DecodeWall(CGameTask* task)
{
  MacroTaskState* s = (MacroTaskState*)task->data;
  switch (s->step) {
  case 0:
    s->value = MacroReadValueInt();
    if (s->value == 0)
      GetGameState()->night = 1;
    else
      GetGameState()->night = 0;
    ComposePlanes(8, 9);
    ClearSurface(5, 1);
    ClearSurface(6, 1);
    ClearSurface(7, 1);
    SetPlaneEnabled(8, 1);
    FreeFace();
    FillFaceArea(1);
    ClearMessageWindow();
    DestroyMessageWindow();
    StartCrossFade(8, 0x3e);
    s->step++;
    return;
  case 2:
    ComposePlanes(8, 9);
    LoadWall(GetGameState()->scene, GetGameState()->night);
    SetPlaneEnabled(8, 1);
    StartCrossFade(8, 0x3e);
    s->step++;
    return;
  case 3:
    s->step++;
    return;
  case 4:
    if (IsCrossFadeDone() != 0) {
      ComposePlanes(8, 9);
      ShowMessageWindow();
      StartCrossFade(8, 0x1f);
      s->step++;
      return;
    }
    break;
  case 1:
  case 5:
    if (IsCrossFadeDone() != 0) { s->step++; return; }
    break;
  case 6:
    EndMacroTask(task);
    g_macro.decoding = 1;
    break;
  }
}

/* MINIGAME n ("CSakuraMacro::DecodeMinigame"): fades out and hands over to GameMain's minigame mode, the script's
   position saved to come back to. */
void DecodeMinigame(CGameTask* task)
{
  int r;
  int n;
  MacroTaskState* s = (MacroTaskState*)task->data;
  if (!IsTaskAlive(task->owner)) {
    EndMacroTask(task);
    return;
  }
  switch (s->step) {
  case 0:
    ComposePlanes(8,9);
    ClearSurface(5,1);
    ClearSurface(6,1);
    ClearSurface(7,1);
    SetPlaneEnabled(8,1);
    FreeBustup(1);
    FreeFace();
    FillFaceArea(1);
    ClearMessageWindow();
    DestroyMessageWindow();
    HideShadeBg();
    StartCrossFade(8,0x3e);
    s->step++;
    return;
  case 1:
    if (IsCrossFadeDone() == 1) { s->step++; return; }
    break;
  case 2:
    r = BgmIsStopped();
    if (r == 0) { BgmSetVolume(r,0x3c); s->step++; return; }
    s->step++;
    break;
  case 3:
    if (BgmFadeDone() != 0) {
      BgmSetVolume(100,0);
      SeStopStatic(-1);
      BgmStop();
      VoiceStop();
      SeStop();
      s->step++;
      return;
    }
    break;
  case 4:
    SetAdvMinigame((unsigned short)MacroReadValueInt());
    SystemData* system = GetSystemData();
    if (GetGameState()->minigame)
      system->field_10 = 1;
    else
      system->field_10 = 0;
    SetAdvRequest(2);
    n = g_macro.pc - g_macro.script;
    GetGameState()->scriptPos = n;
    GetGameState()->resume = 1;
    EndAdvScript();
    s->step++;
    break;
  }
}

/* func_0042A324 was its predecessor's jump table, not a function */

/* EYECATCH ("CSakuraMacro::DecodeEyecatch"): the eyecatch between two halves of a chapter: fades out, plays it
   (StartEyecatchMenu), loads the next scene's script and fades in on it. */
void DecodeEyecatch(CGameTask* task)
{
  int result;
  MacroTaskState* s = (MacroTaskState*)task->data;
  unsigned char step = s->step;
  switch(s->step) {
  case 0:
    ComposePlanes(8,9);
    func_0042A630();
    MacroReadValueInt();
    MacroClearChara();
    MacroClearFace();
    FillFaceArea(1);
    ClearMessageWindow();
    DestroyMessageWindow();
    s->count = 0x1f;
    s->frames = 0;
    if (g_macro.faceOn == 1) {
      g_macro.face = 0;
      g_macro.faceOn = 0;
    }
    if (g_macro.charaOn == 1) {
            GetGameState()->ncId = 0;
      g_macro.charaOn = 0;
            GetGameState()->picture = 99;
      g_macro.chara = 99;
      FreeBustup(1);
    }
    if (g_macro.bgOn == 1) {
      g_macro.bgOn = 0;
    }
    SetPlaneEnabled(5,0);
    SetPlaneEnabled(6,0);
    SetPlaneEnabled(7,0);
    HideShadeBg();
    StartCrossFade(8,0x3e);
    s->step++;
    return;
  case 1:
    result = IsCrossFadeDone();
    if (result == 0) {
      return;
    }
    result = BgmIsStopped();
    if (result == 0) {
      BgmSetVolume(0,0x3c);
      s->step++;
      return;
    }
    goto advance;
  case 2:
    result = BgmFadeDone();
    if (result != 0) {
      BgmSetVolume(100,0);
      SeStopStatic(-1);
      BgmStop();
      VoiceStop();
      SeStop();
      s->step++;
      return;
    }
    break;
  case 3:
next_step:
    s->step = step + 1;
    return;
  case 4:
    s->step = 6;
    return;
  case 6:
    StartEyecatchMenu();
    s->step++;
    return;
  case 7:
    result = IsEyecatchMenuRunning();
    if (result == 0) {
      s->step = 9;
      return;
    }
    break;
  case 9:
    result = MacroLoadNextScene();
    if (result == 0) {
      DebugTrace0("MacroLoad Error\n");
      s->step = 99;
      return;
    }
    g_macro.sp = 0;
    g_macro.callSp = 0;
    ComposePlanes(8,9);
    StartCrossFade(8,0x3e);
    goto advance;
  case 10:
    result = IsCrossFadeDone();
    if (result != 0) {
      SeStopStatic(-1);
      BgmStop();
      VoiceStop();
      SeStop();
      s->step++;
      return;
    }
    break;
  case 11:
    ComposePlanes(8,9);
    ResetAdvPlanes();
    SetPlaneEnabled(5,0);
    SetPlaneEnabled(6,0);
    SetPlaneEnabled(7,0);
    HideShadeBg();
        LoadWall(GetGameState()->scene,(unsigned short)GetGameState()->night);
    MacroLoadBgAnime();
    StartCrossFade(8,0x3e);
    goto advance;
  case 12:
    result = IsCrossFadeDone();
    if (result == 0) {
      return;
    }
    ComposePlanes(8,9);
    ShowMessageWindow();
    StartCrossFade(8,0x1f);
advance:
    s->step++;
    return;
  case 13:
    result = IsCrossFadeDone();
    if (result != 0) {
      g_macro.windowOn = 1;
      step = s->step;
      goto next_step;
    }
    break;
  case 14:
    ShowMouseCursor();
    EndMacroTask(task);
    g_macro.decoding = 1;
  }
  return;
}

/* Keeps in SystemData which of the numbers 1..6, 21..27 P[0..9] hold (a bit each; unclear: the Hanagumi's ...). */
void func_0042A630(void) {
  SystemData* system = GetSystemData();
  unsigned short* p = g_macro.varP;
  int n = 10;
  do {
    unsigned short v = *p; int shift; int value;
    if (v >= 1 && (value = v) <= 6) shift = value - 1;
    else if (v >= 21 && (value = v) <= 27) shift = value - 5;
    else goto next;
    system->field_54 |= 1 << shift;
next:
    ++p;
  } while (--n);
}

/* FIGHT ("CSakuraMacro::DecodeFight"): fades out and hands over to GameMain's battle mode (6). */
void DecodeFight(CGameTask* task)
{
  int result;
  MacroTaskState* s = (MacroTaskState*)task->data;
  if (!IsTaskAlive(task->owner)) {
    EndMacroTask(task);
    return;
  }
  switch(s->step) {
  case 0:
    func_0042A630();
    ComposePlanes(8,9);
    ClearSurface(5,1);
    ClearSurface(6,1);
    ClearSurface(7,1);
    SetPlaneEnabled(8,1);
    MacroClearChara();
    MacroClearFace();
    FillFaceArea(1);
    ClearMessageWindow();
    DestroyMessageWindow();
    HideShadeBg();
    StartCrossFade(8,0x3e);
    s->step++;
    return;
  case 1:
    result = IsCrossFadeDone();
    if (result == 1) {
      s->step++;
      return;
    }
    break;
  case 2:
    result = BgmIsStopped();
    if (result == 0) {
      BgmSetVolume(0,0x3c);
    }
    s->step++;
    return;
  case 3:
    result = BgmFadeDone();
    if (result != 0) {
      BgmSetVolume(100,0);
      SeStopStatic(-1);
      BgmStop();
      VoiceStop();
      SeStop();
      s->step++;
      return;
    }
    break;
  case 4:
    MacroReadValueInt();
    SetAdvRequest(6);
    s->step++;
    EndAdvScript();
  }
  return;
}

/* (unused: a debug wait for the decide button) */
void DebugKeyWait(CGameTask* task) {
 MacroTaskState* s = (MacroTaskState*)task->data;
 if(!IsTaskAlive(task->owner)) {EndMacroTask(task); return;}
 switch(s->step) {
 case 0: DebugTrace0("DEBUG KEYWAIT HIT DECIDE KEY!\n"); ++s->step; break;
 case 1: if(IsButtonPressed(0)) ++s->step; break;
 case 2: EndMacroTask(task); g_macro.decoding=1; break;
 }
}

/* SPECIAL n: the commands added for the PC (fades, the extras, the album ...), their arguments in A[0], A[1]. */
void DecodeSpecial(CGameTask* task)
{
  void VSlideTask(CGameTask* task), OM_TestMode(CGameTask* task), OM_WallChange(CGameTask* task), OM_HighCg(CGameTask* task);
  void NoWaitPrint(CGameTask* task), HSlideTask(CGameTask* task), DecodeLineScroll(CGameTask* task), DecodeFadeControl(CGameTask* task);
  void DecodeFadeout(CGameTask* task), DecodeFadein(CGameTask* task), DecodeWhiteout(CGameTask* task), DecodeWhitein(CGameTask* task);
  void DecodeBgtone(CGameTask* task), DecodeBgFadetone(CGameTask* task);
  unsigned value;
  int a0;

  g_macro.decoding = 0;
  switch ((unsigned short)MacroReadValueInt()) {
  case 1:
    DebugTrace0("FADEOUT\n");
    StartMacroTask(task, DecodeFadeout,"CSakuraMacro::DecodeFadeout",0);
    return;
  case 2:
    DebugTrace0("FADEIN\n");
    StartMacroTask(task, DecodeFadein,"CSakuraMacro::DecodeFadein",0);
    return;
  case 3:
    DebugTrace0("WHITEOUT\n");
    StartMacroTask(task, DecodeWhiteout,"CSakuraMacro::DecodeWhiteout",0);
    return;
  case 4:
    DebugTrace0("WHITEIN\n");
    StartMacroTask(task, DecodeWhitein,"CSakuraMacro::DecodeWhitein",0);
    return;
  case 5:
    DebugTrace0("DecodeFlash is not Installed\n");
    return;
  case 6:
    DebugTrace0("BGTONE\n");
    StartMacroTask(task, DecodeBgtone,"CSakuraMacro::DecodeBgtone",0);
    return;
  case 7:
    a0 = *(int*)g_macro.varA;   /* (A[0] read as a dword, with A[1], as the game's code does) */
    value = a0 & 0xffff;
    DebugTrace1("DecodeSEVolume %d\n", value);   /* A[0]: 0..127 */
    if ((unsigned short)a0 == 0) SeSetVolume(0, 0);
    else SeSetVolume((int)(value * 50) / 127 + 50, 0);
    g_macro.decoding = 1;
    return;
  case 8:
    DebugTrace0("HSlide\n");
    StartMacroTask(task, HSlideTask,"CSakuraMacro::HSlideTask",0);
    return;
  case 9:
    DebugTrace0("HSlide\n");
    StartMacroTask(task, VSlideTask,"CSakuraMacro::VSlideTask",0);
    return;
  case 10:
    DebugTrace0("\220[\220\354\224p\211\256\203\214\203x\203\213\202P\n");
    GetGameState()->fukagawa = 1;
    GetGameState()->fukaLevel = 1;
    MapLoadSprites();
    g_macro.decoding = 1;
    return;
  case 11:
    DebugTrace0("\220[\220\354\224p\211\256\203\214\203x\203\213\202Q\n");
    GetGameState()->fukagawa = 1;
    GetGameState()->fukaLevel = 2;
    MapLoadSprites();
    g_macro.decoding = 1;
    return;
  case 12:
    DebugTrace0("\220[\220\354\224p\211\256\203\214\203x\203\213\202R\n");
    GetGameState()->fukagawa = 1;
    GetGameState()->fukaLevel = 3;
    MapLoadSprites();
    g_macro.decoding = 1;
    return;
  case 13:
    DebugTrace0("\220[\220\354\224p\211\256\203\214\203x\203\213\202S\n");
    GetGameState()->fukagawa = 1;
    GetGameState()->fukaLevel = 4;
    MapLoadSprites();
    g_macro.decoding = 1;
    return;
  case 14:
    DebugTrace0("\222\351\214\200\203}\203b\203v\203\214\203x\203\213\202Q\n");
    g_macro.decoding = 1;
    GetGameState()->mapLevel = 1;
    return;
  case 15:
    DebugTrace0("\222\351\214\200\203}\203b\203v\203\214\203x\203\213\202R\n");
    g_macro.decoding = 1;
    GetGameState()->mapLevel = 2;
    return;
  case 16:
    DebugTrace0("OMAKE TEST MODE\n");
    StartMacroTask(task, OM_TestMode,"CSakuraMacro::OM_TestMode",0);
    return;
  case 17:
    DebugTrace0("OMAKE WALL CHANGE\n");
    StartMacroTask(task, OM_WallChange,"CSakuraMacro::OM_WallChange",0);
    return;
  case 18:
    DebugTrace0("OMAKE HIGH CG\n");
    StartMacroTask(task, OM_HighCg,"CSakuraMacro::OM_HighCg",0);
    return;
  case 19:
    DebugTrace0("LINESCROLL\n");
    StartMacroTask(task, DecodeLineScroll,"CSakuraMacro::DecodeLineScroll",0);
    return;
  case 20:
    DebugTrace0("LINESCROLL STOP\n");
    LineScrollStop();
    return;
  case 21:
    DebugTrace0("FADECONTROL\n");
    StartMacroTask(task, DecodeFadeControl,"CSakuraMacro::DecodeFadeControl",0);
    g_macro.decoding = 1;
    return;
  case 22:
    DebugTrace0("FADECONTROL STOP\n");
    FadeControlStop();
    return;
  case 23:
    DebugTrace0("ReadBg2095 is not Installed\n");
    return;
  case 24:
    DebugTrace0("NoWaitPrint\n");
    StartMacroTask(task, NoWaitPrint,"CSakuraMacro::NoWaitPrint",0);
    return;
  case 25:
    value = (unsigned)Random() >> 2;   /* A[0] = a random number, 0..A[0] */
    g_macro.varA[0] = (unsigned short)(value % (g_macro.varA[0] + 1));
    DebugTrace1("Randam %d\n", g_macro.varA[0]);
    g_macro.decoding = 1;
    return;
  case 90:
    MacroBackupVarA();
    g_macro.decoding = 1;
    return;
  case 91:
    MacroRestoreVarA();
    g_macro.decoding = 1;
    return;
  case 96:
    DebugTrace0("BGFADETONE\n");
    StartMacroTask(task, DecodeBgFadetone,"CSakuraMacro::DecodeBgFadetone",0);
    return;
  case 97:
    DebugTrace0("SPECIAL ALBUM START\n");
    TraceAlbumStart((g_macro.varA[1] << 8) + g_macro.varA[0]);
    g_macro.decoding = 1;
    return;
  case 98:
    DebugTrace0("SPECIAL ALBUM END\n");
    TraceAlbumEnd((g_macro.varA[1] << 8) + g_macro.varA[0]);
    g_macro.decoding = 1;
    return;
  case 99:
    if (g_macro.varA[0] == 0) {
      g_macro.cancelLock = 0;
      DebugTrace0("SPECIAL CancelLock OFF\n");
    }
    else {
      g_macro.cancelLock = 1;
      DebugTrace0("SPECIAL CancelLock ON\n");
    }
    g_macro.decoding = 1;
    return;
  }
}

/* FADEOUT (SPECIAL 1, "CSakuraMacro::DecodeFadeout"): the screen fades to black in A[0] frames. */
void DecodeFadeout(CGameTask* task) {
 MacroTaskState* s = (MacroTaskState*)task->data;
 if(!IsTaskAlive(task->owner)) {EndMacroTask(task); return;}
 switch(s->step) {
 case 0:
  {
  int c;
  s->frames=(unsigned char)g_macro.varA[0];
  c=s->frames;
  g_macro.fadedOut=1;
  g_macro.fade=StartScreenFade(0,0x100,c,0);
  }
  SetHandleAutoClear(&g_macro.fade);
  ++s->step;
  break;
 case 1: if(g_macro.fade==0) ++s->step; break;
 case 2: g_macro.decoding=1; EndMacroTask(task); break;
 }
}

/* FADEIN (SPECIAL 2): back from black. */
void DecodeFadein(CGameTask* task) {
 MacroTaskState* s = (MacroTaskState*)task->data;
 if(!IsTaskAlive(task->owner)) {EndMacroTask(task); return;}
 switch(s->step) {
 case 0:
  {
  int c;
  s->frames=(unsigned char)g_macro.varA[0];
  c=s->frames;
  g_macro.fadedOut=0;
  g_macro.fade=StartScreenFade(0x100,0,c,0);
  }
  SetHandleAutoClear(&g_macro.fade);
  ++s->step;
  break;
 case 1: if(g_macro.fade==0) ++s->step; break;
 case 2: g_macro.decoding=1; EndMacroTask(task); break;
 }
}

/* WHITEOUT (SPECIAL 3): to white. */
void DecodeWhiteout(CGameTask* task) {
 MacroTaskState* s = (MacroTaskState*)task->data;
 if(!IsTaskAlive(task->owner)) {EndMacroTask(task); return;}
 switch(s->step) {
 case 0:
  {
  register int c;
  s->frames=(unsigned char)g_macro.varA[0];
  c=s->frames;
  g_macro.fadedOut=1;
  g_macro.fade=StartScreenFade(0,0x100,c,1);
  }
  SetHandleAutoClear(&g_macro.fade);
  ++s->step;
  break;
 case 1: if(g_macro.fade==0) ++s->step; break;
 case 2: g_macro.decoding=1; EndMacroTask(task); break;
 }
}

/* WHITEIN (SPECIAL 4): back from white. */
void DecodeWhitein(CGameTask* task) {
 MacroTaskState* s = (MacroTaskState*)task->data;
 if(!IsTaskAlive(task->owner)) {EndMacroTask(task); return;}
 switch(s->step) {
 case 0:
  {
  register int c;
  s->frames=(unsigned char)g_macro.varA[0];
  c=s->frames;
  g_macro.fadedOut=0;
  g_macro.fade=StartScreenFade(0x100,0,c,1);
  }
  SetHandleAutoClear(&g_macro.fade);
  ++s->step;
  break;
 case 1: if(g_macro.fade==0) ++s->step; break;
 case 2: g_macro.decoding=1; EndMacroTask(task); break;
 }
}

#pragma intrinsic(memset)
/* BGTONE (SPECIAL 6, "CSakuraMacro::DecodeBgtone"): background A[0] (0: plane 5's) to the tone A[1] (percent; 100:
   as drawn), by its own task Bg0Tone or Bg1Tone, which keeps the tone until it is 100 again. */
void DecodeBgtone(CGameTask* task)
{
  void Bg0Tone(CGameTask* task), Bg1Tone(CGameTask* task);
  MacroTaskState* s = (MacroTaskState*)task->data;
  Plane* plane;
  MacroTaskState* toneState;
  CGameTask* toneTask;
  if (!IsTaskAlive(task->owner)) {
    EndMacroTask(task);
    return;
  }
  switch (s->step) {
  case 0:
    {
      unsigned short bg = *(int*)g_macro.varA;   /* (A[0] read as a dword, as the game's code does) */
      unsigned short tone = g_macro.varA[1];
      g_macro.timer = CreateTimer();
      if (bg == 0)
        toneTask = FindTask("CSakuraMacro::Bg0Tone");
      else
        toneTask = FindTask("CSakuraMacro::Bg1Tone");
      if (toneTask) {
        ((MacroTaskState*)toneTask->data)->value = tone;
        ++s->step;
        return;
      }
      if (bg == 0)
        plane = GetPlane(5);
      else
        plane = GetPlane(6);
      if (plane->poolSurface != -1) {
        DebugTrace0("DecodeBgTone There is other swapsurface\n");
        if (plane->field_24 != 100) {
          if (bg == 0)
            SwapPlaneSurface(5, plane->poolSurface);
          else
            SwapPlaneSurface(6, plane->poolSurface);
          ReleasePoolSurface(plane->poolSurface);
          plane->poolSurface = -1;
          plane->field_24 = 100;
          DebugTrace0("DecodeBgTone DeleteUserSurface\n");
        } else {
          GetTimerElapsed(g_macro.timer, 0, 1);
          g_macro.decoding = 1;
          s->step = 99;
          return;
        }
      }
      toneState = (MacroTaskState*)::operator new(sizeof(MacroTaskState));
      memset(toneState, 0, sizeof(MacroTaskState));
      toneState->value = tone;
      toneState->value2 = *(unsigned short*)&plane->field_24;
      if (bg == 0)
        StartTask(task->owner, Bg0Tone, "CSakuraMacro::Bg0Tone", toneState, 0);
      else
        StartTask(task->owner, Bg1Tone, "CSakuraMacro::Bg1Tone", toneState, 0);
      ++s->step;
    }
    return;
  case 1:
    if (GetTimerElapsed(g_macro.timer, 0, 0) >= 1) {
      GetTimerElapsed(g_macro.timer, 0, 1);
      g_macro.decoding = 1;
      ++s->step;
    }
    return;
  default:
    EndMacroTask(task);
    return;
  }
}
/* (its task: the tone of background 0's surface, drawn through a pool surface while it isn't 100) */
void Bg0Tone(CGameTask* task)
{
  int BltFromSurfaceId(int,RECT,int,RECT,int);
  int ClearSurfaceRect(int,RECT,int);
  int BlendSurfaces(int,RECT,int,RECT,int,int);
  Plane* plane;
  unsigned short tone, shown;
  RECT a, b;
  MacroTaskState* s = (MacroTaskState*)task->data;
  if (!IsTaskAlive(task->owner)) {
    EndMacroTask(task);
    return;
  }
  plane = GetPlane(5);
  ((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&a, plane->scrollX, plane->scrollY, plane->scrollX + plane->viewWidth, plane->scrollY + plane->viewHeight);
  ((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&b, plane->scrollX, plane->scrollY, plane->scrollX + plane->viewWidth, plane->scrollY + plane->viewHeight);
  tone = s->value;
  shown = s->value2;
  switch (s->step) {
  case 0:
    if (tone != shown) {
      DebugTrace1("Bg0tone tone=%d\n", tone);
      if (plane->poolSurface == -1) {
        plane->poolSurface = CreatePoolSurface(plane->width, plane->height);
        if (plane->poolSurface == -1) {
          DebugTrace0("Bg0Tone CreateUserSurface Failed\n");
          s->step = 0x63;
          return;
        }
        BltFromSurfaceId(5, a, (int)GetPoolSurface(plane->poolSurface), b, 0);
        SwapPlaneSurface(5, plane->poolSurface);
      }
      s->step++;
    } else if (tone >= 0x63) {
      s->step = 0x63;
    }
    return;
  case 1:
    ClearSurfaceRect(5, b, 0);
    BlendSurfaces((int)GetPoolSurface(plane->poolSurface), a, (int)GetSurface(5), b, 1, ((unsigned short)tone << 8) / 100);
    if (!g_macro.fadedOut) SetRedraw(0xe, 1);
    s->value2 = tone;
    plane->field_24 = tone;
    s->step = 0;
    return;
  default:
    if (plane->poolSurface != -1) {
      SwapPlaneSurface(5, plane->poolSurface);
      ReleasePoolSurface(plane->poolSurface);
      plane->poolSurface = -1;
    }
    plane->field_24 = 100;
    EndMacroTask(task);
    return;
  }
}

/* (its task: the tone of background 1's surface, drawn through a pool surface while it isn't 100) */
void Bg1Tone(CGameTask* task)
{
  int BltFromSurfaceId(int,RECT,int,RECT,int);
  int ClearSurfaceRect(int,RECT,int);
  int BlendSurfaces(int,RECT,int,RECT,int,int);
  Plane* plane;
  unsigned short tone, shown;
  RECT a, b;
  MacroTaskState* s = (MacroTaskState*)task->data;
  if (!IsTaskAlive(task->owner)) {
    EndMacroTask(task);
    return;
  }
  plane = GetPlane(6);
  ((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&a, plane->scrollX, plane->scrollY, plane->scrollX + plane->viewWidth, plane->scrollY + plane->viewHeight);
  ((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&b, plane->scrollX, plane->scrollY, plane->scrollX + plane->viewWidth, plane->scrollY + plane->viewHeight);
  tone = s->value;
  shown = s->value2;
  switch (s->step) {
  case 0:
    if (tone != shown) {
      if (plane->poolSurface == -1) {
        plane->poolSurface = CreatePoolSurface(plane->width, plane->height);
        if (plane->poolSurface == -1) {
          DebugTrace0("Bg1Tone CreateUserSurface Failed\n");
          s->step = 0x63;
          return;
        }
        BltFromSurfaceId(6, a, (int)GetPoolSurface(plane->poolSurface), b, 0);
        SwapPlaneSurface(6, plane->poolSurface);
      }
      s->step++;
    } else if (tone >= 0x63) {
      s->step = 0x63;
    }
    return;
  case 1:
    ClearSurfaceRect(6, b, 0);
    BlendSurfaces((int)GetPoolSurface(plane->poolSurface), a, (int)GetSurface(6), b, 1, ((unsigned short)tone << 8) / 100);
    if (!g_macro.fadedOut) SetRedraw(0xe, 1);
    s->value2 = tone;
    plane->field_24 = tone;
    s->step = 0;
    return;
  default:
    if (plane->poolSurface != -1) {
      SwapPlaneSurface(6, plane->poolSurface);
      ReleasePoolSurface(plane->poolSurface);
      plane->poolSurface = -1;
    }
    plane->field_24 = 100;
    EndMacroTask(task);
    return;
  }
}

/* BGFADETONE (SPECIAL 96, "CSakuraMacro::DecodeBgFadetone"): backgrounds A[0] + 1 (bit 0: plane 5's, bit 1:
   plane 6's) from tone A[1] to A[2], cross-faded at speed A[3]. */
void DecodeBgFadetone(CGameTask* task)
{
  int BltFromSurfaceId(int,RECT,int,RECT,int);
  int ClearSurfaceRect(int,RECT,int);
  int BlendSurfaces(int,RECT,int,RECT,int,int);
  int StartCrossFadeRect(int,int,RECT);
  unsigned short bgs, from, to, speed;
  Plane* plane = (Plane*)task;   /* PORT: backgrounds 3 picks no plane and the game reads one all the same: the original's register still held task there, so its rect came from the task's memory. Unset, it may point anywhere */
  int i, id;
  RECT a, b, c;
  MacroTaskState* s = (MacroTaskState*)task->data;
  if (!IsTaskAlive(task->owner)) {
    EndMacroTask(task);
    return;
  }
  from = g_macro.varA[1];
  to = g_macro.varA[2];
  speed = g_macro.varA[3];
  bgs = g_macro.varA[0];
  switch (s->step) {
  case 2:
    for (i = 0; i < 2; i++) {
      if ((bgs + 1) & (1 << i)) {
        if (i) id = 6; else id = 5;
        plane = GetPlane(id);
        if (plane->poolSurface != -1) {
          SwapPlaneSurface(id, plane->poolSurface);
          ReleasePoolSurface(plane->poolSurface);
          plane->poolSurface = -1;
        }
        plane->field_24 = 100;
      }
    }
  default:
    EndMacroTask(task);
    g_macro.decoding = 1;
    return;
  case 1:
    if (IsCrossFadeDone()) {
      for (i = 0; i < 2; i++) {
        if ((bgs + 1) & (1 << i)) {
          if (i) id = 6; else id = 5;
          GetPlane(id)->field_24 = to;
        }
      }
      if (to > 99) ++s->step;
      else s->step = 0x63;
    }
    return;
  case 0:
    DebugTrace4("BgFadeTone bg=%d tone=%d->%d speed=%d\n", bgs, from, to, speed);
    if (to == from) { s->step = 3; return; }
    if (bgs > 3) { s->step = 3; return; }
    ClearSurface(9, 1);
    for (i = 0; i < 2; i++) {
      if ((bgs + 1) & (1 << i)) {
        if (i) id = 6; else id = 5;
        plane = GetPlane(id);
        ((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&a, plane->scrollX, plane->scrollY, plane->scrollX + plane->viewWidth, plane->scrollY + plane->viewHeight);
        ((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&b, plane->scrollX, plane->scrollY, plane->scrollX + plane->viewWidth, plane->scrollY + plane->viewHeight);
        ComposePlane(id, 9, 1);
        if (plane->poolSurface == -1) {
          plane->poolSurface = CreatePoolSurface(plane->width, plane->height);
          if (plane->poolSurface == -1) {
            DebugTrace0("BgFadeTone CreateUserSurface Failed\n");
            s->step = 0x63;
            break;
          }
          BltFromSurfaceId(id, a, (int)GetPoolSurface(plane->poolSurface), b, 0);
          SwapPlaneSurface(id, plane->poolSurface);
        }
        ClearSurfaceRect(id, b, 0);
        BlendSurfaces((int)GetPoolSurface(plane->poolSurface), a, (int)GetSurface(id), b, 1, (to << 8) / 100);
      }
    }
    id = GetPlaneOrder(6) < GetPlaneOrder(5) ? 5 : 6;
    ((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&c, plane->x, plane->y, plane->x + plane->viewWidth, plane->y + plane->viewHeight);
    if (to > from)
      StartCrossFadeRect(id, speed * 1000 / 960, c);
    else
      StartCrossFadeRect(id, speed * 1000 / 960, c);
    s->step++;
    return;
  }
}

/* (a task that only ends with its owner; unclear who starts it) */
void func_0042B110(CGameTask* task) {
  if (!IsTaskAlive(task->owner)) EndMacroTask(task);
}

/* SPECIAL 90, 91: keep A[] and put it back. */
void MacroBackupVarA() { for (int i = 0; i < 256; i++) g_macro.savedVarA[i] = g_macro.varA[i]; }

void MacroRestoreVarA() { for (int i = 0; i < 256; i++) g_macro.varA[i] = g_macro.savedVarA[i]; }

/* SPECIAL 8 ("CSakuraMacro::HSlideTask"): the planes shake sideways A[0] pixels, A[2] times, every A[1] frames. */
void HSlideTask(CGameTask* task) {
  MacroTaskState* s = (MacroTaskState*)task->data;
  Plane* plane;
  unsigned u;
  if (!IsTaskAlive(task->owner)) { EndMacroTask(task); return; }
  switch(s->step) {
  case 0:
    s->item = *(char*)&g_macro.varA[0]; s->count = *(char*)&g_macro.varA[1]; s->flag = *(char*)&g_macro.varA[2];   /* (their low bytes) */
    plane = GetPlane(5); plane->x -= s->item;
    plane = GetPlane(6); plane->x -= s->item;
    plane = GetPlane(7); plane->x -= s->item;
    SetRedraw(0xe,1);
    g_macro.timer=CreateTimer();
    s->step++;
    return;
  case 1:
    u=GetTimerElapsed(g_macro.timer,0,0);
    if(u>=s->count) {
      plane = GetPlane(5); plane->x += s->item*2;
      plane = GetPlane(6); plane->x += s->item*2;
      plane = GetPlane(7); plane->x += s->item*2;
      SetRedraw(0xe,1);
      RestartTimer(g_macro.timer);
      s->step++;
      return;
    }
    break;
  case 2:
    u=GetTimerElapsed(g_macro.timer,0,0);
    if(u>=s->count) {
      plane = GetPlane(5); plane->x -= s->item*2;
      plane = GetPlane(6); plane->x -= s->item*2;
      plane = GetPlane(7); plane->x -= s->item*2;
      SetRedraw(0xe,1);
      RestartTimer(g_macro.timer);
      s->step++;
      return;
    }
    break;
  case 3:
    if(++s->count2>=s->flag) { GetTimerElapsed(g_macro.timer,0,1); s->step++; return; }
    s->step=1;
    return;
  case 4:
    plane = GetPlane(5); plane->x += s->item;
    plane = GetPlane(6); plane->x += s->item;
    plane = GetPlane(7); plane->x += s->item;
    SetRedraw(0xe,1);
    g_macro.decoding=1;
    EndMacroTask(task);
    return;
  }
}

/* SPECIAL 9 ("CSakuraMacro::VSlideTask"): the same up and down. */
void VSlideTask(CGameTask* task) {
  MacroTaskState* s = (MacroTaskState*)task->data;
  Plane* plane;
  unsigned u;
  if (!IsTaskAlive(task->owner)) { EndMacroTask(task); return; }
  switch(s->step) {
  case 0:
    s->item = *(char*)&g_macro.varA[0]; s->count = *(char*)&g_macro.varA[1]; s->flag = *(char*)&g_macro.varA[2];   /* (their low bytes) */
    plane = GetPlane(5); plane->y -= s->item;
    plane = GetPlane(6); plane->y -= s->item;
    plane = GetPlane(7); plane->y -= s->item;
    SetRedraw(0xe,1);
    g_macro.timer=CreateTimer();
    s->step++;
    return;
  case 1:
    u=GetTimerElapsed(g_macro.timer,0,0);
    if(u>=s->count) {
      plane = GetPlane(5); plane->y += s->item*2;
      plane = GetPlane(6); plane->y += s->item*2;
      plane = GetPlane(7); plane->y += s->item*2;
      SetRedraw(0xe,1);
      RestartTimer(g_macro.timer);
      s->step++;
      return;
    }
    break;
  case 2:
    u=GetTimerElapsed(g_macro.timer,0,0);
    if(u>=s->count) {
      plane = GetPlane(5); plane->y -= s->item*2;
      plane = GetPlane(6); plane->y -= s->item*2;
      plane = GetPlane(7); plane->y -= s->item*2;
      SetRedraw(0xe,1);
      RestartTimer(g_macro.timer);
      s->step++;
      return;
    }
    break;
  case 3:
    if(++s->count2>=s->flag) { GetTimerElapsed(g_macro.timer,0,1); s->step++; return; }
    s->step=1;
    return;
  case 4:
    plane = GetPlane(5); plane->y += s->item;
    plane = GetPlane(6); plane->y += s->item;
    plane = GetPlane(7); plane->y += s->item;
    SetRedraw(0xe,1);
    g_macro.decoding=1;
    EndMacroTask(task);
    return;
  }
}

/* SPECIAL 24 ("CSakuraMacro::NoWaitPrint"): prints message A[0], going on by itself after A[1] frames. */
void NoWaitPrint(CGameTask* task) {
  MacroTaskState* s = (MacroTaskState*)task->data;
  if (!IsTaskAlive(task->owner)) { EndMacroTask(task); return; }
  GetSystemData();
  switch(s->step) {
  case 0:
    s->step++;
    return;
  case 1: {
    unsigned int id=*(unsigned int*)g_macro.varA;   /* (A[0] read as a dword, as the game's code does) */
    MacroMessage* message;
    GetGameState()->waitLimit=g_macro.varA[1];
    if(g_macro.trace) DebugTrace1("DataNo = %d\n",(char*)(unsigned short)id);
    message=(MacroMessage*)::operator new(sizeof(MacroMessage));
    id=(unsigned short)id;
    if(!MacroGetMessage(message,id)) { DebugTrace2("MessageData not Found!:0x%x %d\n",id,id); s->step=99; ::operator delete(message); return; }
    ClearMessageWindow();
    PrintMessage(message->text,message->name);
    if(g_macro.trace) DebugTrace2("FaceID=%d NCID = %d\n",GetGameState()->faceId,GetGameState()->ncId);
    if(GetGameState()->faceId==GetGameState()->ncId) {
      if(message->voice==-1 || IsButtonPressed(2)) StartBustupTalk(1,message->name,0);
      else StartBustupTalk(1,message->name,1);
    }
    if(message->voice!=-1 && !IsButtonHeld(2)) {
      char *buf;
      VoiceStop();
      buf=((char *)::operator new(256));
      memset(buf,0,256);
      wsprintfA(buf,"%s%s%.04d%s","sakura1\\voice\\","",message->voice,".wav");
      DebugTrace1("Voice = %s\n",buf);
      VoicePlay(buf);
      ::operator delete((void*)buf);
    }
    ::operator delete(message);
    s->step++;
    return;
  }
  case 2:
    if(IsMessageTextDone()==1) {
      if(!IsVoicePlaying()) StopBustupTalk(1);
      g_macro.timer=CreateTimer();
      s->step++;
      return;
    }
    break;
  case 3: {
    unsigned u;
    if(((IsButtonHeld(2) || IsButtonPressed(1)) && IsVoicePlaying()) || GetSystemData()->field_68==1) VoiceStop();
    if(!IsVoicePlaying()) StopBustupTalk(1);
    u=GetTimerElapsed(g_macro.timer,0,0);
    if(u>GetGameState()->waitLimit || IsButtonPressed(0) || IsButtonPressed(1) || IsButtonHeld(2)) {
      if(!IsVoicePlaying()) {
        GetTimerElapsed(g_macro.timer,0,1);
        GetGameState()->waitLimit=0;
        s->step++;
        return;
      }
    }
    break;
  }
  case 4:
    StopBustupTalk(1);
    ClearMessageWindow();
    g_macro.decoding=1;
    EndMacroTask(task);
    return;
  }
}

/* SPECIAL 16 ("CSakuraMacro::OM_TestMode"): the extras' test mode (A[0]: which of the extras' screens, text_00430EC0). */
void OM_TestMode(CGameTask* task) {
  MacroTaskState* s = (MacroTaskState*)task->data;
  int r;
  if(!IsTaskAlive(task->owner)) { EndMacroTask(task); return; }
  switch(s->step) {
  case 0:
    ComposePlanes(8,9);
    MacroClearChara();
    MacroClearFace();
    FillFaceArea(1);
    ClearMessageWindow();
    DestroyMessageWindow();
    FreeBustup(1);
    ClearSurface(4,0);
    ClearSurface(5,1);
    ClearSurface(6,1);
    ClearSurface(7,1);
    SetPlaneEnabled(5,0);
    SetPlaneEnabled(6,0);
    SetPlaneEnabled(7,0);
    SetPlaneEnabled(8,1);
    StartCrossFade(8,0x3e);
    HideShadeBg();
    s->step++;
    break;
  case 1:
  case 10:
  case 12:
    if(IsCrossFadeDone()) s->step++;
    break;
  case 2:
    if(g_macro.faceOn==1) { g_macro.face=0; g_macro.faceOn=0; }
    if(g_macro.charaOn==1) { GetGameState()->ncId=0; g_macro.charaOn=0; g_macro.chara=0; }
    g_macro.windowOn=0;
    if(g_macro.bgOn==1) g_macro.bgOn=0;
    s->step++;
    break;
  case 3:
  case 4:
  case 5:
  case 8:
    s->step++;
    break;
  case 6:
    r=MacroGetVarA(0)&0xffff;
    switch(r) {
    case 1: StartMovieTest(task); break;
    case 2: StartSoundTest(task); break;
    case 3: StartPicTest(task); break;
    default: StartSoundTest(task); break;
    }
    s->step++;
    break;
  case 7:
    switch(MacroGetVarA(0)&0xffff) {
    case 1: if(IsMovieTestDone()) s->step++; break;
    case 2: if(IsSoundTestDone()) s->step++; break;
    case 3: if(IsPicTestDone()) s->step++; break;
    default: if(IsSoundTestDone()) s->step++; break;
    }
    break;
  case 9:
    ComposePlanes(8,9);
    LoadWall(GetGameState()->scene,(unsigned short)GetGameState()->night);
    SetPlaneEnabled(4,1);
    SetPlaneEnabled(5,0);
    SetPlaneEnabled(6,0);
    SetPlaneEnabled(7,0);
    SetPlaneEnabled(8,1);
    StartCrossFade(8,0x3e);
    g_macro.bgOn=0;
    g_macro.windowOn=0;
    HideShadeBg();
    s->step++;
    break;
  case 11:
    ComposePlanes(8,9);
    g_macro.windowOn=1;
    ShowMessageWindow();
    StartCrossFade(8,0x1f);
    s->step++;
    break;
  case 13:
    EndMacroTask(task);
    g_macro.decoding=1;
    break;
  }
}

/* SPECIAL 18 ("CSakuraMacro::OM_HighCg"): the extras' pictures of the minigames (SAKURA3\\CG\\..., A[0] which). */
void OM_HighCg(CGameTask* task) {
  char* names[8];
  MacroTaskState* s;
  unsigned short r;
  names[0]="SAKURA3\\CG\\SOUJI\\BG_SOUJI.SPR"; names[1]="SAKURA3\\CG\\SWIM\\BG_SWIM.SPR"; names[2]="SAKURA3\\CG\\COOK\\BG_RYORI.SPR"; names[3]="SAKURA3\\CG\\MAIGO\\BG_MAIGO.SPR";
  names[4]="SAKURA3\\CG\\SLOT\\BG_SLOT.SPR"; names[5]="SAKURA3\\CG\\HANA\\BG_HANA.SPR"; names[6]="SAKURA3\\CG\\SHOT\\BG_SYATE.SPR"; names[7]="SAKURA3\\CG\\KOIKOI\\BG_KOI.SPR";
  s=(MacroTaskState*)task->data;
  if(!IsTaskAlive(task->owner)) { EndMacroTask(task); return; }
  switch(s->step) {
  case 0:
  case 7:
    StartScreenFadeMs(0,0x100,0x3e0);
    goto fade;
  case 1:
    if(IsScreenFadeDone()) { HideMouseCursor(); s->step++; }
    break;
  case 2:
    MacroClearChara();
    MacroClearFace();
    FillFaceArea(1);
    ClearMessageWindow();
    DestroyMessageWindow();
    g_macro.windowOn=0;
    g_macro.bgOn=0;
    g_macro.charaOn=0;
    SetPlaneEnabled(5,0);
    SetPlaneEnabled(6,0);
    SetPlaneEnabled(7,0);
    SetPlaneEnabled(8,1);
    HideShadeBg();
    r=MacroGetVarA(0);
    if(r>0 && r<9) { LoadBg(names[r-1],8,1); s->step++; break; }
    goto next;
  case 5:
    if(IsScreenFadeDone()) { s->step++; goto end3; }
    break;
  case 6:
    if(IsButtonPressed(0)) { s->step++; goto end1; }
    break;
  case 8:
    if(IsScreenFadeDone()) { s->step++; goto end2; }
    break;
  case 9:
    ClearSurface(8,1);
    ShowMessageWindow();
    g_macro.windowOn=1;
  next:
    s->step++;
    break;
  case 3:
  case 10:
    StartScreenFadeMs(0x100,0,0x3e0);
  fade:
    s->step++;
    break;
  case 12:
    if(IsScreenFadeDone()) { ShowMouseCursor(); s->step++; return; }
    break;
  case 4:
  case 11:
    s->step++;
    return;
  case 13:
    EndMacroTask(task);
    g_macro.decoding=1;
    break;
  }
  end1:;
  end2:;
  end3:;
}

/* SPECIAL 17 ("CSakuraMacro::OM_WallChange"): the extras' wallpaper. */
void OM_WallChange(CGameTask* task) {
  MacroTaskState* s = (MacroTaskState*)task->data;
  if(!IsTaskAlive(task->owner)) { EndMacroTask(task); return; }
  switch(s->step) {
  case 0:
    g_macro.fade=StartScreenFade(0,0x100,0x3b,0);
    SetHandleAutoClear(&g_macro.fade);
    s->step++;
    return;
  case 2:
    *(short*)&g_macro.wall=g_macro.varA[0];
    MacroLoadWall();
    RedrawMessageWindow();
    s->step++;
    return;
  case 3:
    g_macro.fade=StartScreenFade(0x100,0,0x3b,0);
    SetHandleAutoClear(&g_macro.fade);
    s->step++;
    return;
  case 1:
  case 4:
    if(g_macro.fade==0) s->step++;
    return;
  case 5:
    EndMacroTask(task);
    g_macro.decoding=1;
    return;
  }
}

/* func_0042CA78 was its predecessor's jump table, not a function */

/* Draws the extras' wallpaper (sakura1\\WALL\\...) on surface 4. */
void MacroLoadWall() {
unsigned int n=g_macro.wall;
char *names[4]={"KABE0100.SPR","OMAKE01.SPR","OMAKE02.SPR","OMAKE03.SPR"};
char *p=((char *)::operator new(256));
wsprintfA(p,"%s%s","sakura1\\WALL\\",names[n&65535]);
DebugTrace1("WallFile = %s\n",p);
LoadPicture(p,0,0,0,4);
::operator delete((void*)p);
}

struct FontDesc { int height,width,escapement,orientation,weight; unsigned char italic,underline,strikeout,charset,outprecision,clipprecision,quality,pitch; char face[32]; };

#define CreateFontIndirectA CreateFontIndirectA

#define MessageBoxA MessageBoxA

/* SPECIAL 19 ("CSakuraMacro::DecodeLineScroll"): scrolls a picture line by line (unclear). */
void DecodeLineScroll(CGameTask* task) {
    int StartCrossFadeRect(int,int,RECT);

    MacroTaskState* s = (MacroTaskState*)task->data;
    RECT r;
    if(!IsTaskAlive(task->owner)){EndMacroTask(task);return;}
    switch(s->step){
    case 0:
        s->step++;
        s->count=0;
        return;
    case 1:
        if(GetGameState()->bgPlane5==0x82d){
            s->count=1;
            ComposePlanes(6,9);
            if(GetPlaneOrder(5)<GetPlaneOrder(6))SwapPlaneOrder(5,6);
            ((int(__stdcall*)(void*,int,int,int,int))SetRect)(&r,0x20,0x10,0x260,0x150);
            StartCrossFadeRect(5,0x3e,r);
            DebugTrace0("Raster & Fade Animation\n");
        }
        if(GetGameState()->bgPlane5==0x8be){
            s->count=2;
            ComposePlanes(6,9);
            if(GetPlaneOrder(5)<GetPlaneOrder(6))SwapPlaneOrder(5,6);
            ((int(__stdcall*)(void*,int,int,int,int))SetRect)(&r,0x20,0x10,0x260,0x150);
            StartCrossFadeRect(5,0x3e,r);
            DebugTrace0("Raster Animation\n");
        }
        s->step++;
        return;
    case 2:
        if(s->count){
            if(!IsCrossFadeDone())return;
            if(g_macro.bgAnimeSprites){
                g_macro.bgAnime=PlayAnimeLooped(g_macro.bgAnimeSprites,0,0,0,5,0);
            }
        }
        g_macro.decoding=1;
        s->step++;
        return;
    case 3:
        if(s->item!=1)return;
        s->step++;
        return;
    case 4:
        if(s->count==1){
            ComposePlanes(5,9);
            if(GetPlaneOrder(5)>GetPlaneOrder(6))SwapPlaneOrder(5,6);
            ((int(__stdcall*)(void*,int,int,int,int))SetRect)(&r,0x20,0x10,0x260,0x150);
            StartCrossFadeRect(6,0x3e,r);
        }
        s->step++;
        return;
    case 5:
        if(s->count){
            if(!IsCrossFadeDone())return;
            StopAnime(&g_macro.bgAnime);
            ReleaseSpriteSet(&g_macro.bgAnimeSprites);
            s->step=s->step+1;
            return;
        }
        s->step++;
        return;
    case 6:
        s->step++;
        return;
    case 7:
        EndMacroTask(task);
        g_macro.decoding=1;
        return;
    }
}

/* SPECIAL 20: asks DecodeLineScroll to end. */
void LineScrollStop(void)
{
  CGameTask* task = FindTask("CSakuraMacro::DecodeLineScroll");
  if (task && task->data) ((MacroTaskState*)task->data)->item = 1;
}

/* SPECIAL 21 ("CSakuraMacro::DecodeFadeControl"): (unclear) */
void DecodeFadeControl(CGameTask* task) {
 MacroTaskState* s = (MacroTaskState*)task->data;
 if(!IsTaskAlive(task->owner)) {EndMacroTask(task);return;}
 switch(s->step) {case 0:case 1: ++s->step;return;case 2:case 3: if(s->item==1)s->step=4;break;case 4:s->step=5;return;case 5:EndMacroTask(task);g_macro.decoding=1;}
}

/* SPECIAL 22: asks DecodeFadeControl to end. */
void FadeControlStop(void)
{
  CGameTask* task = FindTask("CSakuraMacro::DecodeFadeControl");
  if (task && task->data) ((MacroTaskState*)task->data)->item = 1;
}

/* A minigame's messages, Sakura2\\Macro\\MnnMES.BIN, as the scene's text. */
int MacroLoadMinigameText(int minigame) {
  char name[256]; wsprintfA(name, "%sM%02dMES.BIN", "Sakura2\\Macro\\", minigame); DebugTrace1("MacroLoad Text Filename %s\n", name);
  int file = FileOpenRead(name); if (file == -1) return 0;
  unsigned int size = FileGetSize(file);
  if (g_macro.text) ::operator delete(g_macro.text);
  size = size / 2 * 2; g_macro.text = (unsigned short*)::operator new(size);
  FileRead(file, g_macro.text, size); FileClose(file); g_macro.textPos = g_macro.text;
  Port_EnglishTable(name, g_macro.text);   /* PORT: -english, the battle's or minigame's English messages too */
  return 1;
}

/* The first of P[0..9] that is 0 (10 if none). */
unsigned short MacroCountItems(void) {
  unsigned short i;
  for (i = 1; i <= 10; i++) { if (((short*)g_macro.varP)[i - 1] == 0) return i + 65535; }
  return i;
}

/* P[i], for i up to 10. */
unsigned short MacroGetItem(unsigned short p) {  if(p>10)return 0; return g_macro.varP[p]; }
