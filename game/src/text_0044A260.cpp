/* 99 functions from 0x0044A260 to 0x0044E4A0: the minigames (their table, the sprites, the images, the scripts' text). */
#include "common.h"
#include <windows.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>
#include "minigame.h"

int MgKoiProc(int);
int MgShotProc(int);
int MgMaigoProc(int);
int MgSlotProc(int);
int MgHanaProc(int);
int CookMinigame(int);
int SoujiMinigame(int);
int SwimMinigame(int);
int MinigameTest(int);

/* The minigames' data, in the order the game has it (.data from 0x53D818: the minigames' table, three ints, then
   its strings; .bss from 0x655D18). */
Minigame g_minigames[16] = {
  {"sakura3\\od\\mg_test.od", MinigameTest},
  {"sakura3\\od\\mg_swim.od", SwimMinigame},
  {"sakura3\\od\\mg_souji.od", SoujiMinigame},
  {"sakura3\\od\\mg_cook.od", CookMinigame},
  {"sakura3\\od\\mg_hana.od", MgHanaProc},
  {"sakura3\\od\\mg_slot.od", MgSlotProc},
  {"sakura3\\od\\mg_maigo.od", MgMaigoProc},
  {"sakura3\\od\\mg_shot.od", MgShotProc},
  {"sakura3\\od\\mg_koi.od", MgKoiProc},
  {"sakura3\\od\\mg_airis.od", MgHanaProc},
  {"sakura3\\od\\mg_kanna.od", MgHanaProc},
  {"sakura3\\od\\mg_maria.od", MgHanaProc},
  {"sakura3\\od\\mg_sumir.od", MgHanaProc},
  {"sakura3\\od\\mg_sakur.od", MgHanaProc},
  {"sakura3\\od\\mg_ayame.od", MgHanaProc},
  {"sakura3\\od\\mg_aya2.od", MgHanaProc}
};
int g_mgFrameStep = 1;
int g_mgMenuCursor = -1;
int g_mgSavedMenuCursor = -1;
int g_mgTextSpeed = 0;
int g_mgFrozen2Alpha = 0;
int g_mgCallerMode = 0;
int g_mgSavedMenuCursorAnime = 0;
int g_mgFrozenLayer = 0;
int g_mgMouseY = 0;
int g_mgFade = 0;
int g_mgMouseX = 0;
int g_mgTextPrompt = 0;
int g_mgFrozen2Layer = 0;
int g_mgClipRight = 0;
int g_mgClipLeft = 0;
int g_mgKeys = 0;
int g_mgClipBottom = 0;
int g_mgSavedMenuCursorX = 0;
int g_mgClipTop = 0;
short** g_mgAnimes = 0;
int g_mgTileRows = 0;
int g_mgSavedMenuCursorY = 0;
int g_mgTileCols = 0;
int g_mgFrozenAlpha = 0;
int D_00655D6C = 0; /* (nothing refers to it by its address) */
char g_mgObjectFileName[256] = {0};
char g_mgTextBuffer[512] = {0};
int D_00656070 = 0; /* (nothing refers to it by its address) */
int g_minigameRegisters[16] = {0};
int g_minigameSave[32] = {0};
int g_mgTextLeft = 0;
int g_mgTextTop = 0;
char** g_mgStrings = 0;
int g_mgSin[256] = {0};
MgObject g_mgObjects[256] = {0};
int g_mgTextWaitKey = 0;
int g_mgTileH = 0;
int g_mgTileW = 0;
short** g_mgScripts = 0;
int g_mgMenuMouseX = 0;
int g_mgMenuCursorAnime = 0;
int g_mgMenuMouseY = 0;
int D_0066155C = 0;
int g_mgMenuCursorY = 0;
int g_mgMenuCursorX = 0;
int g_mgCos[256] = {0};
int g_mgMenuLocked = 0;
int g_mgTileTopRow = 0;
int g_mgTileStride = 0;
int g_mgTileScrollY = 0;
int g_mgTileScrollX = 0;
char g_mgObjectFile[65536] = {0};
int D_0067197C = 0; /* (nothing refers to it by its address) */
MgMenuItem g_mgMenu[256] = {0};
MgImage g_mgImages[512] = {0};
int g_mgTileFrontLayer = 0;
int g_mgTileBackLayer = 0;
int g_minigameId = 0;
int g_mgLayers[1024] = {0};
int g_mgSavedMenuSelection = 0;
int g_mgMenuSelection = 0;
int g_minigameMode = 0;
char g_mgError[256] = {0};
int g_mgTileImage = 0;
int g_mgTextY = 0;
int g_mgTextX = 0;
int g_mgCallerId = 0;
MgMenuItem g_mgSavedMenu[256] = {0};
int g_mgSnapshotBlend = 0;
int g_minigameState = 0;
int g_minigameOpen = 0;
int g_mgResult = 0;
int g_mgClearScreen = 0;
int g_mgLetterbox = 0;
int g_mgWhiteout = 0;
int g_mgStartTick = 0;
int g_mgFrame = 0;
int g_mgTileMap = 0;
int g_mgShake = 0;
int g_mgShakeY = 0;
int g_mgFont = 0;
int g_mgTextImage = 0;
unsigned char* g_mgText = 0;  /* the text box's next character (0: none) */
int g_mgFadeState = 0;
int g_mgFrozen = 0;
int g_mgFrozen2 = 0;
int g_mgFrozen2X = 0;
int g_mgFrozen2Y = 0;
int g_mgSnapshotTaken[2] = {0};   /* the two snapshots' surfaces (1018, 1019) hold a picture */
int g_mgTextWait = 0;

int StartMinigame(int id,int mode);
int EndMinigame(void);
int RunMinigameFrame();
int MgRestoreSurfaces(void);
int MgFreeImages(void);
int MgUpdateObjects(void);
int MgUpdateMenu(void);
int func_0044D7A0(void);
int MgUpdateShake();
int MgUpdateText();
void MgEndSe(void);
void MgEndVoice(void);
void MgIsBgmPlaying(void);
void MgIsVoiceOn(void);
void MgFreeSoundList(void);

extern "C" {


}
/* Starts minigame id (g_minigames) in a mode (0 or 1: register 3): its registers, its save, the sine table, the font.
   Its object file is loaded on its first frame. */
int StartMinigame(int id,int mode){
int  MgOpenScreen(...),MgReadFile(...),MgGetVarA(...),MgGetVarP(...),MgGetFont(...);



EndMinigame();if(!g_minigames[id].file)return 0;
MgOpenScreen();MgSetClipRect(0,0,640,480);
memset(g_mgImages,0,sizeof g_mgImages);MgClearAll();
g_minigameMode=mode;memset(g_minigameSave,0,128);g_minigameState=2;g_minigameId=id;
MgReadFile("save\\minigame.dat",g_minigameSave,128);
SetMinigameRegister(0,g_minigameId);SetMinigameRegister(3,g_minigameMode);SetMinigameRegister(11,MgGetVarA(0));
if(g_minigameMode==0)SetMinigameRegister(12,MgGetVarP(0x53));else SetMinigameRegister(12,MgGetVarP(0x50));
for(int i=0;i<256;++i){double angle=i*0.02454369234375;g_mgSin[i]=(int)(sin(angle)*65536.0);g_mgCos[i]=(int)(cos(angle)*65536.0);}
g_mgFont=MgGetFont();g_mgStartTick=GetTickCount();g_mgFrame=0;g_mgFrameStep=1;g_minigameOpen=1;return 1;
}

int EndMinigame(void)
{
  int MgWriteFile(...);
  int MgCloseScreen(...);
  if (g_minigameOpen != 0) {
    g_minigameOpen = 0;
    MgWriteFile("save\\minigame.dat", g_minigameSave, 0x80);
    MgEndSe();
    MgEndVoice();
    MgFreeImages();
    MgCloseMenu();
    MgClearTileMap();
    MgCloseTextBox();
    MgUnfreeze();
    MgUnfreeze2();
    MgFreeSnapshots();
    MgFreeSoundList();
    g_minigameState = 0;
    MgCloseScreen();
  }
  return 1;
}

int MgClearAll(void)
{
  MgCloseMenu();
  MgClearTileMap();
  MgCloseTextBox();
  MgUnfreeze();
  MgUnfreeze2();
  MgFreeSnapshots();
  MgFreeSoundList();
  memset(((int*)&g_mgObjects), 0, 0xb000);
  memset(g_mgMenu, 0, 0x800);
  D_0066155C = 0;
  g_mgFadeState = 0;
  g_mgFade = 0x100;
  g_mgSnapshotBlend = 0x100;
  g_mgClearScreen = 0;
  g_mgLetterbox = 0;
  if (g_mgWhiteout < 1000) {
    g_mgWhiteout = 0;
  }
  g_mgTextWaitKey = 0;
  return 1;
}

void MgCallMinigame(int a, int b)
{
  g_mgCallerId = g_minigameId;
  g_mgCallerMode = g_minigameMode;
  StartMinigame(a, b);
}

int MgReturnFromMinigame(int result)
{
  int StartMinigame(...);
  StartMinigame(g_mgCallerId,g_mgCallerMode);
  SetMinigameRegister(1,result);
  return 1;
}

bool IsMinigameRunning(void)
{
  return g_minigameState != 0;
}


void MgRunFrame(void) {
    RunMinigameFrame();
}

/* A frame of the running minigame: as many 60ths of a second as have passed (up to 6, and one more than the last
   time at most) of its procedure (on the first one, after loading its object file), then the objects, the menu, the
   text and the screen's shake for each, then the drawing (through the fade, when g_mgFade isn't 256). */
