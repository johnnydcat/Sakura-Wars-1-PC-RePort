/* 11 functions from 0x0045DED0 to 0x0045F910: one original object (its .data from 0x542178, its .bss from 0x677770,
   its 256.0 in .rdata at 0x51E368): the swimming minigame ("sakura3\\od\\mg_swim.od", SwimMinigame) and the
   minigames' test ("mg_test.od", MinigameTest), the first two entries of the minigames' table (text_0044A260).

   The swim: the player's swimmer (sprite 11) starts at the bottom of a pool and swims up it (y falling, in pixels;
   the screen follows), a stroke on each press of button 0x400, steered left and right, past the floating things of
   the course (g_swimObstacles, sprites 100-149, their shadows 150-199) to the far end and to sprite 12 waiting there.
   Minigame register 3 picks the mode: 1 counts the time up (and compares it with GetMinigameRecord(0), a record), the
   other counts 30 s (1800 frames) down. */
#include "common.h"
#include <math.h>
#include <stdlib.h>
#include <windows.h>
#include <ddraw.h>
#include <string.h>
#include "layout.h"
/* A floating thing of the swim's course (44 bytes; g_swimObstacles[50], SwimPlaceObstacle places one). */
struct SwimObstacle {
    int x;          /* +0x00 its position in the pool, in pixels */
    int y;          /* +0x04 */
    int fxX;        /* +0x08 the same in 24.8 */
    int fxY;        /* +0x0C */
    int sprite;     /* +0x10 its sprite (100 + its index; its shadow's is 50 more) */
    int vx;         /* +0x14 the speed of the ones that drift across (type 1), 24.8 */
    int vy;         /* +0x18 the bobbing, 24.8 a frame: turned round every 18 frames */
    int state;      /* +0x1C 0: free; 1: placed; the types' handlers step it further */
    int type;       /* +0x20 1 drifts across, 2 set off by the swimmer, 3 a row of four, 4 circles,
                       5 bursting (hit by the swimmer, or type 2's time up) */
    int bobTimer;   /* +0x24 */
    int angle;      /* +0x28 type 4's angle (256 a turn) */
};
LAYOUT_CHECK(SwimObstacle, sizeof(SwimObstacle) == 44 && OFFSET_IS(SwimObstacle, angle, 0x28));
void SwimPlaceCourse(void);
void SwimMoveObstacles();

/* Its data, in the order the game has it. */
/* D_00542174 is a variable the game has in .data though it starts at 0 (a zero initialiser goes to .bss without the
   pragma, which puts the globals of the object in a .data section of their own: all of them, so they stay in order). */
/* PORT: the `#pragma data_seg(".data")` here (to its `#pragma data_seg()`) is left out: with a current compiler it
   puts all the globals between in one section, in the compiler's order. tools/canon.py puts each where the original
   has it instead, the zero ones too. */
int D_00542174 = 0;   /* (nothing refers to it by its address) */
int g_swimWave[12] = {   /* the water's wave, a step every 12 frames (MgSetTileMapImage) */
   0, 1, 2, 3, 4, 5, 6, 5, 4, 3, 2, 1};
short g_swimPoolTiles[150] = {   /* the pool's background, 5 x 30 tiles (MgSetTileMap) */
   
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 3, 3, 3, 3, 3};
char* g_swimVoices[9] = {   /* the voices played one after another while the swimmer swims */
    "sakura3\\voice\\2357.wav",
    "sakura3\\voice\\2358a.wav",
    "sakura3\\voice\\2358b.wav",
    "sakura3\\voice\\2358c.wav",
    "sakura3\\voice\\2358d.wav",
    "sakura3\\voice\\2358e.wav",
    "sakura3\\voice\\2358f.wav",
    "sakura3\\voice\\2358g.wav",
    "sakura3\\voice\\2358h.wav",
};
int g_swimRandomRows[22] = {   /* mode 1's course: the types of its 22 rows, shuffled (SwimPlaceCourse) */
   3, 2, 3, 2, 3, 2, 3, 2, 3, 4, 3, 4, 3, 4, 3, 4, 1, 1, 1, 1, 0, 0};
int g_swimCourseThings[12][2] = {   /* the fixed course's things: {x / 2, type} */
   {160, 4}, {80, 4}, {240, 4}, {160, 3}, {80, 3}, {240, 3}, {160, 2}, {80, 2}, {240, 2}, {160, 1}, {32, 1}, {288, 1}};
