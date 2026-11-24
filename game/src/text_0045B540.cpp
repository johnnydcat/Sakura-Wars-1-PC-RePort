/* 28 functions from 0x0045B540 to 0x0045DED0: one original object (its .data from 0x541FA0, its .bss from
   0x677024): the cleaning minigame ("sakura3\\od\\mg_souji.od", SoujiMinigame; Sakura's music): wiping the theatre's
   corridor with a floor cloth. The player's wiper (sprite 0x41, g_soujiX/g_soujiY) is steered left and right
   while the corridor scrolls (g_soujiScroll, 6 pixels a frame; sprite 0x40 follows 14 frames behind); the patterns
   (SoujiPattern00 ... SoujiPattern18, run by SoujiStepCourse from g_soujiPatterns in mode 1, D_00542070 in the other) put
   obstacles on the floor's rows (g_soujiFloor: 10 rows of 10 cells, 96 pixels a row), things that fall and things
   that run across. Running into one ends the run (0x2739: souji08.wav); 10 points every 32 pixels (g_soujiScore);
   getting through the last pattern clears it (g_soujiCleared). */
#include "common.h"
#include <stdlib.h>
/* A pattern of the course: how long it lasts (seconds; -1: until it says), the function placing its rows. */
struct SoujiPattern { int dur; void (*fn)(void); };
/* A thing that runs across the floor (24 bytes; g_soujiRunners[16], sprites 92-107). */
struct SoujiRunner {
    int active;     /* +0x00 its type (1: turns at the walls showing its side; 2, 3), 0: none */
    int x, y;       /* +0x04 */
    int dx, dy;     /* +0x0C its speed a frame */
    int drift;      /* +0x14 its sidestep while it is against an obstacle */
};
/* A thing that falls (12 bytes; g_soujiDrops[48], sprites 16-63). */
struct SoujiDrop { int active, x, y; };
/* The two tables read through their structs (defined as int arrays: a struct array would be 8-aligned, moving the
   object's .bss) */
#define SOUJI_RUNNERS ((SoujiRunner*)g_soujiRunners)
#define SOUJI_DROPS ((SoujiDrop*)g_soujiDrops)

/* Its data, in the order the game has it. */
void SoujiPattern00(void);
void SoujiPattern01(void);
void SoujiPattern02(void);
void SoujiPattern03(void);
void SoujiPattern04(void);
void SoujiPattern05(void);
void SoujiPattern06(void);
void SoujiPattern07(void);
void SoujiPattern08(void);
void SoujiPattern09(void);
void SoujiPattern10(void);
void SoujiPattern11(void);
void SoujiPattern12(void);
void SoujiPattern13(void);
void SoujiPattern14(void);
void SoujiPattern15(void);
void SoujiPattern16(void);
void SoujiPattern17(void);
void SoujiPattern18(void);

int D_00541FA0[12] = {-32, 16, 64, 16, -16, 32, 48, 32, 0, 48, 32, 48};
SoujiPattern g_soujiPatterns[20] = {
    {3, SoujiPattern00}, {3, SoujiPattern01}, {4, SoujiPattern02}, {4, SoujiPattern03},
    {4, SoujiPattern04}, {4, SoujiPattern05}, {4, SoujiPattern06}, {4, SoujiPattern07},
    {-1, SoujiPattern08}, {-1, SoujiPattern09}, {-1, SoujiPattern10}, {-1, SoujiPattern11},
    {-1, SoujiPattern12}, {-1, SoujiPattern13}, {-1, SoujiPattern14}, {-1, SoujiPattern15},
    {-1, SoujiPattern16}, {-1, SoujiPattern17}, {-1, SoujiPattern18}, {-1, SoujiPattern18}};
SoujiPattern D_00542070[14] = {
    {1, SoujiPattern00}, {1, SoujiPattern01}, {1, SoujiPattern02}, {1, SoujiPattern03},
    {1, SoujiPattern04}, {1, SoujiPattern05}, {1, SoujiPattern06}, {1, SoujiPattern07},
    {-1, SoujiPattern08}, {-1, SoujiPattern09}, {-1, SoujiPattern11}, {-1, SoujiPattern12},
    {-1, SoujiPattern18}, {-1, SoujiPattern18}};
/* the sound effects loaded (MgSetSoundList) */
char* g_soujiSounds[7] = {"sakura3\\se\\system00.wav", "sakura3\\se\\system01.wav", "sakura3\\se\\system02.wav", "sakura3\\se\\system03.wav", "sakura3\\se\\souji09.wav", "sakura3\\se\\souji08.wav", 0};