int RunMinigameFrame(){
int  MgReadButtons(...),MgGetCursor(...),MgLoadObjectFile(...),MgFreeSurface(...),MgDrawObjects(...),MgRedrawScreen(...),MgCreateSurface(...),MgBlitFaded(...);
char* MgGetErrorText(...);


int t,cur,n,i,mode,r;
if(!g_minigameState)return 1;
if(g_minigameState==1&&!MgRestoreSurfaces())return 0;
t=GetTickCount()-g_mgStartTick;
cur=t*60/1000;
n=cur-g_mgFrame;
if(n==0&&cur+1==(t+4)*60/1000){cur++;n=1;}
g_mgFrame=cur;
if(n<=0)return 1;
if(n>6)n=6;
if(n>g_mgFrameStep)n=++g_mgFrameStep;else g_mgFrameStep=n;
g_mgKeys=MgReadButtons();
MgGetCursor(((char*)&g_mgMouseX),((char*)&g_mgMouseY));
for(i=0;i<n;i++){
 mode=g_minigameState;
 if(g_minigameState==2){
  r=MgLoadObjectFile((int)g_minigames[g_minigameId].file);
  if(r!=1){
   if(*MgGetErrorText())((char*(__stdcall*)(char*,const char*))lstrcpy)(g_mgError,MgGetErrorText());
   else ((char*(__stdcall*)(char*,const char*))lstrcpy)(g_mgError,"mg_obj_create");
   goto fail;}
  g_minigameState=r;
 }else if(!g_minigameState)break;
 r=g_minigames[g_minigameId].proc(mode);
 if(r!=1){
  if(*MgGetErrorText())((char*(__stdcall*)(char*,const char*))lstrcpy)(g_mgError,MgGetErrorText());
  else ((char*(__stdcall*)(char*,const char*))lstrcpy)(g_mgError,"mg_proc");
fail:
  g_mgResult=r;EndMinigame();return r;
 }
 if(mode==2){g_mgStartTick=GetTickCount();g_mgFrame=0;g_mgFrameStep=1;break;}
}
MgUpdateMenu();
for(;n>0;n--){MgUpdateText();MgUpdateShake();func_0044D7A0();MgUpdateObjects();}
if(g_mgFade==0x100){
 if(g_mgFadeState){MgFreeSurface(0x3fd);g_mgFadeState=0;}
 MgDrawObjects(0x3ff);MgRedrawScreen();return 1;
}
if(g_mgFadeState==0){MgCreateSurface(0x3fd,0x280,0x1e0,1);g_mgFadeState=1;goto s1;}
if(g_mgFadeState==1){s1:MgDrawObjects(0x3fd);g_mgFadeState=2;goto s2;}
if(g_mgFadeState==2){s2:MgBlitFaded(0x3ff,0,0,0x280,0x1e0,0x3fd,0,0,g_mgFade);}
MgRedrawScreen();return 1;
}

/* An image's entry in an object file (.od: 512 offsets to them first): its MgImage flags, then its file's name (a
   .bmp, or a .spr of several images) or, with flag 8, the size and colour of a plain surface. */
struct MgOdImage {
    unsigned short flags;   /* +0x00 (0x10: colour keyed; 8: a plain colour, not a file) */
    short w;                /* +0x02 (or the file's name, from here) */
    short h;                /* +0x04 */
    unsigned char blue;     /* +0x06 */
    unsigned char pad7;
    unsigned char green;    /* +0x08 */
    unsigned char pad9;
    unsigned char red;      /* +0x0A */
};
LAYOUT_CHECK(MgOdImage, OFFSET_IS(MgOdImage, h, 4) && OFFSET_IS(MgOdImage, red, 0xA));

/* Loads an object file (sakura3\od\mg_*.od): its images' surfaces, its animations, scripts and strings. */
int MgLoadObjectFile(int a) {
int  MgReadFile(...),MgCreateSurface(...),MgSetPixel(...),MgFillRect(...),MgGetSurfaceSize(...),MgLoadSprSurface(...),MgLoadBmpSurface(...);
unsigned short MgGetPixel(...);



int ok;
int* r;
int i;
MgFreeImages();
if(MgReadFile(a,g_mgObjectFile,0x10000)!=1){((char*(__stdcall*)(char*,const char*))lstrcpy)(g_mgError,(char*)a);return 0;}
((char*(__stdcall*)(char*,const char*))lstrcpy)(g_mgObjectFileName,(char*)a);
i=0;
while(i<512) {
 if(((int*)g_mgObjectFile)[i]) {
  char* e=g_mgObjectFile+((int*)g_mgObjectFile)[i];
  int flag=0;
  ((int*)g_mgObjectFile)[i]=(int)e;
  unsigned short tag=*(unsigned short*)e;
  short* p=(short*)(e+2);
  if(tag&0x10)flag=1;
  if(tag&8) {
   if(!MgCreateSurface(i,((MgOdImage*)e)->w,((MgOdImage*)e)->h,flag))return 0;
   int color=(((MgOdImage*)e)->red<<16)|(((MgOdImage*)e)->green<<8)|((MgOdImage*)e)->blue;
   MgSetPixel(i,0,0,color);
   unsigned short pixel=MgGetPixel(i,0,0);
   MgFillRect(i,0,0,((MgOdImage*)e)->w,((MgOdImage*)e)->h,pixel);
   MgGetSurfaceSize(i,&g_mgImages[i].w,&g_mgImages[i].h);
   g_mgImages[i].flags=(*(short*)e)|1;
  } else {
   if(((int(__stdcall*)(const char*,const char*))lstrcmpi)((char*)p+((int(__stdcall*)(const char*))lstrlen)((char*)p)-4,".spr")!=0) {
    if(!MgLoadBmpSurface(i,p,flag))return 0;
    MgGetSurfaceSize(i,&g_mgImages[i].w,&g_mgImages[i].h);
    g_mgImages[i].flags=(*(short*)e)|1;
   } else {
    ok=0;
    while(MgLoadSprSurface(i+ok,p,ok,flag)) {
     MgGetSurfaceSize(i+ok,&g_mgImages[i+ok].w,&g_mgImages[i+ok].h);
     g_mgImages[i+ok].flags=*(short*)e|1;
     ++ok;
    }
   }
   if(!ok)return 0;
  }
 }
 i++;
}
/* The file's three tables of offsets (at +0x800 the animations, +0x1000 the scripts, +0x1400 the strings) made
   pointers into it. (Each bound is the next table's address, compared signed, as the game's.) */
for(r=(int*)(g_mgObjectFile+0x800);(int)r<(int)(g_mgObjectFile+0x1000);r++)if(*r)*r+=(int)g_mgObjectFile;
g_mgAnimes=(short**)(g_mgObjectFile+0x800);
for(r=(int*)(g_mgObjectFile+0x1000);(int)r<(int)(g_mgObjectFile+0x1400);r++)if(*r)*r+=(int)g_mgObjectFile;
g_mgScripts=(short**)(g_mgObjectFile+0x1000);
for(r=(int*)(g_mgObjectFile+0x1400);(int)r<(int)(g_mgObjectFile+0x1800);r++)if(*r)*r+=(int)g_mgObjectFile;
g_mgStrings=(char**)(g_mgObjectFile+0x1400);
return 1;
}

int MgRestoreSurfaces(void)
{
  int MgIsSurfaceLost(...);
  int MgLoadObjectFile(...);
  int i;
  for (i = 0; i < 0x200; i++) {
    if (MgIsSurfaceLost(i)) {
      MgLoadObjectFile(((char*)&g_mgObjectFileName));
      if (g_mgFrozen) {
        MgUnfreeze();
        MgFreezeBehind(g_mgFrozenAlpha, g_mgFrozenLayer);
      }
      if (g_mgFrozen2) {
        MgUnfreeze2();
        MgFreezeBehind2(g_mgFrozen2Alpha, g_mgFrozen2Layer);
      }
      return 1;
    }
  }
  return 1;
}



int MgFreeSurface(...);
int MgFreeImages(void)
{
    int i = 0;
    MgImage* p = g_mgImages;
    do {
        if (p->flags & MGI_LOADED)
            MgFreeSurface(i);
        p->flags = 0;
        p++;
        i++;
    } while ((int)p < (int)&g_mgImages[512]);
    return 1;
}