int* D_005423B0[2] = {g_swimCourseThings[0], 0};   /* (nothing refers to it by its address) */
int* D_005423B8[3] = {g_swimCourseThings[1], g_swimCourseThings[2], 0};
int* D_005423C4[2] = {g_swimCourseThings[3], 0};
int* D_005423CC[3] = {g_swimCourseThings[7], g_swimCourseThings[8], 0};   /* (nothing refers to it by its address) */
int* D_005423D8[2] = {g_swimCourseThings[9], 0};
int* D_005423E0[3] = {g_swimCourseThings[4], g_swimCourseThings[5], 0};
int* D_005423EC[2] = {g_swimCourseThings[6], 0};
int* D_005423F4[3] = {g_swimCourseThings[1], g_swimCourseThings[2], 0};   /* (nothing refers to it by its address) */
int* D_00542400[3] = {g_swimCourseThings[10], g_swimCourseThings[11], 0};
int* D_0054240C[2] = {g_swimCourseThings[3], 0};   /* (nothing refers to it by its address) */
int* D_00542414[4] = {g_swimCourseThings[4], g_swimCourseThings[5], g_swimCourseThings[0], 0};
int** g_swimCourse[22] = {   /* the fixed course: its 22 rows (from the top), each a list of g_swimCourseThings's */
   D_00542414, 0, 0, 0, 0, D_00542400, 0, 0, 0, D_005423EC, D_005423E0, 0, D_005423D8, 0, 0, D_005423C4, 0, 0, D_005423B8, 0, 0, 0};
char* g_swimSounds[8] = {   /* the sound effects loaded (MgSetSoundList) */
   "sakura3\\se\\system00.wav", "sakura3\\se\\system01.wav", "sakura3\\se\\system02.wav", "sakura3\\se\\system03.wav", "sakura3\\se\\swim09.wav", "sakura3\\se\\swim07.wav", "sakura3\\se\\swim08.wav", 0};

/* PORT: (`#pragma data_seg()` left out, as above) */
int g_swimFrameDone = 0;
int g_swimWaveTimer = 0;
int D_00677778 = 0;
int D_0067777C[2] = {0};  /* (nothing refers to it by its address) */
int D_00677784 = 0;
int D_00677788[2] = {0};  /* (nothing refers to it by its address) */
int g_swimStep = 0;
int g_swimScrollY = 0;
int D_00677798 = 0;       /* (nothing refers to it by its address) */
int g_swimShuffledRows[22] = {0};
int g_swimFxX = 0;
int g_swimFxY = 0;
int g_swimFxZ = 0;
int g_swimWait = 0;
int g_swimSplashX = 0;
int g_swimSplashY = 0;
int g_swimEndX = 0;
int g_swimEndY = 0;
int g_swimFromX = 0;
int g_swimFromY = 0;
int g_swimSpeed = 0;
int g_swimHeading = 0;
int g_swimFrame = 0;
int g_swimSinceStroke = 0;
int g_swimX = 0;
int g_swimY = 0;
int g_swimWavePhase = 0;
int g_swimGoalX = 0;
int g_swimGoalY = 0;
int D_00677840[2] = {0};  /* (nothing refers to it by its address) */
SwimObstacle g_swimObstacles[50] = {0};   /* the course's floating things */
int D_006780E0 = 0;
int g_swimState = 0;
int g_swimClockStopped = 0;
int D_006780EC = 0;
int g_swimTime = 0;
int D_006780F4 = 0;
int g_swimHitSide = 0;
int D_006780FC[3] = {0};  /* (where SwimPlaceCourse's loop over g_swimObstacles ends) */
int g_mgTestState = 0;
int D_0067810C = 0;       /* (nothing refers to it by its address) */
int D_00678110 = 0;
int g_mgTestFrameDone = 0;
int D_00678118[2] = {0};  /* (nothing refers to it by its address) */
int g_mgTestPattern = 0;
int D_00678124[3] = {0};  /* (nothing refers to it by its address) */
struct Point0045DED0 { int x, y; };   /* the player's position read as one 8-byte copy (as the game's) */

/* The minigame functions the file calls (unprototyped, as the game's code calls them). (SwimMinigame, next,
   compiles as the game's only with the names numbered as they are in front of it: a name more or less here, in the
   data or in an included header can change it; check after any change) */
int RunMinigameFrontScreen(...);
int EndMinigame(...);
int MgClearAll(...);
int MgSetCursorObject(...);
int MgSetSoundList(...);
int MgSetKeyMode(...);
int MgScrollTileMap(...);
int MgSetTileMap(...);
int MgSetObjectWithZ(...);
int MgAttachObject(...);
int GetMinigameRegister(...);
int MgSetObjectAnime(...);
int MgSetObjectValue(...);
int MgPlayBgm(...);
int MgSetFade(...);
int MgGetFade(...);
int MgSetObjectFlag(...);
int MgTakeKey(...);
int MgPlaySound(...);
int MgSin(...);
int MgCos(...);
int MgPlayVoiceFile(...);
int MgEndBgm(...);
int GetMinigameRecord(...);
int MgIsVoiceOn(...);
int MgEndVoice(...);
int MgCheckKey(...);
int SetMinigameRegister(...);
int MinigameRecordScore(...);
int MgSetTileMapImage(...);
int MgSetObjectX(...);
int MgSetObjectY(...);
int MgSetObjectParent(...);
int MgSetObjectZ(...);
int MgIsObjectAnimating(...);
int MgSetClearScreen(...);
int MgSetObjectNumber(...);