int D_00677024 = 0;
int D_00677028 = 0;
int D_0067702C = 0;
int D_00677030 = 0;
int D_00677034 = 0;
int D_00677038[2] = {0};  /* (nothing refers to it by its address) */
int g_soujiPattern = 0;
int D_00677044 = 0;
int D_00677048 = 0;
int D_0067704C = 0;
int D_00677050[2] = {0};  /* (nothing refers to it by its address) */
int D_00677058 = 0;
int D_0067705C = 0;
int D_00677060 = 0;
int D_00677064 = 0;
int D_00677068 = 0;
int D_0067706C = 0;
int D_00677070 = 0;
int D_00677074 = 0;
int D_00677078 = 0;
int D_0067707C = 0;
int D_00677080 = 0;
int D_00677084 = 0;
int D_00677088 = 0;
int D_0067708C = 0;
int D_00677090 = 0;
int D_00677094 = 0;
int D_00677098[2] = {0};  /* (nothing refers to it by its address) */
int D_006770A0 = 0;
int D_006770A4 = 0;
int D_006770A8 = 0;
int D_006770AC[3] = {0};  /* (nothing refers to it by its address) */
int g_soujiDrops[48][3] = {0};   /* the things that fall: SoujiDrop (SOUJI_DROPS) */
int g_soujiX = 0;
int g_soujiY = 0;
int D_00677300 = 0;
int D_00677304 = 0;
int g_soujiTrailIndex = 0;
int D_0067730C = 0;
int D_00677310 = 0;
int D_00677314 = 0;       /* (nothing refers to it by its address) */
int D_00677318 = 0;
int D_0067731C = 0;
int D_00677320 = 0;       /* (nothing refers to it by its address) */
int D_00677324 = 0;
int D_00677328 = 0;       /* (nothing refers to it by its address) */
int D_0067732C = 0;
int D_00677330 = 0;
int D_00677334 = 0;
int D_00677338 = 0;
int D_0067733C = 0;
int D_00677340 = 0;
int D_00677344 = 0;
int D_00677348 = 0;
int D_0067734C = 0;
int D_00677350 = 0;
int D_00677354 = 0;
int D_00677358 = 0;
int D_0067735C = 0;
int D_00677360 = 0;       /* (nothing refers to it by its address) */
int D_00677364 = 0;
int D_00677368 = 0;
int D_0067736C = 0;
int D_00677370 = 0;
int D_00677374 = 0;       /* (nothing refers to it by its address) */
int D_00677378 = 0;
int D_0067737C = 0;
int D_00677380[2] = {0};  /* (nothing refers to it by its address) */
int D_00677388 = 0;
int D_0067738C = 0;
int D_00677390 = 0;
int D_00677394 = 0;
int D_00677398 = 0;
int D_0067739C = 0;       /* (nothing refers to it by its address) */
int D_006773A0 = 0;
int D_006773A4 = 0;       /* (nothing refers to it by its address) */
int D_006773A8 = 0;
int D_006773AC = 0;
int D_006773B0[2] = {0};  /* (nothing refers to it by its address) */
int D_006773B8 = 0;
int D_006773BC = 0;
int D_006773C0 = 0;       /* (nothing refers to it by its address) */
int D_006773C4 = 0;
int D_006773C8[3] = {0};  /* (nothing refers to it by its address) */
int D_006773D4 = 0;
int D_006773D8 = 0;
int D_006773DC = 0;
int D_006773E0 = 0;
int D_006773E4 = 0;       /* (nothing refers to it by its address) */
int D_006773E8 = 0;
int g_soujiTrail[14] = {0};
int D_00677424 = 0;
int D_00677428[2] = {0};  /* (nothing refers to it by its address) */
int D_00677430 = 0;
int D_00677434[2] = {0};  /* (nothing refers to it by its address) */
int D_0067743C = 0;
int D_00677440 = 0;
int g_soujiPatternTime = 0;
int D_00677448 = 0;
int D_0067744C = 0;
int D_00677450 = 0;
int D_00677454 = 0;       /* (nothing refers to it by its address) */
int D_00677458 = 0;
int D_0067745C = 0;
int D_00677460 = 0;
int D_00677464 = 0;
int D_00677468 = 0;
int D_0067746C = 0;
int D_00677470 = 0;
int D_00677474 = 0;       /* (nothing refers to it by its address) */
int D_00677478 = 0;
int D_0067747C = 0;
int D_00677480 = 0;       /* (nothing refers to it by its address) */
int D_00677484 = 0;
int g_soujiScore = 0;
int D_0067748C = 0;
int g_soujiCleared = 0;
int D_00677494 = 0;       /* (nothing refers to it by its address) */
int D_00677498 = 0;
int D_0067749C = 0;       /* (nothing refers to it by its address) */
int g_soujiRunners[16][6] = {0};   /* the things that run across the floor: SoujiRunner (SOUJI_RUNNERS) */
int D_00677620 = 0;
short* g_soujiFloorRow = 0;
int D_00677628 = 0;       /* (nothing refers to it by its address) */
int D_0067762C = 0;
int D_00677630 = 0;
int D_00677634 = 0;
int D_00677638 = 0;
int D_0067763C = 0;
int D_00677640 = 0;
int D_00677644 = 0;
int g_soujiWait = 0;
int g_soujiState = 0;
int D_00677650 = 0;
int g_soujiFrameDone = 0;
int D_00677658 = 0;
int D_0067765C = 0;
int D_00677660[4] = {0};  /* (nothing refers to it by its address) */
int D_00677670 = 0;
int D_00677674 = 0;       /* (nothing refers to it by its address) */
int D_00677678 = 0;
int D_0067767C = 0;
int D_00677680 = 0;
int D_00677684 = 0;
int D_00677688 = 0;
int D_0067768C = 0;
int D_00677690 = 0;
int D_00677694 = 0;
int D_00677698 = 0;
short g_soujiFloor[100] = {0};   /* the floor's rows of cells (g_soujiFloorRow points at the one being filled) */
int g_soujiScroll = 0;
int D_00677768 = 0;
int D_0067776C = 0;       /* (nothing refers to it by its address) */

/* The course's patterns (g_soujiPatterns): each puts the next row's obstacles and things. */
void SoujiPattern00(void) {
int SoujiPutThing(...),SoujiNextPattern(...);
if(D_00677318++==2) D_00677638=-1;
D_006773C4=0;
for(;;) { switch(D_00677638) {
case -1: D_00677034=0;
case 0: D_006773E0=1; D_00677638=10000;
case 10000:
if(D_006773E0--==0) {
SoujiPutThing((((rand()<<4)>>4)%9)<<6,0,0);
SoujiNextPattern(); D_00677638=-2;
}
case -2: D_006773C4=1; return;
} }
}

void SoujiPattern01(void) {
int SoujiPutThing(...),SoujiNextPattern(...);
if(D_00677318++==2) D_0067765C=-1;
D_00677688=0;
for(;;) { switch(D_0067765C) {
case -1: D_006773D8=0;
case 0: D_00677350=1; D_0067765C=10001;
case 10001:
if(D_00677350--==0) {
int r=((rand()<<4)>>4)%8;
SoujiPutThing(r<<6,0,0);
SoujiPutThing((r+1)<<6,0,0);
SoujiNextPattern(); D_0067765C=-2;
}
D_00677688=1; return;
case -2: D_00677688=1; return;
} }
}

void SoujiPattern02(void) {
int SoujiPutThing(...),SoujiNextPattern(...);
if(D_00677318++==2) D_006773B8=-1;
D_00677358=0;
for(;;) { switch(D_006773B8) {
case -1: D_00677630=0;
case 0: D_0067731C=2; D_006773B8=10002;
case 10002:
if(D_0067731C--==0) {
int r=((rand()<<4)>>4)%7;
SoujiPutThing(r++<<6,0,0);
SoujiPutThing(r++<<6,0,0);
SoujiPutThing(r<<6,0,0);
SoujiNextPattern(); D_006773B8=-2;
}
D_00677358=1; return;
case -2: D_00677358=1; return;
} }
}