int MgUpdateObjects(void)
{
  int MgPlaySoundIndex(...);
  int i, v;

  memset(g_mgLayers, 0, 4096);
  for (i = 0; i < 256; i++) {
    if (g_mgFrozen == 2 && g_mgObjects[i].z >= g_mgFrozenLayer) continue;
    if (g_mgFrozen2 == 2 && g_mgObjects[i].z >= g_mgFrozen2Layer) continue;
    if (g_mgObjects[i].flags & 2) {
      while (g_mgObjects[i].scriptWait == 0) {
        switch (*g_mgObjects[i].script++) {
        case 0:
          g_mgObjects[i].flags &= MGO_ALL - MGO_SCRIPT;
          g_mgObjects[i].scriptWait = 9999;
          break;
        case 1: {
          v = *g_mgObjects[i].script++;
          int b = *g_mgObjects[i].script++;
          MgSetObjectPos(i, v, b);
          break;
        }
        case 2: {
          v = *g_mgObjects[i].script++;
          MgSetObjectAnime(i, v);
          break;
        }
        case 3: {
          v = *g_mgObjects[i].script++;
          int b = *g_mgObjects[i].script++;
          int c = *g_mgObjects[i].script++;
          MgMoveObject(i, v, b, c);
          break;
        }
        case 4:
          g_mgObjects[i].scriptWait = *g_mgObjects[i].script;
          g_mgObjects[i].script++;
          break;
        case 5:
          if (g_mgObjects[i].flags & 1) g_mgObjects[i].script--;
          g_mgObjects[i].scriptWait = 1;
          break;
        case 6:
          if (!(g_mgObjects[i].flags & MGO_ANIME_END)) g_mgObjects[i].script--;
          g_mgObjects[i].scriptWait = 1;
          break;
        case 7: {
          v = *g_mgObjects[i].script++;
          int b = *g_mgObjects[i].script++;
          MgSetObjectFlag(i, 1 << v, b);
          break;
        }
        case 8: {
          v = *g_mgObjects[i].script++;
          MgPlaySoundIndex(v);
          break;
        }
        }
      }
      g_mgObjects[i].scriptWait--;
    }
    if (g_mgObjects[i].flags & 1) {
      if (--g_mgObjects[i].moveLeft == 0) {
        g_mgObjects[i].x = g_mgObjects[i].destX;
        g_mgObjects[i].y = g_mgObjects[i].destY;
        g_mgObjects[i].z = g_mgObjects[i].destZ;
        g_mgObjects[i].flags &= MGO_ALL - (MGO_MOVING | MGO_EASE_IN | MGO_EASE_OUT);
      } else {
        v = g_mgObjects[i].moveLeft << 8;
        int T = g_mgObjects[i].moveTime << 8;
        int w = T - v;
        if (g_mgObjects[i].flags & MGO_EASE_IN) {
          v = v * v / T;
          w = T - v;
        } else if (g_mgObjects[i].flags & MGO_EASE_OUT) {
          v = (T * 2 - v) * v / T;
          w = T - v;
        }
        g_mgObjects[i].x = (g_mgObjects[i].destX * w + g_mgObjects[i].startX * v) / T;
        g_mgObjects[i].y = (g_mgObjects[i].destY * w + g_mgObjects[i].startY * v) / T;
        g_mgObjects[i].z = (g_mgObjects[i].destZ * w + g_mgObjects[i].startZ * v) / T;
      }
      if (g_mgObjects[i].flags & MGO_SPIN) {
        g_mgObjects[i].flags |= MGO_ROTATED;
        g_mgObjects[i].roll += 0x20;
      }
    } else if (g_mgObjects[i].flags & 4) {
      if (g_mgObjects[i].yaw != 0) {
        g_mgObjects[i].yaw = (g_mgObjects[i].yaw + 8) & 0xff;
        g_mgObjects[i].flags |= MGO_ROTATED;
        if (g_mgObjects[i].yaw == 0xc0) g_mgObjects[i].anime = g_mgObjects[i].flipAnime;
      } else {
        g_mgObjects[i].flags &= MGO_ALL - (MGO_FLIPPING | MGO_ROTATED);
      }
    } else if (g_mgObjects[i].flags & MGO_SPIN) {
      g_mgObjects[i].flags &= MGO_ALL - (MGO_ROTATED | MGO_SPIN);
      g_mgObjects[i].roll = 0;
    }
    if (g_mgObjects[i].parent) {
      v = g_mgObjects[i].parent;
      if (!(g_mgObjects[i].flags & MGO_OWN_Z)) g_mgObjects[i].z = g_mgObjects[v].z;
    }
    if (g_mgObjects[i].flags & MGO_Z_FROM_Y) g_mgObjects[i].z = g_mgObjects[v].y + 0x100;
    if (!(g_mgObjects[i].flags & MGO_BOX)) {
      g_mgObjects[i].w = 0;
      g_mgObjects[i].h = 0;
    }
    v = g_mgObjects[i].anime;
    if (v) {
      if (g_mgAnimes[v]) {
        if (--g_mgObjects[i].animeTimer == 0) {
          if ((g_mgObjects[i].flags & MGO_HOLD) && *g_mgObjects[i].animePtr == -1) {
            if (g_mgObjects[i].flags & MGO_FREE_AT_END) {
              g_mgObjects[i].flags = 0;
              g_mgObjects[i].anime = 0;
              continue;
            }
            g_mgObjects[i].animeTimer = 0xe10;
            g_mgObjects[i].flags |= MGO_ANIME_END;
          } else {
            g_mgObjects[i].mirror = 0;
            g_mgObjects[i].offsetY = 0;
            g_mgObjects[i].offsetX = 0;
            g_mgObjects[i].partCount = 0;
            if (*g_mgObjects[i].animePtr == -1) {
              if (g_mgObjects[i].flags & MGO_FREE_AT_END) {
                g_mgObjects[i].flags = MGO_ANIME_END;
                g_mgObjects[i].anime = 0;
                continue;
              }
              g_mgObjects[i].animePtr = g_mgAnimes[v];
              g_mgObjects[i].flags |= MGO_ANIME_END;
              if (g_mgObjects[i].thenAnime) MgSetObjectAnime(i, g_mgObjects[i].thenAnime);
            }
            int f = *g_mgObjects[i].animePtr++;
            if (f <= -2) {
              g_mgObjects[i].partCount = -2 - f;
              g_mgObjects[i].parts = g_mgObjects[i].animePtr;
              g_mgObjects[i].mirror = *(unsigned short *)g_mgObjects[i].animePtr & 0xf000;
              g_mgObjects[i].image = *(unsigned short *)g_mgObjects[i].animePtr & 0xfff;
              g_mgObjects[i].animePtr++;
              g_mgObjects[i].offsetX = *g_mgObjects[i].animePtr;
              g_mgObjects[i].animePtr++;
              g_mgObjects[i].offsetY = *g_mgObjects[i].animePtr;
              g_mgObjects[i].animePtr++;
              g_mgObjects[i].animePtr += g_mgObjects[i].partCount * 3;
              g_mgObjects[i].animeTimer = *g_mgObjects[i].animePtr;
              g_mgObjects[i].animePtr++;
            } else {
              g_mgObjects[i].partCount = 0;
              g_mgObjects[i].image = f;
              g_mgObjects[i].animeTimer = *g_mgObjects[i].animePtr;
              g_mgObjects[i].animePtr++;
            }
          }
        }
        if (g_mgObjects[i].flags & MGO_PAUSED) g_mgObjects[i].animeTimer++;
      } else {
        g_mgObjects[i].image = v;
        g_mgObjects[i].mirror = 0;
        g_mgObjects[i].offsetY = 0;
        g_mgObjects[i].offsetX = 0;
        g_mgObjects[i].partCount = 0;
      }
      if (g_mgObjects[i].z >= 0 && g_mgObjects[i].z < 0x400 && !(g_mgObjects[i].flags & MGO_HIDDEN)) {
        int next = g_mgLayers[g_mgObjects[i].z];
        g_mgLayers[g_mgObjects[i].z] = i;
        g_mgObjects[i].next = next;
      }
    } else {
      g_mgObjects[i].mirror = 0;
      g_mgObjects[i].offsetY = 0;
      g_mgObjects[i].offsetX = 0;
      g_mgObjects[i].partCount = 0;
    }
  }
  return 1;
}







int MgFillRect(...), MgBlitBlended(...), MgSetTarget(...), MgGetTarget(...), MgDrawTileMap(...), MgSetClip(...);
int MgBlit(...), MgBlitKeyed(...), MgBlitMirrored(...), MgBlitMirroredKeyed(...), MgBlitStretched(...), MgBlitStretchedKeyed(...);
int MgDrawQuad(...), MgBlitShadow(...), MgDrawBustup(...), MgDrawFace(...), MgBlitFaded(...);