/* The swimming minigame's frame (mode 2: start it). g_swimState is its state: -1 loads it, 0 sets the pool up,
   0x2711 fades in, then the dive (0x2713-0x272C: the screen shows the pool, the swimmer jumps in: swim07.wav), the
   swim (0x272D-0x2733), the end (0x2734 mode 1's, 0x2735-0x2738 the other's: the swimmer is taken to sprite 12 and
   a voice says how it went), the result (0x273A: minigame register 2 is 2, 1 or 0 by the time left; 9 is set at
   20 s or less) and the fade out (0x273B). The states that wait count g_swimWait frames down. */
int SwimMinigame(int a)
{
    switch (RunMinigameFrontScreen(a)) {
    case 3:
        EndMinigame();
    case 1:
        return 1;
    case 2:
        RunMinigameFrontScreen(2);
        g_swimState = -1;
        break;
    default:
        goto D;
    }
    if (0) {
    D:
        if (a == 2)
            g_swimState = -1;
    }
    g_swimFrameDone = 0;
    do {
        switch (g_swimState) {
        case -1:
            D_006780F4 = 0;
            MgClearAll();
            MgSetCursorObject(1, 0x1ef);
            MgSetSoundList(g_swimSounds);
            MgSetKeyMode(1);
            g_swimState = 0;
        case 0:
            D_006780EC = 0;
            g_swimWaveTimer = 0;
            g_swimWavePhase = 0;
            g_swimHeading = 0;
            g_swimX = 0x140;
            g_swimY = 0xf0;
            g_swimFrame = 99;
            g_swimClockStopped = 1;
            g_swimHitSide = 0;
            MgSetTileMap(g_swimPoolTiles, 9, 0x80, 0x50, 5, 6, 5, 0x1e);
            MgSetObjectWithZ(0xd, 0, 0, 0x300, 8, 0);
            MgSetObjectWithZ(0xe, 0, 0, 0x300, 9, 0);
            MgSetObjectWithZ(0xb, 0, 0, 0x100, 0x6b, 0x81000);
            MgSetObjectWithZ(0xf, 0, 0, 0x100, 0x6b, 0);
            MgAttachObject(0xf, 0xb, -0x18, 0x18, 0x300);
            MgSetObjectWithZ(0xc, 0, 0, 0x100, 0xce, 0);
            MgSetObjectWithZ(0x10, 0, 0, 0x100, 0xce, 0);
            MgAttachObject(0x10, 0xc, -0x18, 0x18, 0x300);
            MgSetObjectWithZ(8, 0x160, 0x1b0, 0x100, 400, 0x20000);
            if (GetMinigameRegister(3) == 1) {
                g_swimTime = 0;
                MgSetObjectAnime(0xb, 0x6c);
                g_swimY = 0xd8;
                MgSetObjectAnime(0xc, 200);
                g_swimGoalX = 0x140;
                g_swimGoalY = -0x770;
                g_swimScrollY = 0xb5;
            } else {
                MgSetObjectWithZ(9, 0x180, 0x1b0, 0x100, 0x19f, 0);
                g_swimTime = 0x708;
                MgSetObjectValue(8, 0x708);
                g_swimY = 0x180;
                g_swimGoalX = 0x140;
                g_swimGoalY = -0x6e0;
                g_swimScrollY = 0;
            }
            D_00677784 = 1;
            g_swimFxX = g_swimX << 8;
            g_swimFxY = g_swimY << 8;
            g_swimFxZ = -0x1800;
            SwimPlaceCourse();
            MgPlayBgm("sakura1\\bgm\\sumire.wav");
            MgSetFade(0, 0);
            g_swimState = 0x2711;
            g_swimFrameDone = 1;
            break;
        case 0x2711:
            if (MgGetFade() < 0x100) {
                MgSetFade(MgGetFade() + 8, 0);
                g_swimFrameDone = 1;
                break;
            }
            if (GetMinigameRegister(3) == 1) {
                g_swimState = 0x2712;
                break;
            }
            D_006780EC = 1;
            g_swimScrollY = 0;
            g_swimState = 0x2713;
            goto L2713;
        case 0x2713:
            if (g_swimScrollY >= 2000) {
                g_swimState = 0x2714;
                break;
            }
        L2713:
            MgScrollTileMap(0, g_swimScrollY + 0x30);
            g_swimWait = 1;
            g_swimState = 0x2715;
        case 0x2715:
            if (g_swimWait-- != 0) {
                g_swimFrameDone = 1;
                break;
            }
            g_swimScrollY += 0x10;
            g_swimState = 0x2713;
            break;
        case 0x2714:
            g_swimScrollY = 2000;
            g_swimWait = 0x3c;
            g_swimState = 0x2716;
        case 0x2716:
            if (g_swimWait-- != 0) {
                g_swimFrameDone = 1;
                break;
            }
            g_swimScrollY = 2000;
            g_swimState = 0x2717;
            goto L2717;
        case 0x2717:
            if (g_swimScrollY <= 0) {
                g_swimState = 0x2718;
                break;
            }
        L2717:
            MgScrollTileMap(0, g_swimScrollY + 0x30);
            g_swimWait = 1;
            g_swimState = 0x2719;
        case 0x2719:
            if (g_swimWait-- != 0) {
                g_swimFrameDone = 1;
                break;
            }
            g_swimScrollY -= 0x10;
            g_swimState = 0x2717;
            break;
        case 0x2718:
            g_swimScrollY = 0;
            MgSetObjectFlag(0xb, 0x80000, 0);
            D_00677784 = 0;
            g_swimWait = 0x3c;
            g_swimState = 0x271a;
        case 0x271a:
            if (g_swimWait-- != 0) {
                g_swimFrameDone = 1;
                break;
            }
            g_swimStep = 0;
            goto L271B;
        case 0x271b:
            if (g_swimStep >= 0x1e) {
                g_swimState = 0x271c;
                break;
            }
        L271B:
            g_swimFxY -= 0x400;
            g_swimWait = 1;
            g_swimState = 0x271d;
        case 0x271d:
            if (g_swimWait-- != 0) {
                g_swimFrameDone = 1;
                break;
            }
            g_swimStep++;
            g_swimState = 0x271b;
            break;
        case 0x271c:
            g_swimState = 0x271e;
            break;
        case 0x2712:
            MgSetObjectAnime(0xb, 0x6c);
            MgSetObjectFlag(0xb, 0x80000, 1);
            g_swimStep = 0;
            g_swimState = 0x271f;
            goto L271F;
        case 0x271f:
            if (g_swimStep >= 300) {
                g_swimState = 0x2720;
                break;
            }
        L271F:
            if (MgTakeKey(0x400) == 1) {
                g_swimState = 0x2721;
                break;
            }
            g_swimWait = 1;
            g_swimState = 0x2722;
        case 0x2722:
            if (g_swimWait-- != 0) {
                g_swimFrameDone = 1;
                break;
            }
            g_swimStep++;
            g_swimState = 0x271f;
            break;
        case 0x2720:
            MgSetObjectAnime(0xb, 0x70);
            MgSetObjectFlag(0xb, 0x80000, 0);
            g_swimStep = 0;
            g_swimState = 0x2723;
            goto L2723;
        case 0x2723:
            if (g_swimStep >= 0x78) {
                g_swimState = 0x2724;
                break;
            }
        L2723:
            if (MgTakeKey(0x400) == 1) {
                g_swimState = 0x2721;
                break;
            }
            g_swimWait = 1;
            g_swimState = 0x2725;
        case 0x2725:
            if (g_swimWait-- != 0) {
                g_swimFrameDone = 1;
                break;
            }
            g_swimStep++;
            g_swimState = 0x2723;
            break;
        case 0x2724:
            g_swimState = 0x2712;
            break;
        case 0x2721:
            MgSetObjectAnime(0xb, 0x6c);
            MgSetObjectFlag(0xb, 0x80000, 0);
            D_00677784 = 0;
            g_swimWait = 0x55;
            g_swimState = 0x2726;
        case 0x2726:
            if (g_swimWait-- != 0) {
                g_swimFrameDone = 1;
                break;
            }
        case 0x271e:
            g_swimClockStopped = 0;
            D_00677778 = 0xf;
            g_swimStep = 0;
            goto L2727;
        case 0x2727:
            if (g_swimStep >= 0x1e) {
                g_swimState = 0x2728;
                break;
            }
        L2727:
            g_swimFxY -= 0x300;
            g_swimFxZ += -D_00677778 * 0x100;
            D_00677778--;
            g_swimWait = 1;
            g_swimState = 0x2729;
        case 0x2729:
            if (g_swimWait-- != 0) {
                g_swimFrameDone = 1;
                break;
            }
            g_swimStep++;
            g_swimState = 0x2727;
            break;
        case 0x2728:
            g_swimSplashX = g_swimX;
            g_swimSplashY = g_swimY - 0x20;
            g_swimSpeed = -0x100;
            MgSetObjectWithZ(10, 0, 0, 0x100, 0x6d, 0x40000);
            MgPlaySound("sakura3\\se\\swim07.wav");
            MgSetObjectAnime(0xb, g_swimFrame);
            MgSetObjectFlag(0xb, 0x1000, 0);
            g_swimStep = 0;
            goto L272A;
        case 0x272a:
            if (g_swimStep >= 0x1e) {
                g_swimState = 0x272b;
                break;
            }
        L272A:
            g_swimFxY -= 0x200;
            g_swimFxZ += -D_00677778 * 0x100;
            D_00677778--;
            g_swimWait = 1;
            g_swimState = 0x272c;
        case 0x272c:
            if (g_swimWait-- != 0) {
                g_swimFrameDone = 1;
                break;
            }
            g_swimStep++;
            g_swimState = 0x272a;
            break;
        case 0x272b:
            g_swimState = 0x272d;
        case 0x272d:
            if (g_swimHitSide == 0) {
                g_swimState = 0x272f;
                break;
            }
            MgSetObjectAnime(0xb, 0xc0);
            D_006780E0 = 1;
            if (g_swimHitSide == 1) {
                MgSetObjectFlag(0xb, 0x8000, 1);
                D_006780E0 = -D_006780E0;
            }
            D_00677778 = 0x14;
            g_swimStep = 0;
            goto L2730;
        case 0x2730:
            if (g_swimStep >= 0x28) {
                g_swimState = 0x2731;
                break;
            }
        L2730:
            D_00677778 = D_00677778 - 1;
            g_swimFxY += 0x200;
            g_swimFxX += (D_006780E0 << 8);
            g_swimFxZ += -D_00677778 * 256;
            g_swimWait = 1;
            g_swimState = 0x2732;
        case 0x2732:
            if (g_swimWait-- != 0) {
                g_swimFrameDone = 1;
                break;
            }
            g_swimStep++;
            g_swimState = 0x2730;
            break;
        case 0x2731:
            g_swimSplashX = g_swimX;
            g_swimSplashY = g_swimY - 0x20;
            g_swimSpeed = 0;
            MgSetObjectWithZ(10, 0, 0, 0x100, 0x6d, 0x40000);
            MgPlaySound("sakura3\\se\\swim07.wav");
            MgSetObjectFlag(0xb, 0x8000, 0);
            MgSetObjectAnime(0xb, g_swimFrame);
            g_swimHitSide = 0;
            g_swimState = 0x272f;
        case 0x272f:
            if (MgTakeKey(0x400)) {
                g_swimSpeed = -0x100;
                if (g_swimHeading > 0)
                    g_swimHeading--;
                else if (g_swimHeading < 0)
                    g_swimHeading++;
                g_swimSinceStroke = 0;
                if (g_swimFrame == 0x6e) {
                    g_swimFrame = 99;
                    MgSetObjectAnime(0xb, 99);
                }
                MgPlaySound("sakura3\\se\\swim08.wav");
            } else {
                g_swimSinceStroke++;
            }
            if (MgTakeKey(0x800000) || MgTakeKey(0x10000)) {
                g_swimHeading -= 3;
                if (g_swimHeading < -0x70)
                    g_swimHeading = -0x70;
            }
            if (MgTakeKey(0x1000000) || MgTakeKey(0x20000)) {
                g_swimHeading += 3;
                if (g_swimHeading > 0x70)
                    g_swimHeading = 0x70;
            }
            if (g_swimSinceStroke >= 4) {
                g_swimSinceStroke = 0;
                g_swimSpeed += 8;
                if (g_swimSpeed > 0)
                    g_swimSpeed = 0;
            }
            if (g_swimSpeed == 0) {
                g_swimHeading = 0;
                if (g_swimFrame == 99) {
                    g_swimFrame = 0x6e;
                    MgSetObjectAnime(0xb, 0x6e);
                }
            }
            g_swimFxX += (MgSin(g_swimHeading / 2) * g_swimSpeed / 0x10000) * -2;
            g_swimFxY += (MgCos(g_swimHeading / 2) * g_swimSpeed / 0x10000) * 2;
            g_swimWait = 1;
            g_swimState = 0x2733;
        case 0x2733:
            if (g_swimWait-- != 0) {
                g_swimFrameDone = 1;
                break;
            }
            if (GetMinigameRegister(3) == 1) {
                if (g_swimY < -0x6f4) {
                    g_swimState = 0x2734;
                    break;
                }
            } else {
                if (g_swimY < -0x668) {
                    g_swimState = 0x2735;
                    break;
                }
                if (g_swimTime == 0) {
                    g_swimState = 0x2736;
                    break;
                }
            }
            g_swimState = 0x272d;
            break;
        case 0x272e:
        case 0x2735:
            { Point0045DED0 old; int dx, dy; old=*(Point0045DED0*)&g_swimX;
            g_swimEndX = 0x18 + g_swimGoalX;
            g_swimEndY = g_swimGoalY + 0x30;
            g_swimFromX = old.x;
            g_swimFromY = old.y;
            dx = g_swimFromX - g_swimEndX;
            dy = g_swimFromY - g_swimEndY;
            D_00677778 = (int)(sqrt((double)(dx * dx + dy * dy)) * 256.0 / abs(-0x200)); }
            g_swimStep = 0;
        case 0x2737:
            if (g_swimStep > D_00677778) {
                g_swimState = 0x2738;
                break;
            }
            g_swimFxX = ((g_swimEndX * g_swimStep + (D_00677778 - g_swimStep) * g_swimFromX) / D_00677778) << 8;
            g_swimFxY = ((g_swimEndY * g_swimStep + (D_00677778 - g_swimStep) * g_swimFromY) / D_00677778) << 8;
            g_swimWait = 1;
            g_swimState = 0x2739;
        case 0x2739:
            if (g_swimWait-- != 0) {
                g_swimFrameDone = 1;
                break;
            }
            g_swimStep++;
            g_swimState = 0x2737;
            break;
        case 0x2738:
            g_swimClockStopped = 1;
            MgSetObjectAnime(0xb, 0x69);
            MgSetObjectFlag(0xb, 0x1000, 1);
            MgSetObjectAnime(0xc, 0xcf);
            D_006780EC = 0;
            if (g_swimTime >= 600)
                MgPlayVoiceFile("sakura3\\voice\\2359.wav");
            else if (g_swimTime >= 300)
                MgPlayVoiceFile("sakura3\\voice\\2360.wav");
            else
                MgPlayVoiceFile("sakura3\\voice\\2361.wav");
            g_swimState = 0x2736;
            break;
        case 0x2734:
            g_swimClockStopped = 1;
            MgSetObjectAnime(0xb, 0x65);
            MgSetObjectFlag(0xb, 0x1000, 1);
            MgSetObjectAnime(0xc, 0xca);
            MgSetObjectFlag(0xc, 0x1000, 1);
            if (GetMinigameRecord(0) > g_swimTime) {
                MgSetObjectAnime(0xb, 0x67);
                MgSetObjectAnime(0xc, 0xc9);
                MgPlayVoiceFile("sakura3\\voice\\2362.wav");
            } else if (g_swimTime < 0x960) {
                MgPlayVoiceFile("sakura3\\voice\\2363.wav");
            } else {
                MgPlayVoiceFile("sakura3\\voice\\2364.wav");
            }
        case 0x2736:
            g_swimState = 0x273a;
        case 0x273a:
            if (MgIsVoiceOn() == 0 || MgCheckKey(1) != 0) {
                MgEndVoice();
                if (g_swimTime >= 600)
                    SetMinigameRegister(2, 2);
                else if (g_swimTime > 0)
                    SetMinigameRegister(2, 1);
                else
                    SetMinigameRegister(2, 0);
                if (g_swimTime <= 0x4b0)
                    SetMinigameRegister(9, 1);
                MinigameRecordScore(g_swimTime);
                MgSetFade(0x100, 0);
                g_swimState = 0x273b;
            }
            g_swimFrameDone = 1;
            break;
        case 0x273b:
            if (MgGetFade() > 0) {
                MgSetFade(MgGetFade() - 8, 0);
            } else {
                MgEndBgm();
                EndMinigame();
            }
            g_swimFrameDone = 1;
            break;
        }
    } while (g_swimFrameDone == 0);
    g_swimWaveTimer++;
    if (g_swimWaveTimer >= 12) {
        g_swimWaveTimer = 0;
        g_swimWavePhase = (g_swimWavePhase + 1) % 0xc;
        MgSetTileMapImage((g_swimWave[g_swimWavePhase] + 3) * 3);
    }
    if (g_swimClockStopped == 0) {
        if (GetMinigameRegister(3) == 1)
            g_swimTime++;
        else
            g_swimTime--;
        if (g_swimTime < 0)
            g_swimTime = 0;
    }
    MgSetObjectValue(8, g_swimTime);
    if (D_006780EC != 0 && MgIsVoiceOn() != 1)
        MgPlayVoiceFile(g_swimVoices[rand() % 9]);
    if (g_swimFxZ > 0)
        g_swimFxZ = 0;
    g_swimX = g_swimFxX / 256;
    g_swimY = g_swimFxZ / 0x1bb + g_swimFxY / 256;
    if (g_swimX < 0x20)
        g_swimFxX = 0x2000;
    else if (g_swimX > 0x260)
        g_swimFxX = 0x26000;
    MgSetObjectX(0xb, g_swimX);
    MgSetObjectY(0xb, g_swimY + g_swimScrollY);
    MgSetObjectX(0xc, g_swimGoalX);
    MgSetObjectY(0xc, g_swimGoalY + g_swimScrollY);
    MgSetObjectX(10, g_swimSplashX);
    MgSetObjectY(10, g_swimSplashY - 0x18 + g_swimScrollY);
    if (D_00677784 == 0) {
        g_swimScrollY = 0x180 - g_swimY;
        if (g_swimScrollY > 2000)
            g_swimScrollY = 2000;
    }
    MgScrollTileMap(0, g_swimScrollY + 0x30);
    MgSetObjectY(0xd, g_swimScrollY + 0xb0);
    MgSetObjectY(0xe, g_swimScrollY - 0x7e0);
    SwimMoveObstacles();
    return 1;
}



