/* 52 functions from 0x0050DF80 to 0x005115F0: map 03's battle scene (SAKURA2/MAP/MAP03; its scenes EVS03nnn) (g_map03Events; StartMap03Events starts them), its script functions first. One original object: its data is its C's. */
#include "common.h"
#include "scene.h"
#include "slg.h"
#include <string.h>

void Map03ShowActorAnime(SlgActor* actor,int* pos,short drawMode);

SlgActor* FindUnitActor(int, int);
void SlgTakeActorOffCell(int);
void SlgTurnActor(int, int);
void SlgSetActorState(int, int);
void SlgSnapToCellHeight(short *, int, int);
void SlgPutActorOnCell(int);
int EventPlaceActor(...);

extern "C" void PlayActorRemark(int,int,int);

extern "C" void PlayMessageAddTrust(int,int,int);

void Map03StartFallingSprites(void);

void Map03SwayTask(SlgTask* task);
void Map03FallingSpriteTask(SlgTask* task);
int UpdateFixShown(SlgTask* task);

int SlgSetAnimeBank(...);
int SlgRestartActorAnime(...);
int SlgSetAnimeDepth(...);
int SlgSetAnimeHandleDepth(...);
/* The units 0x50-0x55's drift by their character (16.16 a frame, x and y pairs): the table is D_00525D68 and
   D_00525D6C (the game reads each y through D_00525D6C's address). */
#define MAP03_DRIFT_X(offset) (*(const int*)((const char*)D_00525D68 + (offset)))   /* offset: character * 8 */
#define MAP03_DRIFT_Y(offset) (*(const int*)((const char*)D_00525D6C + (offset)))

int func_004CE9F0(...);
int EventLoadBin(...);
int EventLoadAll(...);
int EventStopMusic(...);
int EventMessages(...);
int EventScrollTo(...);
int EventWait(...);
int SlgPlaySe(...);
int EventAddActors(...);
int EventRemoveActors(...);
int SlgPlayBgm(...);
int EventResumeActors(...);
int SetEventActorFlags(...);
int SlgEventDone(...);

int EventDeleteActor(void*);
int EventDeleteUnit(...);

int SlgSin(int);

void Map03Unit50Proc(SlgActor* actor,int* pos);
void Map03Unit56Proc(SlgActor* actor,int* pos);
void Map03Unit58Proc(SlgActor* actor,int* pos);
void Map03Unit59Proc(SlgActor* actor,int* pos);
void Map03Unit67Proc(SlgActor* actor,int* pos);
void Map03Unit66Proc(SlgActor* actor,int* pos);
void Map03Unit69Proc(SlgActor* actor,int* pos);
void Map03Unit6AProc(SlgActor* actor,int* pos);
void Map03Unit68Proc(SlgActor* actor,int* pos);
void Map03Unit6BProc(SlgActor* actor,int* pos);
void Map03Unit6CProc(SlgActor* actor,int* pos);
void Map03Event100(void);
void Map03Event101(void);
void Map03Event97(void);
void Map03Event102(int a);
void Map03Event103(int a);
void Map03Event104(int a);
void Map03Event105(int a);
void Map03Event98(void);
void Map03Event106(int a);
void Map03Event107(int arg);
void Map03Event500(int a);
void Map03Event501(int a0);
void Map03Event502(int a0);
void Map03Event504(int a0);
void Map03Event505(int a0);
void Map03Event600(int a);
void Map03Event601(int a0);
void Map03Event602(int a0);
void Map03Event603(int a0);
void Map03Event605(int a0);
void Map03Event606(int a0);
void Map03Event520(int a);
void Map03Event521(int a);
void Map03Event522(int a);
void Map03Event524(int a);
void Map03Event525(int a);
void Map03Event530(int a);
void Map03Event531(int a);
void Map03Event532(int a0);
void Map03Event534(int a);
void Map03Event535(int a);
void EventUnitPlaceAndPlayOnceDepthDown();
void func_00518FE0();
extern char D_0054B0E4[], D_0054B0F4[], D_0054B114[], D_0054B124[], D_0054B134[], D_0054B144[], D_0054B16C[], D_0054B178[], D_0054B190[], D_0054B19C[], D_0054B1A8[], D_0054B1B4[], D_0054B1C0[], D_0054B1D8[], D_0054B1E4[], D_0054B1F0[], D_0054B218[], D_0054B224[], D_0054B23C[], D_0054B248[], D_0054B254[], D_0054B260[], D_0054B27C[], D_0054CDF0[], D_0054E2A4[], D_0054E2AC[], D_0054E52C[], D_0054EBBC[], D_0054ECB0[], D_0054FFE8[], D_0055097C[];   /* conditions of earlier scenes */

extern int g_slgScrollHold;
extern int g_eventStep;

