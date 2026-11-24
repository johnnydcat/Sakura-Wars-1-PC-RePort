/* 73 functions from 0x0046D500 to 0x00471330: the SLG's main object (its .data from 0x543930, its .bss from 0xAE3400:
   the actors and the state the other SLG objects use). */
#include "common.h"
#include "string.h"
#include <stdio.h>
#include <windows.h>

#include "slg.h"
#include "slgact.h"
#include "task.h"
#include "trace.h"
#include "input.h"
#include "gamestate.h"
#include "macro.h"
#include "fileio.h"
/* Its data, in the order the game has it (a pair of 16.16 numbers first, which nothing refers to by its address:
   8 bytes, so the object's .data is 8-aligned). */
struct Pair_00543928 { int a, b; };
Pair_00543928 D_00543928 = {0, 480 << 16};
SlgUnitData g_slgUnitTypes[52] = {
    {120, 120, 100, 100, {14, 14, 3}, 0, {5, 5, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 2, 50, 0, 8, 15, 2}},
    {120, 120, 100, 100, {7, 6, 3}, 0, {5, 5, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 2, 50, 0, 0, 10, 2}},
    {120, 120, 100, 100, {7, 7, 2}, 0, {5, 5, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 2, 50, 0, 0, 7, 2}},
    {120, 120, 100, 100, {9, 2, 3}, 0, {5, 5, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 2, 50, 0, 0, 8, 2}},
    {120, 120, 100, 100, {6, 8, 2}, 0, {5, 5, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 2, 50, 0, 0, 120, 2}},
    {120, 120, 100, 100, {6, 4, 2}, 0, {5, 5, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 2, 50, 0, 0, 16, 2}},
    {120, 120, 100, 100, {11, 6, 3}, 0, {5, 5, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 2, 50, 0, 0, 12, 2}},
    {180, 180, 100, 100, {21, 18, 3}, 0, {8, 8, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 2, 80, 0, 8, 12, 2}},
    {180, 180, 100, 100, {12, 9, 3}, 0, {8, 8, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 2, 80, 0, 0, 9, 2}},
    {180, 180, 100, 100, {12, 11, 2}, 0, {8, 8, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 2, 80, 0, 0, 7, 2}},
    {180, 180, 100, 100, {15, 5, 3}, 0, {8, 8, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 2, 80, 0, 0, 8, 2}},
    {180, 180, 100, 100, {10, 13, 2}, 0, {8, 8, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 2, 80, 0, 0, 180, 2}},
    {180, 180, 100, 100, {10, 7, 2}, 0, {8, 8, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 2, 80, 0, 0, 20, 2}},
    {180, 180, 100, 100, {17, 10, 3}, 0, {8, 8, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 2, 80, 0, 0, 15, 2}},
    {80, 80, 0, 0, {5, 4, 1}, 0, {4, 4, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 30, 0, 0, 0, 2}},
    {80, 80, 0, 0, {4, 2, 2}, 0, {4, 4, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 2, 30, 0, 0, 0, 2}},
    {80, 80, 0, 0, {6, 0, 0}, 0, {4, 4, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 30, 0, 0, 0, 2}},
    {120, 120, 0, 0, {10, 10, 1}, 0, {6, 6, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 50, 0, 0, 0, 2}},
    {120, 120, 0, 0, {9, 8, 2}, 0, {6, 6, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 2, 50, 0, 0, 0, 2}},
    {120, 120, 0, 0, {12, 2, 0}, 0, {6, 6, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 50, 0, 0, 0, 2}},
    {300, 300, 0, 0, {7, 4, 1}, 0, {8, 8, 4}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 2, 80, 0, 0, 0, 2}},
    {900, 900, 0, 100, {12, 25, 0}, 0, {8, 8, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 9, 200, 0, 0, 0, 2}},
    {400, 400, 0, 100, {9, 9, 3}, 0, {5, 5, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 2}},
    {600, 600, 0, 100, {6, 9, 5}, 0, {7, 6, 2}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 50, 0, 0, 6, 2}},
    {900, 900, 0, 100, {13, 8, 2}, 0, {7, 6, 2}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 50, 0, 0, 6, 2}},
    {600, 600, 0, 100, {6, 8, 3}, 0, {7, 7, 4}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 2, 200, 0, 0, 10, 2}},
    {600, 600, 0, 100, {8, 4, 1}, 0, {8, 8, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 1, 100, 0, 0, 0, 2}},
    {900, 900, 0, 100, {12, 10, 1}, 0, {8, 8, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 1, 200, 0, 0, 0, 2}},
    {1200, 1200, 100, 100, {16, 6, 2}, 0, {9, 12, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 50, 0, 0, 8, 2}},
    {800, 800, 100, 100, {14, 11, 5}, 0, {9, 12, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 1, 200, 0, 0, 7, 2}},
    {900, 900, 100, 100, {15, 8, 1}, 0, {9, 12, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 1, 200, 0, 0, 15, 2}},
    {300, 300, 0, 0, {15, 13, 2}, 0, {8, 8, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 50, 0, 0, 0, 2}},
    {666, 666, 100, 100, {15, 15, 1}, 0, {8, 8, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 1, 200, 0, 0, 7, 2}},
    {2000, 2000, 0, 100, {26, 28, 0}, 0, {0, 0, 0}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7, 2}},
    {80, 80, 0, 0, {5, 4, 1}, 0, {5, 5, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2}},
    {120, 120, 0, 0, {7, 8, 2}, 0, {5, 5, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2}},
    {150, 150, 0, 0, {10, 7, 1}, 0, {8, 8, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2}},
    {37, 37, 0, 0, {37, 37, 0}, 0, {37, 37, 0}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2}},
    {150, 150, 0, 0, {0, 0, 0}, 0, {15, 10, 0}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2}},
    {60, 60, 0, 0, {0, 0, 0}, 0, {0, 7, 0}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2}},
    {60, 60, 0, 0, {0, 0, 0}, 0, {0, 7, 0}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2}},
    {80, 80, 0, 0, {0, 0, 0}, 0, {0, 8, 0}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2}},
    {200, 200, 0, 0, {0, 0, 0}, 0, {0, 15, 0}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2}},
    {200, 200, 0, 0, {0, 0, 0}, 0, {0, 16, 0}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2}},
    {300, 300, 0, 0, {0, 0, 0}, 0, {0, 18, 0}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2}},
    {300, 300, 0, 0, {0, 0, 0}, 0, {24, 18, 0}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2}},
    {46, 46, 0, 0, {46, 46, 0}, 0, {46, 46, 0}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2}},
    {47, 47, 0, 0, {47, 47, 0}, 0, {47, 47, 0}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 50, 0, 0, 0, 2}},
    {150, 150, 0, 0, {8, 7, 1}, 0, {10, 10, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2}},
    {150, 150, 0, 0, {5, 4, 2}, 0, {10, 10, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 50, 0, 0, 0, 2}},
    {150, 150, 0, 0, {11, 0, 0}, 0, {10, 10, 3}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 50, 0, 0, 0, 2}},
    {51, 51, 0, 0, {51, 51, 0}, 0, {51, 51, 0}, 0, {0, 0, 0}, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 50, 0, 0, 0, 2}}};
/* A name table (SlgFindName looks a name up in one): {value, name}, up to {-1, 0}. */
struct Name_0046C060 { int value; const char* name; };
Name_0046C060 g_slgSystemSpriteNames[24] = {
    {1, "MouseCursor:"}, {0, "Cursor:"}, {2, "Grid:"}, {3, "CommandWindow:"},
    {4, "InfoWindow:"}, {5, "LifeGauge:"}, {6, "KiaiGauge:"}, {7, "MojiBDigit:"},
    {8, "DamageDigit:"}, {9, "LargeGauge:"}, {10, "OkuriCursor:"}, {11, "Shadow:"},
    {16, "Continue:"}, {17, "YesNo:"}, {18, "StartMenu:"}, {19, "AllMap:"},
    {20, "NameUnit:"}, {21, "NameCharacter:"}, {22, "NameSpecialAttack:"}, {12, "BougyoEffect:"},
    {13, "KaifukuEffect:"}, {14, "TameEffect:"}, {15, "PachiPachiEffect:"}, {-1, 0}};
unsigned char g_slgComboCharacters[8] = {0, 1, 2, 3, 6, 4, 5, 0};
short g_slgNeighbourOffsets[8] = {48, -24, 48, 24, -48, 24, -48, -24};
unsigned int g_slgLookActor = 0xffffffff;

int g_slgInitUnit = 0;
short g_slgOrderCount = 0;
short D_00AE3406 = 0;         /* (nothing refers to it by its address) */
SlgMainState* g_slgMainState = 0;
unsigned int D_00AE340C = 0;
SlgState g_slgState = {0};
unsigned short g_slgFlags = 0;
unsigned char g_slgModeStep = 0;
unsigned char g_slgActionsLeft = 0;
unsigned char g_slgActionsDone = 0;
char D_00AE87FD = 0;          /* (nothing refers to it by its address) */
unsigned char g_slgAttackKind = 0;
unsigned char g_slgComboPartner = 0;
unsigned int g_slgTaskOwner = 0;
short D_00AE8804 = 0;
short D_00AE8806 = 0;         /* (nothing refers to it by its address) */
char g_slgSystemSprites[44] = {0};
char D_00AE8834 = 0;
char D_00AE8835 = 0;          /* (nothing refers to it by its address) */
short D_00AE8836 = 0;         /* (nothing refers to it by its address) */
int D_00AE8838[7] = {0};  /* (nothing refers to it by its address) */
int D_00AE8854 = 0;
int D_00AE8858[18] = {0}; /* (nothing refers to it by its address) */
int D_00AE88A0 = 0;
int D_00AE88A4 = 0;
int D_00AE88A8 = 0;       /* (nothing refers to it by its address) */
int D_00AE88AC = 0;
int D_00AE88B0 = 0;
int D_00AE88B4[6] = {0};  /* (nothing refers to it by its address) */
int D_00AE88CC = 0;
int D_00AE88D0 = 0;
int D_00AE88D4[6] = {0};  /* (nothing refers to it by its address) */
int D_00AE88EC = 0;
int D_00AE88F0[151] = {0};/* (nothing refers to it by its address) */
int D_00AE8B4C = 0;
int D_00AE8B50[18] = {0}; /* (nothing refers to it by its address) */
int D_00AE8B98 = 0;
int D_00AE8B9C[18] = {0}; /* (nothing refers to it by its address) */
int D_00AE8BE4 = 0;
int D_00AE8BE8[18] = {0}; /* (nothing refers to it by its address) */
int D_00AE8C30 = 0;
int D_00AE8C34[18] = {0}; /* (nothing refers to it by its address) */
int D_00AE8C7C = 0;
int D_00AE8C80[18] = {0}; /* (nothing refers to it by its address) */
int D_00AE8CC8 = 0;
int D_00AE8CCC = 0;
int D_00AE8CD0 = 0;       /* (nothing refers to it by its address) */
int D_00AE8CD4 = 0;
int D_00AE8CD8 = 0;
int D_00AE8CDC[6] = {0};  /* (nothing refers to it by its address) */
int D_00AE8CF4 = 0;
int D_00AE8CF8 = 0;
int D_00AE8CFC[6] = {0};  /* (nothing refers to it by its address) */
int D_00AE8D14 = 0;
int D_00AE8D18 = 0;
int D_00AE8D1C = 0;       /* (nothing refers to it by its address) */
int D_00AE8D20 = 0;
int D_00AE8D24 = 0;
int D_00AE8D28[6] = {0};  /* (nothing refers to it by its address) */
int D_00AE8D40 = 0;
int D_00AE8D44 = 0;
int D_00AE8D48[6] = {0};  /* (nothing refers to it by its address) */
int D_00AE8D60 = 0;
int D_00AE8D64 = 0;
int D_00AE8D68 = 0;       /* (nothing refers to it by its address) */
int D_00AE8D6C = 0;
int D_00AE8D70 = 0;
int D_00AE8D74[6] = {0};  /* (nothing refers to it by its address) */
int D_00AE8D8C = 0;
int D_00AE8D90 = 0;
int D_00AE8D94[25] = {0}; /* (nothing refers to it by its address) */
int D_00AE8DF8 = 0;
int D_00AE8DFC[18] = {0}; /* (nothing refers to it by its address) */
int D_00AE8E44 = 0;
int D_00AE8E48[18] = {0}; /* (nothing refers to it by its address) */
int D_00AE8E90 = 0;
int D_00AE8E94[18] = {0}; /* (nothing refers to it by its address) */
char D_00AE8EDC = 0;
char D_00AE8EDD = 0;          /* (nothing refers to it by its address) */
short D_00AE8EDE = 0;         /* (nothing refers to it by its address) */
int g_slgMenuState = 0;
short g_slgInfoState = 0;
short D_00AE8EE6 = 0;         /* (nothing refers to it by its address) */
unsigned D_00AE8EE8 = 0;
SystemData* g_slgSystemData = 0;
int g_slgMapViewX = 0;
int D_00AE8EF4 = 0;
int g_slgMapCells2[4] = {0};
char D_00AE8F08 = 0;
char D_00AE8F09 = 0;          /* (nothing refers to it by its address) */
short D_00AE8F0A = 0;         /* (nothing refers to it by its address) */
int D_00AE8F0C[1931] = {0};/* (nothing refers to it by its address) */
unsigned D_00AEAD38 = 0;
unsigned D_00AEAD3C = 0;
int D_00AEAD40 = 0;
int D_00AEAD44 = 0;       /* (nothing refers to it by its address) */
char D_00AEAD48 = 0;
char D_00AEAD49 = 0;          /* (nothing refers to it by its address) */
short D_00AEAD4A = 0;         /* (nothing refers to it by its address) */
int D_00AEAD4C[30] = {0}; /* (nothing refers to it by its address) */
int g_slgMapViewY = 0;
unsigned char g_slgCommands = 0;
unsigned char D_00AEADC9 = 0;
unsigned char D_00AEADCA = 0;
unsigned char D_00AEADCB = 0;
unsigned char D_00AEADCC = 0;
unsigned char D_00AEADCD = 0;
unsigned char D_00AEADCE = 0;
unsigned char D_00AEADCF = 0;
unsigned char D_00AEADD0 = 0;
unsigned char D_00AEADD1 = 0;
unsigned char D_00AEADD2 = 0;
unsigned char D_00AEADD3 = 0;
unsigned char D_00AEADD4 = 0;
unsigned char D_00AEADD5 = 0;
unsigned char D_00AEADD6 = 0;
unsigned char D_00AEADD7 = 0;
unsigned char D_00AEADD8 = 0;
unsigned char D_00AEADD9 = 0;
short D_00AEADDA = 0;         /* (nothing refers to it by its address) */
int D_00AEADDC = 0;
int D_00AEADE0 = 0;
int D_00AEADE4 = 0;       /* (nothing refers to it by its address) */
int D_00AEADE8 = 0;
int D_00AEADEC = 0;
SlgActor * SlgMostTrustedActor(void);
/* The whole map's view (mode 12; SlgAlloc(28), D_00AEADF4). */
struct SlgAllMap {
    int field_00;
    int scale;                  /* +0x04 the map's scale (16.16: 0x2C00) */
    short x, y;                 /* +0x08 the window's place on the screen */
    short mapX, mapY;           /* +0x0C the map's */
    short frames;               /* +0x10 the frames since it opened (the marks blink by it) */
    short actor;                /* +0x12 the unit whose status window is shown */
    char pad_14[8];
};
LAYOUT_CHECK(SlgAllMap, sizeof(SlgAllMap) == 28 && OFFSET_IS(SlgAllMap, actor, 0x12));
extern SlgAllMap* D_00AEADF4;   /* (text_00471330's) */
extern char g_slgOrder[256];   /* (text_00471330's) */
/* An entry of the action order (g_slgOrder, 64 of them; SlgMakeOrder makes it, sorted by key). */
struct SlgOrderEntry {
    unsigned short actor;       /* +0x00 its index in g_slgState.actors */
    unsigned short key;         /* +0x02 the lower, the sooner (255 less its field_0A and its trust) */
};
#define SLG_ORDER ((SlgOrderEntry*)g_slgOrder)
extern int D_00AEAF1C;
extern int D_00AEAF20;
extern int D_00AEAF24;
/* The map's second layer of cells (MapNN.bin's second; 0x800: the cursor can't stand there, the low 5 bits the
   height): 88 rows of 22 from g_slgMapCells2, over the separate globals after it in the game's data. */