/* Clears the course and places its floating things: in mode 1 a shuffle of g_swimRandomRows's (the even and the odd
   entries shuffled apart), in the other the fixed course g_swimCourse (each row a list of {x / 2, type}), a row every
   64 pixels from y -0x600 to -0x80. */
void SwimPlaceCourse(void)
{
  void SwimPlaceObstacle(int,int,int);
  int *state = &g_swimObstacles[0].state;
  do {
    *state = 0;
    state += sizeof(SwimObstacle) / 4;
  } while ((int)state < (int)&D_006780FC);
  if (GetMinigameRegister(3) == 1) {
    memcpy(g_swimShuffledRows, g_swimRandomRows, 0x58);
    int i;
    for (i = 0; i < 0x20; i++) {
      int a = rand() % 0xb * 2;
      int b = rand() % 0xb * 2;
      int t = g_swimShuffledRows[a];
      g_swimShuffledRows[a] = g_swimShuffledRows[b];
      g_swimShuffledRows[b] = t;
    }
    for (i = 0; i < 0x20; i++) {
      int a = rand() % 0xb * 2 + 1;
      int b = rand() % 0xb * 2 + 1;
      int t = g_swimShuffledRows[a];
      g_swimShuffledRows[a] = g_swimShuffledRows[b];
      g_swimShuffledRows[b] = t;
    }
    int y = -0x600;
    int *type = g_swimShuffledRows;
    for (; y < -0x80; y += 0x40, type++)
      if (*type)
        SwimPlaceObstacle((rand() % 3 + 1) * 0xa0, y, *type);
  } else {
    int y = -0x600;
    int ***rows = g_swimCourse;
    do {
      int **row = *rows;
      if (row) {
        int *e;
        for (e = *row; e; e = *++row)
          SwimPlaceObstacle(e[0] * 2, y, e[1]);
      }
      y += 0x40;
      rows++;
    } while (y < -0x80);
  }
}