short D_00550A0C[20] = {
    0, 0, -1, 0, -1, 0, -1, 0, -1, 0, -1, 0, -1, 0, -1, 0,
    -1, 0, -1, 0,
};
short D_00550A34[4] = {
    80, 81, 82, 83,
};
short D_00550A3C[2] = {
    84, 85,
};
short D_00550A40[4] = {
    276, 3345, -1, 0,
};
EventLine D_00550A48[2] = {
    {278, 30000}, {-1, 0},
};
EventLine D_00550A50[2] = {
    {11, 3030}, {-1, 0},
};
EventLine D_00550A58[2] = {
    {110, 3031}, {-1, 0},
};
EventLine D_00550A60[5] = {
    {276, 3032}, {278, 3033}, {278, 3034}, {279, 30002}, {-1, 0},
};
signed char D_00550A74[4] = {
    15, 4, 8, 12,
};
int D_00550A78[14] = {
    766, 720, 668, 672, 526, 794, 574, 720,
    0, 0, 674, 770, 622, 744,
};
char D_00550AB0[4] = {
    24, 15, 31, 31,
};
void (*g_map03UnitProcs[29])() = {
    (void (*)())Map03Unit50Proc,
    (void (*)())Map03Unit50Proc,
    (void (*)())Map03Unit50Proc,
    (void (*)())Map03Unit50Proc,
    (void (*)())Map03Unit50Proc,
    (void (*)())Map03Unit50Proc,
    (void (*)())Map03Unit56Proc,
    (void (*)())Map03Unit56Proc,
    (void (*)())Map03Unit58Proc,
    (void (*)())Map03Unit59Proc,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())Map03Unit66Proc,
    (void (*)())Map03Unit67Proc,
    (void (*)())Map03Unit68Proc,
    (void (*)())Map03Unit69Proc,
    (void (*)())Map03Unit6AProc,
    (void (*)())Map03Unit6BProc,
    (void (*)())Map03Unit6CProc,
};
/* (the conditions are char arrays: see text_004E1350) */
char D_00550B28[] = "0>LP(IKA,-1,768,888);";
char D_00550B40[] = "0>LP(IKO,-1,768,888);";
char D_00550B58[] = "0>LP(IMA,-1,768,888);";
char D_00550B70[] = "0>LP(ISU,-1,768,888);";
char D_00550B88[] = "0>LP(ISA,-1,768,888);";
char D_00550BA0[] = "0>LP(IOG,-1,768,888);";
char D_00550BB8[] = "KP(IKA)&PFP(IKA);";
char D_00550BCC[] = "PP(IKA);";
const int D_00525D68[1] = {
    -131072,
};
const short D_00525D6C[22] = {   /* (with D_00525D68: MAP03_DRIFT_X/Y) */
    0, 1, 0, -2, 0, 1, 0, -2, 0, 1, 0, -2, 0, 1, 0, 2,
    0, 1, 0, 2, 0, 1,
};
const EventLine D_00525D98[2] = {
    {239, 30115}, {-1, 0},
};
const EventLine D_00525DA0[3] = {
    {239, 30116}, {11, 30117}, {-1, 0},
};
const short D_00525DAC[4] = {
    239, 30003, -1, 0,
};
const short D_00525DB4[4] = {
    239, 30004, -1, 0,
};
const short D_00525DBC[4] = {
    239, 30005, -1, 0,
};
const short D_00525DC4[4] = {
    138, 30006, -1, 0,
};
const EventLine D_00525DCC[2] = {
    {138, 30100}, {-1, 0},
};
const EventLine D_00525DD4[2] = {
    {139, 30102}, {-1, 0},
};
const EventLine D_00525DDC[4] = {
    {139, 30103}, {137, 30104}, {137, 30105}, {-1, 0},
};
const EventLine D_00525DEC[2] = {
    {138, 30106}, {-1, 0},
};
const EventLine D_00525DF4[3] = {
    {138, 30107}, {138, 30108}, {-1, 0},
};
const EventLine D_00525E00[4] = {
    {139, 30109}, {139, 30110}, {139, 30111}, {-1, 0},
};
const EventLine D_00525E10[4] = {
    {140, 30112}, {140, 30113}, {137, 30105}, {-1, 0},
};
const short D_00525E20[4] = {
    138, 30007, -1, 0,
};
const EventLine D_00525E28[2] = {
    {33, 30017}, {-1, 0},
};
const EventLine D_00525E30[2] = {
    {278, 30014}, {-1, 0},
};
const EventLine D_00525E38[2] = {
    {36, 2027}, {-1, 0},
};
const EventLine D_00525E40[2] = {
    {279, 30019}, {-1, 0},
};
const EventLine D_00525E48[3] = {
    {11, 30008}, {278, 30009}, {-1, 0},
};
const EventLine D_00525E54[4] = {
    {33, 30010}, {213, 30011}, {141, 30012}, {-1, 0},
};
const EventLine D_00525E64[2] = {
    {15, 30013}, {-1, 0},
};
const EventLine D_00525E6C[2] = {
    {278, 30014}, {-1, 0},
};
const EventLine D_00525E74[3] = {
    {18, 30015}, {279, 30019}, {-1, 0},
};
const EventLine D_00525E80[2] = {
    {13, 30016}, {-1, 0},
};
const EventLine D_00525E88[2] = {
    {15, 30018}, {-1, 0},
};
const EventLine D_00525E90[3] = {
    {36, 2029}, {36, 2027}, {31, 2028},
};
const short D_00525E9C[6] = {
    81, 2051, 81, 2049, 76, 2050,
};
const short D_00525EA8[6] = {
    117, 2073, 117, 2071, 112, 2072,
};
const short D_00525EB4[6] = {
    144, 2142, 144, 2140, 144, 2141,
};
const short D_00525EC0[6] = {
    216, 2119, 216, 2117, 216, 2118,
};
const EventLine D_00525ECC[14] = {
    {0, 0}, {0, 0}, {30, 2025}, {30, 2026}, {75, 2047}, {75, 2048}, {111, 2069}, {111, 2070}, {4, 2093},
    {4, 2094}, {210, 2115}, {210, 2116}, {138, 2138}, {138, 2139},
};
const short D_00525F04[10] = {
    36, 2023, 30, 2022, 29, 2019, 29, 2020, 29, 2021,
};
const short D_00525F18[10] = {
    81, 2045, 75, 2044, 74, 2041, 75, 2042, 74, 2043,
};
const short D_00525F2C[10] = {
    117, 2067, 111, 2066, 110, 2063, 110, 2064, 110, 2065,
};
const short D_00525F40[10] = {
    144, 2136, 138, 2135, 137, 2132, 137, 2133, 137, 2134,
};
const short D_00525F54[10] = {
    216, 2113, 210, 2112, 209, 2109, 209, 2110, 209, 2111,
};
const EventEntry g_map03Events[37] = {
    {3100, 0x8000, "", "", {100, 0}, "", {100, 0}, {0, 0}, Map03Event100},
    {3101, 0x8000, D_0054FFE8, "", {101, 0}, "", {101, 0}, {0, 0}, Map03Event101},
    {3097, 0x8000, D_0054E2AC, "", {97, 0}, "", {97, 104}, {0, 0}, Map03Event97},
    {3102, 0x2, D_0054EBBC, D_0054B27C, {102, 0}, "", {102, 0}, {104, 0}, (void (*)())Map03Event102},
    {3103, 0x2, D_0054E2A4, D_0054B27C, {103, 0}, "", {103, 0}, {102, 0}, (void (*)())Map03Event103},
    {3104, 0x2, D_0054ECB0, D_0054B27C, {104, 0}, "", {104, 0}, {103, 0}, (void (*)())Map03Event104},
    {3105, 0x8, "", D_00550BCC, {105, 0}, "", {105, 0}, {0, 0}, (void (*)())Map03Event105},
    {3106, 0x4, "", D_00550BB8, {106, 0}, "", {106, 0}, {0, 0}, (void (*)())Map03Event106},
    {3098, 0x8, D_0054E52C, D_00550BCC, {98, 0}, "", {98, 0}, {0, 0}, Map03Event98},
    {3107, 0x4, "", D_00550BA0, {107, 0}, D_0055097C, {107, 0}, {0, 0}, (void (*)())Map03Event107},
    {3107, 0x4, "", D_00550B88, {107, 0}, D_0054B260, {107, 0}, {0, 0}, (void (*)())Map03Event107},
    {3107, 0x4, "", D_00550B70, {107, 0}, D_0054B248, {107, 0}, {0, 0}, (void (*)())Map03Event107},
    {3107, 0x4, "", D_00550B58, {107, 0}, D_0054B23C, {107, 0}, {0, 0}, (void (*)())Map03Event107},
    {3107, 0x4, "", D_00550B40, {107, 0}, D_0054B218, {107, 0}, {0, 0}, (void (*)())Map03Event107},
    {3107, 0x4, "", D_00550B28, {107, 0}, D_0054B224, {107, 0}, {0, 0}, (void (*)())Map03Event107},
    {500, 0x8000, "", D_0054B260, {500, 0}, D_0054B254, {500, 0}, {0, 0}, (void (*)())Map03Event500},
    {501, 0x8000, "", D_0054B248, {501, 0}, D_0054B254, {501, 0}, {0, 0}, (void (*)())Map03Event501},
    {502, 0x8000, "", D_0054B23C, {502, 0}, D_0054B254, {502, 0}, {0, 0}, (void (*)())Map03Event502},
    {504, 0x8000, "", D_0054B224, {504, 0}, D_0054B254, {504, 0}, {0, 0}, (void (*)())Map03Event504},
    {505, 0x8000, "", D_0054B218, {505, 0}, D_0054B254, {505, 0}, {0, 0}, (void (*)())Map03Event505},
    {520, 0x4, "", D_0054B1F0, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map03Event520},
    {521, 0x4, "", D_0054B1E4, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map03Event521},
    {522, 0x4, "", D_0054B1D8, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map03Event522},
    {524, 0x4, "", D_0054B1C0, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map03Event524},
    {525, 0x4, "", D_0054B1B4, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map03Event525},
    {530, 0x10, "", D_0054B1A8, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map03Event530},
    {531, 0x10, "", D_0054B19C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map03Event531},
    {532, 0x10, "", D_0054B190, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map03Event532},
    {534, 0x10, "", D_0054B178, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map03Event534},
    {535, 0x10, "", D_0054B16C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map03Event535},
    {600, 0x8, "", D_0054CDF0, {0, 0}, D_0054B144, {0, 0}, {0, 0}, (void (*)())Map03Event600},
    {601, 0x8, "", D_0054B134, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map03Event601},
    {602, 0x8, "", D_0054B124, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map03Event602},
    {603, 0x8, "", D_0054B114, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map03Event603},
    {605, 0x8, "", D_0054B0E4, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map03Event605},
    {606, 0x8, "", D_0054B0F4, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map03Event606},
    {0, 0, 0, 0, {0, 0}, 0, {0, 0}, {0, 0}, 0},
};

int D_00B2FB80 = 0;
int D_00B2FB84 = 0;
int D_00B2FB88 = 0;   /* (nothing refers to it by its address) */
SlgActor* D_00B2FB8C = 0;
int D_00B2FB90 = 0;
int D_00B2FB94 = 0;
int D_00B2FB98 = 0;
short D_00B2FB9C = 0;
SlgActor* D_00B2FBA0 = 0;
int D_00B2FBA4 = 0;   /* (nothing refers to it by its address) */
int D_00B2FBA8 = 0;
int D_00B2FBAC = 0;
int D_00B2FBB0 = 0;
int D_00B2FBB4 = 0;
SlgActor* D_00B2FBB8 = 0;
unsigned char D_00B2FBBC = 0;
int D_00B2FBC0 = 0;
int D_00B2FBC4 = 0;
int D_00B2FBC8 = 0;
int D_00B2FBCC = 0;
int D_00B2FBD0 = 0;
int D_00B2FBD4 = 0;
int D_00B2FBD8 = 0;
int D_00B2FBDC = 0;
SlgActor* D_00B2FBE0 = 0;
int D_00B2FBE4 = 0;
int D_00B2FBE8 = 0;
int D_00B2FBEC = 0;
SlgActor* D_00B2FBF0 = 0;
char D_00B2FBF4 = 0;
SlgActor* D_00B2FBF8 = 0;
int D_00B2FBFC = 0;   /* (nothing refers to it by its address) */
int D_00B2FC00 = 0;
int D_00B2FC04 = 0;
int D_00B2FC08[2] = {0};   /* (nothing refers to it by its address) */
int D_00B2FC10 = 0;
int D_00B2FC14 = 0;
SlgActor* D_00B2FC18 = 0;
short D_00B2FC1C = 0;
short D_00B2FC1E = 0;   /* (nothing refers to it by its address) */
int D_00B2FC20[2] = {0};   /* (nothing refers to it by its address) */
int D_00B2FC28 = 0;
int D_00B2FC2C = 0;
SlgActor* D_00B2FC30 = 0;
SlgActor* D_00B2FC34 = 0;
int D_00B2FC38 = 0;   /* (nothing refers to it by its address) */
int D_00B2FC3C = 0;
int D_00B2FC40 = 0;
int D_00B2FC44 = 0;
int D_00B2FC48 = 0;
int D_00B2FC4C = 0;
int D_00B2FC50 = 0;
int D_00B2FC54 = 0;   /* (nothing refers to it by its address) */
int D_00B2FC58 = 0;
int D_00B2FC5C = 0;
int D_00B2FC60 = 0;   /* (nothing refers to it by its address) */
int D_00B2FC64 = 0;
int D_00B2FC68 = 0;
int D_00B2FC6C = 0;   /* (nothing refers to it by its address) */
int g_map03Walk = 0;
int D_00B2FC74[2] = {0};   /* (nothing refers to it by its address) */
int D_00B2FC7C = 0;
unsigned short D_00B2FC80 = 0;
unsigned char D_00B2FC82 = 0;
int D_00B2FC84 = 0;
int D_00B2FC88 = 0;
int D_00B2FC8C = 0;
int D_00B2FC90 = 0;
int D_00B2FC94 = 0;   /* (nothing refers to it by its address) */

/* The scene's 46 falling sprites (fix tasks of type 8 run by Map03FallingSpriteTask, the task's arg their number) and a
   task of type 9 (Map03SwayTask) that sways them: D_00B2FB48 goes from 0 to 3 (16.16) and back, 300 frames each. */
void Map03StartFallingSprites(void)
{
  SlgTask* AddFixTask(int type, int sprites, void (*proc)(SlgTask*), int x, int y);
  extern int D_00B1A1D8;
  int i;
  D_00B1A1D8 = 0;
  AddFixTask(9,0x66,Map03SwayTask,0,0);
  for (i = 0; i < 0x2e; i++) {
    AddFixTask(8,0x65,Map03FallingSpriteTask,0,0)->arg = (char)i;
  }
}