#define SLG_MAP_CELLS2 ((int (*)[22])g_slgMapCells2)
void SlgDrawAllMapMarks(short x,short y);
int SlgActorTrust(SlgActor*);

struct CellPos { short x, y; };
/* A record of the enemies' AI data (EnThkNN.DAT, EnCndNN.DAT: 20 bytes): its kind, and up to four points. */
struct SlgEnemyRecord {
    unsigned char kind;         /* +0x00 (the conditions': 12 and 13 have points) */
    signed char type;           /* +0x01 (the thinks': 0, 2 and 6 have points) */
    short pad_02;
    CellPos points[4];          /* +0x04 */
};
LAYOUT_CHECK(SlgEnemyRecord, sizeof(SlgEnemyRecord) == 20);
extern SlgEnemyRecord* g_aiCommands;  /* (text_00471330's: the thinks) */
extern void* g_aiChangeTable;            /* (the think change table) */
extern SlgEnemyRecord* g_aiConditions;  /* (the conditions) */
/* The command menu: rows of three entries, each the mode it starts (255: none), set up by SlgSetUpCommands (separate
   bytes in the game's data: g_slgCommands ... D_00AEADD9). */
/* The system sprites (System.Tab's sets by their names' ids, g_slgSystemSpriteNames: separate globals in the game's data,
   g_slgSystemSprites ... D_00AE8EDC): a sprite set and an animation of it. */
struct SlgSystemSprite {
    int set;                    /* +0x00 LoadSpriteSet's */
    SlgAnime anime;             /* +0x04 */
};
LAYOUT_CHECK(SlgSystemSprite, sizeof(SlgSystemSprite) == 0x4C);
#define SLG_SYSTEM_SPRITES ((SlgSystemSprite*)g_slgSystemSprites)
#define SLG_COMMANDS ((unsigned char (*)[3])&g_slgCommands)

void GeneralManeger(CGameTask* task);
int DestroyMessageWindow(void);

/* SlgFreeBattle (the battle's end: frees what it loaded) is __stdcall, but the game calls it as an undeclared
   function (cdecl: the pops of the calls before it wait until after it): its callers declare it so. */
void SlgEndMapStatus(void);
void SlgScrollToActor(int id);
int SlgIsFadeDone(...), SlgExit(...), SlgIsAnyActorInState(...), SlgScrollStep(...), SlgCheckEvents(...), SlgSelfHealCommand(...);
void SlgSetMode(SlgMainState* main, unsigned char mode);
void SlgPlaySe(int se);

/* Starts (on) or stops (off) the debug task "SetSlgMapSetTaskMain", which shows map `map`'s planes. */
void SlgDebugShowMap(int on, char map)
{
  extern SlgTask* D_00AEAF28;
  void SlgDebugShowMapTask(SlgTask*);
  if (on != 0) {
    D_00AEAF28 = SlgStartTask((int)GeneralManeger, SlgDebugShowMapTask, "SetSlgMapSetTaskMain");
    D_00AEAF28->arg = map;
    return;
  }
  if (D_00AEAF28 != 0) {
    D_00AEAF28->state = 100;
    D_00AEAF28 = 0;
  }
}

/* Its proc: loads the map's planes, then scrolls them with the buttons 5-8, 32 pixels a frame (g_slgMapViewX,
   g_slgMapViewY: the view's x and y). */
void SlgDebugShowMapTask(SlgTask* task)
{
    int SlgFreePlanes(...); int SlgLoadMapTab(...); int SlgDrawPlanes(...);
    switch (task->state) {
    case 0:
        g_slgMapViewY = 0;
        g_slgMapViewX = 0;
        SlgFreePlanes();
        g_slgFlags |= 2;
        SlgLoadMapTab(task->arg);
        ++task->state;
        break;
    case 1:
        if (IsButtonHeld(8)) g_slgMapViewX += 32;
        if (IsButtonHeld(7)) g_slgMapViewX -= 32;
        if (IsButtonHeld(6)) g_slgMapViewY += 32;
        if (IsButtonHeld(5)) g_slgMapViewY -= 32;
        SlgDrawPlanes(g_slgMapViewX, g_slgMapViewY);
        break;
    default:
        SlgFreePlanes();
        SlgEndTask(task);
        break;
    }
}

/* Starts or stops the debug task "SetSlgUnitAnmTestMain" ("RotateAnm"), which turns the anime `handle` round. */
void SlgDebugRotateAnime(int handle, int on)
{
  extern SlgTask* D_00AEAF2C;
  SlgTask* SlgStartAnimeTask(SlgTaskProc proc, const char* name);
  void SlgDebugRotateAnimeTask(SlgTask*);
  if (on != 0) {
    D_00AEAF2C = SlgStartAnimeTask(SlgDebugRotateAnimeTask, "SetSlgUnitAnmTestMain");
    ((SlgAnime*)D_00AEAF2C->data[0])->handle = handle;
    return;
  }
  if (D_00AEAF2C != 0) {
    D_00AEAF2C->state = 100;
    D_00AEAF2C = 0;
  }
}

/* Its proc: each frame, turns the anime by the frames since the start and moves it round a circle of radius 100. */
void SlgDebugRotateAnimeTask(SlgTask* task)
{
  int SlgVectorFromAngle(...);
  int SlgMoveAnime(...);
  int SlgRotateAnime(...);
  char offset[8];
  int angle; /* never set: VC6 gives it the parameter's dead slot, so it reads as (int)task (the game's bug, kept) */
  if (task->state) {
    SlgEndTask(task);
    return;
  }
  angle = (task->frames + angle) & 511;
  SlgVectorFromAngle(offset, 0x640000, angle);
  SlgMoveAnime(((SlgAnime*)task->data[0])->handle, offset);
  SlgRotateAnime(((SlgAnime*)task->data[0])->handle, angle);
}

/* Starts or stops the debug task "SetSlgZakoDestroyTaskMain" (zako: the small enemies). */
void SlgDebugDestroyZako(int on)
{
  extern SlgTask* D_00AEAF30;
  void SlgDebugDestroyZakoTask(SlgTask*);
  if (on != 0) {
    D_00AEAF30 = SlgStartTask((int)GeneralManeger, SlgDebugDestroyZakoTask, "SetSlgZakoDestroyTaskMain");
    return;
  }
  if (D_00AEAF30 != 0) {
    D_00AEAF30->state = 100;
    D_00AEAF30 = 0;
  }
}

/* Its proc: calls EventBlinkOutEnemies until it answers 1. */
void SlgDebugDestroyZakoTask(SlgTask* task)
{
  int EventBlinkOutEnemies(...);
  if (task->state != 0) {
    SlgEndTask(task);
    return;
  }
  if (EventBlinkOutEnemies() == 1) {
    ++task->state;
  }
}

/* Starts the battle of the stage GetSystemData()->slgStage (0 to 26): its init task, "Slg::SlgInitTask". */
void SlgStartStage(void)
{
  void SlgInitTask(SlgTask*);
  void HideSystemCursor();
  *(int*)&D_00AE8EDC = 0;
  if ((unsigned)GetSystemData()->slgStage > 26) {
    DebugTrace1("Slg::Stage Init Fail! StageNo:%d\n", GetSystemData()->slgStage);
    return;
  }
  SlgStartTask((int)GeneralManeger, SlgInitTask, "Slg::SlgInitTask");
  HideSystemCursor();
}

/* Ends the tasks of the adventure parts and the battle's main task, then goes to the game's mode 0x1A. */
void SlgEndAdvTasks(void)
{
  CGameTask* task;
  task = FindTask("CSakuraMacro::DecodeMacro");
  if (task != 0) {
    task->proc = 0;
    DestroyMessageWindow();
  }
  task = FindTask("CSakuraAdv::AdvMain");
  if (task != 0) {
    task->proc = 0;
    DestroyMessageWindow();
  }
  task = FindTask("Slg::SlgMainTask");
  if (task != 0) {
    task->proc = 0;
  }
  task = FindTask("CSakuraGeneral::GeneralManeger");
  if (task == 0) {
    StartGeneral();
  }
  SetGeneralMode(0x1a);
}

/* Leaves the battle ("Slg::ExitSlg"): back to the adventure, the game's mode 0x1C ("GM_SLG_RET"). */
int SlgExit(...)
{
  void SlgEndMainTask(void);
  void ResetAdvPlanes();
  int SlgFreeBattle(...);
  SlgEndMainTask();
  D_00AEAF1C = 0;
  D_00AEAF24 = 0;
  SlgFreeBattle();
  DebugTrace0("Slg::ExitSlg\n");
  ResetAdvPlanes();
  DebugTrace1("NextMode=%s\n", "GM_SLG_RET");
  return SetGeneralMode(0x1c);
}

/* Ends the battle's main task. */
void SlgEndMainTask(void)
{
  CGameTask* task = FindTask("Slg::SlgMainTask");
  if (task) task->proc = 0;
}

/* Scrolls the map's planes to the screen's position. */
void SlgScrollPlanes(void)
{
  int SlgDrawPlanes(...);
  SlgDrawPlanes(g_slgState.scrollX + g_slgState.scrOffsetX, g_slgState.scrollY + g_slgState.scrOffsetY);
}

/* While a player's unit is the one shown (g_slgState.field_535C): OK ("Press Menu") opens the menu. 1 when it was pressed or
   the unit isn't a player's. */
int SlgPressedMenu(void)
{
  if (g_slgState.actors[*(unsigned*)&g_slgState.field_535C & 0xffff].side == 0) {
    if (IsButtonPressed(0) != 0) {
      SlgPlaySe(0xf);
      DebugTrace0("Press Menu\n");
      return 1;
    }
    return 0;
  }
  return 1;
}

/* The same for cancel ("Press Info"). */
int SlgPressedInfo(void)
{
  if (g_slgState.actors[*(unsigned*)&g_slgState.field_535C & 0xffff].side == 0) {
    if (IsButtonPressed(1) != 0) {
      DebugTrace0("Press Info\n");
      return 1;
    }
    return 0;
  }
  return 1;
}

/* The same, "Press OK". */
int SlgPressedOk(void)
{
  if (g_slgState.actors[*(unsigned*)&g_slgState.field_535C & 0xffff].side == 0) {
    if (IsButtonPressed(0) != 0) {
      DebugTrace0("Press OK\n");
      SlgPlaySe(0xf);
      return 1;
    }
    return 0;
  }
  return 1;
}

int func_0046D990(void) {
    return 0;
}