void SoujiPattern03(void) {
int SoujiStartRunner(...),SoujiNextPattern(...);
if(D_00677318++==2) D_00677470=-1;
D_0067735C=0;
for(;;) { switch(D_00677470) {
case -1: D_006773BC=0;
case 0: D_00677330=1; D_00677470=0x2713;
case 0x2713:
if(D_00677330--==0) {
SoujiStartRunner((((unsigned char)rand()<<4)>>4)*2,1);
SoujiNextPattern(); D_00677470=-2;
}
case -2: D_0067735C=1; return;
} }
}

void SoujiPattern04(void)
{
  void SoujiPutThing(int, int, int); void SoujiNextPattern(void);
  if (D_00677318++ == 2) D_0067730C = -1;
  D_00677378 = 0;
  for (;;) {
    switch (D_0067730C) {
    case -1:
      D_006773A8 = 0;
    case 0:
      D_00677048 = 1;
      D_0067730C = 0x2714;
    case 0x2714:
      if (D_00677048-- == 0) {
        SoujiPutThing(0, 0, 0);
        SoujiPutThing(0x40, 0, 0);
        SoujiPutThing(0x100, 0, 0);
        SoujiPutThing(0x1c0, 0, 0);
        SoujiPutThing(0x200, 0, 0);
        SoujiNextPattern();
        D_0067730C = -2;
      }
    case -2:
      D_00677378 = 1;
      return;
    }
  }
}

void SoujiPattern05(void) {
int SoujiStartRunner(...),SoujiNextPattern(...);
if(D_00677318++==2) D_006770A8=-1;
D_00677028=0;
for(;;) { switch(D_006770A8) {
case -1: D_00677424=0;
case 0: D_0067704C=1; D_006770A8=0x2715;
case 0x2715:
if(D_0067704C--==0) {
SoujiStartRunner((((unsigned char)rand()<<4)>>4)*2,2);
SoujiNextPattern(); D_006770A8=-2;
}
case -2: D_00677028=1; return;
} }
}

void SoujiPattern06(void)
{
  void SoujiPutThing(int, int, int); void SoujiNextPattern(void);
  if (D_00677318++ == 2) D_00677640 = -1;
  D_00677348 = 0;
  for (;;) {
    switch (D_00677640) {
    case -1:
      D_00677078 = 0;
    case 0:
      D_0067748C = 1;
      D_00677640 = 0x2716;
    case 0x2716:
      if (D_0067748C-- == 0) {
        SoujiPutThing(0x40, 0, 0);
        SoujiPutThing(0xc0, 0, 0);
        SoujiPutThing(0x140, 0, 0);
        SoujiPutThing(0x1c0, 0, 0);
        SoujiNextPattern();
        D_00677640 = -2;
      }
    case -2:
      D_00677348 = 1;
      return;
    }
  }
}

void SoujiPattern07(void)
{
  void SoujiPutThing(int, int, int); void SoujiNextPattern(void);
  if (D_00677318++ == 2) D_0067767C = -1;
  D_00677634 = 0;
  for (;;) {
    switch (D_0067767C) {
    case -1:
      D_00677080 = 0;
    case 0:
      D_0067744C = 1;
      D_0067767C = 0x2717;
    case 0x2717:
      if (D_0067744C-- == 0) {
        SoujiPutThing(0, 0, 0);
        SoujiPutThing(0x80, 0, 0);
        SoujiPutThing(0x100, 0, 0);
        SoujiPutThing(0x180, 0, 0);
        SoujiPutThing(0x200, 0, 0);
        SoujiNextPattern();
        D_0067767C = -2;
      }
    case -2:
      D_00677634 = 1;
      return;
    }
  }
}

void SoujiPattern08(void) {
int SoujiPutThing(...),SoujiStartRunner(...),SoujiNextPattern(...);
if(D_00677318++==2) D_00677338=-1;
D_0067737C=0;
do {
switch(D_00677338) {
case -1:
 D_00677300=0;
 D_00677368=0;
 D_0067745C=0;
 D_0067732C=((rand()&0x10)<<4)>>8;
case 0:
 D_00677398=8;
 D_00677338=0x2718;
case 0x2718:
 if(D_00677398--){D_0067737C=1;break;}
case 1:
 D_00677398=1;
 D_00677338=0x2719;
 goto l2719;
case 2:
 D_00677398=1;
 D_00677338=0x271a;
 goto l271a;
case 0x2719:
l2719:
 if(D_00677398--){D_0067737C=1;break;}
 SoujiPutThing(0x100,0,0);
 D_00677338=(++D_00677368>=8)+1;
 break;
case 0x271a:
l271a:
 if(D_00677398--){D_0067737C=1;break;}
 SoujiPutThing(0x100,0,0);
 if(++D_00677368>=4){
  D_00677368=0;
  D_006773A0=((rand()&0x30)<<4)>>8;
  for(D_00677460=0;D_00677460<4;D_00677460++) if(D_00677460!=D_006773A0) SoujiPutThing((D_00677460+D_0067732C*5)<<6,0,0);
  if(!(rand()&0x30)){SoujiStartRunner(((((rand()&3)<<4)>>4)+(D_0067732C^1)*5)*64+0x20,2);}
  if(++D_0067745C>=10){SoujiNextPattern();D_00677338=-2;D_0067737C=1;break;}
 }
 D_00677338=2;
 break;
case -2:
 D_0067737C=1;
 break;
}
} while(!D_0067737C);
}

void SoujiPattern09(void)
{
  int SoujiPutThing(...),SoujiNextPattern(...);
  int i;

  if (D_00677318++ == 2) D_00677394 = -1;
  D_006773D4 = 0;
  do {
    switch (D_00677394) {
    case -1:
      D_006770A0 = 0;
      D_00677430 = 0;
      D_00677090 = ((rand() & 0x10) << 4) >> 8;
      D_00677690 = 0;
    case 0:
      D_00677068 = 8;
      D_00677394 = 0x271b;
    case 0x271b:
      if (D_00677068--) { D_006773D4 = 1; break; }
    case 1:
      D_00677068 = 1;
      D_00677394 = 0x271c;
      goto l271c;
    case 2:
      D_00677068 = 3;
      D_00677394 = 0x271d;
      goto l271d;
    case 0x271d:
    l271d:
      if (D_00677068--) { D_006773D4 = 1; break; }
      for (i = 0; i <= 0x200; i += 0x40) {
        if ((D_00677090 == 0 && i >= 0x100) || (D_00677090 == 1 && i <= 0x100))
          SoujiPutThing(i, 0, 0);
      }
      D_00677090 ^= 1;
      if (++D_00677430 >= 4) {
        SoujiNextPattern();
        D_00677394 = -2;
        D_006773D4 = 1;
        break;
      }
      D_00677394 = 2;
      break;
    case 0x271c:
    l271c:
      if (D_00677068--) { D_006773D4 = 1; break; }
      for (i = 0; i <= D_00677690; i++) SoujiPutThing(i * 0x40, 0, 0);
      for (i = 8 - D_00677690; i <= 8; i++) SoujiPutThing(i * 0x40, 0, 0);
      D_00677690++;
      D_00677394 = (D_00677690 >= 4) + 1;
      break;
    case -2:
      D_006773D4 = 1;
      break;
    }
  } while (!D_006773D4);
}