/* Draws the sprites of every layer, from the back (0x3ff) to the front. */
int MgDrawObjects(int surface)
{
  int layer, i, a, id, saved;
  unsigned int flags;
  /* v0..v17, u0 and u1 are scratch values each drawing branch reuses differently; which branch shares which
     variable decides the stack slots and registers, so they follow the game's frame rather than a name per
     meaning. */
  int x, y, v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v11, v12, v14, v15, v16, v17;
  unsigned int u0, u1;
  short *part;

  if (g_mgWhiteout > 0) {
    g_mgWhiteout--;
    MgFillRect(surface, 0, 0, 640, 480, 0xffff);
    return 1;
  }
  if (g_mgSnapshotBlend < 256 && g_mgSnapshotTaken[0] && g_mgSnapshotTaken[1]) {
    MgBlitBlended(surface, 0, 0, 640, 480, 0x3fa, 0, 0, 0x3fb, 0, 0, g_mgSnapshotBlend);
    return 1;
  }
  MgSetTarget(surface);
  if (g_mgFrozen == 1) MgSetTarget(0x3fc);
  else if (g_mgFrozen2 == 1) MgSetTarget(0x3f9);
  if (g_mgClearScreen)
    MgFillRect(MgGetTarget(), 0, 0, 640, 480, 0);

  for (layer = 0x3ff; layer >= 0; layer--) {
    if ((g_mgFrozen != 2 || g_mgFrozenLayer > layer) && (g_mgFrozen2 != 2 || g_mgFrozen2Layer > layer)) {
      if (layer == g_mgTileBackLayer) MgDrawTileMap(0);
      if (layer == g_mgTileFrontLayer) MgDrawTileMap(1);
    }
    for (i = g_mgLayers[layer]; i; i = g_mgObjects[i].next) {
      if (g_mgObjects[i].surface) {
        saved = MgGetTarget();
        MgSetTarget(g_mgObjects[i].surface);
      }
      id = g_mgObjects[i].image;
      if ((g_mgFrozen != 2 || g_mgFrozenLayer > layer) && (g_mgFrozen2 != 2 || g_mgFrozen2Layer > layer)) {
        if (g_mgImages[id].flags & MGI_HALF)
          g_mgObjects[i].flags |= MGO_HALF;
        if (g_mgObjects[i].attach) {
          a = g_mgObjects[i].attach;
          g_mgObjects[i].x = g_mgObjects[a].x + g_mgObjects[i].attachX;
          g_mgObjects[i].y = g_mgObjects[a].y + g_mgObjects[i].attachY;
          g_mgObjects[i].parent = g_mgObjects[a].parent;
          id = g_mgObjects[a].image;
          g_mgObjects[i].offsetX = g_mgObjects[a].offsetX;
          g_mgObjects[i].offsetY = g_mgObjects[a].offsetY;
        }
        if (g_mgObjects[i].flags & MGO_CLIPPED) {
          y = g_mgShakeY;
          x = 0;
          if (g_mgObjects[i].parent) {
            a = g_mgObjects[i].parent;
            y = g_mgObjects[a].y + g_mgShakeY;
            x = g_mgObjects[a].x;
          }
          MgSetClip(g_mgObjects[i].clipLeft + x, g_mgObjects[i].clipTop + y, g_mgObjects[i].clipRight + x, g_mgObjects[i].clipBottom + y);
        }
        flags = g_mgObjects[i].flags;
        if (flags & MGO_NUMBER) {
          /* a number: the value in its digit count of places, with a minus sign (image id+12) */
          x = g_mgObjects[i].x;
          y = g_mgShakeY + g_mgObjects[i].y;
          if (g_mgObjects[i].parent) {
            a = g_mgObjects[i].parent;
            x += g_mgObjects[a].x;
            y += g_mgObjects[a].y;
          }
          v8 = g_mgObjects[i].value;
          v6 = g_mgObjects[i].digits;
          v9 = v8;
          v2 = ~flags >> 10 & 1;
          if (flags & MGO_SIGN_PLACE) v11 = 1; else v11 = 0;
          if (v9 < 0) {
            v8 = -v9;
            if (v11 == 1) {
              if (g_mgImages[id].flags & MGI_KEYED) MgBlitKeyed(x, y, id + 12);
              else MgBlit(x, y, id + 12);
              if (v2) x += g_mgImages[id + 12].w;
              v6--;
            }
          }
          v12 = 1;
          for (v3 = v6; v3 > 0; v3--) v12 *= 10;
          v8 %= v12;
          if (v6 > 0) {
            v16 = v6;
            do {
              v12 /= 10;
              u1 = v8 / v12;
              v8 %= v12;
              if (v11 == 0 && u1 != 0 && v9 < 0) {
                if (g_mgImages[id].flags & MGI_KEYED) MgBlitKeyed(x - g_mgImages[id + 12].w, y, id + 12);
                else MgBlit(x - g_mgImages[id + 12].w, y, id + 12);
              }
              v11 |= u1;
              if (v11 || v12 == 1) {
                if (g_mgImages[id].flags & MGI_KEYED) MgBlitKeyed(x, y, u1 + id);
                else MgBlit(x, y, u1 + id);
              }
              if (v11 || v2) x += g_mgImages[u1 + id].w;
            } while (--v16);
          }
        } else if (flags & MGO_TIME) {
          /* a time: hours, minutes and hundredths of the value (in 1/60 s) */
          y = g_mgShakeY + g_mgObjects[i].y;
          x = g_mgObjects[i].x;
          if (g_mgObjects[i].parent) {
            v2 = g_mgObjects[i].parent;
            x += g_mgObjects[v2].x;
            y += g_mgObjects[v2].y;
          }
          v3 = g_mgObjects[i].value;
          if (v3 >= 360000) v3 = 359999;
          v1 = v3 / 3600;
          v7 = v3 % 3600;
          if (v1 > 0) {
            if (v1 >= 10) {
              if (g_mgImages[id].flags & MGI_KEYED) MgBlitKeyed(x, y, v1 / 10 + id);
              else MgBlit(x, y, v1 / 10 + id);
            }
            x += g_mgImages[id].w;
            if (g_mgImages[id].flags & MGI_KEYED) MgBlitKeyed(x, y, v1 % 10 + id);
            else MgBlit(x, y, v1 % 10 + id);
            x += g_mgImages[id].w;
            if (g_mgImages[id].flags & MGI_KEYED) MgBlitKeyed(x, y, id + 13);
            else MgBlit(x, y, id + 13);
            x += g_mgImages[id + 13].w;
          } else
            x += g_mgImages[id + 13].w + g_mgImages[id].w * 2;
          v1 = v7 / 60;
          v7 = v7 % 60;
          if (v1 >= 10) {
            if (g_mgImages[id].flags & MGI_KEYED) MgBlitKeyed(x, y, v1 / 10 + id);
            else MgBlit(x, y, v1 / 10 + id);
          }
          x += g_mgImages[id].w;
          if (g_mgImages[id].flags & MGI_KEYED) MgBlitKeyed(x, y, v1 % 10 + id);
          else MgBlit(x, y, v1 % 10 + id);
          x += g_mgImages[id].w;
          if (g_mgImages[id].flags & MGI_KEYED) MgBlitKeyed(x, y, id + 14);
          else MgBlit(x, y, id + 14);
          x += g_mgImages[id + 14].w;
          v1 = v7 * 100 / 60;
          if (g_mgImages[id].flags & MGI_KEYED) MgBlitKeyed(x, y, v1 / 10 + id);
          else MgBlit(x, y, v1 / 10 + id);
          x += g_mgImages[id].w;
          if (g_mgImages[id].flags & MGI_KEYED) MgBlitKeyed(x, y, v1 % 10 + id);
          else MgBlit(x, y, v1 % 10 + id);
        } else if (flags & MGO_ROTATED) {
          /* rotated: a quad around the centre */
          if (g_mgObjects[i].yaw) {
            v6 = g_mgObjects[i].yaw & 0xff;
            v8 = g_mgImages[id].w / 2;
            x = v8 + g_mgObjects[i].offsetX + g_mgObjects[i].x;
            v17 = g_mgImages[id].h / 2;
            y = g_mgObjects[i].y + g_mgObjects[i].offsetY + v17 + g_mgShakeY;
            v4 = g_mgSin[v6] * v8 / 65536 * 3 / 8;
            if (g_mgObjects[i].parent) {
              u0 = g_mgObjects[i].parent;
              x += g_mgObjects[u0].x;
              y += g_mgObjects[u0].y;
            }
            if (flags & 8) {
              v8 = (v8 << 8) / g_mgObjects[i].z;
              v17 = (v17 << 8) / g_mgObjects[i].z;
            }
            if (flags & MGO_EDGE) {
              x -= v8;
              u1 = g_mgCos[v6] * v8 / 65536;
              MgDrawQuad(x, y - v17, x + u1 * 2, v4 - v17 + y, x + u1 * 2, v17 - v4 + y, x, y + v17, id);
            } else {
              u1 = g_mgCos[v6] * v8 / 65536;
              MgDrawQuad(x - u1, y - v4 - v17, x + u1, v4 - v17 + y, x + u1, v17 - v4 + y, x - u1, v4 + v17 + y, id);
            }
          } else if (g_mgObjects[i].pitch) {
            v6 = g_mgObjects[i].pitch & 0xff;
            v5 = g_mgImages[id].h / 2;
            y = g_mgObjects[i].offsetY + g_mgShakeY + g_mgObjects[i].y + v5;
            v16 = g_mgImages[id].w / 2;
            x = g_mgObjects[i].x + v16 + g_mgObjects[i].offsetX;
            v15 = g_mgSin[v6] * v5 / 65536 * 3 / 8;
            if (g_mgObjects[i].parent) {
              v14 = g_mgObjects[i].parent;
              x += g_mgObjects[v14].x;
              y += g_mgObjects[v14].y;
            }
            if (flags & 8) {
              v16 = (v16 << 8) / g_mgObjects[i].z;
              v5 = (v5 << 8) / g_mgObjects[i].z;
            }
            if (flags & MGO_EDGE) {
              y += v5;
              u1 = g_mgCos[v6] * v5 / 65536;
              MgDrawQuad(v15 - v16 + x, y - u1 * 2, v16 - v15 + x, y - u1 * 2, x + v16, y, x - v16, y, id);
            } else {
              u1 = g_mgCos[v6] * v5 / 65536;
              MgDrawQuad(x - v15 - v16, y - u1, v15 + v16 + x, y - u1, v16 - v15 + x, y + u1, v15 - v16 + x, y + u1, id);
            }
          } else if (g_mgObjects[i].roll) {
            v6 = g_mgObjects[i].roll & 0xff;
            v11 = g_mgImages[id].w / 2;
            v5 = g_mgImages[id].h / 2;
            x = g_mgObjects[i].offsetX + g_mgObjects[i].x + v11;
            y = g_mgObjects[i].y + g_mgObjects[i].offsetY + v5 + g_mgShakeY;
            v7 = (g_mgCos[v6] * v11 - g_mgSin[v6] * v5) / 65536;
            v1 = (g_mgCos[v6] * v5 + g_mgSin[v6] * v11) / 65536;
            v15 = (g_mgSin[v6] * v5 + g_mgCos[v6] * v11) / 65536;
            v4 = (g_mgSin[v6] * v11 - g_mgCos[v6] * v5) / 65536;
            if (g_mgObjects[i].parent) {
              u0 = g_mgObjects[i].parent;
              x += g_mgObjects[u0].x;
              y += g_mgObjects[u0].y;
            }
            if (flags & 8) {
              v7 = (v7 << 8) / g_mgObjects[i].z;
              v1 = (v1 << 8) / g_mgObjects[i].z;
              v15 = (v15 << 8) / g_mgObjects[i].z;
              v4 = (v4 << 8) / g_mgObjects[i].z;
            }
            MgDrawQuad(x - v7, y - v1, v15 + x, v4 + y, v7 + x, v1 + y, x - v15, y - v4, id);
          } else {
            y = g_mgObjects[i].y + g_mgShakeY + g_mgObjects[i].offsetY;
            x = g_mgObjects[i].offsetX + g_mgObjects[i].x;
            MgBlit(x, y, id);
          }
        } else if (flags & 8) {
          /* scaled by scale/256, with the linked sprite scaled the same */
          y = g_mgObjects[i].y + g_mgShakeY;
          x = g_mgObjects[i].x;
          if (g_mgObjects[i].parent) {
            v17 = g_mgObjects[i].parent;
            x += g_mgObjects[v17].x;
            y += g_mgObjects[v17].y;
          }
          v8 = (g_mgImages[id].w << 8) / g_mgObjects[i].z;
          v15 = (g_mgImages[id].h << 8) / g_mgObjects[i].z;
          if (g_mgImages[id].flags & MGI_KEYED)
            MgBlitStretchedKeyed((g_mgImages[id].w - v8) / 2 + x, (g_mgImages[id].h - v15) / 2 + y, v8, v15, id);
          else
            MgBlitStretched((g_mgImages[id].w - v8) / 2 + x, (g_mgImages[id].h - v15) / 2 + y, v8, v15, id);
          if (g_mgObjects[i].link) {
            v17 = g_mgObjects[i].link;
            x += g_mgObjects[v17].x;
            y += g_mgObjects[v17].y;
            id = g_mgObjects[v17].image;
            if (g_mgImages[id].flags & MGI_KEYED)
              MgBlitStretchedKeyed((g_mgImages[id].w - v8) / 2 + x, (g_mgImages[id].h - v15) / 2 + y, v8, v15, id);
            else
              MgBlitStretched((g_mgImages[id].w - v8) / 2 + x, (g_mgImages[id].h - v15) / 2 + y, v8, v15, id);
          }
        } else if (flags & MGO_HALF) {
          y = g_mgObjects[i].y + g_mgShakeY;
          x = g_mgObjects[i].x;
          if (g_mgObjects[i].parent) {
            a = g_mgObjects[i].parent;
            x += g_mgObjects[a].x;
            y += g_mgObjects[a].y;
          }
          x += g_mgObjects[i].offsetX;
          y += g_mgObjects[i].offsetY;
          MgBlitBlended(MgGetTarget(), x, y, g_mgImages[id].w, g_mgImages[id].h, id, 0, 0,
                        MgGetTarget(), x, y, 0x80);
        } else if (flags & MGO_ATTACHED) {
          y = g_mgObjects[i].y + g_mgShakeY;
          x = g_mgObjects[i].x;
          if (g_mgObjects[i].parent) {
            a = g_mgObjects[i].parent;
            x += g_mgObjects[a].x;
            y += g_mgObjects[a].y;
          }
          MgBlitShadow(g_mgObjects[i].offsetX + x, g_mgObjects[i].offsetY + y, id);
        } else if (flags & MGO_KIND_8) {
          MgDrawBustup();
        } else if (flags & MGO_KIND_10) {
          x = g_mgObjects[i].x;
          y = g_mgObjects[i].y + g_mgShakeY;
          if (g_mgObjects[i].parent) {
            a = g_mgObjects[i].parent;
            x += g_mgObjects[a].x;
            y += g_mgObjects[a].y;
          }
          MgDrawFace(x, y);
        } else if (flags & MGO_CURSOR) {
          x = g_mgMouseX + g_mgObjects[i].offsetX;
          y = g_mgMouseY + g_mgObjects[i].offsetY;
          if (g_mgImages[id].flags & MGI_KEYED) MgBlitKeyed(x, y, id);
          else MgBlit(x, y, id);
        } else {
          /* a plain sprite, or a list of parts; mirrored by bits 0x8000/0x10000 */
          u1 = 0;
          if (flags & MGO_MIRROR_X) u1 = 1;
          if (flags & MGO_MIRROR_Y) u1 |= 2;
          x = g_mgObjects[i].x;
          y = g_mgObjects[i].y + g_mgShakeY;
          if (g_mgObjects[i].parent) {
            a = g_mgObjects[i].parent;
            x += g_mgObjects[a].x;
            y += g_mgObjects[a].y;
          }
          if (g_mgObjects[i].partCount == 0) {
            v17 = x + g_mgObjects[i].offsetX;
            v6 = g_mgObjects[i].offsetY + y;
            if (g_mgObjects[i].mirror & 0x1000) u1 ^= 1;
            if (g_mgObjects[i].mirror & 0x2000) u1 ^= 2;
            if (u1) {
              if (g_mgImages[id].flags & MGI_KEYED) MgBlitMirroredKeyed(v17, v6, id, u1);
              else MgBlitMirrored(v17, v6, id, u1);
            } else if (g_mgImages[id].flags & MGI_KEYED)
              MgBlitKeyed(v17, v6, id);
            else
              MgBlit(v17, v6, id);
          } else {
            part = g_mgObjects[i].parts;
            for (v0 = 0; v0 < g_mgObjects[i].partCount + 1; v0++) {
              id = *part++;
              v17 = *part++ + x;
              v6 = *part++ + y;
              u1 = 0;
              if (id & 0x1000) u1 = 1;
              if (id & 0x2000) u1 ^= 2;
              id &= 0xfff;
              if (u1) {
                if (g_mgImages[id].flags & MGI_KEYED) MgBlitMirroredKeyed(v17, v6, id, u1);
                else MgBlitMirrored(v17, v6, id, u1);
              } else if (g_mgImages[id].flags & MGI_KEYED)
                MgBlitKeyed(v17, v6, id);
              else
                MgBlit(v17, v6, id);
            }
          }
          if (g_mgObjects[i].link) {
            a = g_mgObjects[i].link;
            id = g_mgObjects[a].image;
            x += g_mgObjects[a].x;
            y += g_mgObjects[a].y;
            if (g_mgImages[id].flags & MGI_KEYED) MgBlitKeyed(x, y, id);
            else MgBlit(x, y, id);
          }
        }
        if (g_mgObjects[i].flags & MGO_CLIPPED)
          MgSetClip(g_mgClipLeft, g_mgClipTop, g_mgClipRight, g_mgClipBottom);
      }
      if (g_mgObjects[i].surface)
        MgSetTarget(saved);
      if (g_mgObjects[i].flags & MGO_ONCE)
        g_mgObjects[i].anime = 0;
      g_mgObjects[i].w = g_mgImages[id].w;
      g_mgObjects[i].h = g_mgImages[id].h;
    }
    if (g_mgFrozenLayer == layer && g_mgFrozen2 != 2) {
      if (g_mgFrozen == 1) {
        MgSetTarget(surface);
        if (g_mgFrozenAlpha) MgBlitFaded(0x3fc, 0, 0, 640, 480, 0x3fc, 0, 0, g_mgFrozenAlpha);
        else MgFillRect(0x3fc, 0, 0, 640, 480, 0);
        MgBlit(0, 0, 0x3fc);
        g_mgFrozen = 2;
        if (g_mgFrozen2 == 1) MgSetTarget(0x3f9);
      } else if (g_mgFrozen == 2)
        MgBlit(0, 0, 0x3fc);
    }
    if (g_mgFrozen2Layer == layer) {
      if (g_mgFrozen2 == 1) {
        MgSetTarget(surface);
        if (g_mgFrozen2Alpha) MgBlitFaded(0x3f9, 0, 0, 640, 480, 0x3f9, 0, 0, g_mgFrozen2Alpha);
        else MgFillRect(0x3f9, 0, 0, 640, 480, 0);
        MgBlit(g_mgFrozen2X, g_mgFrozen2Y, 0x3f9);
        g_mgFrozen2 = 2;
      } else if (g_mgFrozen2 == 2)
        MgBlit(g_mgFrozen2X, g_mgFrozen2Y, 0x3f9);
    }
  }
  MgSetTarget(0x3ff);
  if (g_mgLetterbox) {
    MgFillRect(0x3ff, 0, 0, 640, 16, 0);
    MgFillRect(0x3ff, 0, 0x1d0, 640, 16, 0);
  }
  return 1;
}