void Map03SwayTask(SlgTask* task)
{
  extern int D_00B1A1D8;
  extern int D_00B2FB48;
  extern int D_00B1A1C0;
  extern int D_00B1A1BC;

  if (UpdateFixShown(task)) {
    switch (task->state) {
    case 0:
      D_00B1A1D8 = ((FixData*)task->data[0])->sprites;
      D_00B2FB48 = 0;
      task->state = 3;
      task->startTime = task->now;
      D_00B1A1C0 = D_00B2FB48;
      return;
    case 1:
      D_00B2FB48 = D_00B1A1C0 + task->frames * 0x1999;
      if (D_00B2FB48 >= 0x30000) {
        D_00B1A1BC = 0;
        D_00B2FB48 = 0x30000;
        task->state = 2;
        task->startTime = task->now;
        return;
      }
      break;
    case 2:
      if (task->frames >= 300) {
        task->state = 3;
        task->startTime = task->now;
        D_00B1A1C0 = D_00B2FB48;
        return;
      }
      break;
    case 3:
      D_00B2FB48 = D_00B1A1C0 + task->frames * -0x1999;
      if (D_00B2FB48 <= 0) {
        D_00B1A1BC = 0;
        D_00B2FB48 = 0;
        task->state = 4;
        task->startTime = task->now;
        return;
      }
      break;
    case 4:
      if (task->frames >= 300) {
        task->state = 1;
      }
    }
  }
}

/* One falling sprite: from a random point of the view (state 2) it falls (its height less its speed in
   D_00B19EC0 every frame) and drifts by the sway its trail of 480 recorded (D_00B1A1DC, per sprite), then lands
   and plays its splash (D_00B1A1D8's anime, states 4, 5), and starts again. */
void Map03FallingSpriteTask(SlgTask* task){
int GetViewRect(...),SetFixPosition(...),SlgPlayAnime(...),SetAnimeBlink(...),GetFixScreenOffset(...),UpdateFixSprite(...),SlgIsAnimeFinished(...),StopAnime(...),SlgMoveAnime(...),SlgRand(...);
FixData* GetFixData(SlgTask*);
extern int D_00B19EC0[],D_00B1A1DC[];
extern int D_00B2FB48,D_00B1A1D8;
int pt[2];
int rect[4];
int i,idx,one=1;
int v;
FixData* fix;
if(!UpdateFixShown(task))return;
fix=GetFixData(task);
switch(task->state){
case 0:
task->state=1;
return;
case 1:
task->state=2;
idx=task->arg;
D_00B19EC0[idx*2]=1;
v=SlgRand()>>1;
fix->height=v%0x3c00000;
return;
case 2:
i=0;
do{
D_00B1A1DC[task->arg*0x1e0+i]=-1;
++i;
}while(i<0x1e0);
pt[0]=0x400000;pt[1]=0x400000;
GetViewRect(rect,pt);
fix->x=rect[0]+((SlgRand()>>1)%0x2c0)*0x10000;
fix->y=rect[1]+((SlgRand()>>1)%0x220)*0x10000;
SetFixPosition(task,fix->x,-fix->y);
idx=task->arg;
if(D_00B19EC0[idx*2]!=one)fix->height=0x1e00000;
else D_00B19EC0[idx*2]=0;
v=SlgRand()>>1;
D_00B19EC0[1+task->arg*2]=0x200000-(v&0x7ffff);
task->state=3;
SlgPlayAnime(fix->sprites,fix->sprite->bank,fix->sprite,4);
SetAnimeBlink(fix->sprite->handle,2);
fix->startX=fix->x;fix->startY=fix->y;fix->startHeight=fix->height;
task->startTime=task->now;
task->frames=one;
case 3:
pt[0]=0x400000;pt[1]=0x400000;
GetViewRect(rect,pt);
fix->x=fix->startX;fix->y=fix->startY;fix->height=fix->startHeight;
i=0;
if(task->frames>0){
do{
int* slot=&D_00B1A1DC[task->arg*0x1e0+i];
if(*slot<0)*slot=D_00B2FB48;
v=fix->y;
fix->y=v-(fix->height>>1);
GetFixScreenOffset(pt,fix);
fix->y=v;
fix->x=fix->x+(-0x20000-D_00B1A1DC[task->arg*0x1e0+i]);
fix->height=fix->height-D_00B19EC0[1+task->arg*2];
if(rect[0]<=fix->x && rect[2]>fix->x && rect[1]<=fix->y && rect[3]>fix->y){
 if(fix->height>0){++i;continue;}
 task->state=4;
 break;
}
task->state=2;
StopAnime(&fix->sprite->handle);
break;
}while(i<task->frames);
}
UpdateFixSprite(fix);
SlgMoveAnime(fix->sprite->handle,pt); return;
case 4:
SetFixPosition(task,fix->x,fix->y);
fix->sprite->flags=fix->sprite->flags|one;
SlgPlayAnime(D_00B1A1D8,0,fix->sprite,4);
task->state=5;
case 5:
UpdateFixSprite(fix);
GetFixScreenOffset(pt,fix);
if(SlgIsAnimeFinished(fix->sprite)==one){
StopAnime(&fix->sprite->handle);
task->state=2;
return;
}
SlgMoveAnime(fix->sprite->handle,pt); return;
}
return;
}

/* The units 0x50-0x55's proc: they drift from where they were placed by D_00525D68[their character] every frame. */
void Map03Unit50Proc(SlgActor* actor,int* pos) {
int SlgRestartActorAnime(...),EventPlaceActor(...),SlgMoveAnime(...),GetGameTime(...);

SlgAnime* anime=actor->anime;
switch(actor->state) {
case 0:
anime->flags&=0xfd;
SlgRestartActorAnime(actor,4);EventPlaceActor(actor);
actor->moveFrom[0]=actor->x;
actor->state=1;
actor->moveFrom[1]=actor->y;
actor->moveStart=GetGameTime();
SlgMoveAnime(anime->handle,pos);
break;
case 1:
SlgMoveAnime(anime->handle,pos);
int t=GetGameTime()>=(unsigned)actor->moveStart ? GetGameTime()-actor->moveStart : GetGameTime()-actor->moveStart;
t=t*60/1000;
int offset=actor->character*8;
actor->x=MAP03_DRIFT_X(offset)*t+actor->moveFrom[0];
actor->y=MAP03_DRIFT_Y(offset)*t+actor->moveFrom[1];
EventPlaceActor(actor);break;
}
}

void Map03Unit56Proc(SlgActor* actor,int* pos){
int SlgSetAnimeFlags(...),SlgRestartActorAnime(...),SlgSetAnimeHandleDepth(...),SlgMoveAnime(...),GetGameTime(...),StopAnime(...);

SlgAnime* anime=actor->anime;int t,i;
switch(actor->state){
case 0:SlgSetAnimeFlags(anime,0);SlgRestartActorAnime(actor,4);D_00B2FC1C=-((actor->y/2)>>16);actor->state=1;
case 1:anime->field_1E=1;anime->depth=D_00B2FC1C;SlgSetAnimeHandleDepth(anime->handle,(int)D_00B2FC1C);SlgMoveAnime(anime->handle,pos);
if(D_00B2FBBC==1){D_00B2FC64=0x4000;actor->state=2;D_00B2FBE4=D_00B2FC64;actor->moveFrom[0]=actor->x;actor->moveFrom[1]=actor->y;actor->moveStart=GetGameTime();}break;
case 2:
t=GetGameTime()>=actor->moveStart?GetGameTime()-actor->moveStart:GetGameTime()-actor->moveStart;t=t*60/1000;
actor->x=actor->moveFrom[0];actor->y=actor->moveFrom[1];D_00B2FC64=D_00B2FBE4;
for(i=0;i<t;++i){
D_00B2FC64+=128;
if(D_00B2FC64>=32768){D_00B2FC64=32768;actor->moveFrom[0]=actor->x;actor->state=3;actor->moveFrom[1]=actor->y;actor->moveStart=GetGameTime();}
actor->y+=D_00B2FC64;
}
case 3:
if(actor->state==3){
t=GetGameTime()>=actor->moveStart?GetGameTime()-actor->moveStart:GetGameTime()-actor->moveStart;
actor->y=t*60/1000*D_00B2FC64+actor->moveFrom[1];
}
anime->depth=D_00B2FC1C;SlgSetAnimeHandleDepth(anime->handle,(int)D_00B2FC1C);SlgMoveAnime(anime->handle,pos);
if(actor->y>0x2ee0000){StopAnime(&anime->handle);D_00B2FBBC=0;actor->state=4;}
}
}

void Map03Unit58Proc(SlgActor* actor,int* pos) {
    int SlgSetAnimeBank(...); int SlgRestartActorAnime(...); int SlgSetAnimeHandleDepth(...); int SlgMoveAnime(...); int SlgScaleAnime(...); int GetGameTime(...); SlgAnime* anime=actor->anime; int ticks,i;
 switch(actor->state) {
 case 0: SlgSetAnimeBank(anime,1); D_00B2FB9C=1-(short)((actor->y/2)>>16); actor->state=1;
 case 1: if(D_00B2FBF4==1) {SlgRestartActorAnime(actor,4); D_00B2FC68=8192; D_00B2FBA8=256; D_00B2FBAC=256; actor->state=2; D_00B2FB80=D_00B2FBA8; D_00B2FB84=D_00B2FBAC; D_00B2FB98=D_00B2FC68; actor->moveStart=GetGameTime(); SlgScaleAnime(anime->handle,&D_00B2FBA8);} break;
 case 2: anime->field_1E=1; anime->depth=D_00B2FB9C; SlgSetAnimeHandleDepth(anime->handle,(int)D_00B2FB9C); SlgMoveAnime(anime->handle,pos); SlgScaleAnime(anime->handle,&D_00B2FBA8);
 ticks=GetGameTime()>=actor->moveStart?GetGameTime()-actor->moveStart:GetGameTime()-actor->moveStart;
 ticks=ticks*60/1000; D_00B2FBAC=D_00B2FB84; D_00B2FBA8=D_00B2FB80; D_00B2FC68=D_00B2FB98;
 for(i=0;i<ticks;++i) {D_00B2FBA8+=D_00B2FC68;D_00B2FBAC+=D_00B2FC68; if(D_00B2FBA8>=65536) {D_00B2FBA8-=D_00B2FC68;D_00B2FBAC-=D_00B2FC68;SlgScaleAnime(anime->handle,&D_00B2FBA8);actor->state=3;D_00B2FBF4=2;return;}D_00B2FC68-=256;} break;
 case 3: anime->depth=D_00B2FB9C;SlgSetAnimeHandleDepth(anime->handle,(int)D_00B2FB9C);Map03ShowActorAnime(actor,pos,1);if(D_00B2FBF4==3){actor->state=4;D_00B2FB80=D_00B2FBA8;D_00B2FB84=D_00B2FBAC;D_00B2FB98=D_00B2FC68;actor->moveStart=GetGameTime();}break;
 case 4: anime->field_1E=1;anime->depth=D_00B2FB9C;SlgMoveAnime(anime->handle,pos);SlgScaleAnime(anime->handle,&D_00B2FBA8);
 ticks=GetGameTime()>=actor->moveStart?GetGameTime()-actor->moveStart:GetGameTime()-actor->moveStart;
 ticks=ticks*60/1000;D_00B2FBAC=D_00B2FB84;D_00B2FC68=D_00B2FB98;D_00B2FBA8=D_00B2FB80;
 for(i=0;i<ticks;++i){D_00B2FBA8-=D_00B2FC68;D_00B2FBAC-=D_00B2FC68;D_00B2FC68+=256;if(D_00B2FC68<=0)D_00B2FC68=256;if(D_00B2FBA8<=256){actor->state=5;D_00B2FBF4=4;break;}}break;
 }
}