void SoujiPattern10(void)
{
  int SoujiPutThing(...),SoujiNextPattern(...);
  int i;

  if (D_00677318++ == 2) D_00677464 = -1;
  D_0067733C = 0;
  do {
    switch (D_00677464) {
    case -1:
      D_00677694 = 0;
      D_00677390 = 0;
      D_00677324 = 0;
      D_0067762C = 3;
      D_0067768C = 5;
      D_00677698 = 0;
      D_00677334 = 0;
    case 0:
      D_00677684 = 8;
      D_00677464 = 0x271e;
      goto l271e;
    case 2:
      D_00677684 = 1;
      D_00677464 = 0x2720;
      goto l2720;
    case 0x271e:
    l271e:
      if (D_00677684--) { D_0067733C = 1; break; }
    case 1:
      D_00677684 = 1;
      D_00677464 = 0x271f;
      goto l271f;
    case 0x2720:
    l2720:
      if (D_00677684--) { D_0067733C = 1; break; }
      if (D_0067762C >= 0)
        for (i = 0; i <= D_0067762C; i++) SoujiPutThing(i * 0x40, 0, 0);
      for (i = D_0067768C; i <= 8; i++) SoujiPutThing(i * 0x40, 0, 0);
      if (++D_00677698 == 1) {
        D_00677324 = (rand() & 0x10) ? 1 : -1;
        if (D_00677324 < 0) { if (--D_0067762C < -1) D_0067762C = -1; }
        else { if (++D_0067768C > 9) D_0067768C = 9; }
      }
      if (D_00677698 == 2) {
        D_00677698 = 0;
        if (D_00677324 < 0) { if (--D_0067768C < 1) D_0067768C = 1; }
        else { if (++D_0067762C > 7) D_0067762C = 7; }
        if (++D_00677334 >= 15) {
          SoujiNextPattern();
          D_00677464 = -2;
          D_0067733C = 1;
          break;
        }
      }
      D_00677464 = 2;
      break;
    case 0x271f:
    l271f:
      if (D_00677684--) { D_0067733C = 1; break; }
      for (i = 0; i <= D_00677390; i++) SoujiPutThing(i * 0x40, 0, 0);
      for (i = 8 - D_00677390; i <= 8; i++) SoujiPutThing(i * 0x40, 0, 0);
      D_00677390++;
      D_00677464 = (D_00677390 >= 4) + 1;
      break;
    case -2:
      D_0067733C = 1;
      break;
    }
  } while (!D_0067733C);
}

void SoujiPattern11(){
int SoujiPutThing(...),SoujiNextPattern();
int i,x;
if(D_00677318++==2)D_00677670=-1;
D_00677478=0;
for(;;){
switch(D_00677670){
case -1:D_0067746C=0;D_00677064=0;D_006773E8=((rand()<<4)>>8)%5+1;
case 0:D_00677484=8;D_00677670=10017;
case 10017:if(D_00677484--)goto finish;
case 1:D_00677484=2;D_00677670=10018;
case 10018:{if(D_00677484--)goto finish;
for(i=0;i<D_006773E8;i++)SoujiPutThing(i*64,0,0);
if(D_006773E8+2<=8){x=(D_006773E8+2)*64;do{SoujiPutThing(x,0,0);x+=64;}while(x<=512);}
for(i=0;i<6;i++)SoujiPutThing((D_006773E8*32+D_00541FA0[i*2])*2,D_00541FA0[i*2+1]*2,0);
D_006773E8+=(rand()&0x10)?2:-2;
if(D_006773E8<1)D_006773E8=1;else if(D_006773E8>6)D_006773E8=6;
if(++D_00677064<20){D_00677670=1;if(D_00677478)return;break;}
SoujiNextPattern();D_00677670=-2;}
case -2:goto finish;
default:break;
}
}
finish: D_00677478=1;
}

void SoujiPattern12(void)
{
  int SoujiPutThing(...),SoujiStartRunner(...),SoujiNextPattern(...);
  int i;

  if (D_00677318++ == 2) D_00677070 = -1;
  D_00677364 = 0;
  do {
    switch (D_00677070) {
    case -1:
      D_00677468 = 0;
      D_0067702C = 0;
      D_0067705C = 0;
    case 0:
      D_0067747C = 8;
      D_00677070 = 0x2723;
    case 0x2723:
      if (D_0067747C--) { D_00677364 = 1; break; }
    case 1:
      D_0067747C = 1;
      D_00677070 = 0x2724;
      goto l2724;
    case 2:
      D_0067747C = 1;
      D_00677070 = 0x2725;
      goto l2725;
    case 0x2725:
    l2725:
      if (D_0067747C--) { D_00677364 = 1; break; }
      for (i = 0; i <= 2; i++) SoujiPutThing(i * 0x40, 0, 0);
      for (i = 6; i <= 8; i++) SoujiPutThing(i * 0x40, 0, 0);
      if (!(D_0067702C & 3)) SoujiStartRunner((((rand() & 0x3f) << 4) >> 4) * 2 + 0xe0, 2);
      if (++D_0067702C >= 0x1e) {
        SoujiNextPattern();
        D_00677070 = -2;
        D_00677364 = 1;
        break;
      }
      D_00677070 = 2;
      break;
    case 0x2724:
    l2724:
      if (D_0067747C--) { D_00677364 = 1; break; }
      for (i = 0; i <= D_0067705C; i++) SoujiPutThing(i * 0x40, 0, 0);
      for (i = 8 - D_0067705C; i <= 8; i++) SoujiPutThing(i * 0x40, 0, 0);
      D_0067705C++;
      D_00677070 = (D_0067705C >= 3) + 1;
      break;
    case -2:
      D_00677364 = 1;
      break;
    }
  } while (!D_00677364);
}