int MgClearObjects() { unsigned int *p=(unsigned int *)g_mgObjects; for(int i=sizeof(g_mgObjects)/4;i;i--) *p++=0; return 1; }

int MgSetObject(int a,int b,int c,int d,int e) { MgSetObjectPos(a,b,c); MgSetObjectAnime(a,d); g_mgObjects[a].flags=e; g_mgObjects[a].link=0; g_mgObjects[a].parent=0; return 1; }

int MgSetObjectWithZ(int a,int b,int c,int d,int e,int f) { MgSetObjectPosZ(a,b,c,d); MgSetObjectAnime(a,e); g_mgObjects[a].flags=f; g_mgObjects[a].link=0; g_mgObjects[a].parent=0; return 1; }

int MgSetObjectFlag(int i, unsigned int flags, int on)
{
  if (on == 0) {
    g_mgObjects[i].flags =
         g_mgObjects[i].flags & 0x7fffffff - flags;
    return 1;
  }
  if (on == 1) {
    g_mgObjects[i].flags = g_mgObjects[i].flags | flags;
  }
  return 1;
}

bool MgTestObjectFlag(int i, unsigned int flags)
{
  return (g_mgObjects[i].flags & flags) != 0;
}

int MgSetHitBox(int a, int b, int c, int d, int e, int f)
{
  g_mgObjects[a].flags = 0x800000;
  MgSetObjectAnime(a, 0);
  g_mgObjects[a].x = b;
  g_mgObjects[a].y = c;
  g_mgObjects[a].z = d;
  g_mgObjects[a].w = e;
  g_mgObjects[a].h = f;
  return 1;
}

int MgSetCursorObject(int i, int anime)
{
  g_mgObjects[i].flags = 0x40000000;
  MgSetObjectAnime(i,anime);
  return 1;
}

int MgSetObjectClip(int a,int b,int c,int d,int e){int* q;g_mgObjects[a].flags|=0x4000000;q=&g_mgObjects[a].clipLeft;*q=b;g_mgObjects[a].clipTop=c;g_mgObjects[a].clipRight=d;g_mgObjects[a].clipBottom=e;return 1;}

int MgSetObjectPos(int a, int b, int c)
{
  g_mgObjects[a].x = b;
  g_mgObjects[a].y = c;
  return 1;
}

int MgSetObjectPosZ(int a, int b, int c, int d)
{
  g_mgObjects[a].x = b;
  g_mgObjects[a].y = c;
  g_mgObjects[a].z = d;
  return 1;
}

int MgSetObjectX(int a, int b) { g_mgObjects[a].x=b; return 1; }

int MgSetObjectY(int a, int b) { g_mgObjects[a].y=b; return 1; }

int MgSetObjectZ(int a, int b) { g_mgObjects[a].z=b; return 1; }

int MgSetObjectPitch(int i, int angle)
{
  g_mgObjects[i].pitch = angle;
  return 1;
}

int MgSetObjectYaw(int i, int angle)
{
  g_mgObjects[i].yaw = angle;
  return 1;
}

int MgSetObjectRoll(int i, int angle)
{
  g_mgObjects[i].roll = angle;
  return 1;
}

int MgObjectContains(int a, int x, int y)
{
  if (x >= g_mgObjects[a].x &&
      x < g_mgObjects[a].w + g_mgObjects[a].x &&
      y >= g_mgObjects[a].y &&
      y < g_mgObjects[a].h + g_mgObjects[a].y)
    return 1;
  return 0;
}

int MgSetObjectAnime(int a,int b){short* v;g_mgObjects[a].anime=b;v=g_mgAnimes[b];if(v!=0){g_mgObjects[a].animePtr=v;g_mgObjects[a].animeTimer=1;}g_mgObjects[a].thenAnime=0;return 1;}

int MgChangeObjectAnime(int a, int b)
{
  if (g_mgObjects[a].anime == b) return 1;
  return MgSetObjectAnime(a, b);
}

int MgGetObjectAnime(int i)
{
  return g_mgObjects[i].anime;
}



int MgHasAnime(int i)
{
  if (g_mgAnimes[i] != 0) return 1;
  return g_mgImages[i].flags != 0;
}

int MgSetObjectLink(int a, int b) { g_mgObjects[a].link=b; return 1; }

int MgSetObjectParent(int a, int b) { g_mgObjects[a].parent=b; return 1; }

int MgAttachObject(int a,int b,int c,int d,int e){int* q;g_mgObjects[a].flags|=0x1000000;q=&g_mgObjects[a].attach;*q=b;g_mgObjects[a].attachX=c;g_mgObjects[a].attachY=d;g_mgObjects[a].z=e;return 1;}

int MgSetObjectSurface(int i, int surface)
{
  g_mgObjects[i].surface = surface;
  return 1;
}

#define E g_mgObjects[a]
int MgMoveObject(int a,int b,int c,int d){int x=E.x-b;int y=E.y-c;E.speed=d;int t=(int)(sqrt((double)(y*y+x*x))*16.0/d);E.moveTime=t;E.moveLeft=t+1;E.destX=b;E.destY=c;E.destZ=*(volatile int*)&E.z;E.startX=*(volatile int*)&E.x;E.startY=*(volatile int*)&E.y;*(volatile int*)&E.startZ=*(volatile int*)&E.z;E.flags|=1;return 1;}
#undef E