/* Places a floating thing of a type at (x, y), with its sprite and shadow; type 3 is a row of four, 64 pixels apart
   (moved 128 pixels out from the middle, 96 left). */
SwimObstacle *SwimAllocObstacle(void);
void SwimPlaceObstacle(int x, int y, int type)
{
  SwimObstacle *o = SwimAllocObstacle();
  if (o) {
    o->type = type;
    o->x = x;
    o->y = y;
    switch (type) {
    case 1:
      if (GetMinigameRegister(3) == 1) {
        o->vx = (rand() & 511) - 256;
        o->vx += o->vx > 0 ? 256 : -256;
      } else
        o->vx = 384;
      o->vx = o->vx * 2;
      break;
    case 2:
      if (GetMinigameRegister(3) == 1)
        o->x += ((rand() >> 16) & 63) * 2 - 64;
      break;
    case 3: {
      if (x < 320)
        x -= 128;
      else if (x > 320)
        x += 128;
      x -= 96;
      register int i = 0;
      int pos = x;
      type = x << 8;   /* (type is reused for the 24.8 x, as the game's register is) */
      for (; i < 4; i++, type += 16384, pos += 64) {
        if (i) {
          o = SwimAllocObstacle();
          if (!o)
            break;
        }
        o->type = 3;
        o->x = pos;
        o->y = y;
        o->fxX = type;
        o->fxY = y << 8;
        MgSetObjectWithZ(o->sprite, pos, g_swimScrollY + y, 256, 40, 0);
        MgSetObjectWithZ(o->sprite + 50, -16, 4, 512, 7, 0x2000000);
        MgSetObjectParent(o->sprite + 50, o->sprite);
      }
      break;
    }
    }
    o->fxX = o->x << 8;
    o->fxY = o->y << 8;
    MgSetObjectWithZ(o->sprite, o->x, o->y + g_swimScrollY, 256, 40, 0);
    MgSetObjectWithZ(o->sprite + 50, 0, 0, 512, 7, 0x2000000);   /* its shadow, tied to it */
    MgSetObjectParent(o->sprite + 50, o->sprite);
  }
}