void SoujiPattern13(void)
{
  int SoujiPutThing(...),SoujiNextPattern(...);
  int i;

  if (D_00677318++ == 2) D_00677024 = -1;
  D_0067706C = 0;
  do {
    switch (D_00677024) {
    case -1:
      D_00677440 = 0;
      D_0067738C = 0;
      D_00677658 = (((rand() & 0x10) << 4) >> 8) * 5;
    case 0:
      D_00677644 = 8;
      D_00677024 = 0x2726;
    case 0x2726:
      if (D_00677644--) { D_0067706C = 1; break; }
    case 1:
      D_00677644 = 1;
      D_00677024 = 0x2727;
      goto l2727;
    case 2:
      D_00677644 = 2;
      D_00677024 = 0x2728;
      goto l2728;
    case 0x2728:
    l2728:
      if (D_00677644--) { D_0067706C = 1; break; }
      D_00677024 = 1;
      break;
    case 0x2727:
    l2727:
      if (D_00677644--) { D_0067706C = 1; break; }
      SoujiPutThing(0x100, 0, 0);
      if (!(++D_0067738C & 1)) {
        D_00677658 = (((rand() & 0x10) << 4) >> 8) * 5;
        for (i = 0; i < 4; i++) SoujiPutThing((D_00677658 + i) << 6, 0, 0);
        if (D_0067738C >= 10) {
          SoujiNextPattern();
          D_00677024 = -2;
          D_0067706C = 1;
          break;
        }
        D_00677024 = 2;
      } else {
        D_00677024 = 1;
      }
      break;
    case -2:
      D_0067706C = 1;
      break;
    }
  } while (!D_0067706C);
}

void SoujiPattern14(){
int SoujiStartRunner(...),SoujiNextPattern(...);
if(D_00677318++==2)D_00677354=-1;
D_00677450=0;
for(;;){
switch(D_00677354){
case -1:D_00677094=0;D_006773AC=0;
case 0:D_00677304=8;D_00677354=0x2729;
case 0x2729:if(D_00677304--){D_00677450=1;return;}
case 1:D_00677304=2;D_00677354=0x272a;
case 0x272a:{if(D_00677304--){D_00677450=1;return;}
SoujiStartRunner(((((rand()<<4)>>4)%9)<<6)+0x20,3);
++D_006773AC;
if(D_006773AC<0x14){D_00677354=1;if(D_00677450)return;break;}
SoujiNextPattern();D_00677354=-2;}
case -2:D_00677450=1;return;
}
}
}

void SoujiPattern15(){
int SoujiPutThing(...),SoujiNextPattern();
int i,j,n,t;
if(D_00677318++==2)D_00677060=-1;
D_0067743C=0;
for(;;){
switch(D_00677060){
case -1:D_00677650=0;D_00677030=0;
case 0:D_00677058=8;D_00677060=0x272b;
case 0x272b:if(D_00677058--)goto finish;
D_00677058=2;D_00677060=0x272c;
case 0x272c:if(D_00677058--)goto finish;
case 1:D_00677058=2;D_00677060=0x272d;
case 0x272d:if(D_00677058--)goto finish;
n=((rand()<<4)>>8)%6+1;
for(i=0,j=0;j<=0x200;j+=0x40,i++)if(i<n||i>n+1)SoujiPutThing(j,0,1);
for(i=0,t=n-1,j=0;j<=0x200;j+=0x40,i++)if(i>=t&&i<=n+2)SoujiPutThing(j,0x40,1);
D_00677058=1;D_00677060=0x272e;
case 0x272e:if(D_00677058--)goto finish;
for(j=0;j<=0x200;j+=0x40)SoujiPutThing(j,0,0x8001);
D_00677058=1;D_00677060=0x272f;
case 0x272f:if(D_00677058--)goto finish;
for(j=0;j<=0x200;j+=0x40)SoujiPutThing(j,0,0x8000);
D_00677060=(++D_00677030>=10)?2:1;
if(D_0067743C)return;
break;
case 2:D_00677058=8;D_00677060=0x2730;
case 0x2730:if(D_00677058--)goto finish;
SoujiNextPattern();D_00677060=-2;
goto finish;
case -2:goto finish;
default:break;
}
}
finish:D_0067743C=1;
}

int MgPlaySound(void*);


int GetMinigameRegister(int);int MgPlayVoiceFile(void*);


int MgSetObjectWithZ(int,int,int,int,unsigned int,int);

void SoujiNextPattern();
void SoujiPutThing(int,int,unsigned);
void SoujiStartRunner(int,int);
void SoujiPattern16(){
if(D_00677318++==2)D_00677678=-1;
D_0067708C=0;
for(;;){
switch(D_00677678){
case -1:D_00677458=0;D_006773DC=0;D_00677310=0;
case 0:D_00677370=8;D_00677678=10033;
case 10033:if(D_00677370--){goto finish;}
case 1:D_00677370=2;D_00677678=10034;
case 10034:{if(D_00677370--){goto finish;}
if(D_006773DC<=8){int x=D_006773DC*64; do{SoujiPutThing(x,0,0);x+=128;}while(x<=512);}
++D_00677310;
if(!D_006773DC)SoujiStartRunner((((rand()&3)<<4)>>4)*128+96,2);
D_006773DC^=1;
if(D_00677310<10){D_00677678=1;if(D_0067708C)return;break;}
SoujiNextPattern();D_00677678=-2;}
case -2:goto finish;
default:break;
}
}
finish: D_0067708C=1;
}

void SoujiPattern17(){
if(D_00677318++==2)D_0067734C=-1;
D_0067707C=0;
for(;;){
switch(D_0067734C){
case -1:D_00677044=0;D_00677388=0;
case 0:D_00677084=8;D_0067734C=0x2733;
case 0x2733:if(D_00677084--){D_0067707C=1;return;}
case 1:D_00677084=1;D_0067734C=0x2734;
case 0x2734:{if(D_00677084--){D_0067707C=1;return;}
for(int x=0x20;x<=0x220;x+=0x40)SoujiStartRunner(x,2);
++D_00677388;
if(D_00677388<1){D_0067734C=1;if(D_0067707C)return;break;}
SoujiNextPattern();D_0067734C=-2;}
case -2:D_0067707C=1;return;
}
}
}