/* Cancel ("Press Cancel"): 1 when it was pressed. */
int SlgPressedCancel(void)
{
  if (IsButtonPressed(1) != 0) {
    SlgPlaySe(0x11);
    DebugTrace0("Press Cancel\n");
    return 1;
  }
  return 0;
}

void SlgEnterMode(unsigned char mode);
/* Sets the battle's mode (main: the main task's state) and does what entering it needs. */
void SlgSetMode(SlgMainState* main, unsigned char mode)
{
  g_slgModeStep = 0;
  main->mode = mode;
  g_slgFlags &= 0xfffe;
  SlgEnterMode(main->mode);
}

/* What entering a mode needs: 17 (the menu), 11 and 21 close the status window (SlgEndMapStatus; 11 keeps the acting
   actor in D_00AE8804); 2 (the attack) calls SlgScrollToActor for the acting actor. */
void SlgEnterMode(unsigned char mode)
{
  switch (mode) {
  case 17: SlgEndMapStatus(); return;
  case 11: SlgEndMapStatus(); D_00AE8804 = g_slgActorIndex; return;
  case 21: SlgEndMapStatus(); return;
  case 2: SlgScrollToActor((int)g_slgActorIndex);
  }
}

/* One frame of the modes 3, 15, 16, 17 and 22 (the acting unit's end of turn ...). */
void SlgRunCommonMode(SlgMainState* main)
{
  char SlgEndAction(SlgTurnState* turn);
  switch (main->mode) {
  case 22:
    if (!SlgSelfHealCommand(main, &g_slgState.actors[g_slgActorIndex], &g_slgFlags)) {
      g_slgState.actors[g_slgActorIndex].flags &= ~0x800;
      ((void (*)(SlgMainState*, int))SlgSetMode)(main, (unsigned char)SlgEndAction(SLG_TURN));
    }
    break;
  case 17: SlgSetMode(main, 0); break;
  case 3: if (SlgIsFadeDone()) SlgExit(); break;
  case 16:
    if (!SlgIsAnyActorInState(15)) {
      if (g_slgState.actors[g_slgActorIndex].flags & 0x800) SlgSetMode(main, 22);
      else SlgSetMode(main, 17);
    }
    break;
  case 15:
    if (SlgIsAnyActorInState(15)) {
      SlgScrollToActor((int)g_slgActorIndex);
      return;
    }
    if (SlgScrollStep(&g_slgState)) SlgSetMode(main, 17);
    if (!D_00AEAD38) SlgCheckEvents();
    break;
  }
}

/* For the acting actor: whether it can go to the cursor's cell (g_slgState.mapX/Y): the player's only to a free one;
   Iris (character 4, who moves by teleporting) to a reachable cell (D_00AF3D00), whose point becomes the walk's
   destination (g_slgWalkDestX/Y); the others as SlgFindPath says. */
int SlgCanGoToCursor(SlgActor* actor)
{
  int SlgPixelToCell(...), SlgFindPath(...), SlgSnapToCell(...);
  unsigned short SlgGetCellActor(...);
  extern short D_00AF3D00[], g_slgWalkDestX;
  short pos[2];
  if (actor->side == 0) {
    SlgPixelToCell(pos, g_slgState.mapX, g_slgState.mapY);
    if (SlgGetCellActor(pos) != 0xffff) return 0;
    pos[0] = g_slgState.mapX;
    pos[1] = g_slgState.mapY;
  }
  /* (the point passed as the two 32-bit words at pos and pos + 2, as the game's code pushes them) */
  if (actor->character != 4) return SlgFindPath(actor, *(int*)&pos[0], *(int*)&pos[1]);
  SlgPixelToCell(pos, g_slgState.mapX, g_slgState.mapY);
  int y = pos[1], x = pos[0];
  if (D_00AF3D00[x + y * 22] == 255) return 0;
  pos[0] = g_slgState.mapX;
  pos[1] = g_slgState.mapY;
  SlgSnapToCell(pos, g_slgState.mapX, g_slgState.mapY);
  *(int*)&g_slgWalkDestX = *(int*)pos;   /* (x and y together) */
  return 1;
}

/* An actor's place in the action order (g_slgOrder: g_slgOrderCount entries), or -1. */
int SlgActorOrder(SlgActor* a)
{
  int i = 0;
  int count = g_slgOrderCount;
  if (count > 0) {
    unsigned short id = a->index;
    SlgOrderEntry* q = SLG_ORDER;
    for (; i < count; ++i, ++q) {
      if (q->actor == id) return i;
    }
  }
  return -1;
}

/* Deletes actor n: moves the ones after it down (renumbering them) and takes it out of the action order. */
void SlgDeleteActor(int n)
{
  extern int D_00AEADF8;
  void SlgFreeActorAnimes(SlgActor* actor);
  void SlgRemoveFromOrder(int n);
  SlgFreeActorAnimes(&g_slgState.actors[n]);
  int i = n;
  if (i < (int)SLG_ACTOR_COUNT32 - 1) {
    /* (through a pointer to the actor's index, as the game's code walks them) */
    unsigned char* p = &g_slgState.actors[n].index;
    do {
      unsigned char* d = p - OFFSET_OF(SlgActor, index);
      p += sizeof(SlgActor);
      memcpy(d, d + sizeof(SlgActor), sizeof(SlgActor));
      --*(unsigned char*)((unsigned)p - sizeof(SlgActor));
      ++i;
    } while (i < (int)SLG_ACTOR_COUNT32 - 1);
  }
  --*(unsigned short*)&g_slgState.actorCount;
  if (n == D_00AEADF8) --D_00AEADF8;
  if (n < g_slgActorIndex) --g_slgActorIndex;
  SlgRemoveFromOrder(n);
}

/* Takes actor `actor` out of the action order and renumbers the ones after it. */
void SlgRemoveFromOrder(int actor)
{
  int n;
  int i;
  int j;
  n = g_slgOrderCount;
  for (i = 0; i < n; i++) {
    if (actor == SLG_ORDER[i].actor) break;
  }
  if (i < g_slgOrderCount) {
    for (j = i; j < n - 1; j++) {
      SLG_ORDER[j] = SLG_ORDER[j + 1];
    }
    g_slgOrderCount--;
  }
  n = g_slgOrderCount;
  for (i = 0; i < n; i++) {
    if (SLG_ORDER[i].actor > actor) SLG_ORDER[i].actor--;
  }
}

/* Ends the round: the place in the order goes past its end. */
void SlgEndRound(void)
{
  g_slgState.orderPlace = g_slgOrderCount;
}

/* Deletes the actors out of play (step 255), then puts each of the others on its cell. */
void SlgDeleteDeadActors(void)
{
  void SlgClearCellActors();
  void SlgPutActorOnCell(SlgActor* actor);
  int i;
  int j;
  int n;
  SlgClearCellActors();
  n = SLG_ACTOR_COUNT32;
  i = 0;
  j = 0;
  if (n > 0) {
    int* step = &g_slgState.actors[0].step;
    do {
      if (*step == 0xff) {
        SlgDeleteActor(j);
        --n;
      } else {
        ++j;
        step = (int*)((char*)step + sizeof(SlgActor));
      }
      ++i;
    } while (i < n);
  }
  i = 0;
  if (*(unsigned short*)&g_slgState.actorCount > 0) {
    SlgActor* a = g_slgState.actors;
    do {
      SlgPutActorOnCell(a);
      ++i;
      ++a;
    } while (i < (int)SLG_ACTOR_COUNT32);
  }
}

/* Starts the turn of the actor at place `order` of the action order (-1: none left: the round ends). */
void SlgStartTurn(SlgTurnState* turn, int order)
{
  extern unsigned short D_00AF5F30;
  int SlgFindComboPartner(...), SlgHasComboPartner(...), SlgInitCommWin(...), SlgSetUpCommands(...), SlgApplyTrustBonus(...), SlgSumUnitValues(...);
  short id;
  SlgActor* a;
  int* attackState;
  D_00AF5F30 = 0;
  turn->actionsLeft = 2;
  turn->actionsDone = 0;
  if (order != -1) {
    g_slgState.orderPlace = (short)order;
    g_slgState.field_53DE = g_slgActorIndex;   /* (the previous actor; unclear) */
    id = SLG_ORDER[(short)order].actor;
    g_slgActorIndex = id;
    g_slgState.field_535E = id;
    g_slgState.field_535C = id;
    a = &g_slgState.actors[id];
    attackState = (int*)&a->unit.attackKind;   /* (the attacks' state, cleared 8 bytes at a time) */
    memset(attackState, 0, 8);
    if (a->side == 0) {
      turn->flags &= 0xfffe;
      a->flags &= 0xffffffbf;
      turn->comboPartner = (char)SlgFindComboPartner((int)g_slgActorIndex);
      SlgInitCommWin((int)g_slgActorIndex, SlgHasComboPartner((int)g_slgActorIndex));
      SlgSetUpCommands(SlgHasComboPartner((int)g_slgActorIndex));
      SlgApplyTrustBonus(a, (unsigned char)a->character);
    } else {
      turn->flags &= 0xfffe;
    }
    SlgSumUnitValues(&a->unit);
    SlgScrollToActor((int)g_slgActorIndex);
    *(unsigned short*)&g_slgState.field_53D4 |= 0xc;
    g_slgState.field_53DA = g_slgActorIndex;
  } else {
    g_slgState.field_53DA = 0xffff;
    SlgEndRound();
  }
}

/* The partner of actor n's combined attack: a unit on a neighbouring cell, both with a full kiai, that
   SlgCanCombo allows in this stage (Ogami looks for one of the girls, a girl for Ogami). 255: none. */
unsigned char SlgFindComboPartner(int n)
{
  int SlgPixelToCell(...); unsigned short SlgGetCellActor(...); int SlgCanCombo(...);
  CellPos pos, base;
  unsigned short id;
  short* q = &g_slgNeighbourOffsets[1];   /* the four neighbouring cells' offsets (dx, dy), from their dy */
  base.y = g_slgState.actors[n].y >> 16;
  base.x = g_slgState.actors[n].x >> 16;
  if (!g_slgState.actors[n].character) {
    do {
      pos = base; pos.x += q[-1]; pos.y += q[0];
      SlgPixelToCell(&pos, (int)pos.x, (int)pos.y);
      id = SlgGetCellActor(&pos);
      if (id != 65535) {
        if (!g_slgState.actors[id].side && g_slgState.actors[n].unit.kiai == g_slgState.actors[n].unit.maxKiai &&
            g_slgState.actors[id].unit.kiai == g_slgState.actors[id].unit.maxKiai)
          if (SlgCanCombo((unsigned int)id)) break;
      }
      q += 2;
      if ((int)q >= (int)&g_slgNeighbourOffsets[9]) return 255;
    } while (1);
    return id;
  }
  do {
    pos = base; pos.x += q[-1]; pos.y += q[0];
    SlgPixelToCell(&pos, (int)pos.x, (int)pos.y);
    unsigned short id = SlgGetCellActor(&pos);
    if (id != 65535) {
      if (!g_slgState.actors[id].character && g_slgState.actors[n].unit.kiai == g_slgState.actors[n].unit.maxKiai &&
          g_slgState.actors[id].unit.kiai == g_slgState.actors[id].unit.maxKiai)
        if (SlgCanCombo(n)) break;
    }
    q += 2;
    if ((int)q >= (int)&g_slgNeighbourOffsets[9]) return 255;
  } while (1);
  return n;
}

int SlgFindCharacterActor(...);
int SlgGetMacroVar(...);

/* Whether actor id may make a combined attack with Ogami in this stage: in most stages only a given girl, once
   her trust is 25 or more (stage 6: Sumire or Kanna, the one more trusted), in some the girl with the highest
   trust, in 11 to 19 the one game flag 83 chose (g_slgComboCharacters: the flag's value to the character). */
int SlgCanCombo(unsigned id)
{
  switch ((unsigned)GetSystemData()->slgStage) {
  case 0: case 2: case 3: case 5: case 8: case 9: case 20: case 22: case 23: case 24: case 25: return 0;
  case 1: if ((unsigned char)g_slgState.actors[id].character == 5 && SlgActorTrust(&g_slgState.actors[id]) >= 25) return 1; break;
  case 4: if ((unsigned char)g_slgState.actors[id].character == 3 && SlgActorTrust(&g_slgState.actors[id]) >= 25) return 1; break;
  case 6: {
    if ((unsigned char)g_slgState.actors[id].character == 2 || (unsigned char)g_slgState.actors[id].character == 6) {
      if (SlgActorTrust(&g_slgState.actors[id]) >= 25) {
        int sumire = SlgActorTrust(&g_slgState.actors[(short)SlgFindCharacterActor(2)]);
        if (sumire != SlgActorTrust(&g_slgState.actors[(short)SlgFindCharacterActor(6)])) return 1;
        return (unsigned char)g_slgState.actors[id].character == 2;
      }
    }
    break;
  }
  case 7: if ((unsigned char)g_slgState.actors[id].character == 1 && SlgActorTrust(&g_slgState.actors[id]) >= 25) return 1; break;
  case 10: case 21:
    if (SlgActorTrust(&g_slgState.actors[id]) >= 25 && SlgMostTrustedActor()->index == id) return 1;
    break;
  case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19:
    if (g_slgComboCharacters[(unsigned short)((short (*)(int))SlgGetMacroVar)(83)] == (unsigned char)g_slgState.actors[id].character) return 1;
    break;
  case 26: if ((unsigned char)g_slgState.actors[id].character == 4 && SlgActorTrust(&g_slgState.actors[id]) >= 25) return 1; break;
  }
  return 0;
}