/* Shows the actor's anime at pos with a draw mode. */
void Map03ShowActorAnime(SlgActor* actor, int* pos, short drawMode)
{
  int SlgMoveAnime(...);
  SlgAnime* anime = actor->anime;
  anime->field_1E = drawMode;
  SlgMoveAnime(anime->handle, pos);
}

void Map03Unit59Proc(SlgActor* actor, int* pos) {
    int Map03PlayActorAnime(...);
    Map03PlayActorAnime(actor, pos, 2, 3);
}
/* Plays the actor's anime number bank, drawn below its depth with drawMode. */
void Map03PlayActorAnime(SlgActor* actor,int* pos,int bank,short drawMode) {
SlgAnime* anime=actor->anime;
switch(actor->state) { case 0: SlgSetAnimeBank(anime,bank); SlgRestartActorAnime(actor,4); actor->state=1; case 1: SlgSetAnimeDepth(anime,&actor->x); --anime->depth; SlgSetAnimeHandleDepth(anime->handle,(int)anime->depth); Map03ShowActorAnime(actor,pos,drawMode); }
}

void Map03Unit67Proc(SlgActor* actor,int* pos){
int EventPlaceActor(...),GetActorScreenOffset(...),SlgRestartActorAnime(...),GetGameTime(...),SlgSin(...),SlgSetAnimeHandleDepth(...),SlgMoveAnime(...),SlgGetPlanePriority(...),SlgPlaySe(...);

SlgAnime* anime=actor->anime;
switch(actor->state){
case 0:
actor->x=0x5780000;
actor->y=0x18a0000;
D_00B2FBE8=0x5780000;
D_00B2FBEC=actor->y;
D_00B2FC00=0;D_00B2FC04=0;
D_00B2FB90=0;D_00B2FB94=0;
D_00B2FC80=0;
D_00B2FC7C=0;
EventPlaceActor(actor);
GetActorScreenOffset(pos,actor);
SlgRestartActorAnime(actor,4);
actor->state=1;
actor->moveStart=GetGameTime();
case 1:{
int elapsed=(GetGameTime()>=actor->moveStart?GetGameTime()-actor->moveStart:GetGameTime()-actor->moveStart)*60/1000;
D_00B2FC80=(short)(elapsed*3);
int y;
if((D_00B2FC80&0x200)<0x100)y=(-SlgSin((unsigned short)D_00B2FC80))<<3;
else y=(-SlgSin((unsigned short)D_00B2FC80))<<4;
actor->y=D_00B2FBEC+y;
EventPlaceActor(actor);
short depth=SlgGetPlanePriority(3)-1;
anime->depth=depth;
SlgSetAnimeHandleDepth(anime->handle,(int)depth);
SlgMoveAnime(anime->handle,pos);
if(D_00B2FC7C==1){
SlgPlaySe(0xe2);
D_00B2FBE8=0x5780000;
D_00B2FBEC=0x18a0000;
D_00B2FC00=0;D_00B2FC04=0;
D_00B2FB90=0xfffffc00;
D_00B2FB94=0xfffffe00;
actor->state=2;
actor->moveStart=GetGameTime();
actor->moveFrom[0]=D_00B2FBE8;
actor->moveFrom[1]=D_00B2FBEC;
return;}
}
break;
case 2:{
int elapsed=(GetGameTime()>=actor->moveStart?GetGameTime()-actor->moveStart:GetGameTime()-actor->moveStart)*60/1000;
D_00B2FC00=0;D_00B2FC04=0;
D_00B2FBE8=actor->moveFrom[0];
D_00B2FBEC=actor->moveFrom[1];
for(int i=0;i<elapsed;++i){
D_00B2FC00+=D_00B2FB90;
D_00B2FC04+=D_00B2FB94;
if(D_00B2FC00<=-0x20000){D_00B2FC00=-0x20000;D_00B2FC04=-0x10000;}
D_00B2FBE8+=D_00B2FC00;D_00B2FBEC+=D_00B2FC04;
}
actor->x=D_00B2FBE8;actor->y=D_00B2FBEC;
EventPlaceActor(actor);
anime->field_1E=0x6000;
short depth=SlgGetPlanePriority(3)-1;
anime->depth=depth;
SlgSetAnimeHandleDepth(anime->handle,(int)depth);
SlgMoveAnime(anime->handle,pos);
if(D_00B2FBE8<=0x4e80000){
D_00B2FC7C=1;
actor->state=3;
actor->moveStart=GetGameTime();
actor->moveFrom[0]=D_00B2FBE8;
actor->moveFrom[1]=D_00B2FBEC;
D_00B2FBB0=D_00B2FC00;
D_00B2FBB4=D_00B2FC04;
return;}
}
break;
case 3:{
int elapsed=(GetGameTime()>=actor->moveStart?GetGameTime()-actor->moveStart:GetGameTime()-actor->moveStart)*60/1000;
D_00B2FC00=D_00B2FBB0;D_00B2FC04=D_00B2FBB4;
D_00B2FBE8=actor->moveFrom[0];
D_00B2FBEC=actor->moveFrom[1];
for(int i=0;i<elapsed;++i){
D_00B2FC00+=D_00B2FB90;
D_00B2FC04+=D_00B2FB94;
if(D_00B2FC00<=-0x20000){D_00B2FC00=-0x20000;D_00B2FC04=-0x10000;}
D_00B2FBE8+=D_00B2FC00;D_00B2FBEC+=D_00B2FC04;
}
actor->x=D_00B2FBE8;actor->y=D_00B2FBEC;
EventPlaceActor(actor);
anime->field_1E=0x6000;
short depth=SlgGetPlanePriority(3)-1;
anime->depth=depth;
SlgSetAnimeHandleDepth(anime->handle,(int)depth);
SlgMoveAnime(anime->handle,pos);
}
break;
}}