void SoujiPattern18(void){
if(D_00677318++==2)D_0067763C=-1;
D_006770A4=0;
for(;;){
switch(D_0067763C){
case -1:D_00677340=0;
case 0:D_00677074=8;D_0067763C=0x2735;
case 0x2735:if(D_00677074--==0){SoujiNextPattern();D_0067763C=-2;}
case -2:D_006770A4=1;return;
}
}
}

void SoujiNextPattern(){if(GetMinigameRegister(3)==1){if(g_soujiPattern>=19)g_soujiCleared=1;
else {if(g_soujiPattern<8)D_00677498=((rand()<<4)>>4)%(g_soujiPattern+1);
else if(D_00677448<10){++D_00677448;D_00677498=((rand()<<4)>>4)%8;D_00677318=2;return;}
else {D_00677498=g_soujiPattern;D_00677448=0;++g_soujiPattern;MgPlayVoiceFile("sakura3\\voice\\2386.wav");}
D_00677318=2;}}else {if(g_soujiPattern>=13)g_soujiCleared=1;
else {if(g_soujiPattern<8)D_00677498=((rand()<<4)>>4)%(g_soujiPattern+1);
else if(D_00677448<10){++D_00677448;D_00677498=((rand()<<4)>>4)%8;}
else {D_00677498=g_soujiPattern;D_00677448=0;++g_soujiPattern;MgPlayVoiceFile("sakura3\\voice\\2386.wav");}
D_00677318=2;}}}

/* Puts thing value at x: with y 0, an obstacle on the floor's row; otherwise one that falls from y above. */
void SoujiPutThing(int x,int y,unsigned int value) {
if(y==0) {
  if(value&0x8000) g_soujiFloorRow[x/64]=value+2;
  else g_soujiFloorRow[x/64]=value+0x4002;
  return;
}
for(int n=47;n>=0;n--) {
 if(SOUJI_DROPS[n].active==0) { SOUJI_DROPS[n].active=1; SOUJI_DROPS[n].x=x+32; SOUJI_DROPS[n].y=-96-y; MgSetObjectWithZ(n+16,SOUJI_DROPS[n].x,-96-y,256,value+2,0); return; }
}
}

/* Starts a thing of a type running across the floor from x (souji09.wav). */
void SoujiStartRunner(int x,int type) {
int index=0;int* p=&SOUJI_RUNNERS[0].active;for(; (int)p<(int)&D_00677620;p+=6,++index){if(!*p){
SOUJI_RUNNERS[index].active=type;
switch(type) {
case 1:SOUJI_RUNNERS[index].x=x+32;SOUJI_RUNNERS[index].y=-64;SOUJI_RUNNERS[index].dy=6;
if(rand()&1){SOUJI_RUNNERS[index].dx=-3;MgSetObjectWithZ(index+92,SOUJI_RUNNERS[index].x,SOUJI_RUNNERS[index].y,256,100,0);}
else {SOUJI_RUNNERS[index].dx=3;MgSetObjectWithZ(index+92,SOUJI_RUNNERS[index].x,SOUJI_RUNNERS[index].y,256,100,32768);}break;
case 2:SOUJI_RUNNERS[index].x=x+32;SOUJI_RUNNERS[index].y=-64;SOUJI_RUNNERS[index].dx=0;SOUJI_RUNNERS[index].dy=9;MgSetObjectWithZ(index+92,SOUJI_RUNNERS[index].x,SOUJI_RUNNERS[index].y,256,102,0);break;
case 3:SOUJI_RUNNERS[index].x=x+32;SOUJI_RUNNERS[index].y=-64;SOUJI_RUNNERS[index].dx=(rand()&16)?-3:3;SOUJI_RUNNERS[index].dy=9;MgSetObjectWithZ(index+92,SOUJI_RUNNERS[index].x,SOUJI_RUNNERS[index].y,256,102,0);break;
}MgPlaySound("sakura3\\se\\souji09.wav");return;}}
}

#pragma optimize("a", on)
/* The cleaning minigame's frame (mode 2: start it). g_soujiState is its state; g_soujiFrameDone is set when the frame is
   done. */