/* The actor with the highest trust. */
SlgActor* SlgMostTrustedActor(void)
{
  int SlgGetTrustLevel(...);
  int best;
  int bestTrust;
  int i;
  int trust;
  SlgActor* a;
  bestTrust = 0;
  best = 0;
  i = 0;
  if (*(unsigned short*)&g_slgState.actorCount > 0) {
    a = g_slgState.actors;
    do {
      trust = SlgGetTrustLevel(a);
      if (trust > bestTrust) {
        bestTrust = trust;
        best = i;
      }
      ++i;
      ++a;
    } while (i < (int)SLG_ACTOR_COUNT32);
  }
  return &g_slgState.actors[best];
}

int SlgGetTrustLevel(SlgActor*);
/* An actor's trust (0 to 35; 0 for Ogami and the enemies). */
int SlgActorTrust(SlgActor* a) { return SlgGetTrustLevel(a); }

/* Whether the acting actor has a combined attack's partner. */
bool SlgHasComboPartner() { return SLG_TURN->comboPartner != 0xff; }

/* Sets the command menu up (SLG_COMMANDS: the mode each entry starts, 255: none); with a partner (combo), the
   combined attack (25) comes first in the attacks' row. */
void SlgSetUpCommands(int combo)
{
  SLG_COMMANDS[0][0] = 1;
  SLG_COMMANDS[0][1] = 0xff;
  SLG_COMMANDS[0][2] = 0xff;
  SLG_COMMANDS[2][0] = 9;
  SLG_COMMANDS[2][1] = 10;
  SLG_COMMANDS[2][2] = 8;
  SLG_COMMANDS[3][0] = 18;
  SLG_COMMANDS[3][1] = 12;
  SLG_COMMANDS[3][2] = 6;
  SLG_COMMANDS[4][0] = 19;
  SLG_COMMANDS[4][1] = 0xff;
  SLG_COMMANDS[4][2] = 0xff;
  SLG_COMMANDS[5][0] = 14;
  SLG_COMMANDS[5][1] = 0xff;
  SLG_COMMANDS[5][2] = 0xff;
  if (combo != 0) {
    SLG_COMMANDS[1][0] = 25;
    SLG_COMMANDS[1][1] = 20;
    SLG_COMMANDS[1][2] = 2;
    return;
  }
  SLG_COMMANDS[1][0] = 20;
  SLG_COMMANDS[1][1] = 2;
  SLG_COMMANDS[1][2] = 0xff;
}


void SlgRestartStage();
int SlgNextInOrder();
/* The end of one of the acting actor's actions: with no action left, the next actor's turn (mode 15, unless the
   actor's flags 0x800 keep it); else the commands again (mode 16), the combined attack's partner looked for. */
char SlgEndAction(SlgTurnState* turn)
{
  void SlgSetActorState(SlgActor* actor, int state);
  int SlgFindComboPartner(...); int SlgHasComboPartner(...); int SlgSetAttackMenu(...); int SlgSetUpCommands(...); int func_0047F630(...);
  extern unsigned short g_slgCommand;
  if (turn->actionsLeft == 0) {
    SlgSetActorState(&g_slgState.actors[g_slgActorIndex], 0);
    if (!(g_slgState.actors[g_slgActorIndex].flags & 0x800)) {
      SlgStartTurn(turn, SlgNextInOrder());
      return 15;
    }
  } else {
    turn->comboPartner = SlgFindComboPartner(g_slgActorIndex);
    SlgSetAttackMenu(g_slgActorIndex, SlgHasComboPartner(g_slgActorIndex));
    SlgSetUpCommands(SlgHasComboPartner(g_slgActorIndex));
    g_slgState.field_53D4 |= 4;
    func_0047F630(g_slgCommand);
  }
  return 16;
}

/* The next place in the action order whose actor can act (flags: 0x100 set, 0x20 clear; not out of play), or -1. */
int SlgNextInOrder()
{
  int i = g_slgState.orderPlace + 1;
  int end = g_slgOrderCount;
  if (i < end) {
    SlgOrderEntry* p = &SLG_ORDER[i];
    do {
      /* (byte offsets, as the game's code computes them: an index compiles otherwise) */
      unsigned offset = p->actor * sizeof(SlgActor);
      unsigned flags = *(unsigned*)((char*)&g_slgState.actors[0].flags + offset);
      if (!(flags & 32) && *(int*)((char*)&g_slgState.actors[0].step + offset) != 255 && (flags & 256)) return i;
      ++i;
      ++p;
    } while (i < end);
  }
  return -1;
}

/* "Slg::GameOver": waits for SlgGameOverScreen's answer: 0 leaves the battle, 1 starts the stage again. */
void SlgGameOverTask(SlgTask* task)
{
  int SlgGameOverScreen(...);
  extern int D_00AEAF00;
  int answer = SlgGameOverScreen(task);
  if (answer == 0) {
    if (D_00AEAF00) GetSystemData()->gameOver = 1;
    SlgExit();
    SlgEndTask(task);
    return;
  }
  if (answer == 1) {
    SlgRestartStage();
    SlgEndTask(task);
  }
}

/* Starts the stage again (after a game over): ends the animations, the planes, and changes to the same stage. */
void SlgRestartStage(void)
{
  int SlgFreeAllActorAnimes(...);
  int EndAllHandles(...);
  int FreeSprBuffers(...);
  int SlgFreePlanes(...);
  int SlgRestoreCharacterVars(...);
  void SlgChangeStage(int stage);
  SlgFreeAllActorAnimes();
  EndAllHandles();
  FreeSprBuffers();
  SlgFreePlanes();
  D_00AEAF24 = 1;
  SlgRestoreCharacterVars();
  SlgChangeStage(GetSystemData()->slgStage);
}

/* "Slg::GameWin": ends the main task, fades out (SlgFadeToBlack(64)) and, once the fade is over, leaves the battle. */
void SlgGameWinTask(SlgTask* task)
{
  int SlgFadeToBlack(...);
  switch (task->state) {
  case 0:
    SlgEndMainTask();
    SlgFadeToBlack(64);
    ++task->state;
    break;
  case 1:
    SlgScrollPlanes();
    if (SlgIsFadeDone()) {
      GetSystemData()->gameOver = 0;
      SlgExit();
      SlgEndTask(task);
    }
    break;
  }
}

/* "Slg::SlgInitTask": fades out, sets the battle up (SlgSetUpStage, called until it answers 1) and fades in. A stage
   change (D_00AEAF1C 1: the battle is already set up) skips the first fade, unless it is a restart (D_00AEAF24). */
void SlgInitTask(SlgTask* task)
{
  int SlgFadeFromBlack(...), ClearToNowLoading(...), SlgSetUpStage(...), SlgHasEvents(...), SlgFadeToBlack(...);
  int done;
  switch (task->state) {
  case 0:
    if (D_00AEAF1C == 1 && !D_00AEAF24) {
      task->state = 2;
      return;
    }
    goto start;
  case 1:
    if (SlgIsFadeDone()) {
      SlgFadeFromBlack(0);
      ClearToNowLoading();
      ++task->state;
    }
    break;
  case 2:
    if (SlgIsFadeDone()) ++task->state;
    break;
  case 3:
    done = SlgSetUpStage();
    if (done != 1) return;
    D_00AEAF1C = done;
    D_00AEAF24 = 0;
    if (SlgHasEvents()) {
start:
      SlgFadeToBlack(0);
    }
    ++task->state;
    return;
  default:
    SlgEndTask(task);
  }
}

/* Makes the next actor of a placement of the map data (kind: its .kind) and gives it its type's values; returns
   its index. */
int SlgNewActor(SlgPlacement* p, char kind)
{
  int SlgSumUnitValues(...);
  int index = *(unsigned*)&g_slgState.actorCount & 65535;
  memset(&g_slgState.actors[index], 0, sizeof(SlgActor));
  g_slgState.actors[index].flags = 0;
  g_slgState.actors[index].kind = kind;
  g_slgState.actors[index].x = p->x << 16;
  g_slgState.actors[index].y = p->y << 16;
  g_slgState.actors[index].facing = p->field_08;
  g_slgState.actors[index].character = p->character;
  g_slgState.actors[index].side = p->side;
  g_slgState.actors[index].index = index;
  g_slgState.actors[index].step = 0;
  g_slgState.actors[index].flags = (unsigned int)p->flags & 0xffffu;
  g_slgState.actors[index].height = 0;
  unsigned entry = p->unitEntry;
  /* (through a pointer, as the game's code stores it: a plain store, or a pointer to the actor, compiles otherwise) */
  char* field07 = (char*)&g_slgState.actors[index].field_07;
  *field07 = g_slgState.mapData->unitTable[entry].field_01;
  g_slgState.actors[index].unitType = g_slgState.mapData->unitTable[entry].unitType;
  g_slgState.actors[index].unit = g_slgUnitTypes[g_slgState.actors[index].unitType];
  g_slgState.actors[index].unit.field_10[0] = 0;
  g_slgState.actors[index].unit.field_10[2] = 0;
  g_slgState.actors[index].unit.field_10[1] = 0;
  SlgSumUnitValues(&g_slgState.actors[index].unit);
  ++*(unsigned short*)&g_slgState.actorCount;
  return index;
}

/* Changes to stage n: "Slg::_exchangeStage" (with a fade) for the stages 17 and 22 to 25, else
   "Slg::_exchangeStageNofade"; the main task ends. */
void SlgChangeStage(int n)
{
  void SlgExchangeStageNofadeTask(SlgTask* task);
  void SlgExchangeStageTask(SlgTask* task);
  GetSystemData()->slgStage = n;
  if (n != 17 && (n <= 21 || n > 25)) {
    SlgStartTask(g_slgTaskOwner, SlgExchangeStageNofadeTask, "Slg::_exchangeStageNofade");
    SlgEndMainTask();
    return;
  }
  SlgStartTask(g_slgTaskOwner, SlgExchangeStageTask, "Slg::_exchangeStage");
  SlgEndMainTask();
}

/* "Slg::_exchangeStage": fades out (g_slgFlags 32: the stage is being changed), frees the battle and starts the new
   stage's init task. */
void SlgExchangeStageTask(SlgTask* task)
{
  int func_0046BC10(...), SlgStopSounds(...), SlgFadeToBlack(...), SlgFreeBattle(...);
  void SlgStartStage(...);   /* (the game passes the owner, which it doesn't read) */
  switch (task->state) {
  case 0:
    g_slgFlags |= 32;
    D_00AE340C = 1;
    SlgFadeToBlack(32);
    ++task->state;
    break;
  case 1:
    if (SlgIsFadeDone()) {
      SlgEndTask(task);
      func_0046BC10();
      SlgFreeBattle();
      SlgStopSounds();
      SlgStartStage(g_slgTaskOwner);
    }
    break;
  }
}

/* "Slg::_exchangeStageNofade": the same without the fade. */
void SlgExchangeStageNofadeTask(SlgTask* task)
{
  int SlgStopSounds(...), SlgFreeBattle(...);
  void SlgStartStage(...);   /* (the game passes the owner, which it doesn't read) */
  if (task->state == 0) {
    SlgEndTask(task);
    SlgFreeBattle();
    SlgStopSounds();
    SlgStartStage(g_slgTaskOwner);
  }
}

void SlgMainTaskProc(CGameTask* task);
/* The stage setup, one step a call (D_00AEAF34) until it answers 1: clears the battle's state, loads the stage's
   data and planes, places the units the map places at the start, puts the screen on the map's start point and
   starts "Slg::SlgMainTask" ("SLG INIT END"). */