/* Takes a free floating thing, from the last; 0 when all 50 are in use. */
SwimObstacle *SwimAllocObstacle(void)
{
  int n;
  for (n = 0x31; n >= 0; n--) {
    if (g_swimObstacles[n].state == 0) {
      SwimObstacle *o = &g_swimObstacles[n];
      o->state = 1;
      o->bobTimer = 0;
      o->vx = 0;
      o->vy = -0x40;
      o->sprite = n + 0x64;
      return o;
    }
  }
  return 0;
}

/* Moves the course's floating things a frame: bobs them, tests the swimmer against them (a hit bursts the thing and
   throws the swimmer back: g_swimHitSide is the side it came from, 1 or 2) and runs each type's handler. */
void SwimMoveObstacles()
{
  int SwimRunDrifter(...), SwimRunTrap(...), SwimRunRow(...), SwimRunCircler(...), SwimRunBurst(...);
  for (int i = 0; i < 50; ++i) {
    SwimObstacle *o = &g_swimObstacles[i];
    if (o->state) {
      int y = (o->fxY += o->vy) / 256;
      o->y = y;
      int x;
      if (o->type != 5 && !g_swimHitSide && (x = o->x) - 48 < g_swimX && x + 48 > g_swimX &&
          y - 32 < g_swimY - 64 && y + 32 > g_swimY - 64) {
        o->state = 1;
        g_swimHitSide = (x <= g_swimX) + 1;
        o->type = 5;
      }
      switch (o->type) {
      case 1: SwimRunDrifter(o); break;
      case 2: SwimRunTrap(o); break;
      case 3: SwimRunRow(o); break;
      case 4: SwimRunCircler(o); break;
      case 5: SwimRunBurst(o); break;
      }
      if (++o->bobTimer >= 18) {
        o->bobTimer = 0;
        o->vy = -o->vy;
      }
    }
  }
}