int MgMoveObjectIn(int a,int b,int c,int d){g_mgObjects[a].moveTime=d;g_mgObjects[a].moveLeft=d+1;g_mgObjects[a].destX=b;g_mgObjects[a].destY=c;g_mgObjects[a].destZ=*(volatile int*)&g_mgObjects[a].z;g_mgObjects[a].startX=*(volatile int*)&g_mgObjects[a].x;g_mgObjects[a].startY=*(volatile int*)&g_mgObjects[a].y;g_mgObjects[a].startZ=*(volatile int*)&g_mgObjects[a].z;g_mgObjects[a].flags|=1;return 1;}

#pragma optimize("a", off)
int MgIsObjectMoving(int a) { unsigned v=*(volatile signed char*)&g_mgObjects[a].flags; v &= 1; if(v) v=v; return v; }
#pragma optimize("", on)
int MgAreObjectsStill() {
  for(unsigned char* p=(unsigned char*)&g_mgObjects[1].flags;(int)p<(int)&g_mgObjects[256].flags;p+=sizeof(MgObject)) {
    int f=*(volatile int*)p;
    if(f & 1) return 0;
    if(f & 4) return 0;
  }
  return 1;
}

#pragma intrinsic(abs)
int MgMoveObjectZ(int index,volatile int a,volatile int b,int c,int d) {

 int v=abs(g_mgObjects[index].z-c)*16/d;
 int aa=a;
 g_mgObjects[index].moveTime=v;
 g_mgObjects[index].moveLeft=v+1;
 int bb=b;
 *(volatile int*)&g_mgObjects[index].destX=aa;
 *(volatile int*)&g_mgObjects[index].destY=bb;
 *(volatile int*)&g_mgObjects[index].destZ=c;
 g_mgObjects[index].startX=*(volatile int*)&g_mgObjects[index].x;
 g_mgObjects[index].startY=*(volatile int*)&g_mgObjects[index].y;
 g_mgObjects[index].startZ=*(volatile int*)&g_mgObjects[index].z;
 g_mgObjects[index].flags|=1;
 return 1;
}

int MgRunObjectScript(int i, int script)
{
  short* code = g_mgScripts[script];
  if (code != 0) {
    g_mgObjects[i].script = code;
    g_mgObjects[i].flags = 2;
    g_mgObjects[i].scriptWait = 0;
  }
  return 1;
}

int MgRunObjectScriptZ(int i,int script,int z) {
  short* code=g_mgScripts[script];
  if(code) {
    g_mgObjects[i].script=code;
    g_mgObjects[i].flags=2;
    g_mgObjects[i].z=z;
    g_mgObjects[i].scriptWait=0;
  }
  return 1;
}

#pragma optimize("p", on)
int MgIsObjectScriptRunning(int a) { unsigned v=*(volatile signed char*)&g_mgObjects[a].flags; v &= 2; if(v) v=v; return v >> 1; }
#pragma optimize("", on)
int MgAreScriptsDone() {
  for(unsigned char* p=(unsigned char*)&g_mgObjects[1].flags;(int)p<(int)&g_mgObjects[256].flags;p+=sizeof(MgObject)) {
    if(*p & 2) return 0;
  }
  return 1;
}

int MgFlipObject(int a,int b){g_mgObjects[a].flipAnime=b;*(volatile int*)&g_mgObjects[a].flags=*(volatile int*)&g_mgObjects[a].flags|4;g_mgObjects[a].yaw=128;return 1;}

int MgIsObjectFlipping(int a) { unsigned v=*(volatile signed char*)&g_mgObjects[a].flags; v &= 4; if(v) v=v; return v >> 2; }

int MgSetObjectThenAnime(int i, int anime)
{
  g_mgObjects[i].thenAnime = anime;
  return 1;
}

int MgIsObjectAnimating(int i)
{
  return ~g_mgObjects[i].flags >> 0xe & 1;
}

int MgGetObjectX(int i)
{
  return g_mgObjects[i].x;
}

int MgGetObjectY(int i)
{
  return g_mgObjects[i].y;
}

int MgGetObjectZ(int i)
{
  return g_mgObjects[i].z;
}

int MgGetObjectW(int i)
{
  return g_mgObjects[i].w;
}

int MgGetObjectH(int i)
{
  return g_mgObjects[i].h;
}

int MgSetBackground(int a0) {
    MgSetObjectWithZ(255, 0, 0, 1023, a0, 0);
    return 1;
}

int MgSetObjectNumber(int a, int b, int c)
{
  g_mgObjects[a].value = b;
  g_mgObjects[a].digits = c;
  return 1;
}

int MgSetObjectValue(int i, int value)
{
  g_mgObjects[i].value = value;
  return 1;
}

int MgObjectHitsPixel(int a,int b,int c){short MgGetPixel(int,int,int);short MgGetColorKey();return MgGetPixel(g_mgObjects[a].image,b-g_mgObjects[a].x,c-g_mgObjects[a].y)!=MgGetColorKey();}

int MgSetBustupObject(int a,int b,int c){void MgLoadBustup(int,int);MgLoadBustup(b,c);g_mgObjects[a].flags=0x8000000;g_mgObjects[a].anime=511;return 1;}

int MgSetFaceObject(int a,int b){void MgLoadFace(int);MgLoadFace(b);g_mgObjects[a].flags=0x10000000;g_mgObjects[a].anime=511;return 1;}

int MgOpenMenu(int a,int b){MgCloseMenu();g_mgMenuCursor=a;g_mgMenuCursorAnime=b;g_mgMenuSelection=-1;MgSetObject(a,0,0,0,0);g_mgMenuMouseX=-1;g_mgMenuMouseY=-1;g_mgMenuCursorY=0;g_mgMenuCursorX=0;return 1;}

int MgCloseMenu(){int a=g_mgMenuCursor;if(a!=-1){MgMenuItem* p=g_mgMenu;do{p->active=0;p++;}while((int)p<(int)&g_mgMenu[256]);MgSetObjectWithZ(a,0,0,0,0,0);g_mgMenuCursor=-1;g_mgMenuLocked=0;}return 1;}

#pragma optimize("",on)
int MgSetMenuCursorOffset(int a0, int a1) {
    g_mgMenuCursorX = a0;
    g_mgMenuCursorY = a1;
    return 1;
}

int MgSetMenuLocked(int a0) {
    g_mgMenuLocked = a0;
    return 1;
}

int MgSaveMenu(){g_mgSavedMenuCursor=-1;if(g_mgMenuCursor==-1)return 1;g_mgSavedMenuCursor=g_mgMenuCursor;g_mgSavedMenuCursorAnime=g_mgMenuCursorAnime;g_mgSavedMenuSelection=g_mgMenuSelection;memcpy(g_mgSavedMenu,g_mgMenu,sizeof g_mgMenu);g_mgSavedMenuCursorX=g_mgMenuCursorX;g_mgSavedMenuCursorY=g_mgMenuCursorY;return 1;}

int MgRestoreMenu(){if(g_mgSavedMenuCursor==-1)return 1;MgOpenMenu(g_mgSavedMenuCursor,g_mgSavedMenuCursorAnime);g_mgMenuSelection=g_mgSavedMenuSelection;g_mgMenuCursorX=g_mgSavedMenuCursorX;memcpy(g_mgMenu,g_mgSavedMenu,sizeof g_mgMenu);g_mgMenuCursorY=g_mgSavedMenuCursorY;g_mgSavedMenuCursor=-1;return 1;}





int MgSetCursor(int,int);

/* The menu (MgOpenMenu): the item under the mouse, or the nearest one the arrow keys point to, becomes the selection,
   and the cursor object goes to it. */