int SlgSetUpStage(void)
{
  int BgmGetVolume(...), SlgSaveCharacterVars(...), SlgLoadTables(...), SetAnimeCommandHook(...), GetMemoryStatus(...);
  int SlgInitStateHandlers(...), SlgLoadStage(...), SlgClearCellActors(...), SlgClearAnimePool(...), SlgInitCommWinTables(...);
  int SlgInitCommWin(...), SlgCloseMapStatus(...), ResetActorDeaths(...), SlgClearBattleVars(...), SlgIsNoZako(...);
  int SlgLoadEnemyAi(...), SlgLoadSystemSprites(...), LoadFaceOn(...), FreeFace(...), SlgPlaceActor(...), SlgApplyTrustBonus(...);
  int SlgSumUnitValues(...), func_00477160(...), StartSceneEvents(...), SlgSetUpScreen(...), SlgResetScroll(...);
  int SlgAnimeSoundCommand(), SlgRunUnitTypeHandler(), SlgFlowerUnitStep(), RunEventActor();
  extern int D_00AEAF34, D_00AEAF04, D_00AEAF00, D_00AF2390, D_00AF2394;
  extern unsigned short g_slgFace;
  switch (D_00AEAF34) {
  case 0: {
    int i;
    for (i = 0; i < SLG_STATE_INTS; i++) ((int*)&g_slgState)[i] = 0;   /* (all of the battle's state, as ints) */
    memset(SLG_TURN, 0, sizeof(SlgTurnState));
    D_00AEAD40 = BgmGetVolume();
    g_slgSystemData = GetSystemData();
    SlgSaveCharacterVars();
    SlgLoadTables();
    SetAnimeCommandHook(SlgAnimeSoundCommand);
    /* the detail (D_00AEAF04) by the memory: up to 128 MB 0, 192 MB 1, 224 MB 2, more 3 */
    unsigned memory = GetMemoryStatus(0);
    if (memory <= 0x8000000) D_00AEAF04 = 0;
    else if (memory <= 0xc000000) D_00AEAF04 = 1;
    else D_00AEAF04 = 2 + (memory > 0xe000000);
    SlgInitStateHandlers();
    /* the actors' handlers by their field_07 (g_slgState.actorHandlers, text_004788F0's SlgRunActor calls them): 0 the Flower Division's, 3 the events' */
    g_slgState.actorHandlers[0] = (void (*)(SlgActor*, void*))SlgFlowerUnitStep;
    g_slgState.actorHandlers[1] = (void (*)(SlgActor*, void*))SlgRunUnitTypeHandler;
    g_slgState.actorHandlers[2] = (void (*)(SlgActor*, void*))SlgRunUnitTypeHandler;
    g_slgState.actorHandlers[4] = (void (*)(SlgActor*, void*))SlgRunUnitTypeHandler;
    g_slgState.actorHandlers[3] = (void (*)(SlgActor*, void*))RunEventActor;
    D_00AEAF34++;
    return 0; }
  case 1:
    SlgLoadStage(g_slgSystemData->slgStage);
    D_00AEAF34++;
    return 0;
  case 2:
    D_00AEAF00 = D_00AEADDC = 0;
    g_slgActorIndex = -1;
    g_slgActionsLeft = 2;
    g_slgModeStep = 0;
    g_slgFlags = 0xe;
    D_00AEAF20 = 1;
    g_slgState.field_53D4 = 0;
    memset(&g_slgState.eventRound, 0, 14);
    SlgClearCellActors();
    SlgClearAnimePool();
    SlgInitCommWinTables();
    SlgInitCommWin(-1, 0);
    SlgSetUpCommands(0);
    SlgCloseMapStatus();
    ResetActorDeaths();
    SlgClearBattleVars();
    D_00AF2390 = 0;
    D_00AF2394 = 0;
    if (!SlgIsNoZako()) SlgLoadEnemyAi(g_slgSystemData->slgStage);
    SlgLoadSystemSprites();
    LoadFaceOn(g_slgFace, 0xc, 0, 1);
    FreeFace();
    D_00AEAF34++;
    return 0;
  case 3:
    g_slgState.actorCount = 0;
    g_slgState.field_5362 = g_slgState.mapData->numUnits;
    g_slgInitUnit = 0;
    D_00AEAF34 = 4;
  case 4:
    /* one unit a call (g_slgInitUnit: the next of the map's units): those placed at the start */
    if ((int)g_slgInitUnit < (int)g_slgState.mapData->numUnits) {
      if (g_slgState.mapData->units[g_slgInitUnit].atStart == 1) {
        int n = SlgNewActor(&g_slgState.mapData->units[g_slgInitUnit], g_slgInitUnit);
        SlgPlaceActor(&g_slgState.actors[n], &g_slgState.mapData->units[g_slgInitUnit]);
        if (g_slgState.actors[n].side == 0) SlgApplyTrustBonus(&g_slgState.actors[n], (unsigned char)g_slgState.actors[n].character);
        SlgSumUnitValues(&g_slgState.actors[n].unit);
      }
      g_slgInitUnit++;
      DebugTrace1("Slg::InitUnit %d\n", g_slgInitUnit);
      return 0; }
    D_00AEAF34++;
    return 0;
  case 5: {
    short x, y;
    x = *(unsigned short*)&g_slgState.mapX = *(unsigned short*)&g_slgState.scrollX = g_slgState.mapData->startX;
    y = *(unsigned short*)&g_slgState.mapY = *(unsigned short*)&g_slgState.scrollY = g_slgState.mapData->startY;
    g_slgState.scrollX -= 320;
    g_slgState.scrollY -= 240;
    g_slgState.scrOffsetX = g_slgState.mapData->scrOffsetX;
    g_slgState.scrOffsetY = g_slgState.mapData->scrOffsetY;
    g_slgState.cursorX = 0;
    g_slgState.cursorY = 0;
    g_slgState.round = 0;
    g_slgState.orderPlace = *(int*)&g_slgState.actorCount + 1;   /* (read as 32 bits, as the game's code) */
    DebugTrace2("fxMapX=%d fxMapY=%d\n", x, y);
    DebugTrace2("fxScrX=%d fxScrY=%d\n", g_slgState.scrollX, g_slgState.scrollY);
    DebugTrace2("ScrOffsetX=%d ScrOffsetY=%d\n", g_slgState.scrOffsetX, g_slgState.scrOffsetY);
    func_00477160();
    StartSceneEvents(g_slgSystemData->slgStage);
    g_slgTaskOwner = (int)GeneralManeger;
    D_00AEAF34++;
    return 0; }
  case 6: {
    StartTaskWithBuffer((CGameTask*)g_slgTaskOwner, SlgMainTaskProc, "Slg::SlgMainTask");
    SlgMainState* main = (SlgMainState*)FindTask("Slg::SlgMainTask")->data;
    main->mode = 17;
    g_slgMainState = main;
    SlgSetUpScreen();
    SlgResetScroll();
    D_00AEAF34 = 0;
    DebugTrace0("SLG INIT END\n");
    return 1; }
  }
  return 0;
}

/* Loads the system sprites ("Slg::Loading System Sprite...") the first time a battle is set up. */
void SlgLoadSystemSprites(void)
{
  void SlgLoadSystemTab(void);
  int LoadIconSprites(...);
  if (D_00AEAF1C == 0) {
    DebugTrace0("Slg::Loading System Sprite...\n");
    SlgLoadSystemTab();
    LoadIconSprites();
    return;
  }
  return;
}

/* Loads the sprite sets System.Tab names ("Cursor:  name" lines; '#' a comment) into SLG_SYSTEM_SPRITES, by the
   names' ids (g_slgSystemSpriteNames). */
void SlgLoadSystemTab(void)
{
  int SlgFindName(...), LoadSpriteSet(...), SetAnimeAlpha(...);
  int line = 0;
  TextFile f;
  char file[0x100], name[0x100], path[0x100], text[0x100];
  strcpy(file, "sakura2\\");
  strcat(file, "System.Tab");
  if (f.Open((int)file)) {
    while (!f.AtEnd()) {
      f.ReadLine(text, 0x100);
      file[0] = 0; name[0] = 0;
      sscanf(text, " %s %s ", name, file);
      _strupr(file);
      ++line;
      if (name[0] != '#' && name[0] != 0) {
        int id = SlgFindName(g_slgSystemSpriteNames, name);
        if (id < 0) { DebugTrace3("%s:%d: Error: No match ID '%s'.\n", "System.Tab", line, name); break; }
        if (SLG_SYSTEM_SPRITES[id].set != 0) { DebugTrace3("%s:%d: Error: '%s' is defined multiplily.\n", "System.Tab", line, name); break; }
        strcpy(path, "sakura2\\");
        strcat(path, file);
        SLG_SYSTEM_SPRITES[id].set = LoadSpriteSet(path);
      }
    }
  } else {
    DebugTrace1("Error: Can't open %s.\n", "System.Tab");
  }
  SetAnimeAlpha(SLG_SYSTEM_SPRITES[11].set, 0, 0x80000);   /* "Shadow:", at half */
}

/* Sets the screen up for the battle: SlgSavePlaneFlags of D_00AEAD48, plane 4 cleared and the only one enabled, not
   shown yet. */
void SlgSetUpScreen(void)
{
  int SlgSavePlaneFlags(...);
  int ClearSurface(...);
  int SetPlaneEnabled(...);
  int SetPlaneShown(...);
  int SetClearBack(...);
  SlgSavePlaneFlags(&D_00AEAD48);
  ClearSurface(4, 0);
  SetPlaneEnabled(4, 0);
  SetPlaneEnabled(5, 0);
  SetPlaneEnabled(6, 0);
  SetPlaneEnabled(7, 0);
  SetPlaneEnabled(8, 0);
  SetPlaneEnabled(4, 1);
  SetPlaneShown(4, 0);
  SetClearBack(0);
  return;
}

/* "Slg::SlgMainTask": a frame of the battle: the mode's step (SlgRunFrame, unless D_00AE8EE8), the actors' frames
   (those with flags 128) and, with D_00AE8EDC 1, their places in the order; then the planes scrolled. */
void SlgMainTaskProc(CGameTask* task)
{
  void SlgRunFrame(SlgMainState* main);
  void SlgRunActor(SlgActor* actor);
  void SlgDrawOrderNumber(SlgActor* actor);
  extern int D_00AEADF8;
  SlgMainState* main = (SlgMainState*)task->data;
  GetSystemData();
  if (!D_00AEAD38) g_slgState.field_53D4 = 0x8000;
  if (D_00AE8EE8 == 0) SlgRunFrame(main);
  if (!D_00AEAD38) SlgCheckEvents();
  D_00AEAD3C = 0;
  D_00AEADF8 = 0;
  if (*(unsigned short*)&g_slgState.actorCount > 0) {
    do {
      if (g_slgState.actors[D_00AEADF8].step != 255) {
        if (g_slgState.actors[D_00AEADF8].flags & 128) SlgRunActor(&g_slgState.actors[D_00AEADF8]);
        if (*(unsigned*)&D_00AE8EDC == 1 && D_00AEADF8 >= 0) SlgDrawOrderNumber(&g_slgState.actors[D_00AEADF8]);
      }
    } while (++D_00AEADF8 < (int)SLG_ACTOR_COUNT32);
  }
  SlgScrollPlanes();
  D_00AEAF20 = 0;
}

/* The battle's frame: the cursor's cell (g_slgState.cursorCell) and point (g_slgState.cursorPoint) from g_slgState.mapX/Y; at the round's end
   (the order run through) a new round: game over when one actor is left, the dead deleted, the round counted
   (g_slgState.round, the macro's variable 72), the order made again and its first actor's turn; then the acting actor's
   mode: the player's (SlgRunPlayerMode) or the enemies' AI (AiRunTurn). */
void SlgRunFrame(SlgMainState* main)
{
  int SlgGetCursorPos(...), SlgMoveMapCursor(...), SlgPixelToCell(...), SlgSnapToCell(...), SlgDrawCursor(...), SlgDrawMousePointer(...);
  int SlgDeleteDeadActors(...), SlgMakeOrder(...), SlgRunPlayerMode(...), AiRunTurn(...);
  extern int D_00AEAF00;
  int xy[2];
  CellPos point, cell;
  if (main->mode == 13) {
    SlgGetCursorPos(xy);
    g_slgState.cursorX = xy[0] << 16;
    g_slgState.cursorY = xy[1] << 16;
  } else SlgMoveMapCursor(*(unsigned char*)&g_slgFlags & 1);
  SlgPixelToCell(&cell, (int)g_slgState.mapX, (int)g_slgState.mapY);
  *(CellPos*)&g_slgState.cursorCell = cell;
  SlgSnapToCell(&point, (int)g_slgState.mapX, (int)g_slgState.mapY);
  *(CellPos*)&g_slgState.cursorPoint = point;
  if (*(unsigned char*)&g_slgFlags & 8) {
    SlgDrawCursor();
    SlgDrawMousePointer(4);
  }
  if (g_slgState.orderPlace >= g_slgOrderCount) {
    if (g_slgState.actorCount == 1) {
      SlgStartTask((int)GeneralManeger, SlgGameOverTask, "Slg::GameOver");
      SlgEndMainTask();
    }
    SlgDeleteDeadActors();
    g_slgState.orderPlace = -1;
    ++g_slgState.round;
    MacroSetVarP(72, g_slgState.round);
    g_slgState.field_53D4 |= 1;
    g_slgState.eventRound = g_slgState.round;
    SlgMakeOrder();
    int order = SlgNextInOrder();
    if (order != -1) {
      SlgStartTurn(SLG_TURN, order);
      SlgSetMode(main, 15);
    }
  }
  if (D_00AEAF00 == 1) {
    g_slgModeStep = 0;
    SlgStartTask((int)GeneralManeger, SlgGameOverTask, "Slg::GameOver");
    SlgEndMainTask();
    return;
  }
  if (g_slgState.actors[g_slgActorIndex].step != 255) {
    if (!g_slgState.actors[g_slgActorIndex].side && !g_slgState.actors[g_slgActorIndex].field_07) {
      SlgRunPlayerMode(main);
      return;
    }
    AiRunTurn(main);
  }
}

int SlgAllMapMode(SlgMainState* main, SlgActor* actor, SlgTurnState* turn);
int SlgOptionMode(SlgMainState* main, SlgTurnState* turn);
/* A frame of the player's turn, by the battle's mode: 0 the commands' buttons (OK on a unit: its status window,
   21; the menu's button: the menu, 17), 1 the move (29 takes it back), 2 the attack and 20 the special attack
   (attackKind 0 and 1), 25 the combined attack (with g_slgComboPartner), 8, 9 and 10 the other actions, 6 looking at the
   units, 11, 12 the whole map, 13 the options, 17 the command menu, 26 to 28 the menus after a game over (unclear);
   the others: SlgRunCommonMode. Each action done counts one of the turn's two (g_slgActionsLeft) and then SlgEndAction
   picks the next mode. */