/* Type 1: drifts across, turned at the pool's sides. */
void SwimRunDrifter(SwimObstacle *o)
{
  switch (o->state) {
  case 1:
    o->fxX = o->fxX + o->vx;
    o->x = o->fxX / 256;
    if (o->x < 0 || o->x > 0x280) {
      o->vx = -o->vx;
    }
    MgSetObjectX(o->sprite,o->x);
    MgSetObjectY(o->sprite,o->y + g_swimScrollY);
  }
}

/* Type 2: set off when the swimmer comes within 64 pixels (frame 0x2D); 31 frames later it bursts (type 5), a hit
   if the swimmer is still that close. */
void SwimRunTrap(SwimObstacle *o)
{
  int state = o->state;
  switch (state) {
  case 1:
    if (o->x - 0x40 < g_swimX && o->x + 0x40 > g_swimX &&
        o->y - 0x40 < g_swimY - 0x40 && o->y + 0x40 > g_swimY - 0x40) {
      MgSetObjectAnime(o->sprite,0x2d);
      o->state = o->state + 1;
    }
    break;
  case 0x20:
    if (o->x - 0x40 < g_swimX && o->x + 0x40 > g_swimX &&
        o->y - 0x40 < g_swimY - 0x40 && o->y + 0x40 > g_swimY - 0x40) {
      g_swimHitSide = (o->x <= g_swimX) + 1;
    }
    o->state = 1;
    o->type = 5;
    break;
  default:
    if (state == 0) {
      return;
    }
    o->state = state + 1;
    MgSetObjectY(o->sprite,o->y + g_swimScrollY);
    return;
  }
  MgSetObjectY(o->sprite,o->y + g_swimScrollY);
}