int SoujiMinigame(int mode)
{
  int RunMinigameFrontScreen(...);
  int MgSetObjectWithZ(...);
  int MgTileMapHits(...);
  int MgSetObjectPos(...);
  void SoujiMoveRunners();
  int MgIsVoiceOn();
  int MgEndVoice();
  int EndMinigame(...);
  int MgClearAll(...);
  int MgSetCursorObject(...);
  int MgSetSoundList(...);
  int MgSetTileMap(...);
  int MgScrollTileMap(...);
  int SoujiClearDrops(...);
  int SoujiClearRunners(...);
  int GetMinigameRegister(...);
  int MgSetObjectNumber(...);
  int MgPlayBgm(...);
  int MgSetFade(...);
  int MgGetFade(...);
  int MgSetObjectFlag(...);
  int MgSetObjectAnime(...);
  int MgPlayVoiceFile(...);
  int MgCheckKey(...);
  int MgTakeKey(...);
  int SoujiMoveDrops(...);
  int SoujiStepCourse(...);
  int MgPlaySound(...);
  int MgMoveObjectIn(...);
  int MgAreObjectsStill(...);
  int MgEndBgm(...);
  int SetMinigameRegister(...);
  int MinigameRecordScore(...);

  extern short D_00677776[];

  int i;
  int idx;
  int *p;
  short *q;

  switch (RunMinigameFrontScreen(mode)) {
  case 1:
    return 1;
  case 3:
    EndMinigame();
    return 1;
  case 2:
    RunMinigameFrontScreen(2);
    g_soujiState = -1;
    break;
  default: goto entry_default;
  }
  if(0) {
entry_default:
    if(mode==2) g_soujiState=-1;
  }
  g_soujiFrameDone = 0;
  do {
    switch (g_soujiState) {
    case -1:
      D_00677088 = 0;
      MgClearAll();
      MgSetCursorObject(199, 0x1ef);
      MgSetSoundList(g_soujiSounds);
      MgSetTileMap(g_soujiFloor, 0, 0x40, 0x60, 10, 5, 10, 10);
      g_soujiState = 0;
    case 0:
      g_soujiScroll = 0;
      MgScrollTileMap(0x20, 0);
      for (i = 0; i < 14; i++) {
        g_soujiTrail[i] = 0x140;
      }
      g_soujiX = 0x140;
      g_soujiY = 0x180;
      D_00677344 = 14;
      MgSetObjectWithZ(0x41, 0x140, 0x180, 0x100, 0x12d, 0);
      MgSetObjectWithZ(0x40, g_soujiX, g_soujiY + 0x40, 0x100, 0xc9, 0);
      for(D_0067736C=0;D_0067736C<10;D_0067736C++) {
        for(D_00677680=0;D_00677680<9;D_00677680++)
          g_soujiFloor[D_0067736C*10+D_00677680]=1;
        g_soujiFloor[D_0067736C*10+D_00677680]=0x4004;
      }
      g_soujiPattern = 0;
      D_00677448 = 0;
      D_00677498 = 0;
      D_00677318 = 2;
      g_soujiCleared = 0;
      SoujiClearDrops();
      SoujiClearRunners();
      g_soujiScore = 0;
      if (GetMinigameRegister(3)) {
        MgSetObjectWithZ(1, 0x1e0, 0x20, 0x80, 400, 0x80);
        MgSetObjectNumber(1, g_soujiScore, 4);
      }
      MgPlayBgm("sakura1\\bgm\\sakura.wav");
      MgSetFade(0, 0);
      g_soujiFrameDone = 1;
      g_soujiState = 0x2736;
      break;
    case 0x2736:
      if (MgGetFade() < 0x100) {
        MgSetFade(MgGetFade() + 8, 0);
        g_soujiFrameDone = 1;
        break;
      }
      MgSetObjectFlag(0x41, 0x1000, 1);
      MgSetObjectAnime(0x41, 0x132);
      MgSetObjectFlag(0x40, 0x1000, 1);
      MgSetObjectAnime(0x40, 0xce);
      MgPlayVoiceFile("sakura3\\voice\\2385.wav");
      g_soujiState = 0x2737;
    case 0x2737:
      if (MgIsVoiceOn() && !MgCheckKey(1)) {
        g_soujiFrameDone = 1;
        break;
      }
      MgEndVoice();
      MgSetObjectAnime(0x41, 0x12d);
      MgSetObjectFlag(0x41, 0x1000, 0);
      MgSetObjectAnime(0x40, 0xc9);
      MgSetObjectFlag(0x40, 0x1000, 0);
      g_soujiState = 0x2738;
    case 0x2738:
      if (D_00677768 == 0) {
        if (MgTileMapHits(g_soujiX - 8, g_soujiY - 16, 16, 16)) {
          g_soujiState = 0x2739;
          break;
        }
        for (D_00677344 = 0, p = &SOUJI_RUNNERS[0].x; (int)p < (int)&g_soujiFloorRow; p += 6, D_00677344++) {
          if (p[-1] != 0 && g_soujiX - 8 <= p[0] + 4 && g_soujiX + 8 >= p[0] - 4 &&
              g_soujiY - 8 <= p[1] && g_soujiY + 8 >= p[1] - 8)
            break;
        }
        if (D_00677344 != 16) {
          g_soujiState = 0x2739;
          break;
        }
        for (D_00677344 = 0, p = &SOUJI_RUNNERS[0].x; (int)p < (int)&g_soujiFloorRow; p += 6, D_00677344++) {
          if(p[-1]==0) continue;
          { int d=g_soujiTrail[g_soujiTrailIndex];
            if(d-8 > p[0]+4) continue;
            if(d+8 < p[0]-4) continue; }
          if(g_soujiY+0x4c<=p[1] && g_soujiY+0x5c>=p[1]-8) break;
        }
        if (D_00677344 != 16) {
          g_soujiState = 0x2739;
          break;
        }
      }
      D_0067736C = g_soujiX;
      if (MgTakeKey(0x800000) || MgTakeKey(0x10000)) {
        g_soujiX -= 6;
      } else if (MgTakeKey(0x1000000) || MgTakeKey(0x20000)) {
        g_soujiX += 6;
      }
      if (g_soujiX < 0x20) {
        g_soujiX = 0x20;
      } else if (g_soujiX > 0x260) {
        g_soujiX = 0x260;
      }
      if (MgTileMapHits(g_soujiX - 8, g_soujiY - 16, 16, 16)) {
        g_soujiX = D_0067736C;
      }
      MgSetObjectPos(0x41, g_soujiX, g_soujiY);
      MgSetObjectPos(0x40, g_soujiTrail[g_soujiTrailIndex], g_soujiY + 0x54);
      g_soujiTrail[g_soujiTrailIndex] = g_soujiX;
      g_soujiTrailIndex = (g_soujiTrailIndex + 1) % 14;
      g_soujiScroll += 6;
      MgScrollTileMap(0x20, g_soujiScroll);
      if (g_soujiScroll % 0x60 == 0) {
        idx = ((g_soujiScroll + 0x1e0) % 0x3c0) / 0x60 * 10;
        for(D_00677680=0;D_00677680<9;D_00677680++) g_soujiFloor[idx+D_00677680]=1;
        D_0067736C = idx + 9;
        g_soujiFloor[D_0067736C] = 0x4004;
      }
      if (g_soujiScroll % 32 == 0) {
        g_soujiScore += 10;
        MgSetObjectNumber(1, g_soujiScore, 4);
      }
      SoujiMoveDrops();
      SoujiMoveRunners();
      SoujiStepCourse();
      if (g_soujiCleared == 1) {
        g_soujiState = 0x273a;
        break;
      }
      if (D_00677768) {
        D_00677768--;
      }
      if (D_00677768 & 1) {
        MgSetObjectPos(0x41, 0x2c0, 0x220);
        MgSetObjectPos(0x40, 0x2c0, 0x220);
      }
      g_soujiWait = 1;
      g_soujiState = 0x273b;
    case 0x273b:
      if (g_soujiWait--) {
        g_soujiFrameDone = 1;
        break;
      }
      g_soujiState = 0x2738;
      break;
    case 0x2739:
      MgPlaySound("sakura3\\se\\souji08.wav");
      MgSetObjectFlag(0x41, 0x1000, 1);
      MgSetObjectAnime(0x41, 0x136);
      MgSetObjectFlag(0x40, 0x1000, 1);
      MgSetObjectAnime(0x40, 0xd2);
      g_soujiWait = 0x3c;
      g_soujiState = 0x273d;
    case 0x273d:
      if (g_soujiWait--) {
        g_soujiFrameDone = 1;
        break;
      }
      g_soujiState = 0x273e;
      break;
    case 0x273a:
      MgSetObjectWithZ(2, 0, -0xc0, 0x300, 5, 0);
      D_00677344 = 0;
      g_soujiState = 0x273f;
    case 0x273f:
      if (D_00677344 >= 0xc0) {
        g_soujiState = 0x2740;
        break;
      }
      g_soujiScroll += 3;
      MgScrollTileMap(0x20, g_soujiScroll);
      if (g_soujiScroll % 0x60 == 0) {
        idx = ((g_soujiScroll + 0x1e0) % 0x3c0) / 0x60 * 10;
        for(D_00677680=0;D_00677680<10;D_00677680++) g_soujiFloor[idx+D_00677680]=0;
        D_0067736C = idx + 10;
      }
      g_soujiWait = 1;
      g_soujiState = 0x2741;
    case 0x2741:
      if (g_soujiWait--) {
        g_soujiFrameDone = 1;
        break;
      }
      MgSetObjectPos(2, 0, D_00677344 - 0xc0);
      D_00677344 += 3;
      g_soujiState = 0x273f;
      break;
    case 0x2740:
      MgMoveObjectIn(0x41, 0x120, 0xf0, 0x3c);
      MgMoveObjectIn(0x40, 0x160, 0xf0, 0x3c);
      g_soujiState = 0x2742;
    case 0x2742:
      if (!MgAreObjectsStill()) {
        g_soujiFrameDone = 1;
        break;
      }
      MgSetObjectFlag(0x41, 0x1000, 1);
      MgSetObjectAnime(0x41, 0x130);
      MgSetObjectFlag(0x40, 0x1000, 1);
      MgSetObjectAnime(0x40, 0xcd);
      g_soujiWait = 0x3c;
      g_soujiState = 0x2743;
    case 0x2743:
      if (g_soujiWait--) {
        g_soujiFrameDone = 1;
        break;
      }
      g_soujiState = 0x273e;
    case 0x273e:
      if (g_soujiCleared == 1) {
        SetMinigameRegister(2, 2);
      } else if (g_soujiScore >= 2000) {
        SetMinigameRegister(2, 1);
      } else {
        SetMinigameRegister(2, 0);
      }
      if (g_soujiCleared == 1) {
        SetMinigameRegister(9, 1);
      }
      MinigameRecordScore(g_soujiScore);
      MgSetFade(0x100, 0);
      g_soujiFrameDone = 1;
      g_soujiState = 0x2744;
      break;
    case 0x2744:
      if (MgGetFade() > 0) {
        MgSetFade(MgGetFade() - 8, 0);
        g_soujiFrameDone = 1;
        break;
      }
      MgEndBgm();
      EndMinigame();
      g_soujiFrameDone = 1;
      break;
    }
  } while (!g_soujiFrameDone);
  return 1;
}