void SlgRunPlayerMode(SlgMainState* main)
{
  int SlgSetActorState(...), func_0047F630(...), SlgSetMode(...), SlgRunMapStatus(...), func_0047F640(...);
  int SlgGetCellActor(...), SlgMoveCommand(...), SlgCommandDone(...), SlgAttackCommand(...), SlgEnableMenuItem(...);
  int SlgPixelToCell(...), SlgLookMode(...), SlgKiaiCommand(...), SlgHealCommand(...), SlgDefendCommand(...);
  int SlgUnitInfoCommand(...), SlgKabauCommand(...), SlgCommWinInput(...), SlgCommandMenuMode(...), SlgGattaiCommand(...);
  int SlgRestartStageDialog(...), func_00480410(...), func_004805E0(...), SlgUndoMoveCommand(...), SlgUndoCommandDone(...);
  unsigned char SlgCommandButton(...);
  unsigned char SlgEndAction(...);
  int SlgEnterMode(char);
  extern unsigned short g_slgCommand;
  unsigned char done;
  short actor;
  int r;
  unsigned mode;
  int cell;

  g_slgState.field_535E = 0xffff;

  switch(main->mode) {

  case 0:
    r = SlgPressedInfo();
    if (r != 0) {
      actor = SlgGetCellActor(&g_slgState.cursorCell);
      if (actor != -1) {
        SlgPlaySe(0xf);
        D_00AE8804 = SlgGetCellActor(&g_slgState.cursorCell);
        SlgSetMode(main,0x15);
      }
    } else {
      r = SlgPressedMenu();
      if (r != 0) {
        SlgSetActorState(&g_slgState.actors[g_slgActorIndex],8);
        SlgScrollToActor((int)g_slgActorIndex);
        func_0047F630(0);
        SlgSetMode(main,0x11);
      } else {
        unsigned char c = SlgCommandButton();
        if (c == 0xff) main->mode = 0;
        else main->mode = c;
        SlgEnterMode(main->mode);
        if (main->mode != 0) {
          g_slgState.field_53D4 = g_slgState.field_53D4 | 2;
          g_slgState.field_53D8 = main->mode;
          func_0047F640();
          g_slgModeStep = 0;
        }
      }
    }
    SlgRunMapStatus(main->mode);
    goto finish; /* not `break`: same place, but case 1's identical tail then merges into case 0xb's, as in the game */

  case 1:
    if ((g_slgActionsDone & 2) != 0) {
      SlgSetMode(main,0x11);
    }
    r = SlgMoveCommand(main,&g_slgState.actors[g_slgActorIndex],SLG_TURN);
    if (r == 0) {
      SlgCommandDone(6);
      func_0047F630(0);
      g_slgActionsLeft = g_slgActionsLeft - 1;
      g_slgActionsDone = g_slgActionsDone | 2;
      g_slgModeStep = 0;
      main->mode = SlgEndAction(SLG_TURN);
      break;
    }
    if (r == 2) {
      func_0047F630(0);
      SlgSetMode(main,0x11);
      goto finish;
    }
    SlgRunMapStatus(main->mode); break;
  case 0x1d:
    r = SlgUndoMoveCommand(main,&g_slgState.actors[g_slgActorIndex],SLG_TURN);
    if (r == 0) {
      SlgUndoCommandDone(6);
      func_0047F630(0);
      g_slgActionsLeft = g_slgActionsLeft + 1;
      g_slgActionsDone = g_slgActionsDone & 0xfd;
      SlgSetMode(main,0x11);
      break;
    }
    goto update_state;
  case 2:
    actor = g_slgActorIndex;
    if (g_slgModeStep == 0) {
      g_slgAttackKind = 0;
      g_slgState.actors[g_slgActorIndex].unit.attackKind = 0;
    }
    D_00AE8EF4 = 1;
    r = SlgAttackCommand(main,&g_slgState.actors[actor],SLG_TURN);
    if (r == 0) {
      D_00AE8EF4 = 0;
      SlgCommandDone(9);
      if (g_slgState.actors[g_slgActorIndex].unit.attackKind == 1) {
        SlgEnableMenuItem(2,2);
      }
      done = g_slgActionsDone | 4;
      g_slgModeStep = 0;
      g_slgActionsLeft--;
      g_slgActionsDone = done;
      g_slgCommand = 0;
      main->mode = SlgEndAction(SLG_TURN);
      goto finish;
    }
    if(r==2) {
      D_00AE8EF4 = 0;
      func_0047F630(0);
      SlgSetMode(main, 0x11);
      break;
    }
    if(r==1 && (g_slgState.actors[g_slgActorIndex].state==0 || g_slgState.actors[g_slgActorIndex].state==8))
      SlgRunMapStatus(main->mode);
    break;

  case 0x14:
    actor = g_slgActorIndex;
    if (g_slgModeStep == 0) {
      g_slgAttackKind = 1;
      g_slgState.actors[g_slgActorIndex].unit.attackKind = 1;
    }
    D_00AE8EF4 = 1;
    r = SlgAttackCommand(main,&g_slgState.actors[actor],SLG_TURN);
    if (r == 0) {
D_00AE8EF4 = 0;
    goto finish_attack;
    } else {
      if (r == 2) {
        D_00AE8EF4 = 0;
        func_0047F630(0);
        SlgSetMode(main,0x11);
      }
      if ((g_slgState.actors[g_slgActorIndex].state == 0) ||
         (g_slgState.actors[g_slgActorIndex].state == 8)) {
        SlgRunMapStatus(main->mode);
      }
      break;

    }

  case 0xe:
    r = SlgKabauCommand(&g_slgState.actors[g_slgActorIndex],SLG_TURN);
    if (r == 0) {
      g_slgModeStep = 0;
      main->mode = SlgEndAction(SLG_TURN);
    }
    else if (r == 2) {
      func_0047F630(0);
      SlgSetMode(main,0x11);
    }
    if (g_slgModeStep == 1) {
      SlgRunMapStatus(main->mode);
    }
    break;

  case 9:
    r = SlgHealCommand(main,&g_slgState.actors[g_slgActorIndex],SLG_TURN);
    if (r == 0) {
      SlgCommandDone(0x11);
      g_slgModeStep = 0;
      g_slgActionsLeft--;
      g_slgActionsDone |= 8;
      g_slgCommand = 0;
      main->mode = SlgEndAction(SLG_TURN);
    }
    else if (r == 2) {
      func_0047F630(0);
      SlgSetMode(main,0x11);
    }
    if (g_slgModeStep < 5) {
      SlgRunMapStatus(main->mode);
    }
    break;

  case 10:
    r = SlgDefendCommand(main,&g_slgState.actors[g_slgActorIndex],SLG_TURN);
    if (r == 0) {
      SlgCommandDone(0x11);
      g_slgModeStep = 0;
      g_slgActionsLeft--;
      g_slgActionsDone |= 8;
      g_slgCommand = 0;
      main->mode = SlgEndAction(SLG_TURN);
      break;
    }
    if (r == 2) {
      func_0047F630(0);
      SlgSetMode(main,0x11);
    }
    goto finish;

  case 8:
    r = SlgKiaiCommand(main,&g_slgState.actors[g_slgActorIndex],SLG_TURN);
    if (r == 0) {
      SlgCommandDone(0x11);
      if (g_slgState.actors[g_slgActorIndex].unit.kiai ==
          g_slgState.actors[g_slgActorIndex].unit.maxKiai) {
        SlgEnableMenuItem(1,0);
      }
      done = g_slgActionsDone | 8;
      g_slgModeStep = 0;
      g_slgActionsLeft--;
      g_slgActionsDone = done;
      g_slgCommand = 0;
      main->mode = SlgEndAction(SLG_TURN);
      break;
    }
    if (r == 2) {
      func_0047F630(0);
      SlgSetMode(main,0x11);
    }
    break;

  case 0xb:
    r = SlgUnitInfoCommand(SLG_TURN);
    if (r == 0) {
      SlgScrollToActor((int)g_slgActorIndex);
      g_slgModeStep = 0;
      main->mode = SlgEndAction(SLG_TURN);
      goto update_state;
    }
    if (r == 2) {
      func_0047F630(0);
      SlgScrollToActor((int)g_slgActorIndex);
      SlgSetMode(main,0x11);
    }
update_state:
    SlgRunMapStatus(main->mode); break;

  case 0x11:
    SlgCommWinInput(0);
    mode = SlgCommandMenuMode(SLG_TURN);
    main->mode = (char)mode;
    SlgEnterMode(mode);
    if (main->mode != 0x11) {
      g_slgState.field_53D4 = g_slgState.field_53D4 | 2;
      g_slgState.field_53D8 = main->mode;
      func_0047F640();
      g_slgModeStep = 0;
    }
    break;

  case 6:
    SlgPixelToCell(&cell,(int)g_slgState.mapX,(int)g_slgState.mapY);
    r = SlgLookMode(main,&cell);
    if (r == 0) {
      func_0047F630((unsigned int)g_slgCommand);
      SlgSetMode(main,0x11);
    }
    SlgRunMapStatus(main->mode);
    break;

  case 7:
    if (g_slgState.actors[g_slgActorIndex].state == 8) {
      SlgSetMode(main,0);
    }
    SlgRunMapStatus(main->mode);
    break;

  case 0xc:
    r = SlgAllMapMode(main,&g_slgState.actors[g_slgActorIndex],SLG_TURN);
    if(r!=2) break; goto reset_state;

  case 0xd:
    r = SlgOptionMode(main,SLG_TURN);
    if (r != 0) break;
    mode = 0;
    SlgSetMode(main,mode); break;

  case 0x13:
    g_slgActionsLeft = 0;
    SlgSetMode(main,SlgEndAction(SLG_TURN)&255);
    break;

  case 0x15:
    D_00AE8EF4 = 1;
    r = SlgUnitInfoCommand(SLG_TURN);
    if (r != 1) {
      SlgScrollToActor((int)g_slgActorIndex);
      SlgSetMode(main,0);
      D_00AE8EF4 = 0;
    }
    break;

  case 0x19:
    r = SlgGattaiCommand(SLG_TURN,&g_slgState.actors[g_slgComboPartner]);
    if (r == 0) {
finish_attack:
    SlgCommandDone(9);
    SlgEnableMenuItem(2,2);
    g_slgModeStep = 0;
    g_slgActionsLeft--;
    g_slgActionsDone |=4;
    g_slgCommand = 0;
    main->mode = SlgEndAction(SLG_TURN);
    goto finish;
    } else {
      if (r == 2) {
        func_0047F630(0);
        SlgSetMode(main,0x11);
      }
      if (g_slgModeStep < 4) {
        SlgRunMapStatus(main->mode);
      }
      break;

    }

  case 0x1a:
    r = SlgRestartStageDialog(SLG_TURN);
    if (r != 2) {
      if (r == 0) {
        SlgRestartStage();
      }
      break;
    }
    SlgSetMode(main,0x11); break;

  case 0x1b:
    r = func_00480410(SLG_TURN);
    if (r != 2) break; goto reset_state;
    break;

  case 0x1c:
    r=func_004805E0(SLG_TURN);
    if(r==2) SlgSetMode(main,0xd);
    else if(r==0) SlgSetMode(main,0x1a);
    else if(r==3) {
reset_state:
      SlgSetMode(main,0x11);
    }
    break;

  case 0x12:

  case 0x18:
    SlgSetMode(main,0x11); break;

  case 0x17:
    break;
  default:
    SlgRunCommonMode(main);
    return;

  }
finish:
  if (D_00AEAD38 != 0) {
    return;
  }
  SlgCheckEvents();
  return;
}

/* Mode 13: the option menu (OptionOpen under the main task), the actors held (flags 8) while it is open. 0 once
   it is closed. */
int SlgOptionMode(SlgMainState* main, SlgTurnState* turn)
{
  int SlgShowPlaneMode(...), OptionSetFlags(...), OptionOpen(...), SlgCursorToMouse(...), SlgDrawMousePointer(...), OptionIsClosed(...);
  short i;
  int count;
  switch (turn->step) {
  case 0:
    SlgEndMapStatus();
    /* (the count re-read as 32 bits after each actor, as the game's code) */
    i = 0;
    if (*(unsigned short*)&(*(volatile int*)&g_slgState.actorCount) > 0)
      do { g_slgState.actors[i].flags |= 8; ++i; } while ((count = *(volatile int*)&g_slgState.actorCount, i < (count & 0xffff)));
    turn->flags &= 0xfff7;
    SlgShowPlaneMode(8, 1);
    OptionSetFlags(0x110);
    OptionOpen(g_slgMainState);
    turn->step = 1;
    break;
  case 1:
    SlgCursorToMouse();
    SlgDrawMousePointer(2);
    if (OptionIsClosed()) {
      SlgShowPlaneMode(8, 0);
      i = 0;
      if ((unsigned short)*(volatile int*)&g_slgState.actorCount > 0)
        do { g_slgState.actors[i].flags &= ~8; ++i; } while ((count = *(volatile int*)&g_slgState.actorCount, i < (count & 0xffff)));
      turn->flags = (turn->flags & 0xfffe) | 10;
      return 0;
    }
  }
  return 1;
}

/* Mode 12: the whole map (SlgAllMap, D_00AEADF4) with the units' marks and one unit's status window; left and right
   (SlgPressedNext, SlgPressedPrev) go to the next or the previous unit shown on it (flags 0x1000), cancel closes it
   after 4 frames. 1 while it is open, 2 once closed. */