void Map03Unit66Proc(SlgActor* actor,int* pos) {
int EventPlaceActor(...),GetActorScreenOffset(...),SlgMoveAnime(...),SlgRestartActorAnime(...),GetGameTime(...);
int SlgPlaySe(...),SlgSetAnimeBank(...),SlgSetAnimeFlags(...),SlgIsAnimeFinished(...);
SlgAnime* anime=actor->anime;
switch(actor->state) {
case 0:
anime->flags&=0xfd;
EventPlaceActor(actor);
GetActorScreenOffset(pos,actor);
SlgRestartActorAnime(actor,4);
D_00B2FC82=0;
actor->state=1;
actor->moveStart=GetGameTime();
*(SlgPoint*)actor->moveFrom=*(SlgPoint*)&actor->x;
break;
case 1: {
int elapsed=(GetGameTime()>=actor->moveStart?GetGameTime()-actor->moveStart:GetGameTime()-actor->moveStart)*60/1000;
int x=actor->moveFrom[0]+(elapsed<<16);
int y=actor->moveFrom[1]+(elapsed<<15);
actor->x=x;
actor->y=y;
EventPlaceActor(actor);
GetActorScreenOffset(pos,actor);
SlgMoveAnime(anime->handle,pos);
if(actor->x>=0x3940000 && actor->y>=0x1da0000) {
actor->x=0x3ca0000;
actor->y=0x1f00000;
SlgPlaySe(0xe1);
SlgSetAnimeBank(anime,1);
SlgSetAnimeFlags(anime,1);
SlgRestartActorAnime(actor,4);
EventPlaceActor(actor);
GetActorScreenOffset(pos,actor);
SlgMoveAnime(anime->handle,pos);
actor->state=2;
}
break;
}
case 2:
EventPlaceActor(actor);
GetActorScreenOffset(pos,actor);
anime->depth=0x7fff;
SlgMoveAnime(anime->handle,pos);
if(SlgIsAnimeFinished(anime)==1) {SlgSetAnimeFlags(anime,2);actor->state=3;}
break;
case 3:
EventPlaceActor(actor);
GetActorScreenOffset(pos,actor);
anime->depth=0x7fff;
SlgMoveAnime(anime->handle,pos);
break;
}
D_00B2FC82=actor->state;
}
void Map03Unit69Proc(SlgActor* actor,int* pos){
int EventPlaceActor(...),SlgSetAnimeBank(...),SlgSetAnimeFlags(...),SlgRestartActorAnime(...),ClearEventActorFlags(...),EventAddActors(...),func_004CE9E0(...),GetActorScreenOffset(...),SlgSetAnimeDepth(...),SlgMoveAnime(...),SlgIsAnimeFinished(...),SlgSnapToCellHeight(...),SetEventActorFlags(...),EventRemoveActors(...);

SlgAnime* anime=actor->anime;
switch(actor->state){
case 0:
D_00B2FBF0=actor;
D_00B2FBE0=FindUnitActor(0,0);
actor->x=D_00B2FBE0->x;
actor->y=D_00B2FBE0->y;
EventPlaceActor(actor);
D_00B2FC10=0x40000;D_00B2FC14=0xfff60000;D_00B2FBC4=0x6666;
SlgSetAnimeBank(anime,3);
SlgSetAnimeFlags(anime,1);
SlgRestartActorAnime(actor,4);
ClearEventActorFlags(0,0x80);
EventAddActors(0x68);
func_004CE9E0(0x68);
D_00B2FC84=0;
actor->state=1;
case 1:
EventPlaceActor(actor);
GetActorScreenOffset(pos,actor);
SlgSetAnimeDepth(anime,&actor->x);
SlgMoveAnime(anime->handle,pos);
if(SlgIsAnimeFinished(anime)==1){
actor->state=2;
*(SlgPoint*)actor->moveFrom=*(SlgPoint*)&actor->x;
D_00B2FC28=D_00B2FC10;
D_00B2FC2C=D_00B2FC14;
D_00B2FC58=D_00B2FBC0;
D_00B2FC5C=D_00B2FBC4;
anime->userStartTime=anime->userNow;
return;}
break;
case 2: {
int i;SlgPoint lim;short pt[2];
actor->x=actor->moveFrom[0];
actor->y=actor->moveFrom[1];
D_00B2FC10=D_00B2FC28;
D_00B2FC14=D_00B2FC2C;
D_00B2FBC0=D_00B2FC58;
D_00B2FBC4=D_00B2FC5C;
for(i=0;i<anime->userFrames;i++){
D_00B2FC14+=D_00B2FBC4;
actor->x+=D_00B2FC10;
actor->y+=D_00B2FC14;
SlgSnapToCellHeight(pt,0x42a,0x1fe);
lim.x=pt[0]<<16;
lim.y=pt[1]<<16;
if(actor->x>=lim.x){actor->x=lim.x;D_00B2FC10=0;}
if(actor->y>=lim.y&&D_00B2FC14>0){actor->y=lim.y;D_00B2FC14=0;D_00B2FBC4=0;}
}
if(actor->x==lim.x&&actor->y==lim.y){
D_00B2FC88=1;
SlgSetAnimeBank(anime,5);
SlgRestartActorAnime(actor,4);
actor->state=3;
}
EventPlaceActor(actor);
GetActorScreenOffset(pos,actor);
SlgSetAnimeDepth(anime,&actor->x);
SlgMoveAnime(anime->handle,pos);
break; }
case 3:
EventPlaceActor(actor);
GetActorScreenOffset(pos,actor);
SlgSetAnimeDepth(anime,&actor->x);
SlgMoveAnime(anime->handle,pos);
if(D_00B2FC8C==1)actor->state=4;
break;
case 4:
D_00B2FBE0->x=actor->x;
D_00B2FBE0->y=actor->y;
EventPlaceActor(D_00B2FBE0);
SlgMoveAnime(D_00B2FBE0->anime->handle,pos);
SetEventActorFlags(0,0x80);
D_00B2FC84=1;
EventRemoveActors(0x69);
}
}

void Map03Unit6AProc(SlgActor* actor,int* pos){
int EventPlaceActor(...),SlgSetAnimeBank(...),SlgSetAnimeFlags(...),SlgRestartActorAnime(...),ClearEventActorFlags(...),EventAddActors(...),func_004CE9E0(...),GetActorScreenOffset(...),SlgSetAnimeDepth(...),SlgMoveAnime(...),SlgIsAnimeFinished(...),SlgSnapToCellHeight(...),SetEventActorFlags(...),EventRemoveActors(...);

SlgAnime* anime=actor->anime;
int i;
int lim[2];
short pt[2];
switch(actor->state){
case 0:
D_00B2FBF0=actor;
D_00B2FBE0=FindUnitActor(0,1);
actor->x=D_00B2FBE0->x;
actor->y=D_00B2FBE0->y;
EventPlaceActor(actor);
D_00B2FC10=0x50000;D_00B2FC14=0xfffa0000;D_00B2FBC4=0x4000;
SlgSetAnimeBank(anime,3);
SlgSetAnimeFlags(anime,1);
SlgRestartActorAnime(actor,4);
ClearEventActorFlags(1,0x80);
EventAddActors(0x68);
func_004CE9E0(0x68);
D_00B2FC84=0;
actor->state=1;
case 1:
EventPlaceActor(actor);
GetActorScreenOffset(pos,actor);
SlgSetAnimeDepth(anime,&actor->x);
SlgMoveAnime(anime->handle,pos);
if(SlgIsAnimeFinished(anime)==1){
actor->state=2;
*(SlgPoint*)actor->moveFrom=*(SlgPoint*)&actor->x;
D_00B2FC28=D_00B2FC10;
D_00B2FC2C=D_00B2FC14;
D_00B2FC58=D_00B2FBC0;
D_00B2FC5C=D_00B2FBC4;
anime->userStartTime=anime->userNow;
return;}
break;
case 2:
actor->x=actor->moveFrom[0];
actor->y=actor->moveFrom[1];
D_00B2FC10=D_00B2FC28;
D_00B2FC14=D_00B2FC2C;
D_00B2FBC0=D_00B2FC58;
D_00B2FBC4=D_00B2FC5C;
for(i=0;i<anime->userFrames;i++){
D_00B2FC14+=D_00B2FBC4;
actor->x+=D_00B2FC10;
actor->y+=D_00B2FC14;
SlgSnapToCellHeight(pt,0x42a,0x1fe);
lim[0]=pt[0]<<16;
lim[1]=pt[1]<<16;
if(actor->x>=lim[0]){actor->x=lim[0];D_00B2FC10=0;}
if(actor->y>=lim[1]&&D_00B2FC14>0){actor->y=lim[1];D_00B2FC14=0;D_00B2FBC4=0;}
}
if(actor->x==lim[0]&&actor->y==lim[1]){
D_00B2FC88=1;
SlgSetAnimeBank(anime,5);
SlgRestartActorAnime(actor,4);
actor->state=3;
}
EventPlaceActor(actor);
GetActorScreenOffset(pos,actor);
SlgSetAnimeDepth(anime,&actor->x);
SlgMoveAnime(anime->handle,pos);
break;
case 3:
EventPlaceActor(actor);
GetActorScreenOffset(pos,actor);
SlgSetAnimeDepth(anime,&actor->x);
SlgMoveAnime(anime->handle,pos);
if(D_00B2FC8C==1)actor->state=4;
break;
case 4:
D_00B2FBE0->x=actor->x;
D_00B2FBE0->y=actor->y;
EventPlaceActor(D_00B2FBE0);
SlgMoveAnime(D_00B2FBE0->anime->handle,pos);
SetEventActorFlags(1,0x80);
D_00B2FC84=1;
EventRemoveActors(0x6a);
}
}

void Map03Unit68Proc(SlgActor* actor,int* pos) {
int func_004CE9E0(short);
int EventPlaceActor(...),GetActorScreenOffset(...),SlgSetAnimeFlags(...),SlgRestartActorAnime(...),SlgSetAnimeHandleDepth(...),SlgMoveAnime(...),SlgIsAnimeFinished(...),EventRemoveActors(...);

SlgAnime* anime=actor->anime;
switch(actor->state) {
case 0:
func_004CE9E0(actor->unitType);
SlgSetAnimeFlags(anime,1);
D_00B2FC88=0; D_00B2FC8C=0; actor->state=1;
return;
case 1:
if(!D_00B2FC88) return;
actor->state=2;
SlgRestartActorAnime(actor,4);
case 2: {
actor->x=D_00B2FBF0->x;
actor->y=D_00B2FBF0->y;
EventPlaceActor(actor); GetActorScreenOffset(pos,actor);
short v=D_00B2FBF0->anime->depth-1;
anime->depth=v;
SlgSetAnimeHandleDepth(anime->handle,(int)v);
SlgMoveAnime(anime->handle,pos);
if(SlgIsAnimeFinished(anime)==1) actor->state=3;
break;
}
case 3:
D_00B2FC8C=1; EventRemoveActors(104); break;
}
}

void Map03Unit6BProc(SlgActor* actor,int* pos) {
int func_004CE9E0(short);
int EventPlaceActor(...),GetActorScreenOffset(...),SlgSetAnimeBank(...),SlgSetAnimeFlags(...),SlgRestartActorAnime(...),SlgSetAnimeHandleDepth(...),SlgMoveAnime(...),SlgIsAnimeFinished(...),EventRemoveActors(...);

SlgAnime* anime=actor->anime;
switch(actor->state) {
case 0:
func_004CE9E0(actor->unitType);
D_00B2FB8C=FindUnitActor(0,0);
actor->x=D_00B2FB8C->x;
actor->y=D_00B2FB8C->y;
EventPlaceActor(actor); GetActorScreenOffset(pos,actor); SlgSetAnimeBank(anime,0); SlgSetAnimeFlags(anime,1); SlgRestartActorAnime(actor,4);
actor->state=1; break;
case 1:
short v=D_00B2FB8C->anime->depth-1;
anime->depth=v;
SlgSetAnimeHandleDepth(anime->handle,(int)v);
SlgMoveAnime(anime->handle,pos);
if(SlgIsAnimeFinished(anime)==1) { EventRemoveActors(107); actor->state=2; }
break;
}
}

void Map03Unit6CProc(SlgActor* actor,int* pos) {
int func_004CE9E0(short);
int EventPlaceActor(...),GetActorScreenOffset(...),SlgSetAnimeBank(...),SlgSetAnimeFlags(...),SlgRestartActorAnime(...),SlgSetAnimeHandleDepth(...),SlgMoveAnime(...),SlgIsAnimeFinished(...),EventRemoveActors(...);

SlgAnime* anime=actor->anime;
switch(actor->state) {
case 0:
func_004CE9E0(actor->unitType);
D_00B2FBF8=FindUnitActor(0,1);
actor->x=D_00B2FBF8->x;
actor->y=D_00B2FBF8->y;
EventPlaceActor(actor); GetActorScreenOffset(pos,actor); SlgSetAnimeBank(anime,0); SlgSetAnimeFlags(anime,1); SlgRestartActorAnime(actor,4);
actor->state=1; break;
case 1:
anime->depth=D_00B2FBF8->anime->depth-1;
{short* depth=&anime->depth;int* handle=&anime->handle;   /* (through pointers: compiles as the game's; direct reads don't) */
SlgSetAnimeHandleDepth(*handle,(int)*depth);}
SlgMoveAnime(anime->handle,pos);
if(SlgIsAnimeFinished(anime)==1) { EventRemoveActors(108); actor->state=2; }
break;
}
}