/* Moves the falling things a frame, and points g_soujiFloorRow at the floor's row coming in. */
void SoujiMoveDrops(void)
{
  int MgSetObject(...);
  int MgSetObjectPos(...);
  int j;
  g_soujiFloorRow = (short*)(((char *)&g_soujiFloor) + (((int)(g_soujiScroll + 0x1e0) % 0x3c0) / 0x60) * 0x14);
  for (j = 0; j < 48; j++) {
    if (SOUJI_DROPS[j].active) {
      SOUJI_DROPS[j].y += 6;
      if (SOUJI_DROPS[j].y >= 0x1e0) {
        SOUJI_DROPS[j].active = 0;
        MgSetObject(j + 16, 0, 0, 0, 0);
      } else {
        MgSetObjectPos(j + 16, SOUJI_DROPS[j].x, SOUJI_DROPS[j].y);
      }
    }
  }
}

/* Clears the falling things. */
void SoujiClearDrops(void)
{
  int MgSetObject(short, int, int, int, int);
  int i = 0;
  int *p = &SOUJI_DROPS[0].active;
  do {
    *p = 0;
    MgSetObject(i + 0x10, 0, 0, 0, 0);
    p += 3;
    i++;
  } while ((int)p < (int)&g_soujiX);
}

/* Clears the running things. */
void SoujiClearRunners(void)
{
  int MgSetObject(short, int, int, int, int);
  int i = 0;
  int *p = &SOUJI_RUNNERS[0].active;
  do {
    *p = 0;
    MgSetObject(i + 0x5c, 0, 0, 0, 0);
    p += 6;
    i++;
  } while ((int)p < (int)&D_00677620);
}

/* Moves the running things a frame: turned at the walls, sidestepping obstacles. */
void SoujiMoveRunners(){int MgSetObjectWithZ(...);int MgTileMapHits(...);int MgSetObjectPos(...);unsigned char r=rand();int drift=(r&1)?3:-3;SoujiRunner* m=SOUJI_RUNNERS;for(int i=92;i-92<16;++m,++i){if(m->active){m->x+=m->dx;m->y+=m->dy;if(m->y>=512){m->active=0;MgSetObjectWithZ(i,0,0,0,0,0);}else{int dx=m->dx;if((dx+m->x<40&&dx<0)||(dx+m->x>600&&dx>0)){m->dx=-m->dx;m->drift=-m->drift;m->x+=m->dx;if(m->active==1){if(m->dx<0)MgSetObjectWithZ(i,m->x,m->y,256,100,0);else MgSetObjectWithZ(i,m->x,m->y,256,100,0x8000);}}if(MgTileMapHits(m->x-4,m->y-16,8,8)){m->x+=m->drift;m->y+=6-m->dy;}else m->drift=drift;MgSetObjectPos(i,m->x,m->y);}}}}

/* Steps the course: the next pattern when its time is up, and the pattern's function every 96 pixels. */
void SoujiStepCourse(void)
{
  int GetMinigameRegister(...);
  g_soujiPatternTime++;
  if (GetMinigameRegister(3) == 1) {
    if (g_soujiPatterns[g_soujiPattern].dur >= 0 && g_soujiPatternTime >= g_soujiPatterns[g_soujiPattern].dur * 60) {
      g_soujiPatternTime = 0;
      g_soujiPattern++;
    }
    if (g_soujiScroll % 96 == 0) g_soujiPatterns[D_00677498].fn();
  } else {
    if (D_00542070[g_soujiPattern].dur >= 0 && g_soujiPatternTime >= D_00542070[g_soujiPattern].dur * 60) {
      g_soujiPatternTime = 0;
      g_soujiPattern++;
    }
    if (g_soujiScroll % 96 == 0) D_00542070[D_00677498].fn();
  }
}

#pragma optimize("", on)