int SlgAllMapMode(SlgMainState* main, SlgActor* actor, SlgTurnState* turn)
{
  int GetGameTime(...), SlgAlloc(...), SlgOpenStatusWindow(...), SlgFxMul(...), SlgSetActorsFlag8(...);
  int SlgPressedNext(...), SlgPressedPrev(...), SlgFreeFace(...), SlgDrawWindowSprite(...), SlgDrawAllMapImage(...);
  int SlgClearActorsFlag8(...), SlgFree(...);
  void func_00470250(); void SlgDrawAllMapPointer();
  extern short D_00AEADF2;
  int result;
  int now = GetGameTime();
  int frames = (now >= D_00AEADEC ? now - D_00AEADEC : now - D_00AEADEC) * 60 / 1000;
  switch (turn->step) {
  case 0:
    turn->flags = (turn->flags & 0xfff7) | 1;
    D_00AEADF4 = (SlgAllMap*)SlgAlloc(28);
    if (!D_00AEADF4) for (;;) {}
    func_00470250();
    SlgEndMapStatus();
    SlgOpenStatusWindow(&g_slgState.actors[g_slgActorIndex]);
    D_00AEADF4->actor = g_slgActorIndex;
    D_00AEADF4->x = 0;
    D_00AEADF4->y = 48;
    D_00AEADF4->scale = 0x2c00;
    /* the map centred in the 352 pixels' square (0xB00000: 176 in 16.16) */
    result = SlgFxMul((unsigned int)g_slgState.mapData->width << 16, 0x2c00);
    result = 0xB00000 - result / 2;
    D_00AEADF4->mapX = (short)(result >> 16) + D_00AEADF4->x + 16;
    result = SlgFxMul((unsigned int)g_slgState.mapData->height << 16, 0x2c00);
    result = 0xB00000 - result / 2;
    D_00AEADF4->mapY = (short)(result >> 16) + D_00AEADF4->y + 16;
    SlgSetActorsFlag8();
    D_00AEADF2 = 4;
    D_00AEADEC = now;
    turn->step = 1;
    result = 1;
    break;
  case 1:
    if (D_00AEADF2 <= frames) { turn->step = 2; result = 1; break; }
    result = 1;
    break;
  case 2:
    if (SlgPressedCancel()) {
      turn->flags = (turn->flags & 0xfffe) | 8;
      D_00AEADF2 = 4;
      D_00AEADEC = now;
      turn->step = 3;
      result = 1;
      break;
    }
    if (SlgPressedNext()) {
      do {
        ++D_00AEADF4->actor;
        if ((int)D_00AEADF4->actor >= (int)(unsigned short)*(int*)&g_slgState.actorCount) D_00AEADF4->actor = 0;
      } while (!(g_slgState.actors[D_00AEADF4->actor].flags & 4096) || g_slgState.actors[D_00AEADF4->actor].step == 255);
      SlgFreeFace();
      SlgOpenStatusWindow(&g_slgState.actors[D_00AEADF4->actor]);
    } else if (SlgPressedPrev()) {
      do {
        --D_00AEADF4->actor;
        if (D_00AEADF4->actor < 0) D_00AEADF4->actor = *(int*)&g_slgState.actorCount - 1;
      } while (!(g_slgState.actors[D_00AEADF4->actor].flags & 4096) || g_slgState.actors[D_00AEADF4->actor].step == 255);
      SlgFreeFace();
      SlgOpenStatusWindow(&g_slgState.actors[D_00AEADF4->actor]);
    }
  default:
    SlgDrawWindowSprite(19, 12, (int)D_00AEADF4->x, (int)D_00AEADF4->y);
    SlgDrawAllMapImage((int)D_00AEADF4->mapX, (int)D_00AEADF4->mapY);
    SlgDrawAllMapMarks(D_00AEADF4->mapX, D_00AEADF4->mapY - 28);
    SlgDrawAllMapPointer();
    D_00AEADF4->frames = frames;
    result = 1;
    break;
  case 3:
    turn->step = 4;
    result = 1;
    break;
  case 4:
    if (D_00AEADF2 <= frames) {
      SlgClearActorsFlag8();
      SlgFree(D_00AEADF4);
      SlgEndMapStatus();
      result = 2;
      break;
    }
    result = 1;
  }
  return result;
}

void func_00470250(void) {
}

/* Draws the whole map's pointer to the shown unit: its mark (13 the player's, 14 side 3's, 15 the others'), a line
   from it to the unit's status window and the window (SlgDrawSmallStatus) at the right, at the unit's height. */
void SlgDrawAllMapPointer()
{
  void SlgAllMapPos(short* out, SlgActor* actor);
  int SlgDrawWindowSprite(...), SlgFxMul(...), SlgPutPolygon(...), SlgDrawSmallStatus(...);
  short pos[2], offset[2];
  SlgPolygon line;
  SlgAllMapPos(offset, &g_slgState.actors[D_00AEADF4->actor]);
  short x = D_00AEADF4->mapX + offset[0] + 10;
  short y = D_00AEADF4->mapY + offset[1] + 8;
  char side = g_slgState.actors[D_00AEADF4->actor].side;
  int mark;
  if (!side) mark = 13;
  else mark = side == 3 ? 14 : 15;
  SlgDrawWindowSprite(19, mark, x - 58, y - 28);
  pos[0] = 128;
  pos[1] = SlgFxMul(g_slgState.actors[D_00AEADF4->actor].y, 0x2100) >> 16;
  pos[0] += 320;
  line.pos.x = -320 << 16;
  line.pos.y = -240 << 16;
  line.color = 0xffff;
  line.corners[0].x = x;
  line.corners[0].y = y;
  line.corners[1].x = pos[0] + 16;
  line.corners[1].y = pos[1] + 12;
  line.corners[2].x = pos[0] + 16;
  line.corners[2].y = line.corners[1].y + 1;
  line.corners[3].x = x;
  line.corners[3].y = y + 1;
  line.z = (short)0xfbb4;
  SlgPutPolygon(0, &line, 4);
  SlgDrawSmallStatus(pos, &g_slgState.actors[D_00AEADF4->actor], 1);
}

extern char D_00AEAF0C;

/* An actor's place on the whole map, from the map's top left (its height lifts it). */
void SlgAllMapPos(short* out, SlgActor* actor)
{
  int SlgFxMul(...);
  out[0] = SlgFxMul(actor->x, D_00AEADF4->scale) >> 16;
  out[1] = SlgFxMul(actor->y - actor->height, D_00AEADF4->scale) >> 16;
}

/* Draws the units' marks on the whole map at (x, y), in the order's order: those shown on it (flags 0x1000) and in
   play; the player's, sides 1 and 2, the others', each blinking through 4 pictures. */
void SlgDrawAllMapMarks(short x, short y)
{
  int SlgFxMul(...), SlgDrawWindowSprite(...);
  int scale = D_00AEADF4->scale;
  for (short i = 0; i < g_slgOrderCount; ++i) {
    SlgActor* a = &g_slgState.actors[SLG_ORDER[i].actor];
    if (a->flags & 0x1000) {
      int mx = SlgFxMul(a->x, scale);
      int my = SlgFxMul(a->y - a->height, scale);
      if (a->step != 255) {
        char side = a->side;
        if (side == 0) SlgDrawWindowSprite(19, (D_00AEADF4->frames / 8) & 3, (short)(mx >> 16) + x, (short)(my >> 16) + y + 24);
        else if ((side == 2) | (side == 1)) SlgDrawWindowSprite(19, ((D_00AEADF4->frames / 8) & 3) + 8, (short)(mx >> 16) + x, (short)(my >> 16) + y + 24);
        else SlgDrawWindowSprite(19, ((D_00AEADF4->frames / 8) & 3) + 4, (short)(mx >> 16) + x, (short)(my >> 16) + y + 24);
      }
    }
  }
}

/* The whole map's "next unit": OK, or the buttons 5 or 8. */
int SlgPressedNext()
{
  if (IsButtonPressed(0) == 0) {
    if (IsButtonPressed(5) == 0) {
      if (IsButtonPressed(8) == 0) return 0;
    }
  }
  return 1;
}

/* Its "previous unit": the buttons 6 or 7. */
int SlgPressedPrev(void)
{
  if (IsButtonPressed(6) == 0) {
    if (IsButtonPressed(7) == 0) {
      return 0;
    }
  }
  return 1;
}

/* Mode 6: looking at the units: the info window (SlgZoomStatusWindow, its state g_slgInfoState) of the unit on the cursor's
   cell (g_slgLookActor: the one shown, -1 none), at the screen's side away from it. 0 once cancelled. */
int SlgLookMode(SlgMainState* main, unsigned int cell)
{
  unsigned short SlgGetCellActor(...);
  int func_00475AE0(...), SlgMapPointToScreen(...);
  short SlgZoomStatusWindow(void*, void*, short);
  int pos[2];
  switch (g_slgModeStep) {
  case 0: {
    unsigned int id = SlgGetCellActor(cell) & 65535;
    if (id != 65535 && g_slgLookActor != id) {
      g_slgLookActor = id;
      func_00475AE0(&g_slgState.actors[id]);
      g_slgInfoState = 0;
      g_slgModeStep = 1;
      break;
    }
    if (SlgPressedOk() || func_0046D990()) {
      SlgScrollToActor((int)g_slgActorIndex);
      g_slgModeStep = 3;
      return 1;
    }
    if (SlgPressedCancel()) {
      g_slgInfoState = 3;
      g_slgModeStep = 4;
      return 1;
    }
    break; }
  case 1:
    g_slgModeStep = 2;
    return 1;
  case 2: {
    unsigned int id = SlgGetCellActor(cell);
    if (id == 65535) {
      g_slgLookActor = id;
      g_slgInfoState = 3;
      g_slgModeStep = 0;
      return 1;
    }
    if (id != g_slgLookActor) {
      g_slgLookActor = 65535;
      g_slgModeStep = 0;
      return 1;
    }
    if (SlgPressedCancel()) {
      g_slgModeStep = 4;
      return 1;
    }
    SlgMapPointToScreen(pos, &g_slgState.actors[id].x);
    SlgCell& place = *(SlgCell*)&cell;   /* (the parameter's slot reused for the window's place, as the game's code does) */
    place.x = 0;
    if (pos[0] <= 0) place.x = 320;
    place.y = 0;
    SlgZoomStatusWindow(&g_slgState.actors[id], &place, 2);
    return 1; }
  case 3:
    if (SlgScrollStep(&g_slgState)) {
      g_slgModeStep = 0;
      return 1;
    }
    break;
  case 4:
    g_slgLookActor = 65535;
    return 0;
  case 6:
    g_slgInfoState = SlgZoomStatusWindow(0, &cell, g_slgInfoState);
    if (g_slgInfoState == 5) g_slgModeStep = 0;
    break;
  }
  return 1;
}

/* The command buttons: the mode each starts, or -1: 10 the attack (2), 9 the move (1; 29 to take a move back),
   13 the whole map (12), 14 (18), 11 (10) and 12 (8) when SlgIsCommandEnabled/SlgIsSubMenu2ItemEnabled allow them (unclear). */
char SlgCommandButton()
{
  int SlgIsCommandEnabled(...), SlgIsSubMenu2ItemEnabled(...);
  if (IsButtonPressed(10)) { if (SlgIsCommandEnabled(8)) return 2; }
  else if (IsButtonPressed(9)) { if (SlgIsCommandEnabled(5)) return (g_slgActionsDone & 2) ? (char)29 : (char)1; }
  else if (IsButtonPressed(13)) return 12;
  else if (IsButtonPressed(14)) return 18;
  else if (IsButtonPressed(11)) { if (SlgIsCommandEnabled(16) && SlgIsSubMenu2ItemEnabled(1)) return 10; }
  else if (IsButtonPressed(12)) { if (SlgIsCommandEnabled(16) && SlgIsSubMenu2ItemEnabled(2)) return 8; }
  return -1;
}

int SlgCommWinStep(int, SlgActor*, int);
/* Mode 17: the command menu (SlgCommWinStep, its state g_slgMenuState): opens it, waits for a choice (SlgCommandMenuChoice),
   closes it and answers the chosen mode (17 while none). */
char SlgCommandMenuMode(SlgTurnState* turn)
{
  char SlgCommandMenuChoice();
  switch (turn->step) {
  case 0:
    turn->flags = (turn->flags & 0xfffe) | 8;
    SlgScrollToActor(g_slgActorIndex);
    turn->step = 1;
    break;
  case 1:
    if (SlgScrollStep(&g_slgState)) {
      g_slgFlags |= 1;
      g_slgMenuState = 0;
      turn->step += 1;
    }
    break;
  case 2:
    SlgScrollStep(&g_slgState);
    g_slgMenuState = SlgCommWinStep(0, &g_slgState.actors[g_slgActorIndex], g_slgMenuState);
    if (g_slgMenuState == 2)
      turn->step = 3;
    break;
  case 3:
    g_slgMenuState = SlgCommWinStep(0, &g_slgState.actors[g_slgActorIndex], g_slgMenuState);
    D_00AEAF0C = SlgCommandMenuChoice();
    if (D_00AEAF0C != 0x11) {
      g_slgMenuState = 3;
      turn->step = 4;
    }
    break;
  case 4:
    g_slgMenuState = SlgCommWinStep(0, &g_slgState.actors[g_slgActorIndex], g_slgMenuState);
    if (g_slgMenuState == 5) {
      g_slgFlags &= 0xfffe;
      return D_00AEAF0C;
    }
    break;
  }
  return 0x11;
}

/* The command menu's choice: button 4 (28), OK on the menu's entry (SlgGetCommWinChoice: its row and column, the mode in
   SLG_COMMANDS), cancel (0), a command button (SlgCommandButton); 17: none yet. */