int MgUpdateMenu(void)
{
  int pos;
  int found;    /* the key's test, then the best one's distance */
  int curPos;
  int bestPos;
  int k;
  int cur;
  int best;
  int previous;
  int dist;

  if (g_mgMenuCursor != -1) {
    previous = g_mgMenuSelection;
    if (g_mgMenuLocked == 0) {
      if (g_mgMouseX != g_mgMenuMouseX || g_mgMouseY != g_mgMenuMouseY) {
        /* the mouse moved: the item under it */
        for (k = 0; k < 0x100; k++) {
          if (g_mgMenu[k].active != 0) {
            int obj = g_mgMenu[k].object;
            int x = g_mgObjects[obj].x + g_mgObjects[obj].offsetX;
            int y = g_mgObjects[obj].y + g_mgObjects[obj].offsetY + g_mgShakeY;
            if (g_mgObjects[obj].parent != 0) {
              cur = g_mgObjects[obj].parent;
              x = x + g_mgObjects[cur].x;
              y = y + g_mgObjects[cur].y;
            }
            if (g_mgMouseX >= x && g_mgMouseX < g_mgObjects[obj].w + x && g_mgMouseY >= y &&
                g_mgMouseY < g_mgObjects[obj].h + y) {
              g_mgMenuSelection = k;
              break;
            }
          }
        }
      }
      /* left: the nearest item that way (wrapping round to the farthest), the nearest y of equals */
      found = MgTakeKey(0x80);
      if (found != 0) {
        bestPos = -0x10000;
        best = -1;
        found = 0x10000;
        cur = g_mgMenu[g_mgMenuSelection].object;
        curPos = g_mgObjects[cur].x;
        for (k = 0; k < 256; k++) {
          if (g_mgMenu[k].active != 0) {
            pos = g_mgObjects[g_mgMenu[k].object].x;
            if ((pos < curPos && (pos >= bestPos || bestPos > curPos)) ||
                (pos > curPos && pos >= bestPos && (bestPos > curPos || bestPos == -0x10000))) {
              dist = abs(g_mgObjects[g_mgMenu[k].object].y - g_mgObjects[cur].y);
              if (pos != bestPos) {
                bestPos = pos; best = k; found = dist;
              } else if (dist < found) {
                bestPos = pos; best = k; found = dist;
              }
            }
          }
        }
        if (best >= 0) {
          g_mgMenuSelection = best;
        }
      }
      /* right: the nearest item that way (wrapping round to the farthest), the nearest y of equals */
      found = MgTakeKey(0x100);
      if (found != 0) {
        bestPos = 0x10000;
        best = -1;
        found = 0x10000;
        cur = g_mgMenu[g_mgMenuSelection].object;
        curPos = g_mgObjects[cur].x;
        for (k = 0; k < 256; k++) {
          if (g_mgMenu[k].active != 0) {
            pos = g_mgObjects[g_mgMenu[k].object].x;
            if ((pos > curPos && (pos <= bestPos || bestPos < curPos)) ||
                (pos < curPos && pos <= bestPos && (bestPos < curPos || bestPos == 0x10000))) {
              dist = abs(g_mgObjects[g_mgMenu[k].object].y - g_mgObjects[cur].y);
              if (pos != bestPos) {
                bestPos = pos; best = k; found = dist;
              } else if (dist < found) {
                bestPos = pos; best = k; found = dist;
              }
            }
          }
        }
        if (best >= 0) {
          g_mgMenuSelection = best;
        }
      }
      /* up: the nearest item that way (wrapping round to the farthest), the nearest x of equals */
      found = MgTakeKey(0x20);
      if (found != 0) {
        bestPos = -0x10000;
        best = -1;
        found = 0x10000;
        cur = g_mgMenu[g_mgMenuSelection].object;
        curPos = g_mgObjects[cur].y;
        for (k = 0; k < 256; k++) {
          if (g_mgMenu[k].active != 0) {
            pos = g_mgObjects[g_mgMenu[k].object].y;
            if ((pos < curPos && (pos >= bestPos || bestPos > curPos)) ||
                (pos > curPos && pos >= bestPos && (bestPos > curPos || bestPos == -0x10000))) {
              dist = abs(g_mgObjects[g_mgMenu[k].object].x - g_mgObjects[cur].x);
              if (pos != bestPos) {
                bestPos = pos; best = k; found = dist;
              } else if (dist < found) {
                bestPos = pos; best = k; found = dist;
              }
            }
          }
        }
        if (best >= 0) {
          g_mgMenuSelection = best;
        }
      }
      /* down: the nearest item that way (wrapping round to the farthest), the nearest x of equals */
      found = MgTakeKey(0x40);
      if (found != 0) {
        bestPos = 0x10000;
        best = -1;
        found = 0x10000;
        cur = g_mgMenu[g_mgMenuSelection].object;
        curPos = g_mgObjects[cur].y;
        for (k = 0; k < 256; k++) {
          if (g_mgMenu[k].active != 0) {
            pos = g_mgObjects[g_mgMenu[k].object].y;
            if ((pos > curPos && (pos <= bestPos || bestPos < curPos)) ||
                (pos < curPos && pos <= bestPos && (bestPos < curPos || bestPos == 0x10000))) {
              dist = abs(g_mgObjects[g_mgMenu[k].object].x - g_mgObjects[cur].x);
              if (pos != bestPos) {
                bestPos = pos; best = k; found = dist;
              } else if (dist < found) {
                bestPos = pos; best = k; found = dist;
              }
            }
          }
        }
        if (best >= 0) {
          g_mgMenuSelection = best;
        }
      }
    }
    if (g_mgMenuCursorAnime != 0) {
      if (g_mgMenuSelection == -1) {
        MgSetObjectAnime(g_mgMenuCursor, 0);
      }
      else {
        cur = g_mgMenu[g_mgMenuSelection].object;
        MgSetObjectPos(g_mgMenuCursor, g_mgObjects[cur].x + g_mgMenuCursorX, g_mgObjects[cur].y + g_mgMenuCursorY);
        if (g_mgMenuCursorAnime == -1) {
          /* the cursor is the item itself, drawn bigger */
          MgChangeObjectAnime(g_mgMenuCursor, g_mgObjects[cur].anime);
          MgSetObjectLink(g_mgMenuCursor, g_mgObjects[cur].link);
          MgSetObjectParent(g_mgMenuCursor, g_mgObjects[cur].parent);
          g_mgObjects[g_mgMenuCursor].flags |= MGO_SCALED;
          g_mgObjects[g_mgMenuCursor].z = 0xd8;
        }
        else {
          MgChangeObjectAnime(g_mgMenuCursor, g_mgMenuCursorAnime);
          MgSetObjectParent(g_mgMenuCursor, g_mgObjects[cur].parent);
          g_mgObjects[g_mgMenuCursor].z = g_mgObjects[cur].z;
        }
      }
    }
    g_mgMenuMouseX = g_mgMouseX;
    g_mgMenuMouseY = g_mgMouseY;
    if (g_mgMenuSelection != previous) {
      MgPlaySound("sakura3\\se\\system00.wav");
    }
  }
  return 1;
}
int MgAddMenuItem(int a,int b) { if(a>=256) return 0; g_mgMenu[a].active=1; g_mgMenu[a].object=b; if(g_mgMenuSelection==-1) g_mgMenuSelection=a; return 1; }

int MgGetMenuSelection(void) {
    return g_mgMenuSelection;
}

#pragma optimize("t", on)
int MgCheckKey(int a) { return MgTakeKey(a); }
#pragma optimize("", on)
int MgGetMouseX(void) {
    return g_mgMouseX;
}

int MgGetMouseY(void) {
    return g_mgMouseY;
}

void MgSetMouse(int a,int b) { g_mgMouseX=a; g_mgMouseY=b; MgSetCursor(a,b); }

int MgSetTileMap(int a,int b,int c,int d,int e,int f,int g,int h) {
g_mgTileScrollX=0; g_mgTileScrollY=0; g_mgTileMap=a; g_mgTileImage=b; g_mgTileW=c; g_mgTileH=d; g_mgTileStride=e; g_mgTileBackLayer=1023; g_mgTileFrontLayer=128; g_mgTileTopRow=f; g_mgTileCols=g; g_mgTileRows=h; return 1;
}

int MgClearTileMap(void) {
    g_mgTileMap = 0;
    return 1;
}

int MgScrollTileMap(int a0, int a1) {
    g_mgTileScrollX = a0;
    g_mgTileScrollY = a1;
    return 1;
}

int MgSetTileMapLayers(int a0, int a1) {
    g_mgTileBackLayer = a0;
    g_mgTileFrontLayer = a1;
    return 1;
}

int MgSetTileMapImage(int a0) {
    g_mgTileImage = a0;
    return 1;
}

int func_0044D7A0(void) {
    return 1;
}

static inline int tile_0044D7B0(int x,int y){ return ((unsigned short*)g_mgTileMap)[((g_mgTileTopRow*g_mgTileH-y+g_mgTileScrollY)/g_mgTileH%g_mgTileRows)*g_mgTileStride+(x-g_mgTileScrollX)/g_mgTileW]; }
int MgTileMapHits(int a,int b,int c,int d){
return (tile_0044D7B0(a,b)|tile_0044D7B0(a,b+d)|tile_0044D7B0(a+c,b)|tile_0044D7B0(a+c,b+d))&0x4000;
}

#pragma optimize("w", off)
int MgDrawTileMap(int mode){int MgBlit(int,int,int);int MgBlitKeyed(int,int,int);
if(!g_mgTileMap){return 0;}else{
if(mode==1){mode=(g_mgTileW*g_mgTileStride+g_mgTileScrollX)%g_mgTileW-g_mgTileW;
int row=480/g_mgTileH+(g_mgTileRows+g_mgTileScrollY/g_mgTileH);
for(int y=(g_mgTileTopRow*g_mgTileH+g_mgTileScrollY)%g_mgTileH-g_mgTileH+g_mgShakeY;y<480;y+=g_mgTileH){
int base=(row%g_mgTileRows)*g_mgTileStride;--row;
int col=g_mgTileScrollX/g_mgTileW+g_mgTileCols-1;
for(int x=mode;x<640;x+=g_mgTileW){
int index=col%g_mgTileCols; unsigned int tile=*(unsigned short*)(g_mgTileMap+(index+base)*2); ++col;
int id=tile&255;
if((tile&0x8000)!=0 && id){int sprite=g_mgTileImage+id;if(g_mgImages[sprite].flags&MGI_KEYED)MgBlitKeyed(x,y,sprite);else MgBlit(x,y,sprite);}
}}
return 1;}else{mode=(g_mgTileW*g_mgTileStride+g_mgTileScrollX)%g_mgTileW-g_mgTileW;
int row=480/g_mgTileH+(g_mgTileRows+g_mgTileScrollY/g_mgTileH);
for(int y=(g_mgTileTopRow*g_mgTileH+g_mgTileScrollY)%g_mgTileH-g_mgTileH+g_mgShakeY;y<480;y+=g_mgTileH){
int base=(row%g_mgTileRows)*g_mgTileStride;--row;
int col=g_mgTileScrollX/g_mgTileW+g_mgTileCols-1;
for(int x=mode;x<640;x+=g_mgTileW){
int index=col%g_mgTileCols; unsigned int tile=*(unsigned short*)(g_mgTileMap+(index+base)*2); ++col;
int id=tile&255;
if((tile&0x8000)==0 && id){int sprite=g_mgTileImage+id;if(g_mgImages[sprite].flags&MGI_KEYED)MgBlitKeyed(x,y,sprite);else MgBlit(x,y,sprite);}
}}
return 1;}}}
#pragma optimize("", on)
int MgSetFade(int a,int b){if(g_mgFadeState==2&&g_mgFade==0)g_mgFadeState=1;g_mgFade=a;D_0066155C=b;return 1;}

int MgGetFade(void) {
    return g_mgFade;
}

int MgFreezeBehind(int a,int b){int MgCreateSurface(...);if(!g_mgFrozen)MgCreateSurface(1020,640,480,0);g_mgFrozen=1;g_mgFrozenAlpha=a;g_mgFrozenLayer=b;return 1;}

int MgUnfreeze(void)
{
  int MgFreeSurface(...);
  if (g_mgFrozen != 0) {
    g_mgFrozen = 0;
    MgFreeSurface(0x3fc);
  }
  return 1;
}

int MgGetFreezeAlpha(void) {
    return g_mgFrozenAlpha;
}

int MgFreezeBehind2(int a,int b){int MgCreateSurface(...);if(!g_mgFrozen2)MgCreateSurface(1017,640,480,0);g_mgFrozen2=1;g_mgFrozen2Alpha=a;g_mgFrozen2Layer=b;g_mgFrozen2X=0;g_mgFrozen2Y=0;return 1;}

int MgMoveFrozen2(int a0, int a1) {
    g_mgFrozen2X = a0;
    g_mgFrozen2Y = a1;
    return 1;
}

int MgUnfreeze2(){int MgFreeSurface(...);if(g_mgFrozen2){g_mgFrozen2=0;MgFreeSurface(1017);}return 1;}

int MgGetFreeze2Alpha(void) {
    return g_mgFrozen2Alpha;
}