void Map03Event100(void)
{
  
  int SlgFadeFromBlack(...);
  
  
  int ClearEventActorFlags(...);
  int func_004CE9F0(...);
  
  int NewEventWalk(...);
  int EventLoadBin(...);
  
  
  int EventAddActors(unsigned short);
int EventRemoveActors(unsigned short);
int func_004CE9E0(int);
  int EventLoadPcm(...);
  
  int EventPlaySound(...);
  int SlgSnapToCellHeight(...);
  int EventWalkActorOf(int walk, int type, int speed, short x, short y, int);   /* (shorts: the game pushes the 32-bit words at the shorts) */
  int EventWait(...);
  
  
  int EventScrollTo(...);
  int EventLoadBg(...);
  int EventMessages(...);
  
  int EventFreeBg(...);
  int EventLoadAll(...);
  
  int SlgPlaySe(...);
  int SlgSeCommand(...);
  
  
  int DeleteEventWalk(...);
  int SlgEventDone(...);
  int r;
  short *type;
  short pos[2];   /* (SlgSnapToCellHeight: the cell's position) */
  
  switch(g_eventStep) {
  case 0:
    SlgFadeFromBlack(0x40);
    D_00B2FBBC = 0;
    D_00B2FBF4 = 0;
    ClearEventActorFlags(0,0x80);
    ClearEventActorFlags(1,0x80);
    ClearEventActorFlags(2,0x80);
    ClearEventActorFlags(3,0x80);
    ClearEventActorFlags(5,0x80);
    ClearEventActorFlags(6,0x80);
    func_004CE9F0(0x4f100);
    g_map03Walk = NewEventWalk();
    g_eventStep = 1;
    return;
  case 1:
    r = EventLoadBin("EVS03100.BIN",0x60c0000);
    if (r == 1) {
      type = D_00550A34;
      do {
        EventAddActors(*type);
        ++type;
      } while ((int)type < (int)&D_00550A3C);
      EventAddActors(0x56);
      EventAddActors(0x57);
      EventAddActors(0x58);
      EventAddActors(0x59);
      EventAddActors(0x67);
      func_004CE9E0(0x50);
      func_004CE9E0(0x51);
      func_004CE9E0(0x52);
      func_004CE9E0(0x53);
      func_004CE9E0(0x54);
      func_004CE9E0(0x55);
      func_004CE9E0(0x56);
      func_004CE9E0(0x57);
      func_004CE9E0(0x58);
      func_004CE9E0(0x59);
      func_004CE9E0(0x59);
      g_eventStep = 2;
      return;
    }
    break;
  case 2:
    r = EventLoadPcm("PEOPLE2.PCM");
    if (r == 1) {
      EventPlaySound(0x136);
      g_eventStep = 3;
      return;
    }
    break;
  case 3:
    if (g_map03Walk == 0) {
      g_eventStep = 4;
      return;
    }
    SlgSnapToCellHeight(pos,0x44a,0x6a8);
    r = EventWalkActorOf(g_map03Walk,0xe,0x100,pos[0],pos[1],0);
    if (r == 1) {
      g_eventStep = 4;
      return;
    }
    break;
  case 4:
    r = EventWait(0x3c);
    if (r == 1) {
      type = D_00550A34;
      do {
        EventRemoveActors(*type);
        ++type;
      } while ((int)type < (int)&D_00550A3C);
      type = D_00550A3C;
      do {
        EventAddActors(*type);
        ++type;
      } while ((int)type < (int)&D_00550A40);
      g_eventStep = 5;
      return;
    }
    break;
  case 5:
    r = EventLoadPcm("PEOPLE1.PCM");
    if (r == 1) {
      g_eventStep = 6;
      return;
    }
    break;
  case 6:
    r = EventScrollTo(0x3120000,0x3320000,0x80000);
    if (r == 1) {
      EventPlaySound(0x135);
      g_eventStep = 7;
      return;
    }
    break;
  case 7:
    if (g_map03Walk == 0) {
      g_eventStep = 8;
      return;
    }
    SlgSnapToCellHeight(pos,0x4dc,0x482);
    r = EventWalkActorOf(g_map03Walk,0xe,0x200,pos[0],pos[1],0);
    if (r == 1) {
      g_eventStep = 8;
      return;
    }
    break;
  case 8:
    r = EventScrollTo(0x3120000,0x1000000,0x20000);
    if (r == 1) {
      type = D_00550A3C;
      do {
        EventRemoveActors(*type);
        ++type;
      } while ((int)type < (int)&D_00550A40);
      g_eventStep = 9;
      return;
    }
    break;
  case 9:
    r = EventWait(0x3c);
    if (r == 1) {
      g_eventStep = 10;
      return;
    }
    break;
  case 10:
    EventLoadBg(0xcb);
    g_eventStep = 0xb;
    return;
  case 0xb:
    r = EventMessages(D_00550A40);
    if (r == 1) {
      g_eventStep = 0xc;
      return;
    }
    break;
  case 0xc:
    EventFreeBg();
    func_004CE9E0(0x56);
    func_004CE9E0(0x57);
    func_004CE9E0(0x58);
    func_004CE9E0(0x59);
    EventLoadAll("SEBE03.ALL");
    g_eventStep = 0xd;
    return;
  case 0xd:
    r = EventWait(0x3c);
    if (r != 0) {
      g_eventStep = 0xe;
      return;
    }
    break;
  case 0xe:
    r = EventLoadAll("SEBE03.ALL");
    if (r == 1) {
      SlgPlaySe(0xe4);
      D_00B2FBF4 = 1;
      g_eventStep = 0xf;
      return;
    }
    break;
  case 0xf:
    if (D_00B2FBF4 == 2) {
      SlgPlaySe(0xe6);
      g_eventStep = 0x10;
      return;
    }
    break;
  case 0x10:
    D_00B2FBBC = 1;
    g_eventStep = 0x11;
    return;
  case 0x11:
    if (D_00B2FBBC == 0) {
      SlgSeCommand(0xe6,2);
      g_eventStep = 0x12;
      return;
    }
    break;
  case 0x12:
    D_00B2FBF4 = 3;
    g_eventStep = 0x13;
    return;
  case 0x13:
    if (D_00B2FBF4 == 4) {
      EventRemoveActors(0x56);
      EventRemoveActors(0x57);
      EventRemoveActors(0x58);
      EventRemoveActors(0x59);
      g_eventStep = 0x14;
      return;
    }
    break;
  case 0x14:
    EventLoadBg(0xcb);
    g_eventStep = 0x15;
    return;
  case 0x15:
    r = EventMessages(D_00550A48);
    if (r == 1) {
      g_eventStep = 0x16;
      return;
    }
    break;
  case 0x16:
    EventFreeBg();
    g_eventStep = 0x17;
    return;
  case 0x17:
    g_slgScrollHold = 1;
    DeleteEventWalk(g_map03Walk);
    SlgEventDone();
  }
  return;
}
void Map03Event101(void) {
 switch(g_eventStep){
 case 0:
  func_004CE9F0(0x4f100);
  g_eventStep=1;
 case 1:
  if(EventLoadBin("EVS03101.BIN",0x60c0000)==1)g_eventStep=2;
  return;
 case 2:
  EventLoadAll("SEBE03.ALL");
  EventStopMusic();
  g_eventStep=3;
  return;
 case 3:
  if(EventMessages(D_00550A50)==1)g_eventStep=4;
  return;
 case 4:
  if(EventLoadAll("SEBE03.ALL")==1)g_eventStep=5;
  return;
 case 5:
  if(EventScrollTo(0x1f00000,0x5e80000,0x100000)==1)g_eventStep=6;
  return;
 case 6:
  if(EventWait(0xf))g_eventStep=7;
  return;
 case 7:
  SlgPlaySe(0x86);
  EventAddActors(0x5a);EventAddActors(0x5b);EventAddActors(0x5c);EventAddActors(0x5d);EventAddActors(0x5e);EventAddActors(0x5f);
  g_eventStep=8;
  return;
 case 8:
  if(EventWait(0xf)==1)g_eventStep=9;
  return;
 case 9:
  EventAddActors(0x60);EventAddActors(0x61);EventAddActors(0x62);EventAddActors(0x63);EventAddActors(0x64);EventAddActors(0x65);
  g_eventStep=0xa;
  return;
 case 10:
  if(EventWait(0x4b)==1){EventRemoveActors(0x5a);EventRemoveActors(0x5b);EventRemoveActors(0x5c);EventRemoveActors(0x5d);EventRemoveActors(0x5e);EventRemoveActors(0x5f);g_eventStep=0xb;}
  return;
 case 11:
  g_eventStep=0xc;
  return;
 case 12:
  if(EventMessages(D_00550A58)==1){SlgPlayBgm(0xd);g_eventStep=0xd;}
  return;
 case 13:
  SlgPlaySe(0x83);
  EventResumeActors(0x60);EventResumeActors(0x61);EventResumeActors(0x62);EventResumeActors(0x63);EventResumeActors(0x64);EventResumeActors(0x65);
  g_eventStep=0xe;
  return;
 case 14:
  if(EventWait(0x5a)==1)g_eventStep=0xf;
  return;
 case 15:
  if(EventMessages(D_00550A60)==1)g_eventStep=0x10;
  return;
 case 16:
  if(EventWait(0x1e)==1)g_eventStep=0x11;
  return;
 case 17:
  EventRemoveActors(0x60);EventRemoveActors(0x61);EventRemoveActors(0x62);EventRemoveActors(0x63);EventRemoveActors(0x64);EventRemoveActors(0x65);
  SetEventActorFlags(0,0x80);SetEventActorFlags(1,0x80);SetEventActorFlags(2,0x80);SetEventActorFlags(3,0x80);SetEventActorFlags(5,0x80);SetEventActorFlags(6,0x80);
  SlgEventDone();
  return;
 }
}