char SlgCommandMenuChoice()
{
  int SlgCommandButton(...), SlgGetCommWinChoice(...), SlgCommandAt(...);
  struct { unsigned char row, column; } choice;
  if (IsButtonPressed(4)) return 28;
  if (!SlgPressedOk() && !func_0046D990()) {
    if (SlgPressedCancel()) return 0;
    char c = SlgCommandButton();
    if (c == -1) return 17;
    return c;
  }
  SlgGetCommWinChoice(&choice, 0);
  if ((char)choice.row == -1) return 17;
  return SlgCommandAt(choice.row, choice.column);
}

/* The mode of the command menu's entry (row, column); the move (1) is 29 (taking it back) once moved. */
char SlgCommandAt(int row, int column)
{
  int mode = 0;
  mode = SLG_COMMANDS[row][column];
  if (mode == 1 && (g_slgActionsDone & 2) != 0) {
    mode = 0x1d;
  }
  return (char)mode;
}

/* Makes the action order: the actors that act (flags 0x100), each with its key (255 less its unit.field_08[2] and
   its trust), sorted (SlgSortOrder). */
void SlgMakeOrder()
{
  extern char D_00AEAE02;
  int SlgGetTrustLevel(...);
  void SlgSortOrder(unsigned short);
  int i = 0;
  *(unsigned short*)&g_slgOrderCount = 0;
  if (*(unsigned short*)&g_slgState.actorCount > 0) {
    short* key = (short*)&D_00AEAE02;   /* (SLG_ORDER[0].key, through the game's own name for it) */
    SlgActor* a = g_slgState.actors;
    do {
      if (a->flags & 256) {
        key[-1] = a->index;
        *key = 255 - a->unit.field_08[2] - SlgGetTrustLevel(a);
        ++*(unsigned short*)&g_slgOrderCount;
        key += 2;
      }
      ++i;
      ++a;
    } while (i < (*(int*)&*(unsigned short*)&g_slgState.actorCount & 0xffff));
  }
  SlgSortOrder(*(unsigned short*)&g_slgOrderCount);
}

/* Sorts the first n entries of the action order by their keys (a bubble sort from the end). */
void SlgSortOrder(unsigned short n)
{
  extern char D_00AEADFC;
  unsigned short i = 0;
  if (n - 1 > 0) {
    unsigned short j = n - 1;
    do {
      if (j > i) {
        /* (SLG_ORDER[j - 1], through the int before it, D_00AEADFC, as the game's code addresses it) */
        SlgOrderEntry* p = (SlgOrderEntry*)(&D_00AEADFC + 4 * (unsigned)j);
        int count = (unsigned)j - (unsigned)i;
        do {
          if (p[0].key > p[1].key) {
            SlgOrderEntry* q = p + 1;
            SlgOrderEntry t = *p;
            *p = *q;
            *q = t;
          }
          --p;
        } while (--count);
      }
      ++i;
    } while ((int)(unsigned)i < n - 1);
  }
}

/* Draws an actor's place in the action order over it (D_0051DE08's format), for those that act. */
void SlgDrawOrderNumber(SlgActor* actor)
{
  int GetFont24(void);
  int DrawSurfaceText(...);
  extern char D_0051DE08;
  char text[16];
  if (actor->flags & 256) {
    int order = SlgActorOrder(actor);
    short x = (actor->x >> 16) - g_slgState.scrollX;
    short y = (actor->y >> 16) - (actor->height >> 16) - g_slgState.scrollY;
    wsprintfA(text, &D_0051DE08, order);
    DrawSurfaceText(text, (int)x, y + 24, 1, 4, GetFont24());
  }
}

/* A battle's MapNN.bin (big-endian): where its two layers of cells (88 rows of 22) are, from the file's start. */
struct SlgMapBin {
    unsigned char pad_00[0x50];
    int layer1;                 /* +0x50 g_slgState.mapCells */
    int pad_54;
    int layer2;                 /* +0x58 SLG_MAP_CELLS2 */
};

/* Loads stage n's files ("StageSetup"): its map data (MapNN.DAT: g_slgState.mapData), its faces' table (FaceNN.DAT:
   g_slgState.faces) and their conversions (HenkanNN.DAT: D_00AEAF18), its map tabs and its cells (MapNN.bin: the two
   layers, big-endian, into g_slgState.mapCells and SLG_MAP_CELLS2), and its text (MacroLoadMinigameText). */
void SlgLoadStage(int stage)
{
  extern int D_00AEAF18;
  int FileOpenReadEx(...), FileRead(...), FileClose(...), FileGetSize(...), ByteSwap32(...);
  int SlgLoadStageMapTab(...);
  char path[256];
  DebugTrace1("StageSetup StageNo=%d\n", stage);
  if (g_slgState.mapData) ::operator delete(g_slgState.mapData);
  g_slgState.mapData = (SlgMapData*)::operator new(sizeof(SlgMapData));
  int n = stage + 1;
  wsprintfA(path, "%sMap%02d\\Map%02d.DAT", "sakura2\\Map\\", n, n);
  int h = FileOpenReadEx(path, 1);
  if (h != -1) {
    FileRead(h, g_slgState.mapData, sizeof(SlgMapData));
    FileClose(h);
    SlgMapData* map = g_slgState.mapData;
    DebugTrace2("SLW=%d SLH=%d ", map->width, map->height);
    DebugTrace2("SOX=%d SOY=%d ", map->scrOffsetX, map->scrOffsetY);
    DebugTrace2("SSX=%d SSY=%d\n", map->startX, map->startY);
    DebugTrace4("MapPri=%d %d %d %d ", map->mapPri[0], map->mapPri[1], map->mapPri[2], map->mapPri[3]);
    DebugTrace1("NumUnit=%d\n", map->numUnits);
  } else DebugTrace1("Can't open Stage Table data (%s)!! (FATAL)\n", path);
  if (g_slgState.faces) ::operator delete(g_slgState.faces);
  g_slgState.faces = (unsigned char*)::operator new(0x180);
  wsprintfA(path, "%sMap%02d\\Face%02d.DAT", "sakura2\\Map\\", n, n);
  h = FileOpenReadEx(path, 1);
  if (h != -1) {
    FileRead(h, g_slgState.faces, 0x180);
    FileClose(h);
  } else DebugTrace1("Can't open Face Table data (%s)!! (FATAL)\n", path);
  if (D_00AEAF18) ::operator delete((void*)D_00AEAF18);
  D_00AEAF18 = (int)::operator new(0x208);
  wsprintfA(path, "%sMap%02d\\Henkan%02d.DAT", "sakura2\\Map\\", n, n);
  h = FileOpenReadEx(path, 1);
  if (h != -1) {
    FileRead(h, D_00AEAF18, 0x208);
    FileClose(h);
  } else DebugTrace1("Can't open Face Henkan Table data (%s)!! (FATAL)\n", path);
  wsprintfA(path, "%sMap%02d\\Map%02d.bin", "sakura2\\Map\\", n, n);
  h = FileOpenReadEx(path, 1);
  if (h != -1) {
    int size = FileGetSize(h);
    char* file = (char*)::operator new(size);
    FileRead(h, file, size);
    FileClose(h);
    SlgLoadStageMapTab(stage);
    int* src = (int*)(ByteSwap32(((SlgMapBin*)file)->layer1) + (int)file);
    int row, i;
    for (row = 0; row < 88; row++) for (i = 0; i < 22; i++) g_slgState.mapCells[row][i] = ByteSwap32(*src++);
    src = (int*)(ByteSwap32(((SlgMapBin*)file)->layer2) + (int)file);
    for (row = 0; row < 88; row++) for (i = 0; i < 22; i++) SLG_MAP_CELLS2[row][i] = ByteSwap32(*src++);
    ::operator delete((void*)file);
  } else {
    DebugTrace1("Can't open Map Data (%s)!! (FATAL) \n", path);
  }
  MacroLoadMinigameText(n);
}

/* Loads stage n's map tabs. */
void SlgLoadStageMapTab(int stage)
{
  int SlgLoadMapTab(...);
  SlgLoadMapTab(stage);
}

void SlgFreeEnemyAi();
/* Loads the enemies' AI data of stage `stage`: what they think (EnThkNN.DAT: g_aiCommands), the conditions (EnCndNN.DAT:
   g_aiConditions) and the think change table (EnTabNN.DAT: g_aiChangeTable); the points of the records that have them are
   doubled (the Saturn's map coordinates to this version's). */
void SlgLoadEnemyAi(int stage)
{
  int FileOpenReadEx(...), FileRead(...), FileClose(...);
  unsigned int FileGetSize(...);
  char path[256];
  SlgFreeEnemyAi();
  int n = stage + 1;
  wsprintfA(path, "%sMap%02d\\EnThk%02d.DAT", "sakura2\\Map\\", n, n);
  {
    int h = FileOpenReadEx(path, 1);
    if (h != -1) {
      unsigned int size = FileGetSize(h);
      g_aiCommands = (SlgEnemyRecord*)::operator new(size);
      FileRead(h, g_aiCommands, size);
      FileClose(h);
      int count = size / 20;
      if (count > 0) {
        int r = 0;
        do {
          switch (g_aiCommands[r].type) {
          case 0: case 2: case 6:
            int j = 0;
            do {
              g_aiCommands[r].points[j].x *= 2;
              g_aiCommands[r].points[j].y *= 2;
              ++j;
            } while (j < 4);
            break;
          }
          ++r;
        } while (--count);
      }
    } else DebugTrace1("Can't open enemy think data (%s)!\n", path);
  }
  wsprintfA(path, "%sMap%02d\\EnCnd%02d.DAT", "sakura2\\Map\\", n, n);
  {
    int h = FileOpenReadEx(path, 1);
    if (h != -1) {
      unsigned int size = FileGetSize(h);
      g_aiConditions = (SlgEnemyRecord*)::operator new(size);
      FileRead(h, g_aiConditions, size);
      FileClose(h);
      int count = size / 20;
      if (count > 0) {
        int r = 0;
        do {
          if (g_aiConditions[r].kind >= 12 && g_aiConditions[r].kind <= 13) {
            int j = 0;
            do {
              g_aiConditions[r].points[j].x *= 2;
              g_aiConditions[r].points[j].y *= 2;
              ++j;
            } while (j < 4);
          }
          ++r;
        } while (--count);
      }
    } else DebugTrace1("Can't open enemy jouken data (%s)!\n", path);
  }
  wsprintfA(path, "%sMap%02d\\EnTab%02d.DAT", "sakura2\\Map\\", n, n);
  {
    int h = FileOpenReadEx(path, 1);
    if (h != -1) {
      unsigned int size = FileGetSize(h);
      g_aiChangeTable = ::operator new(size);
      FileRead(h, g_aiChangeTable, size);
      FileClose(h);
    } else DebugTrace1("Can't open enemy think change table (%s)!\n", path);
  }
}

/* Frees the enemies' AI data. */
void SlgFreeEnemyAi(void)
{
  if (g_aiCommands != 0) {
    ::operator delete(g_aiCommands);
    g_aiCommands = 0;
  }
  if (g_aiConditions != 0) {
    ::operator delete(g_aiConditions);
    g_aiConditions = 0;
  }
  if (g_aiChangeTable != 0) {
    ::operator delete(g_aiChangeTable);
    g_aiChangeTable = 0;
  }
  return;
}

/* The battle's end: frees what it loaded and stops what it started (the system sprites only when leaving the
   battle, D_00AEAF1C 0). */
void __stdcall SlgFreeBattle()
{
  void SlgStopSystemSprites(); void SlgFreeSystemSprites(); void SlgStopBgmResetVolume();
  int SlgEndEvents(...), SlgFreeAllActorAnimes(...), EndAllHandles(...), FreeSprBuffers(...), SlgFreePlanes(...);
  int SlgFreeTables(...), SlgFadeFromBlack(...), SlgRestorePlaneFlags(...);
  SlgEndEvents();
  SlgFreeAllActorAnimes();
  SlgStopSystemSprites();
  SlgFreeSystemSprites();
  EndAllHandles();
  FreeSprBuffers();
  SlgFreePlanes();
  SlgFreeEnemyAi();
  SlgFreeTables();
  SlgFadeFromBlack(32);
  SlgRestorePlaneFlags(&D_00AEAD48);
  SlgStopBgmResetVolume();
}

/* Frees the system sprites ("Slg::Delete System Sprite..."), when leaving the battle. */
void SlgFreeSystemSprites()
{
  int FreeIconSprites(...), ReleaseSpriteSet(...);
  if (!D_00AEAF1C) {
    DebugTrace0("Slg::Delete System Sprite...\n");
    FreeIconSprites();
    SlgSystemSprite* sprite = SLG_SYSTEM_SPRITES;
    do {
      if (sprite->set) ReleaseSpriteSet(&sprite->set);
      ++sprite;
    } while ((int)sprite < (int)&SLG_SYSTEM_SPRITES[23]);
  }
}

/* Stops the system sprites' animations. */
void SlgStopSystemSprites()
{
  int SlgFreeCommWinSprites(...), StopAnime(...);
  SlgFreeCommWinSprites();
  /* (a pointer to each one's handle, as the game's code walks them) */
  int* handle = &SLG_SYSTEM_SPRITES[0].anime.handle;
  do {
    if (*handle) StopAnime(handle);
    handle = (int*)((char*)handle + sizeof(SlgSystemSprite));
  } while ((int)handle < (int)&SLG_SYSTEM_SPRITES[23].anime.handle);
}

void SlgStopBgmResetVolume(void)
{
  int BgmStop(...);
  int BgmSetVolume(...);
  BgmStop();
  BgmSetVolume(100, 0);
  return;
}