/* Type 3 (a row of four): stays in place. */
void SwimRunRow(SwimObstacle *o)
{
  switch (o->state) {
  case 1:
    MgSetObjectY(o->sprite,o->y + g_swimScrollY);
  }
}

/* Type 4: circles its place, 24 pixels out. */
void SwimRunCircler(SwimObstacle *o)
{
  switch (o->state) {
  case 1:
    o->x = MgCos(o->angle) * 24 / 32768 + o->fxX / 256;
    o->y = MgSin(o->angle) * 24 / 32768 + o->fxY / 256;
    ++o->angle;
    MgSetObjectX(o->sprite, o->x);
    MgSetObjectY(o->sprite, o->y + g_swimScrollY);
  }
}

/* Type 5, bursting: splashes (swim09.wav, frame 50) and goes when its animation ends. */
void SwimRunBurst(SwimObstacle *o)
{
  switch (o->state) {
  case 1:
    MgPlaySound("sakura3\\se\\swim09.wav");
    MgSetObjectAnime(o->sprite, 50);
    MgSetObjectZ(o->sprite, 384);
    MgSetObjectAnime(o->sprite + 50, 0);
    MgSetObjectFlag(o->sprite, 16384, 0);
    MgSetObjectFlag(o->sprite, 4096, 1);
    ++o->state;
    MgSetObjectY(o->sprite, o->y + g_swimScrollY);
    break;
  case 2:
    if (MgIsObjectAnimating(o->sprite) != 1) {
      MgSetObjectAnime(o->sprite, 0);
      o->state = 0;
    }
    MgSetObjectY(o->sprite, o->y + g_swimScrollY);
  }
}

/* The minigames' test ("mg_test.od"): shows sprite pattern 1, 2 ... 199 in turn, the next on each press of button 1
   (g_mgTestPattern the pattern, g_mgTestState the state, g_mgTestFrameDone set when the frame is done). */
int MinigameTest(int arg)
{
  if (arg == 2)
    g_mgTestState = -1;
  g_mgTestFrameDone = 0;
  while (g_mgTestFrameDone == 0) {
    switch (g_mgTestState) {
    case 0x2712:
      if (g_mgTestPattern < 0xc8)
        goto draw;
      g_mgTestState = 0x2713;
      break;
    case 0x2713:
      g_mgTestState = 0x2710;
      break;
    case 0x2714:
      if (MgCheckKey(1) != 0)
        g_mgTestState = 0x2715;
      g_mgTestFrameDone = 1;
      break;
    case 0x2715:
      if (MgCheckKey(1) == 1) {
        g_mgTestFrameDone = 1;
        break;
      }
      g_mgTestPattern++;
      g_mgTestState = 0x2712;
      break;
    case -1:
      D_00678110 = 0;
      MgSetClearScreen(1);
    case 0:
    case 0x2710:
      g_mgTestPattern = 1;
      g_mgTestState = 0x2712;
draw:
      MgSetObjectWithZ(1, 0, 0, 0, 0x190, 0x80);
      MgSetObjectNumber(1, g_mgTestPattern - 1, 4);
      MgSetObjectWithZ(0x64, 0x80, 0x80, 0, g_mgTestPattern, 0);
      g_mgTestFrameDone = 1;
      g_mgTestState = 0x2714;
      break;
    }
  }
  return 1;
}