void Map03Event97(void){ extern short g_slgOrderCount;  
switch(g_eventStep){ case 0: g_eventStep=1; return; case 1: if(EventScrollTo(0x3120000,0x1000000,0x100000)==1){g_eventStep=2;return;} break; case 2: if(EventMessages(D_00525D98)==1){g_eventStep=3;return;} break; case 3: if(EventScrollTo(0x1f00000,0x5e80000,0x100000)==1){g_eventStep=4;return;} break; case 4: if(EventMessages(D_00525DA0)==1){g_eventStep=5;return;} break; case 5: g_slgScrollHold=0; g_slgState.orderPlace=g_slgOrderCount; SlgEventDone(); return; } }

void Map03Event102(int a){
int PlayMessages(...);

PlayMessages(a,D_00525DAC);
}

void Map03Event103(int a){
int PlayMessages(...);

PlayMessages(a,D_00525DB4);
}

void Map03Event104(int a){
int PlayMessages(...);

PlayMessages(a,D_00525DBC);
}

void Map03Event105(int a){
int PlayWaitMessages(...);

PlayWaitMessages(a,D_00525DC4);
}

void Map03Event98(void)
{
  extern int D_00AF2584;
  
  
  int func_004CF320(...), EventMessages(...), EventLips(...), SlgPlaySe(...), EventAddTrust(...), SlgEventDone(...);
  switch (g_eventStep) {
  case 0:
    func_004CF320();
    g_eventStep = 1;
    return;
  case 1:
    if (EventMessages(D_00525DCC) == 1) g_eventStep = 2;
    return;
  case 2:
    if (func_004CF320() == 1) g_eventStep = 3;
    return;
  case 3:
    if (EventLips(0x7595, 300) == 1) g_eventStep = D_00550A74[D_00AF2584];
    return;
  case 4:
    g_eventStep = 5;
    return;
  case 5:
    if (EventMessages(D_00525DD4) == 1) g_eventStep = 6;
    return;
  case 6:
    SlgPlaySe(0x15);
    EventAddTrust(6, -2);
    g_eventStep = 7;
    return;
  case 7:
    if (EventMessages(D_00525DDC) == 1) g_eventStep = 17;
    return;
  case 8:
    g_eventStep = 9;
    return;
  case 9:
    if (EventMessages(D_00525DEC) == 1) g_eventStep = 10;
    return;
  case 10:
    SlgPlaySe(0x14);
    EventAddTrust(6, 5);
    g_eventStep = 11;
    return;
  case 11:
    if (EventMessages(D_00525DF4) == 1) g_eventStep = 17;
    return;
  case 12:
    g_eventStep = 13;
    return;
  case 13:
    if (EventMessages(D_00525E00) == 1) g_eventStep = 14;
    return;
  case 14:
    SlgPlaySe(0x15);
    EventAddTrust(6, -2);
    g_eventStep = 17;
    return;
  case 15:
    g_eventStep = 16;
    return;
  case 16:
    if (EventMessages(D_00525E10) == 1) g_eventStep = 17;
    return;
  case 17:
    SlgEventDone();
    return;
  }
}

void Map03Event106(int a){
int PlayWaitMessages(...);

PlayWaitMessages(a,D_00525E20);
}

void Map03Event107(int arg)
{
  int func_004CF4F0(...),NewEventWalk(...),EventFadeOutMusic(...),SlgFadeToBlack(...),EventLoadBin(...),EventScrollTo(...),SlgIsFadeDone(...),Map03DeleteActorsOfType(...),Map03ReplaceUnit(...),Map03ResetUnitPositions(...),SlgFadeFromBlack(...),SlgSnapToCellHeight(...),EventMessages(...),EventLoadAll(...),EventAddActors(...),func_004CF320(...),EventLips(...),func_0047A310(...),SlgSetActorsFlag8(...),SlgSetActorState(...),func_0047AC10(...),func_004CE9E0(...),SlgPlaySe(...),SlgSetAnimeFlags(...),SlgSetMacroVar(...),func_00511080(...),SlgFadeToWhite(...),ClearEventActorFlags(...),SlgFadeFromWhite(...),EventWait(...),DeleteEventWalk(...),SlgEventDone(...),SlgStartGameWin(...);
  
  int EventWalkUnit(int walk, int side, int unit, short x, short y, int speed);   /* (shorts: as EventWalkActorOf in Map03Event100) */
  extern int D_00AF2390,D_00AF2394,D_00AF2584;
  extern unsigned short g_slgFlags;
  
  
  int r;
  int *p;
  short pos[2];
  switch(g_eventStep){
  case 0:
    func_004CF4F0(2,9);
    p=&D_00B2FBC8;
    do{
      *p=NewEventWalk();
      ++p;
    }while((int)p<(int)&D_00B2FBE0);
    EventFadeOutMusic();
    SlgFadeToBlack(0x40);
    g_eventStep=1;
    return;
  case 1:
    r=EventLoadBin("EVS03107.BIN",0x60c0000);
    if(r==1){g_eventStep=2;return;}
    break;
  case 2:
    r=EventScrollTo(0x33a0000,0xf20000,0x200000);
    if(r==1){g_eventStep=3;return;}
    break;
  case 3:
    r=SlgIsFadeDone();
    if(r!=0){g_eventStep=4;return;}
    break;
  case 4:
    Map03DeleteActorsOfType(0xe);
    Map03DeleteActorsOfType(0xf);
    Map03DeleteActorsOfType(0x10);
    g_eventStep=5;
    return;
  case 5:
    Map03ReplaceUnit(1,0);
    Map03ReplaceUnit(2,0);
    Map03ReplaceUnit(3,0);
    Map03ReplaceUnit(5,0);
    Map03ReplaceUnit(6,0);
    g_eventStep=6;
    return;
  case 6:
    Map03ResetUnitPositions();
    memset(&D_00B2FC3C,0,24);
    SlgFadeFromBlack(0x20);
    g_eventStep=7;
    return;
  case 7:
    r=SlgIsFadeDone();
    if(r!=0){g_eventStep=8;return;}
    break;
  case 8:
    if(D_00B2FC3C==0){
      SlgSnapToCellHeight(pos,0x3be,0x270);
      D_00B2FC3C=EventWalkUnit(D_00B2FBC8,0,0,pos[0],pos[1],1);
    }
    if(D_00B2FC40==0){
      SlgSnapToCellHeight(pos,0x35c,0x240);
      D_00B2FC40=EventWalkUnit(D_00B2FBCC,0,1,pos[0],pos[1],1);
    }
    if(D_00B2FC44==0){
      SlgSnapToCellHeight(pos,0x32e,0x258);
      D_00B2FC44=EventWalkUnit(D_00B2FBD0,0,3,pos[0],pos[1],1);
    }
    if(D_00B2FC48==0){
      SlgSnapToCellHeight(pos,0x35e,0x270);
      D_00B2FC48=EventWalkUnit(D_00B2FBD4,0,6,pos[0],pos[1],1);
    }
    if(D_00B2FC4C==0){
      SlgSnapToCellHeight(pos,0x392,0x28a);
      D_00B2FC4C=EventWalkUnit(D_00B2FBD8,0,5,pos[0],pos[1],1);
    }
    if(D_00B2FC50==0){
      SlgSnapToCellHeight(pos,0x32e,0x28a);
      D_00B2FC50=EventWalkUnit(D_00B2FBDC,0,2,pos[0],pos[1],1);
    }
    if(D_00B2FC50+D_00B2FC4C+D_00B2FC48+D_00B2FC44+D_00B2FC40+D_00B2FC3C>=6){g_eventStep=9;return;}
    break;
  case 9:
    r=EventMessages(D_00525E48);
    if(r==1){g_eventStep=10;return;}
    break;
  case 10:
    r=EventLoadAll("SEBE03.ALL");
    if(r==1){EventAddActors(0x66);g_eventStep=0xb;return;}
    break;
  case 0xb:
    if(D_00B2FC82==3){g_eventStep=0xc;return;}
    break;
  case 0xc:
    r=EventMessages(D_00525E54);
    if(r==1){g_eventStep=0xd;return;}
    break;
  case 0xd:
    r=func_004CF320();
    if(r==1){g_eventStep=0xe;return;}
    break;
  case 0xe:
    r=EventLips(0x7544,0x78);
    if(r==1){
      D_00B2FC90=0;
      g_eventStep=(int)D_00550AB0[D_00AF2584];
      return;
    }
    break;
  case 0xf:
    r=EventMessages(D_00525E64);
    if(r==1){
      D_00B2FC34=FindUnitActor(0,0);
      EventAddActors(0x69);
      g_eventStep=0x10;
      return;
    }
    break;
  case 0x10:
    if(D_00B2FC84==1){g_eventStep=0x11;return;}
    break;
  case 0x11:
    EventFadeOutMusic();
    g_eventStep=0x12;
    return;
  case 0x12:
    r=EventMessages(D_00525E6C);
    if(r==1){func_0047A310();g_eventStep=0x13;return;}
    break;
  case 0x13:
    r=func_004CF4F0(2,9);
    if(r==1){
      D_00AF2390=r;
      D_00B2FBA0=FindUnitActor(2,9);
      D_00B2FC18=FindUnitActor(0,0);
      D_00B2FBA0->unit.attackKind=0;
      D_00B2FBA0->unit.targetIndex=D_00B2FC18->index;
      D_00B2FBA0->unit.field_25=0;
      D_00B2FC18->flags|=1;
      SlgSetActorsFlag8();
      SlgSetActorState(D_00B2FBA0,5);
      SlgSetActorState(D_00B2FC18,9);
      g_eventStep=0x14;
      return;
    }
    break;
  case 0x14:
    if(D_00B2FBA0->state==0||D_00B2FBA0->state==8){
      D_00B2FC18->unit.hp=10;
      D_00AF2390=0;
      D_00AF2394=0;
      func_0047AC10();
      EventAddActors(0x6b);
      func_004CE9E0(0x6b);
      SlgPlaySe(0x87);
      g_eventStep=0x15;
      return;
    }
    break;
  case 0x15:
    SlgSetAnimeFlags(D_00B2FC34->anime,2);
    r=EventMessages(D_00525E74);
    if(r==1){SlgSetMacroVar(0x46,0);g_eventStep=0x1a;return;}
    break;
  case 0x16:
    r=EventMessages(D_00525E80);
    if(r!=0){g_eventStep=0x17;return;}
    break;
  case 0x17:
    if(func_00511080(arg)==1){g_eventStep=0x1a;return;}
    break;
  case 0x18:
    r=EventMessages(D_00525E88);
    if(r!=0){g_eventStep=0x19;return;}
    break;
  case 0x19:
    if(func_00511080(arg)==1){g_eventStep=0x1a;return;}
    break;
  case 0x1a:
    SlgSetAnimeFlags(D_00B2FC34->anime,2);
    SlgFadeToWhite(0x20);
    g_slgFlags|=0x40;
    g_eventStep=0x1b;
    return;
  case 0x1b:
    SlgSetAnimeFlags(D_00B2FC34->anime,2);
    r=SlgIsFadeDone();
    if(r!=0){
      ClearEventActorFlags(0x17,0x80);
      SlgFadeFromWhite(0x80);
      g_slgFlags&=0xffbf;
      D_00B2FC7C=1;
      g_eventStep=0x1c;
      return;
    }
    break;
  case 0x1c:
    r=SlgIsFadeDone();
    if(r!=0){g_eventStep=0x1d;return;}
    break;
  case 0x1d:
    r=EventWait(0x78);
    if(r==1){g_eventStep=0x1e;return;}
    break;
  case 0x1e:
    p=&D_00B2FBC8;
    do{
      DeleteEventWalk(*p);
      ++p;
    }while((int)p<(int)&D_00B2FBE0);
    SlgEventDone();
    SlgStartGameWin();
  }
  return;
}
/* If the Flower Division's unit is on the map: it is deleted and the map's units of type unit + delta are placed
   in its stead (unclear what SlgIsCharacterOut tests). */