int MgSnapshot(int a){int MgCreateSurface(...),MgDrawObjects(...);
if(a!=0&&a!=1)return 0;int flag=g_mgSnapshotTaken[a];g_mgSnapshotBlend=256;if(!flag)MgCreateSurface(a+1018,640,480,1);MgUpdateObjects();MgDrawObjects(a+1018);g_mgSnapshotTaken[a]=1;return 1;}

int MgFreeSnapshots(){int MgFreeSurface(...);
int b;
if(g_mgSnapshotTaken[0])MgFreeSurface(1018);
b=g_mgSnapshotTaken[1];
g_mgSnapshotTaken[0]=0;
if(b)MgFreeSurface(1019);
g_mgSnapshotTaken[1]=0;
return 1;}

int MgSetSnapshotBlend(int a0) {
    g_mgSnapshotBlend = a0;
    return 1;
}

int MgGetSnapshotBlend(void) {
    return g_mgSnapshotBlend;
}

int MgTakeKey(unsigned int key)
{
  unsigned int m;
  if ((key & g_mgKeys) != 0) {
    m = ~(key & 0xffff);
    g_mgKeys = g_mgKeys & m;
    return 1;
  }
  return 0;
}

int MgSin(unsigned int angle)
{
  return g_mgSin[angle & 0xff];
}

int MgCos(unsigned int angle)
{
  return g_mgCos[angle & 0xff];
}

int MgShake(int a0) {
    g_mgShake = a0;
    return 1;
}

int MgUpdateShake(){ if(--g_mgShake<0)g_mgShake=0;g_mgShakeY=g_mgShake;if(g_mgShake&1)g_mgShakeY=-g_mgShake;return 1;}


int MgOpenTextBox(int a,int b,int c,int d,int e,int f){int MgSetObjectWithZ(...);int x,y;MgCloseTextBox();x=e+1;g_mgTextImage=d;y=f+1;g_mgTextLeft=x;g_mgTextX=x;g_mgTextTop=y;g_mgTextY=y;MgSetObjectWithZ(254,a,b,c,d,0);g_mgTextPrompt=0;return 1;}

int MgCloseTextBox(void)
{
  if (g_mgTextImage != 0) {
    MgClearText();
    MgSetObjectAnime(0xfe,0);
    g_mgTextImage = 0;
    g_mgText = 0;
  }
  return 1;
}

int MgSetTestText(){g_mgText=(unsigned char*)"\202`\202f\202\240\n\227\332\227\236";g_mgTextSpeed=6;return 1;}

int MgPrintf(const char* fmt,...){Port_MinigameMark(0);wvsprintfA(g_mgTextBuffer,Port_MinigameText(fmt),(char*)(&fmt+1));   /* PORT: -english, the text's English */
g_mgText=(unsigned char*)g_mgTextBuffer;g_mgTextSpeed=6;return 1;}

int MgSetTextWaitKey(int a0) {
    g_mgTextWaitKey = a0;
    return 1;
}

int MgSetTextPrompt(int a0) {
    g_mgTextPrompt = a0;
    return 1;
}

int MgClearText(...){int MgCopyRect(...);if(g_mgTextX!=g_mgTextLeft||g_mgTextY!=g_mgTextTop){g_mgTextY=g_mgTextTop;g_mgTextX=g_mgTextLeft;MgCopyRect(g_mgTextImage,0,0,g_mgTextImage+1,0,0,g_mgImages[g_mgTextImage].w,g_mgImages[g_mgTextImage].h);}return 1;}




int MgGetDC(...),MgReleaseDC(...);




int MgPlayMusic(int);
#pragma optimize("t", on)
int MgUpdateText() {
unsigned char buf[3];
int dc=0;
if(g_mgText) {
if(!*g_mgText) {
if(g_mgTextWaitKey) {
if(MgTakeKey(1)!=1) {MgSetObjectFlag(g_mgTextPrompt,64,dc);return 1;}
MgSetObjectFlag(g_mgTextPrompt,64,1);MgClearText();
}g_mgText=(unsigned char*)dc;return 1;
}
if(g_mgTextWaitKey && (MgTakeKey(1)||MgTakeKey(2))) g_mgTextSpeed=dc;
buf[2]=0;
while(--g_mgTextWait<0) {
unsigned char c=*g_mgText;
if(c<32) {
if(!c)return 1;
if(c==9)g_mgTextSpeed=dc;
else if(c==10){g_mgTextX=g_mgTextLeft;g_mgTextY+=Port_MinigameLine(32);}   /* PORT: -english, an English line is lower */
else if(c==13){MgClearText();Port_MinigameMark(0);}
else if(c==1)Port_MinigameMark(1);   /* PORT: -english, the sign of an English text */
g_mgTextWait=0;++g_mgText;
} else {
dc=MgGetDC(g_mgTextImage);
((int(__stdcall*)(int,int))SelectObject)(dc,g_mgFont);
((int(__stdcall*)(int,int))SetTextColor)(dc,0);
((int(__stdcall*)(int,int))SetTextColor)(dc,0x101010);
((int(__stdcall*)(int,int))SetBkMode)(dc,1);
c=*g_mgText;
if(Port_MinigameChar(dc,g_mgTextX,g_mgTextY,c)){MgReleaseDC(g_mgTextImage,dc);++g_mgText;g_mgTextX+=12;dc=0;g_mgTextWait=g_mgTextSpeed/3;continue;}   /* PORT: -english, an English character */
if(c<128) {
if(c>='0'&&c<='9'){buf[0]=0x82;buf[1]=*g_mgText+31;}
else if(c>='A'&&c<='Z'){buf[0]=0x82;buf[1]=*g_mgText+31;}
else if(c>='a'&&c<='z'){buf[0]=0x82;buf[1]=*g_mgText+32;}
else buf[0]=0x40;
((int(__stdcall*)(int,int))SetTextColor)(dc,0xc0c0c0);
((int(__stdcall*)(int,int,int,const void*,int,int,const int*,int))TabbedTextOutA)(dc,g_mgTextX+1,g_mgTextY+1,buf,2,0,0,0);
((int(__stdcall*)(int,int))SetTextColor)(dc,0xf0f0f);
((int(__stdcall*)(int,int,int,const void*,int,int,const int*,int))TabbedTextOutA)(dc,g_mgTextX,g_mgTextY,buf,2,0,0,0);
++g_mgText;
} else {
((int(__stdcall*)(int,int))SetTextColor)(dc,0xc0c0c0);
((int(__stdcall*)(int,int,int,const void*,int,int,const int*,int))TabbedTextOutA)(dc,g_mgTextX+1,g_mgTextY+1,g_mgText,2,0,0,0);
((int(__stdcall*)(int,int))SetTextColor)(dc,0xf0f0f);
((int(__stdcall*)(int,int,int,const void*,int,int,const int*,int))TabbedTextOutA)(dc,g_mgTextX,g_mgTextY,g_mgText,2,0,0,0);
g_mgText+=2;
}
MgReleaseDC(g_mgTextImage,dc);g_mgTextX+=28;dc=0;g_mgTextWait=g_mgTextSpeed;
}
}
}return 1;
}
#pragma optimize("", on)
bool MgIsTextRunning(void)
{
  return g_mgText != 0;
}

/* The object file's string n ("" if it has none). */
char* MgGetString(int n)
{
  char* text = g_mgStrings[n];
  if (text == 0) {
    text = "";
  }
  return text;
}

int MgPlayBgm(const char* file) { return MgPlayMusic((int)file); }

int MgPlaySoundByName(int);
int MgPlaySound(const char* file) { return MgPlaySoundByName((int)file); }

int MgPlayVoice(int);
int MgPlayVoiceFile(int a) { return MgPlayVoice(a); }

void MgStopMusic();
void MgEndBgm(){MgStopMusic();}


void MgEndSe(void) {
    int MgStopSe(...);
    MgStopSe();
}


void MgEndVoice(void) {
    int MgStopVoice(...);
    MgStopVoice();
}


void MgIsBgmPlaying(void) {
    int MgIsMusicPlaying(...);
    MgIsMusicPlaying();
}


#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void MgIsVoiceOn(void) {
    int MgIsVoicePlaying(...);
    MgIsVoicePlaying();
}
#pragma optimize("", on)

int MgsStartTalk(int);
int MgStartTalk(int text) { return MgsStartTalk(text); }

void MgEndTalk(void) {
    int MgsStopTalk(...);
    MgsStopTalk();
}

int MgLoadSounds(int);
int MgSetSoundList(int a) { return MgLoadSounds(a); }

void MgFreeSoundList(void) {
    int MgFreeSounds(...);
    MgFreeSounds();
}

int MgsPlaySound(int);
int MgPlaySoundIndex(int a) { return MgsPlaySound(a); }

int MgSetClearScreen(int a0) {
    g_mgClearScreen = a0;
    return 1;
}

int MgSetLetterbox(int a0) {
    g_mgLetterbox = a0;
    return 1;
}

int MgSetWhiteout(int a0) {
    g_mgWhiteout = a0;
    return 1;
}

void MgSetClipRect(int left, int top, int right, int bottom)
{
  int MgSetClip(...);
  g_mgClipLeft = left;
  g_mgClipTop = top;
  g_mgClipRight = right;
  g_mgClipBottom = bottom;
  MgSetClip(left,top,right,bottom);
  return;
}

int MgPutPixel(int a0, int a1, int a2, int a3) {
    int MgSetPixel(...);
    MgSetPixel(a0, a1, a2, a3);
    return 1;
}

int MgIsColorKeyAt(int a,int b,int c) { short MgGetPixel(int,int,int);short MgGetColorKey(void);struct{short v;} s;s.v=MgGetPixel(a,b,c);return s.v==MgGetColorKey(); }

int GetMinigameRegister(int i){return g_minigameRegisters[i];}

int SetMinigameRegister(int i, int value)
{
  g_minigameRegisters[i] = value;
  return 1;
}

int MgsSetKeyMode(int);
int MgSetKeyMode(int a) { return MgsSetKeyMode(a); }

int MgIsKeyHeld(int);
int MgKeyHeld(int a) { return MgIsKeyHeld(a); }



int func_0044E460(void)
{
  return 1;
}

int func_0044E470(void) {
    return 1;
}

int func_0044E480(void) {
    return 1;
}

/* The last error's text (the file or the step that failed). */
int MgGetError(void) {
    return (int)g_mgError;
}