void Map03ReplaceUnit(int unit,short delta){
int SlgIsCharacterOut(...),SlgNewActor(...),SlgPlaceActor(...);
if(SlgIsCharacterOut(0,(short)unit)==1){
    EventDeleteUnit(0,unit);
    short type=unit-(-delta);
    int i=0;
    SlgMapData* map=g_slgState.mapData;
    if(map->numUnits>(unsigned short)i){
        do{
            if(type==map->unitTable[map->units[i].unitEntry].unitType){
                int n=SlgNewActor(&map->units[i],i);
                SlgPlaceActor(&g_slgState.actors[n],&g_slgState.mapData->units[i]);
                map=g_slgState.mapData;
            }
            ++i;
        }while(i<map->numUnits);
    }
}}

/* Deletes the actors of a unit type. */
void Map03DeleteActorsOfType(unsigned short value) {
 short i=0; if((unsigned short)SLG_ACTOR_COUNT32>i) do {
 SlgActor* actor=&g_slgState.actors[i];
 if(value==actor->unitType)EventDeleteActor(actor);
 ++i; }while((int)i<(int)SLG_ACTOR_COUNT32);
}

/* Puts the Flower Division's units (all but unit 4) back on their cells of D_00550A78 (x, y pairs), facing 0. */
void Map03ResetUnitPositions(void)
{
    int SlgTakeActorOffCell(...),SlgTurnActor(...),SlgSetActorState(...),SlgSnapToCellHeight(...),EventPlaceActor(...),SlgPutActorOnCell(...);
    int i=0;
    int* cell=D_00550A78;
    do {
        if ((short)i!=4) {
            SlgActor* actor=FindUnitActor(0,i);
            if (actor) {
                short pt[2];
                SlgTakeActorOffCell(actor);
                SlgTurnActor(actor,0);
                SlgSetActorState(actor,0);
                SlgSnapToCellHeight(pt,cell[0],cell[1]);
                actor->x=pt[0]<<16;
                actor->y=pt[1]<<16;
                EventPlaceActor(actor);
                SlgPutActorOnCell(actor);
            }
        }
        i++;
        cell+=2;
    } while ((short)i<=6);
}

int func_00511080(){
extern int D_00AF2390,D_00AF2394;

int EventMessages(...),EventAddActors(...),EventFadeOutMusic(...),func_0047A310(...),func_004CF4F0(...),SlgSetActorsFlag8(...),SlgSetActorState(...),func_0047AC10(...),func_004CE9E0(...),SlgPlaySe(...),SlgSetAnimeFlags(...),SlgSetMacroVar(...);
int result=0;
switch(D_00B2FC90){
case 0:D_00B2FC34=FindUnitActor(0,1);D_00B2FC90=1;break;
case 1:if(EventMessages(D_00525E28)){EventAddActors(106);D_00B2FC90=2;}break;
case 2:if(D_00B2FC84==1)D_00B2FC90=3;break;
case 3:EventFadeOutMusic();D_00B2FC90=4;break;
case 4:if(EventMessages(D_00525E30)){func_0047A310();D_00B2FC90=5;}break;
case 5:if(func_004CF4F0(2,9)==1){D_00AF2390=1;D_00B2FBB8=FindUnitActor(2,9);D_00B2FC30=FindUnitActor(0,1);D_00B2FBB8->unit.attackKind=0;D_00B2FBB8->unit.targetIndex=D_00B2FC30->index;D_00B2FBB8->unit.field_25=0;D_00B2FC30->flags|=1;SlgSetActorsFlag8();SlgSetActorState(D_00B2FBB8,5);SlgSetActorState(D_00B2FC30,9);D_00B2FC90=6;}break;
case 6:if(D_00B2FBB8->state==0||D_00B2FBB8->state==8){D_00B2FC30->unit.hp=10;D_00AF2390=0;D_00AF2394=0;func_0047AC10();EventAddActors(108);func_004CE9E0(108);SlgPlaySe(135);D_00B2FC90=7;}break;
case 7:SlgSetAnimeFlags(D_00B2FC34->anime,2);if(EventMessages(D_00525E38))D_00B2FC90=8;break;
case 8:SlgSetAnimeFlags(D_00B2FC34->anime,2);D_00B2FC90=9;break;
case 9:SlgSetAnimeFlags(D_00B2FC34->anime,2);D_00B2FC90=10;break;
case 10:SlgSetAnimeFlags(D_00B2FC34->anime,2);if(EventMessages(D_00525E40))D_00B2FC90=11;break;
case 11:SlgSetAnimeFlags(D_00B2FC34->anime,2);SlgSetMacroVar(70,1);result=1;break;
}return result;}

void Map03Event500(int a){void PlayUnitOutRemark(int,int,const EventLine*);PlayUnitOutRemark(a,1,D_00525E90);}

void Map03Event501(int a0) {
    
    int PlayUnitOutRemark(...);
    PlayUnitOutRemark(a0, 2, D_00525E9C);
}

void Map03Event502(int a0) {
    
    int PlayUnitOutRemark(...);
    PlayUnitOutRemark(a0, 3, D_00525EA8);
}

void Map03Event504(int a0) {
    
    int PlayUnitOutRemark(...);
    PlayUnitOutRemark(a0, 6, D_00525EB4);
}

void Map03Event505(int a0) {
    
    int PlayUnitOutRemark(...);
    PlayUnitOutRemark(a0, 5, D_00525EC0);
}

void Map03Event600(int a){
int PlayMostTrustedRemark(...);

PlayMostTrustedRemark(a,D_00525ECC);
}

void Map03Event601(int a0) {
    
    int PlayUnitRemark(...);
    PlayUnitRemark(a0, 1, D_00525F04);
}

void Map03Event602(int a0) {
    
    int PlayUnitRemark(...);
    PlayUnitRemark(a0, 2, D_00525F18);
}

void Map03Event603(int a0) {
    
    int PlayUnitRemark(...);
    PlayUnitRemark(a0, 3, D_00525F2C);
}

void Map03Event605(int a0) {
    
    int PlayUnitRemark(...);
    PlayUnitRemark(a0, 6, D_00525F40);
}

void Map03Event606(int a0) {
    
    int PlayUnitRemark(...);
    PlayUnitRemark(a0, 5, D_00525F54);
}
void Map03Event520(int a){PlayActorRemark(a,0x1e,0xd0a);}

void Map03Event521(int a){PlayActorRemark(a,0x4b,0xd0b);}

void Map03Event522(int a){PlayActorRemark(a,0x6f,0xd0c);}

void Map03Event524(int a){PlayActorRemark(a,0x8a,0x96e);}

void Map03Event525(int a){PlayActorRemark(a,0xd2,0xd0d);}
void Map03Event530(int a){PlayMessageAddTrust(a,0x1e,0x7e8);}

void Map03Event531(int a){PlayMessageAddTrust(a,0x4b,0x7fe);}

void Map03Event532(int a0) {
    int PlayMessageAddTrust(...);
    PlayMessageAddTrust(a0, 110, 2068);
}

void Map03Event534(int a){void PlayMessageAddTrust(int,int,int);PlayMessageAddTrust(a,0x8a,0x859);}

void Map03Event535(int a){void PlayMessageAddTrust(int,int,int);PlayMessageAddTrust(a,0xd2,0x842);}
/* Map 03's scene: hands its events to the SLG's event check (SlgStartEvents) and its units' procs to SetEventActorProcs;
   EventPlayMusic first (with an id of the map's: unclear). */
void StartMap03Events(void)
{
    void EventPlayMusic(int);
    void SlgStartEvents(const EventEntry* events);
    void SetEventActorProcs(void (**procs)());
    EventPlayMusic(6);
    SlgStartEvents(g_map03Events);
    SetEventActorProcs(g_map03UnitProcs);
}
