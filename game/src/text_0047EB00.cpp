/* 57 functions from 0x0047EB00 to 0x00481590: one original object (its .data from 0x545A18, its .bss from 0xAF5D68). */
#include "common.h"
#include <windows.h>
#include <stdlib.h>
#include "string.h"
#include <string.h>
#include "slg.h"

/* Its data, in the order the game has it. */
int g_slgCommandBoxes[24] = {16, 16, 48, 48, 40, 16, 80, 48, 72, 16, 112, 48, 104, 16, 144, 48, 136, 16, 176, 48, 192, 16, 224, 48};

short D_00AF5D68 = 0;
short D_00AF5D6A = 0;
int D_00AF5D6C = 0;       /* (nothing refers to it by its address) */
short D_00AF5D70[1] = {0};
short D_00AF5D72 = 0;
short D_00AF5D74 = 0;
short D_00AF5D76 = 0;
short D_00AF5D78 = 0;
short D_00AF5D7A = 0;         /* (nothing refers to it by its address) */
short D_00AF5D7C = 0;
short D_00AF5D7E = 0;
short D_00AF5D80 = 0;         /* (nothing refers to it by its address) */
short D_00AF5D82 = 0;
int D_00AF5D84 = 0;       /* (nothing refers to it by its address) */
short D_00AF5D88[1] = {0};
short D_00AF5D8A = 0;
short D_00AF5D8C = 0;
short D_00AF5D8E = 0;
short D_00AF5D90 = 0;
short D_00AF5D92 = 0;         /* (nothing refers to it by its address) */
short D_00AF5D94 = 0;
short D_00AF5D96 = 0;
short D_00AF5D98 = 0;         /* (nothing refers to it by its address) */
short D_00AF5D9A = 0;
short D_00AF5D9C = 0;
short D_00AF5D9E = 0;         /* (nothing refers to it by its address) */
short D_00AF5DA0[1] = {0};
short D_00AF5DA2 = 0;
int D_00AF5DA4[1] = {0};
short D_00AF5DA8 = 0;
short D_00AF5DAA = 0;
short* D_00AF5DAC = 0;
short D_00AF5DB0 = 0;
short D_00AF5DB2 = 0;
short* D_00AF5DB4 = 0;
short D_00AF5DB8 = 0;         /* (nothing refers to it by its address) */
short D_00AF5DBA = 0;
short* D_00AF5DBC = 0;
short D_00AF5DC0 = 0;         /* (nothing refers to it by its address) */
short D_00AF5DC2 = 0;
short* D_00AF5DC4 = 0;
short D_00AF5DC8 = 0;
short D_00AF5DCA = 0;
short* D_00AF5DCC = 0;
short D_00AF5DD0 = 0;
short D_00AF5DD2 = 0;
int D_00AF5DD4 = 0;
short D_00AF5DD8[1] = {0};
short D_00AF5DDA = 0;
short D_00AF5DDC = 0;
short D_00AF5DDE = 0;
short D_00AF5DE0 = 0;
short D_00AF5DE2 = 0;         /* (nothing refers to it by its address) */
short D_00AF5DE4 = 0;
short D_00AF5DE6 = 0;
short D_00AF5DE8 = 0;         /* (nothing refers to it by its address) */
short D_00AF5DEA = 0;
short D_00AF5DEC = 0;         /* (nothing refers to it by its address) */
short D_00AF5DEE = 0;
short D_00AF5DF0 = 0;
short D_00AF5DF2 = 0;         /* (nothing refers to it by its address) */
short D_00AF5DF4 = 0;
short D_00AF5DF6 = 0;         /* (nothing refers to it by its address) */
short D_00AF5DF8 = 0;
short D_00AF5DFA = 0;
short D_00AF5DFC = 0;         /* (nothing refers to it by its address) */
short D_00AF5DFE = 0;
short D_00AF5E00 = 0;         /* (nothing refers to it by its address) */
short D_00AF5E02 = 0;
short D_00AF5E04 = 0;
short D_00AF5E06 = 0;
short D_00AF5E08 = 0;
short D_00AF5E0A = 0;         /* (nothing refers to it by its address) */
short D_00AF5E0C = 0;
short D_00AF5E0E = 0;
short D_00AF5E10 = 0;         /* (nothing refers to it by its address) */
short D_00AF5E12 = 0;
int D_00AF5E14 = 0;       /* (nothing refers to it by its address) */
char D_00AF5E18 = 0;
char D_00AF5E19 = 0;          /* (nothing refers to it by its address) */
short D_00AF5E1A = 0;
short D_00AF5E1C = 0;
short D_00AF5E1E = 0;
short D_00AF5E20 = 0;
short D_00AF5E22 = 0;
short D_00AF5E24 = 0;
short D_00AF5E26 = 0;         /* (nothing refers to it by its address) */
short D_00AF5E28 = 0;
short D_00AF5E2A = 0;
short D_00AF5E2C = 0;
short D_00AF5E2E = 0;         /* (nothing refers to it by its address) */
short D_00AF5E30 = 0;
short D_00AF5E32 = 0;
short D_00AF5E34 = 0;
short D_00AF5E36 = 0;         /* (nothing refers to it by its address) */
short D_00AF5E38 = 0;
short D_00AF5E3A = 0;
short D_00AF5E3C = 0;
short D_00AF5E3E = 0;         /* (nothing refers to it by its address) */
short D_00AF5E40 = 0;
short D_00AF5E42 = 0;
short D_00AF5E44 = 0;
short D_00AF5E46 = 0;         /* (nothing refers to it by its address) */
short D_00AF5E48 = 0;
short D_00AF5E4A = 0;         /* (nothing refers to it by its address) */
short D_00AF5E4C = 0;         /* (nothing refers to it by its address) */
short D_00AF5E4E = 0;
int D_00AF5E50[19] = {0}; /* (nothing refers to it by its address) */
int g_slgPairItem = 0;
short D_00AF5EA0 = 0;
short D_00AF5EA2 = 0;         /* (nothing refers to it by its address) */
int D_00AF5EA4 = 0;       /* (nothing refers to it by its address) */
char D_00AF5EA8 = 0;
char D_00AF5EA9 = 0;          /* (nothing refers to it by its address) */
short D_00AF5EAA = 0;
short D_00AF5EAC = 0;
short D_00AF5EAE = 0;
short D_00AF5EB0 = 0;
short D_00AF5EB2 = 0;
short D_00AF5EB4 = 0;         /* (nothing refers to it by its address) */
short D_00AF5EB6 = 0;
short D_00AF5EB8 = 0;
short D_00AF5EBA = 0;
short D_00AF5EBC = 0;         /* (nothing refers to it by its address) */
short D_00AF5EBE = 0;
short D_00AF5EC0 = 0;
short D_00AF5EC2 = 0;
short D_00AF5EC4 = 0;         /* (nothing refers to it by its address) */
short D_00AF5EC6 = 0;
short D_00AF5EC8 = 0;
short D_00AF5ECA = 0;
short D_00AF5ECC = 0;         /* (nothing refers to it by its address) */
short D_00AF5ECE = 0;
short D_00AF5ED0 = 0;
short D_00AF5ED2 = 0;
short D_00AF5ED4 = 0;         /* (nothing refers to it by its address) */
short D_00AF5ED6 = 0;
short D_00AF5ED8 = 0;         /* (nothing refers to it by its address) */
short D_00AF5EDA = 0;
short D_00AF5EDC = 0;
short D_00AF5EDE = 0;
short D_00AF5EE0 = 0;
short D_00AF5EE2 = 0;         /* (nothing refers to it by its address) */
short D_00AF5EE4 = 0;
short D_00AF5EE6 = 0;
short D_00AF5EE8 = 0;         /* (nothing refers to it by its address) */
short D_00AF5EEA = 0;
int D_00AF5EEC = 0;       /* (nothing refers to it by its address) */
short D_00AF5EF0[1] = {0};
short D_00AF5EF2 = 0;
short D_00AF5EF4 = 0;
short D_00AF5EF6 = 0;
short D_00AF5EF8 = 0;
short D_00AF5EFA = 0;         /* (nothing refers to it by its address) */
short D_00AF5EFC = 0;
short D_00AF5EFE = 0;
short D_00AF5F00 = 0;         /* (nothing refers to it by its address) */
short D_00AF5F02 = 0;
short D_00AF5F04 = 0;         /* (nothing refers to it by its address) */
short D_00AF5F06 = 0;
short D_00AF5F08 = 0;
short D_00AF5F0A = 0;         /* (nothing refers to it by its address) */
short D_00AF5F0C = 0;
short D_00AF5F0E = 0;         /* (nothing refers to it by its address) */
short D_00AF5F10 = 0;
short D_00AF5F12 = 0;
short D_00AF5F14 = 0;         /* (nothing refers to it by its address) */
short D_00AF5F16 = 0;
short D_00AF5F18 = 0;         /* (nothing refers to it by its address) */
short D_00AF5F1A = 0;
short D_00AF5F1C = 0;
short D_00AF5F1E = 0;
short D_00AF5F20 = 0;
short D_00AF5F22 = 0;         /* (nothing refers to it by its address) */
short D_00AF5F24 = 0;
short D_00AF5F26 = 0;
short D_00AF5F28 = 0;         /* (nothing refers to it by its address) */
short D_00AF5F2A = 0;
short D_00AF5F2C = 0;
short D_00AF5F2E = 0;         /* (nothing refers to it by its address) */
short D_00AF5F30 = 0;
unsigned short g_slgCommand = 0;      /* the command chosen (its index in the window) */
short D_00AF5F34 = 0;
short D_00AF5F36 = 0;         /* (nothing refers to it by its address) */
int D_00AF5F38 = 0;
int D_00AF5F3C[2] = {0};  /* (nothing refers to it by its address) */
char D_00AF5F44 = 0;
char D_00AF5F45 = 0;
short D_00AF5F46 = 0;         /* (nothing refers to it by its address) */
int D_00AF5F48 = 0;
int D_00AF5F4C = 0;
int D_00AF5F50[5] = {0};  /* (nothing refers to it by its address) */
int D_00AF5F64 = 0;
int D_00AF5F68 = 0;
int D_00AF5F6C[3] = {0};  /* (nothing refers to it by its address) */
int D_00AF5F78 = 0;
short D_00AF5F7C = 0;
short D_00AF5F7E = 0;         /* (nothing refers to it by its address) */
short D_00AF5F80[1] = {0};
short D_00AF5F82 = 0;
short D_00AF5F84 = 0;
short D_00AF5F86 = 0;
short D_00AF5F88 = 0;
short D_00AF5F8A = 0;         /* (nothing refers to it by its address) */
short D_00AF5F8C = 0;
short D_00AF5F8E = 0;
short D_00AF5F90 = 0;         /* (nothing refers to it by its address) */
short D_00AF5F92 = 0;
int D_00AF5F94 = 0;
short D_00AF5F98 = 0;
short D_00AF5F9A = 0;
short D_00AF5F9C = 0;
short D_00AF5F9E = 0;
short D_00AF5FA0 = 0;
short D_00AF5FA2 = 0;
short D_00AF5FA4 = 0;
short D_00AF5FA6 = 0;
short D_00AF5FA8 = 0;         /* (nothing refers to it by its address) */
short D_00AF5FAA = 0;
short D_00AF5FAC = 0;
short D_00AF5FAE = 0;
short D_00AF5FB0 = 0;
short D_00AF5FB2 = 0;         /* (nothing refers to it by its address) */
short D_00AF5FB4 = 0;
short D_00AF5FB6 = 0;         /* (nothing refers to it by its address) */
short D_00AF5FB8 = 0;
short D_00AF5FBA = 0;
short D_00AF5FBC = 0;         /* (nothing refers to it by its address) */
short D_00AF5FBE = 0;
int g_slgSpecialItem = 0;
short D_00AF5FC4 = 0;         /* (nothing refers to it by its address) */
short D_00AF5FC6 = 0;
char* D_00AF5FC8 = 0;
char* D_00AF5FCC = 0;
char* D_00AF5FD0 = 0;
unsigned char D_00AF5FD4[1] = {0};
char D_00AF5FD5 = 0;
unsigned char D_00AF5FD6 = 0;
char D_00AF5FD7 = 0;          /* (nothing refers to it by its address) */
short D_00AF5FD8 = 0;         /* (nothing refers to it by its address) */
char D_00AF5FDA = 0;
unsigned char D_00AF5FDB = 0;
int D_00AF5FDC[5] = {0};  /* (nothing refers to it by its address) */
short D_00AF5FF0 = 0;
short D_00AF5FF2 = 0;
int D_00AF5FF4 = 0;       /* (nothing refers to it by its address) */
short D_00AF5FF8 = 0;         /* (nothing refers to it by its address) */
short D_00AF5FFA = 0;
short D_00AF5FFC = 0;
short D_00AF5FFE = 0;
short D_00AF6000 = 0;
short D_00AF6002 = 0;         /* (nothing refers to it by its address) */
short D_00AF6004 = 0;
short D_00AF6006 = 0;
short D_00AF6008 = 0;         /* (nothing refers to it by its address) */
short D_00AF600A = 0;
short D_00AF600C = 0;         /* (nothing refers to it by its address) */
short D_00AF600E = 0;
short D_00AF6010 = 0;
short D_00AF6012 = 0;         /* (nothing refers to it by its address) */
short D_00AF6014 = 0;
short D_00AF6016 = 0;         /* (nothing refers to it by its address) */
short D_00AF6018 = 0;
short D_00AF601A = 0;
short D_00AF601C = 0;         /* (nothing refers to it by its address) */
short D_00AF601E = 0;
short D_00AF6020 = 0;
short D_00AF6022 = 0;         /* (nothing refers to it by its address) */
short D_00AF6024 = 0;         /* (nothing refers to it by its address) */
short D_00AF6026 = 0;
short D_00AF6028[1] = {0};
short D_00AF602A = 0;
short D_00AF602C = 0;
short D_00AF602E = 0;
short D_00AF6030 = 0;
short D_00AF6032 = 0;         /* (nothing refers to it by its address) */
short D_00AF6034 = 0;
short D_00AF6036 = 0;
short D_00AF6038 = 0;         /* (nothing refers to it by its address) */
short D_00AF603A = 0;
short D_00AF603C = 0;         /* (nothing refers to it by its address) */
short D_00AF603E = 0;
short D_00AF6040 = 0;
short D_00AF6042 = 0;         /* (nothing refers to it by its address) */
short D_00AF6044 = 0;
short D_00AF6046 = 0;         /* (nothing refers to it by its address) */
short D_00AF6048 = 0;         /* (nothing refers to it by its address) */
short D_00AF604A = 0;
short D_00AF604C = 0;
short D_00AF604E = 0;
short D_00AF6050 = 0;
short D_00AF6052 = 0;         /* (nothing refers to it by its address) */
short D_00AF6054 = 0;
short D_00AF6056 = 0;
short D_00AF6058 = 0;         /* (nothing refers to it by its address) */
short D_00AF605A = 0;
int D_00AF605C = 0;       /* (nothing refers to it by its address) */
short D_00AF6060 = 0;
short D_00AF6062 = 0;
int D_00AF6064 = 0;
int D_00AF6068 = 0;
int D_00AF606C = 0;
int D_00AF6070 = 0;
int D_00AF6074 = 0;
int D_00AF6078 = 0;
int D_00AF607C = 0;
int D_00AF6080 = 0;
int D_00AF6084 = 0;
int D_00AF6088 = 0;
int D_00AF608C = 0;
int D_00AF6090[2] = {0};  /* (nothing refers to it by its address) */
int D_00AF6098 = 0;
int D_00AF609C = 0;
short D_00AF60A0 = 0;         /* (nothing refers to it by its address) */
unsigned short D_00AF60A2 = 0;
unsigned short D_00AF60A4 = 0;
unsigned short D_00AF60A6 = 0;
unsigned short D_00AF60A8 = 0;
unsigned short D_00AF60AA = 0;
unsigned short D_00AF60AC = 0;
short D_00AF60AE = 0;         /* (nothing refers to it by its address) */
short D_00AF60B0 = 0;         /* (nothing refers to it by its address) */
unsigned short D_00AF60B2 = 0;
unsigned short D_00AF60B4 = 0;
unsigned short D_00AF60B6 = 0;
unsigned short D_00AF60B8 = 0;
unsigned short D_00AF60BA = 0;
unsigned short D_00AF60BC = 0;
short D_00AF60BE = 0;         /* (nothing refers to it by its address) */
int D_00AF60C0[2] = {0};  /* (nothing refers to it by its address) */
int D_00AF60C8 = 0;
int D_00AF60CC = 0;       /* (nothing refers to it by its address) */
short D_00AF60D0 = 0;
short D_00AF60D2 = 0;         /* (nothing refers to it by its address) */
int D_00AF60D4 = 0;
unsigned char D_00AF60D8 = 0;
char D_00AF60D9 = 0;          /* (nothing refers to it by its address) */
short D_00AF60DA = 0;         /* (nothing refers to it by its address) */
int D_00AF60DC = 0;
short D_00AF60E0 = 0;
short D_00AF60E2 = 0;         /* (nothing refers to it by its address) */
int g_slgGameOverPicture = 0;
int D_00AF60E8[2] = {0};  /* (nothing refers to it by its address) */
short g_slgGameOverChoice = 0;
short D_00AF60F2 = 0;         /* (nothing refers to it by its address) */
int D_00AF60F4 = 0;       /* (nothing refers to it by its address) */
int g_slgAnimesInUse = 0;
int D_00AF60FC[129] = {0};/* (nothing refers to it by its address) */
char D_00AF6300 = 0;
char D_00AF6301 = 0;          /* (nothing refers to it by its address) */
short D_00AF6302 = 0;         /* (nothing refers to it by its address) */
int D_00AF6304[17] = {0}; /* (nothing refers to it by its address) */
char D_00AF6348 = 0;
char D_00AF6349 = 0;          /* (nothing refers to it by its address) */
short D_00AF634A = 0;         /* (nothing refers to it by its address) */
int D_00AF634C[2285] = {0};/* (nothing refers to it by its address) */
int g_slgAnimeAllocs = 0;
int D_00AF8704[130] = {0};/* (nothing refers to it by its address) */
void SlgSnapToCell(void*,int,int);
void RemoveSprBufVar(void*);

/* The command window (the game's "InitCommWin no=%d": SlgInitCommWin opens it for an actor of the Flower
 * Division): a row of commands (COMMANDS: six for Ogami, five for the girls), each with a submenu of items
 * (SUB_MENUS) drawn over a panel (SUBMENU_PANELS: the panel's sprite 2, 3 or 4 shows two, three or four items).
 * Every picture is a sprite of the system sprite set 3 (SlgDrawWindowSprite(set, sprite, x, y)). The tables are separate
 * globals in the game's data (below); these are views of them. */

/* An item of a submenu (10 bytes). */
struct SlgMenuItem {
    short state;                    /* +0x00 0 enabled, -1 disabled (its sprite is then the greyed one, +1) */
    short x;                        /* +0x02 its place, from the window's */
    short y;                        /* +0x04 */
    short set;                      /* +0x06 the sprite set (3) */
    short sprite;                   /* +0x08 */
};
LAYOUT_CHECK(SlgMenuItem, sizeof(SlgMenuItem) == 10 && OFFSET_IS(SlgMenuItem, sprite, 8));

/* A command's submenu (8 bytes; SUB_MENUS[6]). */
struct SlgSubMenu {
    short state;                    /* +0x00 0 enabled, -1 disabled */
    short count;                    /* +0x02 its items */
    SlgMenuItem* items;             /* +0x04 */
};
LAYOUT_CHECK(SlgSubMenu, sizeof(SlgSubMenu) == 8 && OFFSET_IS(SlgSubMenu, items, 4));

/* A picture's place (8 bytes): a command, or a submenu's panel. */
struct SlgMenuPlace {
    short x;                        /* +0x00 from the window's place */
    short y;                        /* +0x02 */
    short set;                      /* +0x04 the sprite set (3) */
    short sprite;                   /* +0x06 a command's: its number (5, 8, 16, 24, 28, 30; +1 disabled) */
};
LAYOUT_CHECK(SlgMenuPlace, sizeof(SlgMenuPlace) == 8 && OFFSET_IS(SlgMenuPlace, sprite, 6));

/* The commands (at 0xAF5E18). */
struct SlgCommands {
    short field_00;                 /* +0x00 (6: set, never read here) */
    SlgMenuPlace places[6];         /* +0x02 */
};
LAYOUT_CHECK(SlgCommands, sizeof(SlgCommands) == 50 && OFFSET_IS(SlgCommands, places, 2));

/* The command window's state (20 bytes at 0xAF5FC8; SlgCommWinInput and SlgCommWinStep index it as an array, by the
 * window's number, but there is only window 0). */
struct SlgCommWin {
    SlgMenuPlace* panels;           /* +0x00 SUBMENU_PANELS */
    SlgCommands* commands;          /* +0x04 COMMANDS */
    SlgSubMenu* subMenus;           /* +0x08 SUB_MENUS */
    unsigned char item[6];          /* +0x0C the item chosen in each submenu */
    unsigned char frame;            /* +0x12 the window's sprite (0 the girls', 1 Ogami's) */
    unsigned char count;            /* +0x13 the commands shown (6 Ogami, 5 the girls) */
};
LAYOUT_CHECK(SlgCommWin, sizeof(SlgCommWin) == 20 && OFFSET_IS(SlgCommWin, item, 0x0C) && OFFSET_IS(SlgCommWin, count, 0x13));

#define COMM_WIN ((SlgCommWin*)&D_00AF5FC8)
#define COMMANDS ((SlgCommands*)&D_00AF5E18)
#define SUBMENU_PANELS ((SlgMenuPlace*)&D_00AF5EA8)
#define SUB_MENUS ((SlgSubMenu*)&D_00AF5DA0)
#define MENU_ITEMS_5D70 ((SlgMenuItem*)&D_00AF5D70)    /* 2 items: submenu 5's */
#define MENU_ITEMS_5D88 ((SlgMenuItem*)&D_00AF5D88)    /* 2: submenu 4's */
#define MENU_ITEMS_5DD8 ((SlgMenuItem*)&D_00AF5DD8)    /* 4: submenu 1's, when it has 4 (SlgSetAttackMenu) */
#define MENU_ITEMS_5E00 ((SlgMenuItem*)&D_00AF5E00)    /* 2 (unused here) */
#define MENU_ITEMS_5ED8 ((SlgMenuItem*)&D_00AF5ED8)    /* 2 (unused here) */
#define MENU_ITEMS_5EF0 ((SlgMenuItem*)&D_00AF5EF0)    /* 4: submenu 3's */
#define MENU_ITEMS_5F18 ((SlgMenuItem*)&D_00AF5F18)    /* 2 (unused here) */
#define MENU_ITEMS_5F80 ((SlgMenuItem*)&D_00AF5F80)    /* 2: submenu 0's */
#define MENU_ITEMS_5F98 ((SlgMenuItem*)&D_00AF5F98)    /* 4: submenu 2's */
#define MENU_ITEMS_5FF8 ((SlgMenuItem*)&D_00AF5FF8)    /* 4 (unused here) */
#define MENU_ITEMS_6028 ((SlgMenuItem*)&D_00AF6028)    /* 3: submenu 1's, when it has 3 */
#define MENU_ITEMS_6048 ((SlgMenuItem*)&D_00AF6048)    /* 2 (unused here) */

/* Sets up the command window's tables: the commands, their submenus' panels and items (all enabled). */
void SlgInitCommWinTables(){
SlgMenuPlace* place;SlgMenuItem* item;SlgSubMenu* menu;
/* (the game's loops: a place or an item at a time, the end tested at its member set's address, as the game's
 * pointer is at set: steering, the compiler then keeps the 3 in a register as the game's does) */
place=SUBMENU_PANELS;do{place->set=3;place++;}while((int)&place->set<(int)&SUBMENU_PANELS[6].set);
SUBMENU_PANELS[0].x=0;SUBMENU_PANELS[0].y=-32;SUBMENU_PANELS[0].sprite=2;SUBMENU_PANELS[1].x=0x20;SUBMENU_PANELS[1].y=-64;SUBMENU_PANELS[1].sprite=3;SUBMENU_PANELS[2].x=0x40;SUBMENU_PANELS[2].y=-96;SUBMENU_PANELS[2].sprite=4;SUBMENU_PANELS[3].x=0x60;SUBMENU_PANELS[3].y=-96;SUBMENU_PANELS[3].sprite=4;SUBMENU_PANELS[4].x=0x80;SUBMENU_PANELS[4].y=-32;SUBMENU_PANELS[4].sprite=2;SUBMENU_PANELS[5].x=0xb0;SUBMENU_PANELS[5].y=-32;SUBMENU_PANELS[5].sprite=2;
COMMANDS->field_00=6;
place=COMMANDS->places;do{place->set=3;place++;}while((int)&place->set<(int)&COMMANDS->places[6].set);
COMMANDS->places[0].x=16;COMMANDS->places[0].y=16;COMMANDS->places[0].sprite=5;COMMANDS->places[1].x=0x30;COMMANDS->places[1].y=16;COMMANDS->places[1].sprite=8;COMMANDS->places[2].x=0x50;COMMANDS->places[2].y=16;COMMANDS->places[2].sprite=16;COMMANDS->places[3].x=0x70;COMMANDS->places[3].y=16;COMMANDS->places[3].sprite=0x18;COMMANDS->places[4].x=0x90;COMMANDS->places[4].y=16;COMMANDS->places[4].sprite=0x1c;COMMANDS->places[5].x=0xc0;COMMANDS->places[5].y=16;COMMANDS->places[5].sprite=0x1e;
item=MENU_ITEMS_5F80;do{item->state=0;item->set=3;item++;}while((int)&item->set<(int)&MENU_ITEMS_5F80[2].set);
MENU_ITEMS_5F80[0].x=16;MENU_ITEMS_5F80[0].y=-18;MENU_ITEMS_5F80[0].sprite=7;MENU_ITEMS_5F80[1].x=16;MENU_ITEMS_5F80[1].y=16;MENU_ITEMS_5F80[1].sprite=5;
item=MENU_ITEMS_5DD8;do{item->state=0;item->set=3;item++;}while((int)&item->set<(int)&MENU_ITEMS_5DD8[4].set);
MENU_ITEMS_5DD8[0].x=0x30;MENU_ITEMS_5DD8[1].x=0x30;MENU_ITEMS_5DD8[0].y=-82;MENU_ITEMS_5DD8[0].sprite=14;MENU_ITEMS_5DD8[1].y=-50;MENU_ITEMS_5DD8[1].sprite=12;MENU_ITEMS_5DD8[2].x=0x30;MENU_ITEMS_5DD8[2].y=-18;MENU_ITEMS_5DD8[2].sprite=10;MENU_ITEMS_5DD8[3].x=0x30;MENU_ITEMS_5DD8[3].y=16;MENU_ITEMS_5DD8[3].sprite=8;
item=MENU_ITEMS_6028;do{item->state=0;item->set=3;item++;}while((int)&item->set<(int)&MENU_ITEMS_6028[3].set);
MENU_ITEMS_6028[0].y=-50;MENU_ITEMS_6028[0].x=0x30;MENU_ITEMS_6028[1].x=0x30;MENU_ITEMS_6028[2].x=0x30;MENU_ITEMS_6028[0].sprite=12;MENU_ITEMS_6028[1].y=-18;MENU_ITEMS_6028[1].sprite=10;MENU_ITEMS_6028[2].y=16;MENU_ITEMS_6028[2].sprite=8;
item=MENU_ITEMS_5F98;do{item->state=0;item->set=3;item++;}while((int)&item->set<(int)&MENU_ITEMS_5F98[4].set);
MENU_ITEMS_5F98[0].y=-82;MENU_ITEMS_5F98[0].x=0x50;MENU_ITEMS_5F98[1].x=0x50;MENU_ITEMS_5F98[2].x=0x50;MENU_ITEMS_5F98[3].x=0x50;MENU_ITEMS_5F98[0].sprite=0x16;MENU_ITEMS_5F98[1].y=-50;MENU_ITEMS_5F98[1].sprite=0x14;MENU_ITEMS_5F98[2].y=-18;MENU_ITEMS_5F98[2].sprite=0x12;MENU_ITEMS_5F98[3].y=16;MENU_ITEMS_5F98[3].sprite=16;
item=MENU_ITEMS_5EF0;do{item->state=0;item->set=3;item++;}while((int)&item->set<(int)&MENU_ITEMS_5EF0[4].set);
MENU_ITEMS_5EF0[0].y=-82;MENU_ITEMS_5EF0[0].x=0x70;MENU_ITEMS_5EF0[1].x=0x70;MENU_ITEMS_5EF0[2].x=0x70;MENU_ITEMS_5EF0[3].x=0x70;MENU_ITEMS_5EF0[0].sprite=0x1b;MENU_ITEMS_5EF0[1].y=-50;MENU_ITEMS_5EF0[1].sprite=0x1a;MENU_ITEMS_5EF0[2].y=-18;MENU_ITEMS_5EF0[2].sprite=0x19;MENU_ITEMS_5EF0[3].y=16;MENU_ITEMS_5EF0[3].sprite=0x18;
item=MENU_ITEMS_5D70;do{item->state=0;item->set=3;item++;}while((int)&item->set<(int)&MENU_ITEMS_5D70[2].set);
MENU_ITEMS_5D70[0].x=0xc0;MENU_ITEMS_5D70[1].x=0xc0;MENU_ITEMS_5D70[0].y=-18;MENU_ITEMS_5D70[0].sprite=0x20;MENU_ITEMS_5D70[1].y=16;MENU_ITEMS_5D70[1].sprite=0x1e;
item=MENU_ITEMS_5D88;do{item->state=0;item->set=3;item++;}while((int)&item->set<(int)&MENU_ITEMS_5D88[2].set);
MENU_ITEMS_5D88[0].x=0x90;MENU_ITEMS_5D88[1].x=0x90;MENU_ITEMS_5D88[0].y=-18;MENU_ITEMS_5D88[0].sprite=0x1d;MENU_ITEMS_5D88[1].y=16;MENU_ITEMS_5D88[1].sprite=0x1c;
item=MENU_ITEMS_5E00;do{item->state=0;item->set=3;item++;}while((int)&item->set<(int)&MENU_ITEMS_5E00[2].set);
MENU_ITEMS_5E00[0].x=0x20;MENU_ITEMS_5E00[0].y=-16;MENU_ITEMS_5E00[0].sprite=0x1e;MENU_ITEMS_5E00[1].x=0x20;MENU_ITEMS_5E00[1].y=16;MENU_ITEMS_5E00[1].sprite=0x1d;
item=MENU_ITEMS_5F18;do{item->state=0;item->set=3;item++;}while((int)&item->set<(int)&MENU_ITEMS_5F18[2].set);
MENU_ITEMS_5F18[0].y=-16;MENU_ITEMS_5F18[0].x=0x30;MENU_ITEMS_5F18[1].x=0x30;MENU_ITEMS_5F18[0].sprite=0x20;MENU_ITEMS_5F18[1].y=16;MENU_ITEMS_5F18[1].sprite=0x1f;
item=MENU_ITEMS_5ED8;do{item->state=0;item->set=3;item++;}while((int)&item->set<(int)&MENU_ITEMS_5ED8[2].set);
MENU_ITEMS_5ED8[0].y=-16;MENU_ITEMS_5ED8[0].x=0x50;MENU_ITEMS_5ED8[1].x=0x50;MENU_ITEMS_5ED8[0].sprite=0x22;MENU_ITEMS_5ED8[1].y=16;MENU_ITEMS_5ED8[1].sprite=0x21;
item=MENU_ITEMS_6048;do{item->state=0;item->set=3;item++;}while((int)&item->set<(int)&MENU_ITEMS_6048[2].set);
MENU_ITEMS_6048[0].y=-16;MENU_ITEMS_6048[0].x=0x70;MENU_ITEMS_6048[1].x=0x70;MENU_ITEMS_6048[0].sprite=0x24;MENU_ITEMS_6048[1].y=16;MENU_ITEMS_6048[1].sprite=0x23;
item=MENU_ITEMS_5FF8;do{item->state=0;item->set=3;item++;}while((int)&item->set<(int)&MENU_ITEMS_5FF8[4].set);
MENU_ITEMS_5FF8[0].x=0x90;MENU_ITEMS_5FF8[1].x=0x90;MENU_ITEMS_5FF8[2].x=0x90;MENU_ITEMS_5FF8[2].y=-16;MENU_ITEMS_5FF8[3].x=0x90;MENU_ITEMS_5FF8[0].y=-80;MENU_ITEMS_5FF8[0].sprite=0x28;MENU_ITEMS_5FF8[1].y=-48;MENU_ITEMS_5FF8[1].sprite=0x27;MENU_ITEMS_5FF8[2].sprite=0x26;MENU_ITEMS_5FF8[3].y=16;MENU_ITEMS_5FF8[3].sprite=0x25;
menu=SUB_MENUS;do{menu->state=0;menu++;}while((int)menu<(int)&SUB_MENUS[6]);
SUB_MENUS[0].count=2;SUB_MENUS[0].items=MENU_ITEMS_5F80;SUB_MENUS[1].count=3;SUB_MENUS[1].items=MENU_ITEMS_6028;SUB_MENUS[2].count=4;SUB_MENUS[2].items=MENU_ITEMS_5F98;SUB_MENUS[3].count=4;SUB_MENUS[3].items=MENU_ITEMS_5EF0;SUB_MENUS[4].count=2;SUB_MENUS[4].items=MENU_ITEMS_5D88;SUB_MENUS[5].count=2;SUB_MENUS[5].items=MENU_ITEMS_5D70;
}

/* Frees the window's sprites (D_00AF5F48 ... D_00AF5F78: unclear which). */
void SlgFreeCommWinSprites(){RemoveSprBufVar(&D_00AF5F48);int*p=&D_00AF5F4C;do{RemoveSprBufVar(p);++p;}while((int)p<(int)&D_00AF5F64);RemoveSprBufVar(&D_00AF5F64);p=&D_00AF5F68;do{RemoveSprBufVar(p);++p;}while((int)p<(int)&D_00AF5F78);RemoveSprBufVar(&D_00AF5F78);}

/* Sets submenu 1 (the attacks', command 8) up for the actor: with a pair attack (pair set: SlgHasComboPartner's), four
 * items (sprite 14 first), else three; the special's item (sprite 12, g_slgSpecialItem) is disabled (13) unless the
 * actor's kiai is full. */
void SlgSetAttackMenu(int actor,int pair){
if(pair){g_slgPairItem=0;g_slgSpecialItem=1;D_00AF5F94=2;SUB_MENUS[1].items=MENU_ITEMS_5DD8;SUB_MENUS[1].count=4;SUBMENU_PANELS[1].sprite=4;SUBMENU_PANELS[1].y=-96;COMM_WIN->item[1]=2;}
else{g_slgPairItem=-1;g_slgSpecialItem=0;D_00AF5F94=1;SUB_MENUS[1].items=MENU_ITEMS_6028;SUB_MENUS[1].count=3;SUBMENU_PANELS[1].sprite=3;SUBMENU_PANELS[1].y=-64;COMM_WIN->item[1]=1;}
if(g_slgState.actors[actor].unit.kiai!=g_slgState.actors[actor].unit.maxKiai){SUB_MENUS[1].items[g_slgSpecialItem].sprite=13;SUB_MENUS[1].items[g_slgSpecialItem].state=-1;}
else{SUB_MENUS[1].items[g_slgSpecialItem].sprite=12;SUB_MENUS[1].items[g_slgSpecialItem].state=0;}
}

/* "InitCommWin": opens the command window for the actor (-1: none) with every command and item enabled, then
 * disables what the actor can't do: the girls' window has five commands, Ogami's six, his sixth (30) disabled while
 * unit.covers (a count the window shows) is 0; submenu 1 as SlgSetAttackMenu sets it; submenu 2's first item (22:
 * the heals, unit.heals left) disabled when none are left, its third (18) when the kiai is full. */
void SlgInitCommWin(int actor,int pair){
int DebugTrace1(...);
if(actor==-1)return;
/* (every submenu and its items enabled. Steering: the end is tested at the counts' addresses (the game's pointer
 * is at the count), and the state's store is volatile: unclear why, it is what matches) */
SlgSubMenu*m=SUB_MENUS;
do{((volatile SlgSubMenu*)m)->state=0;int i=0;if(m->count>0){do{m->items[i].state=0;++i;}while(i<m->count);}m++;}while((int)&m->count<(int)&SUB_MENUS[6].count);
DebugTrace1("InitCommWin no=%d\n",actor);COMM_WIN->subMenus=SUB_MENUS;COMM_WIN->panels=SUBMENU_PANELS;
if(g_slgState.actors[actor].character){COMM_WIN->frame=0;COMM_WIN->commands=COMMANDS;COMM_WIN->count=5;}else{COMM_WIN->frame=1;COMM_WIN->commands=COMMANDS;COMM_WIN->count=6;if(g_slgState.actors[actor].unit.covers<=0){COMMANDS->places[5].sprite=31;SUB_MENUS[5].state=-1;}else{COMMANDS->places[5].sprite=30;SUB_MENUS[5].state=0;}}
COMM_WIN->item[2]=1;D_00AF5F30=0;g_slgCommand=0;D_00AF5F38=0;D_00AF5F34=0;SlgSetAttackMenu(actor,pair);
COMMANDS->places[0].sprite=5;COMMANDS->places[1].sprite=8;COMMANDS->places[2].sprite=16;MENU_ITEMS_5F80[0].sprite=7;
if(g_slgState.actors[actor].unit.kiai==g_slgState.actors[actor].unit.maxKiai){MENU_ITEMS_5F98[2].sprite=19;MENU_ITEMS_5F98[2].state=-1;}else{MENU_ITEMS_5F98[2].sprite=18;MENU_ITEMS_5F98[2].state=0;}
if(g_slgState.actors[actor].unit.heals<=0){MENU_ITEMS_5F98[0].sprite=23;MENU_ITEMS_5F98[0].state=-1;}else{MENU_ITEMS_5F98[0].sprite=22;MENU_ITEMS_5F98[0].state=0;}
}

/* Whether submenu 2's item n is enabled. */
int SlgIsSubMenu2ItemEnabled(int n){switch(n){case 0:return MENU_ITEMS_5F98[0].state!=-1;case 1:return MENU_ITEMS_5F98[1].state!=-1;case 2:return MENU_ITEMS_5F98[2].state!=-1;default:return 0;}}

/* Whether the command (its sprite: 5, 8, 16, 30) has its submenu enabled. */
int SlgIsCommandEnabled(int command){switch(command){case 5:return SUB_MENUS[0].state!=-1;case 8:return SUB_MENUS[1].state!=-1;case 16:return SUB_MENUS[2].state!=-1;case 30:return SUB_MENUS[5].state!=-1;default:return 0;}}

/* Marks a command done (its sprite + 1: 6, 9, 17, 31): it is greyed and disabled and the cursor goes on to the
 * next (6: submenu 0's first item becomes 46 instead; 31: back to the first command). */
void SlgCommandDone(int command){switch(command){case 6:MENU_ITEMS_5F80[0].sprite=46;++g_slgCommand;return;case 9:++g_slgCommand;COMMANDS->places[1].sprite=9;SUB_MENUS[1].state=-1;return;case 17:++g_slgCommand;COMMANDS->places[2].sprite=17;SUB_MENUS[2].state=-1;return;case 31:COMMANDS->places[5].sprite=31;SUB_MENUS[5].state=-1;g_slgCommand=0;}}

/* Undoes SlgCommandDone(6). */
void SlgUndoCommandDone(int command){if(command==6){COMMANDS->places[0].sprite=5;MENU_ITEMS_5F80[0].sprite=7;SUB_MENUS[0].state=0;g_slgCommand=0;}}

/* Enables again submenu 1's special (1) or submenu 2's third item (2). */
void SlgEnableMenuItem(int n){switch(n){case 1:SUB_MENUS[1].items[g_slgSpecialItem].sprite=12;SUB_MENUS[1].items[g_slgSpecialItem].state=0;break;case 2:SUB_MENUS[2].items[2].sprite=18;SUB_MENUS[2].items[2].state=0;break;}}
void func_0047F630(void) {
}

void func_0047F640(void) {
}


      /* the mouse pointer on the screen, 16.16 (SlgIsPointInRect tests it) */
extern char g_slgSystemSprites;                 /* the system sprite sets (text_0046D500's "System.Tab"): SLG_SPRITE_SETS */

/* A system sprite set (76 bytes; text_0046D500 loads them): its sprites, and an animation of them that some
 * windows play (SlgPlayAnime). */
struct SlgSpriteSet {
    int sprites;                    /* +0x00 the set (LoadSpriteSet's) */
    SlgAnime anime;                 /* +0x04 */
};
LAYOUT_CHECK(SlgSpriteSet, sizeof(SlgSpriteSet) == 76 && OFFSET_IS(SlgSpriteSet, anime, 4));
#define SLG_SPRITE_SETS ((SlgSpriteSet*)&g_slgSystemSprites)

/* A box on the screen, 16.16 (SlgIsPointInRect tests whether a point is in it). */
struct SlgRect { int left,top,right,bottom; };
int SlgIsPointInRect(SlgRect*,int,int);
int SlgDrawWindowSprite(int set,int sprite,int x,int y);

/* Draws a submenu's items at pos (16.16, the window's place). */
void SlgDrawSubMenu(SlgSubMenu* sub,int*pos){int i;for(i=0;i<sub->count;i++){SlgMenuItem*item=&sub->items[i];SlgDrawWindowSprite(item->set,item->sprite,(short)(pos[0]>>16)+item->x,(short)(pos[1]>>16)+item->y);}}

/* Draws the command window at pos (16.16) for the actor: its frame, the commands, the chosen command's panel and
 * submenu with the blinking pointer (set 3's animation 23) at the chosen item, the counts beside submenu 2's first
 * item (the heals left) and the sixth command's (unit.covers), and the marker over the actor; keeps the choice in
 * D_00AF5F44/45. */
void SlgDrawCommWin(int window,SlgActor* actor,int* pos){
int GetGameTime(...),GetAnimeFrameCount(...),GetAnimeFrameUnit(...),SlgDrawUnit(...),SlgSnapToCell(...);
short xy[2];
unsigned int frames;
int i,x,y;
unsigned int count,item;
SlgSubMenu* sub;
int now=GetGameTime();
frames=now>=D_00AF6098?now-D_00AF6098:now-D_00AF6098;
frames=frames*60/1000;
SlgDrawWindowSprite(3,COMM_WIN->frame,(short)(*pos>>16),(short)(pos[1]>>16));
for(i=0;i<COMM_WIN->count;i++)
SlgDrawWindowSprite(3,COMM_WIN->commands->places[i].sprite,(short)(*pos>>16)+COMM_WIN->commands->places[i].x,(short)(pos[1]>>16)+COMM_WIN->commands->places[i].y);
{SlgMenuPlace* panel=&COMM_WIN->panels[g_slgCommand];
SlgDrawWindowSprite(3,panel->sprite,(short)(*pos>>16)+panel->x,(short)(pos[1]>>16)+panel->y);}
sub=&COMM_WIN->subMenus[g_slgCommand];
item=COMM_WIN->item[g_slgCommand];
{
int pt[2];
pt[0]=(COMM_WIN->commands->places[g_slgCommand].x-0x140)*0x10000+*pos;
pt[1]=(sub->items[item].y-0xf0)*0x10000+pos[1];
count=GetAnimeFrameCount(SLG_SPRITE_SETS[3].sprites,0x17);
if(count>0){
int r=GetAnimeFrameUnit(SLG_SPRITE_SETS[3].sprites,0x17,(frames>>3)%count);
SlgDrawUnit(SLG_SPRITE_SETS[3].sprites,r,0xfffffbb4,pt,4,1);
}
}
SlgDrawSubMenu(sub,pos);
if(g_slgCommand==2){
if(item!=0||sub->items[0].state==-1)goto marker;
SlgDrawWindowSprite(7,actor->unit.heals,(short)(*pos>>16)+COMM_WIN->commands->places[2].x+0x40,(short)(pos[1]>>16)+sub->items[0].y);
SlgDrawWindowSprite(7,10,COMM_WIN->commands->places[g_slgCommand].x+(short)(*pos>>16)+0x30,(short)(pos[1]>>16)+sub->items[0].y);
}
if(g_slgCommand==5&&item==0){
x=(short)(*pos>>16)+COMM_WIN->commands->places[5].x+0x30;
y=(short)(pos[1]>>16)+sub->items[0].y;
SlgDrawWindowSprite(7,10,x,y);
x+=0x10;
if(actor->unit.covers/10!=0){SlgDrawWindowSprite(7,actor->unit.covers/10,x,y);x+=8;}
SlgDrawWindowSprite(7,actor->unit.covers%10,x,y);
}
marker:
xy[0]=(short)(actor->x>>16);
xy[1]=(short)(actor->y>>16);
SlgSnapToCell(xy,xy[0],xy[1]);
xy[0]-=g_slgState.scrollX;
xy[1]-=(short)((actor->height>>16)+*(int*)&g_slgState.scrollY);
SlgDrawWindowSprite(4,2,xy[0]-0xc,xy[1]+(frames>>3&3)*2-0x36);
D_00AF5F44=(char)g_slgCommand;
D_00AF5F45=COMM_WIN->item[g_slgCommand];
}

/* The command window's opening and closing (0x30 bytes at 0xAF6060, separate globals in the game's data: this is
 * a view of them): the rectangle its frame is stretched over, 16.16 on the screen. */
struct SlgWinOpen {
    int left, top, right, bottom;   /* +0x00 the frame's rectangle now */
    int fromLeft, fromTop, fromRight, fromBottom; /* +0x10 where the opening or closing started */
    int field_20;                   /* +0x20 (zeroed) */
    int pos[2];                     /* +0x24 the window's place (what SlgDrawCommWin draws at) */
    int start;                      /* +0x2C when the opening or closing started (ms) */
};
LAYOUT_CHECK(SlgWinOpen, sizeof(SlgWinOpen) == 0x30 && OFFSET_IS(SlgWinOpen, pos, 0x24));
#define WIN_OPEN ((SlgWinOpen*)&D_00AF6060)

/* The window's place for the hit tests (D_00AF5DD0, D_00AF5DD4: 16.16). */
#define WIN_POS_X (*(int*)&D_00AF5DD0)
#define WIN_POS_Y D_00AF5DD4

/* The command window's task step for the actor (state: 0 places it by the actor and starts opening it, 1 opens it
 * over 7 frames, 2 shows it (SlgDrawCommWin), 3 starts closing it, 4 closes it over 8 frames and frees its sprites,
 * 5 closed): the next state. */
int SlgCommWinStep(int window,SlgActor* actor,int state){
 int GetGameTime(...),SlgDrawCommWin(...),SlgFreeCommWinSprites(...),SlgDrawSystemSpriteInRect(...);
 int now=GetGameTime();
 int frames=now>=WIN_OPEN->start?now-WIN_OPEN->start:now-WIN_OPEN->start;
 frames=frames*60/1000;
 switch(state){
 case 0:{
  int x,y;
  memset(WIN_OPEN,0,0x30);
  x=(g_slgState.scrollX+0x70)<<16;
  x=actor->x-x;
  y=(g_slgState.scrollY+0x78)<<16;
  y=actor->y-y-actor->height;
  if(x<0)x=0;else if(x>0x1a00000)x=0x1a00000;
  if(y-0x600000<0)y=0x600000;else if(y>0x1a00000)y=0x1a00000;
  WIN_OPEN->pos[0]=x;WIN_POS_X=x;
  WIN_OPEN->pos[1]=y;WIN_POS_Y=y;
  {SlgPoint q; q.x=x+0x700000; q.y=y+0x200000;
  state=1;
  *(SlgPoint*)&WIN_OPEN->right=q; *(SlgPoint*)&WIN_OPEN->left=q;
  WIN_OPEN->start=now;
  *(SlgPoint*)&WIN_OPEN->fromLeft=q; *(SlgPoint*)&WIN_OPEN->fromRight=q;}
  WIN_OPEN->field_20=0;
  goto done;
 }
 case 1:{
  int dx=((frames*7)<<21)/2/8;
  WIN_OPEN->left=WIN_OPEN->fromLeft-dx;
  WIN_OPEN->right=WIN_OPEN->fromRight+dx;
  int dy=(frames*0x400000)/2/8;
  WIN_OPEN->top=WIN_OPEN->fromTop-dy;
  WIN_OPEN->bottom=WIN_OPEN->fromBottom+dy;
  if(frames>=7){
   state=2;
   WIN_OPEN->left=WIN_OPEN->fromLeft-0x620000;
   WIN_OPEN->right=WIN_OPEN->fromRight+0x620000;
   WIN_OPEN->top=WIN_OPEN->fromTop-0x1c0000;
   WIN_OPEN->bottom=WIN_OPEN->fromBottom+0x1c0000;
   WIN_OPEN->pos[0]+=0x100000;
   /* Steering, emits no code: both arms reach done, and VC6 drops the test only after register allocation.
      Its two loads through the actor (which may alias WIN_OPEN->pos, so they stay after the update) give case 2's
      arguments and case 3's loads the game's scratch registers. */
   if(actor->x<WIN_OPEN->pos[0]) goto done;
   goto done;
  }
  break;
 }
 case 2:
  SlgDrawCommWin(window,actor,WIN_OPEN->pos);
  goto done;
 case 3:
  state=4;
  WIN_OPEN->fromLeft=WIN_OPEN->left;
  WIN_OPEN->start=now;
  WIN_OPEN->field_20=0;
  WIN_OPEN->fromTop=WIN_OPEN->top;
  WIN_OPEN->fromRight=WIN_OPEN->right;
  WIN_OPEN->fromBottom=WIN_OPEN->bottom;
  goto done;
 case 4:{
  int dx=((frames*7)<<21)/2/8;
  WIN_OPEN->left=WIN_OPEN->fromLeft+dx;
  WIN_OPEN->right=WIN_OPEN->fromRight-dx;
  int dy=(frames*0x400000)/2/8;
  WIN_OPEN->top=WIN_OPEN->fromTop+dy;
  WIN_OPEN->bottom=WIN_OPEN->fromBottom-dy;
  if(frames>=8){
   SlgFreeCommWinSprites();
   memset(WIN_OPEN,0,0x30);
   state=5;
   goto done;
  }
  break;
 }
 default:
  return state;
 }
  SlgDrawSystemSpriteInRect(3,COMM_WIN[window].frame,&WIN_OPEN->left);
  return state;
done: return state;
}

/* Moves the chosen command left or right (buttons 8, 7), past disabled ones, round the ends: the new one. */
int SlgCommWinMoveCommand(SlgCommWin* win,int n){int IsButtonPressed(...);SlgSubMenu* subMenus=win->subMenus;if(IsButtonPressed(8)){do{++n;if(n>win->count-1)n=0;}while(subMenus[n].state==-1);return n;}if(IsButtonPressed(7)){do{--n;if(n<0)n=win->count-1;}while(subMenus[n].state==-1);}return n;}

/* The command window's input (window 0 only): with the mouse (SlgCursorMoved), the command and the item under the
 * pointer; else the buttons: left and right choose the command, down and up (6, 5) the item of its submenu, past
 * disabled ones. */
void SlgCommWinInput(int window) {
int SlgCursorMoved(...),IsButtonPressed(...);
short SlgCommandAtPointer(SlgCommWin*,unsigned short),SlgMenuItemAtPointer(SlgSubMenu*);  /* (the game passes the command too, unread) */
unsigned char* item=COMM_WIN[window].item;
if(window) return;
if(SlgCursorMoved()) {
int v=SlgCommandAtPointer(COMM_WIN,g_slgCommand);
if(v!=-1) {
if(SUB_MENUS[v].state==-1)return;
g_slgCommand=v;
}
int w=SlgMenuItemAtPointer(&SUB_MENUS[g_slgCommand]);
if(w!=-1) item[g_slgCommand]=w;
return;
}
unsigned short n=(unsigned short)SlgCommWinMoveCommand(COMM_WIN,g_slgCommand);
unsigned short count=COMM_WIN->count;
g_slgCommand=n;
if(n>=count) {n=count-1;g_slgCommand=n;}
if(!count) return;   /* PORT: no commands set up yet (battle 20's start): the game goes on to read and write SUB_MENUS[65535], past the program's end */
int last=SUB_MENUS[g_slgCommand].count-1;
if(IsButtonPressed(6)) {
do {
++item[g_slgCommand];
if((unsigned char)item[g_slgCommand]>=last) item[g_slgCommand]=0;
} while(SUB_MENUS[g_slgCommand].items[item[g_slgCommand]].state==-1);
return;
}
if(IsButtonPressed(5)) {
do {
--item[g_slgCommand];
if((signed char)item[g_slgCommand]<0) item[g_slgCommand]=(char)(last-1);
} while(SUB_MENUS[g_slgCommand].items[item[g_slgCommand]].state==-1);
}
}

#define COMMAND_BOXES ((SlgRect*)g_slgCommandBoxes)   /* the commands' boxes, from the window's place */

/* The command under the mouse pointer (-1: none): the commands' boxes are g_slgCommandBoxes's (left, top, right, bottom,
 * from the window's place). */
short SlgCommandAtPointer(SlgCommWin* win) {
 SlgRect r;
 for(short i=0;i<win->count;++i) {
 int x=WIN_POS_X,y=WIN_POS_Y;
 r.left=COMMAND_BOXES[i].left; r.right=COMMAND_BOXES[i].right; r.top=COMMAND_BOXES[i].top; r.bottom=COMMAND_BOXES[i].bottom;
 r.left+=16; r.right+=16;
 r.left<<=16; r.right<<=16; r.top<<=16;
 r.left+=x; r.right+=x; r.top+=y; r.bottom<<=16; r.bottom+=y;
 r.left-=0x1400000; r.right-=0x1400000; r.bottom-=0xf00000; r.top-=0xf00000;
 if(SlgIsPointInRect(&r,g_slgState.cursorX,g_slgState.cursorY)) return i;
 } return -1;
}

/* The enabled item of the submenu under the mouse pointer (-1: none; its last item is never tested). */
short SlgMenuItemAtPointer(SlgSubMenu* sub) { SlgRect r; for(short i=0;i<sub->count-1;++i) {  r.left=((sub->items[i].x+16)<<16)+WIN_POS_X; r.top=(sub->items[i].y<<16)+WIN_POS_Y; r.right=((sub->items[i].x+64)<<16)+WIN_POS_X; r.bottom=((sub->items[i].y+32)<<16)+WIN_POS_Y; r.left-=0x1400000; r.top-=0xf00000; r.right-=0x1400000; r.bottom-=0xf00000; if(SlgIsPointInRect(&r,g_slgState.cursorX,g_slgState.cursorY)&&sub->items[i].state!=-1)return i; }return -1;}

/* The choice made in the window: the command, and the item of its submenu. */
void SlgGetCommWinChoice(unsigned char* choice,int window){choice[0]=(unsigned char)g_slgCommand;choice[1]=COMM_WIN[window].item[g_slgCommand];}

/* Which of n boxes (from pos, in pixels) the mouse pointer is in (-1: none). */
short SlgBoxAtPointer(short* pos,SlgRect** rects,short n) {
 int point[2]={g_slgState.cursorX,g_slgState.cursorY};
 SlgRect r;
 for(short i=0;i<n;++i) {
 r=*rects[i];
 r.left+=pos[0]<<16; r.right+=pos[0]<<16; r.top+=pos[1]<<16; r.bottom+=pos[1]<<16;
 r.left-=0x1400000; r.top-=0xf00000; r.right-=0x1400000; r.bottom-=0xf00000;
 if(SlgIsPointInRect(&r,point[0],point[1])) return i;
 }
 return -1;
}

/* A two-choice dialog's buttons: any of the four directions changes the choice (0, 1). */
unsigned short SlgDialogButtons(unsigned short n){int IsButtonPressed(...);if(IsButtonPressed(7)||IsButtonPressed(8))n=((char)n-1)&1;if(IsButtonPressed(5)||IsButtonPressed(6))n=((char)n-1)&1;return n;}

/* A dialog's state (the caller's: a CGameTask's data, unclear). */
struct SlgDialog {
    unsigned short flags;           /* +0x00 1: open, 2: answered with the second choice or cancelled */
    unsigned char step;             /* +0x02 0 opening, then 1 */
};

/* The two-choice dialogs (SlgRestartStageDialog, func_00480410: sprite set 17's animation; func_004805E0: set 18's): each
 * frame the step; they answer 0 (the first choice) or 2 (the second, or cancelled), or 1 while open.
 * SlgPressedOk/func_0046D990 confirm, SlgPressedCancel cancels (unclear which buttons). */
int SlgRestartStageDialog(SlgDialog*dialog){
int SlgCursorMoved(...),SlgPlayAnime(...),SlgPressedOk(...),func_0046D990(...),SlgPressedCancel(...),StopAnime(...);

short pos[2]={216,184};SlgRect r1={0x100000,0x400000,0x600000,0x600000};SlgRect r2={0x700000,0x400000,0x980000,0x600000};SlgRect*rs[2]={&r1,&r2};
switch(dialog->step){
case 0:D_00AF5D68=1;dialog->flags|=1;SLG_SPRITE_SETS[17].anime.x=0xff980000;SLG_SPRITE_SETS[17].anime.y=0xffc80000;SLG_SPRITE_SETS[17].anime.depth=0xfbb4;SlgPlayAnime(SLG_SPRITE_SETS[17].sprites,D_00AF5D68+2,&SLG_SPRITE_SETS[17].anime,4);++dialog->step;break;
case 1:
if(SlgCursorMoved()){short v=SlgBoxAtPointer(pos,rs,2);D_00AF6020=v;if(v<0){D_00AF5D68=D_00AF5D6A;goto done;}D_00AF5D68=v;}else D_00AF5D68=SlgDialogButtons(D_00AF5D68);
if(D_00AF5D68!=D_00AF5D6A){SlgPlayAnime(SLG_SPRITE_SETS[17].sprites,D_00AF5D68+2,&SLG_SPRITE_SETS[17].anime,4);D_00AF5D6A=D_00AF5D68;}
done:if(SlgPressedOk()||func_0046D990()){StopAnime(&SLG_SPRITE_SETS[17].anime.handle);if(D_00AF5D68==0)return 0;if(D_00AF5D68==1){dialog->flags=(dialog->flags&0xfffe)|2;return 2;}}
if(SlgPressedCancel()){StopAnime(&SLG_SPRITE_SETS[17].anime.handle);dialog->flags=(dialog->flags&0xfffe)|2;return 2;}break;
}return 1;}

int func_00480410(SlgDialog*dialog){
int SlgCursorMoved(...),SlgPlayAnime(...),SlgPressedOk(...),func_0046D990(...),SlgPressedCancel(...),StopAnime(...);

short pos[2]={216,184};SlgRect r1={0x100000,0x400000,0x600000,0x600000};SlgRect r2={0x700000,0x400000,0xc00000,0x600000};SlgRect*rs[2]={&r1,&r2};
switch(dialog->step){
case 0:D_00AF5D9C=1;D_00AF5EA0=1;dialog->flags=(dialog->flags&0xfffd)|1;SLG_SPRITE_SETS[17].anime.x=0xff980000;SLG_SPRITE_SETS[17].anime.y=0xffc80000;SLG_SPRITE_SETS[17].anime.depth=0xfbb4;SlgPlayAnime(SLG_SPRITE_SETS[17].sprites,(int)D_00AF5D9C,&SLG_SPRITE_SETS[17].anime,4);++dialog->step;break;
case 1:
if(SlgCursorMoved()){short v=SlgBoxAtPointer(pos,rs,2);D_00AF5F7C=v;if(v<0){D_00AF5D9C=D_00AF5EA0;goto done;}D_00AF5D9C=v;}else D_00AF5D9C=SlgDialogButtons(D_00AF5D9C);
if(D_00AF5D9C!=D_00AF5EA0){SlgPlayAnime(SLG_SPRITE_SETS[17].sprites,(int)D_00AF5D9C,&SLG_SPRITE_SETS[17].anime,4);D_00AF5EA0=D_00AF5D9C;}
done:if(SlgPressedOk()||func_0046D990()){StopAnime(&SLG_SPRITE_SETS[17].anime.handle);if(D_00AF5D9C==0)return 0;if(D_00AF5D9C==1){return 2;}}
if(SlgPressedCancel()){StopAnime(&SLG_SPRITE_SETS[17].anime.handle);dialog->flags=(dialog->flags&0xfffe)|2;return 2;}break;
}return 1;}

int SlgFxDiv(int,int),SlgFxMul(int,int);
short SlgFindCharacterActor(int);
int SlgCursorMoved(...),SlgPlayAnime(...),SlgPressedOk(...),func_0046D990(...),SlgPressedCancel(...),StopAnime(...);
extern unsigned char D_00AE526B;
struct SlgAnime* SlgAllocAnime();
int SlgRand();
void SlgSetUpAnime(SlgAnime*,unsigned char,short);
int LoadPicture(char*,int,int,int,int);
void GetLastPictureRect(void*);
int GetSurface(int);
int NewSpriteFromSurface(int,int,int,void*,int);
int GetUnitSprId(int,int);
int SlgPutSprite(int,int,int,int,int,int,int,int);
int SlgGetMacroVar(int);
void SlgSetMacroVar(int,unsigned short);
int SlgGetTrust(int);

int func_004805E0(SlgDialog*dialog){
short SlgBoxAtPointer(short*,void*,short);short SlgDialogButtons(short);
short pos[2]={256,184};
int r1[4]={0x100000,0x100000,0x700000,0x300000};
int r2[4]={0x100000,0x400000,0x700000,0x600000};
int*rs[2]={r1,r2};
switch(dialog->step){
case 0:D_00AF5FF2=1;D_00AF5FF0=1;dialog->flags|=1;SLG_SPRITE_SETS[18].anime.x=0xffc00000;SLG_SPRITE_SETS[18].anime.y=0xffc80000;SLG_SPRITE_SETS[18].anime.depth=0xfbb4;SlgPlayAnime(SLG_SPRITE_SETS[18].sprites,(int)D_00AF5FF2,&SLG_SPRITE_SETS[18].anime,4);++dialog->step;break;
case 1:
if(SlgCursorMoved()){short v=SlgBoxAtPointer(pos,rs,2);D_00AF5F2C=v;if(v<0){D_00AF5FF2=D_00AF5FF0;goto done;}D_00AF5FF2=v;}else D_00AF5FF2=SlgDialogButtons(D_00AF5FF2);
if(D_00AF5FF2!=D_00AF5FF0){SlgPlayAnime(SLG_SPRITE_SETS[18].sprites,(int)D_00AF5FF2,&SLG_SPRITE_SETS[18].anime,4);D_00AF5FF0=D_00AF5FF2;}
done:if(SlgPressedOk()||func_0046D990()){StopAnime(&SLG_SPRITE_SETS[18].anime.handle);if(D_00AF5FF2==0)return 0;if(D_00AF5FF2==1)return 2;}
if(SlgPressedCancel()){StopAnime(&SLG_SPRITE_SETS[18].anime.handle);dialog->flags=(dialog->flags&0xfffe)|2;return 3;}break;
}return 1;}

/* (unclear: SlgApplyTrustBonus with the actor's character, then SlgSumUnitValues with its unit's values) */
void SlgUpdateTrustBonus(SlgActor* actor)
{
  int SlgApplyTrustBonus(...);
  int SlgSumUnitValues(...);
  SlgApplyTrustBonus(actor,actor->character);
  SlgSumUnitValues(&actor->unit);
}

/* Keeps (and SlgRestoreCharacterVars puts back) twelve of SlgGetMacroVar's values: numbers 10 ... 61, two for each of the
 * girls 1 to 6 (unclear what they are). */
void SlgSaveCharacterVars(){D_00AF60B2=SlgGetMacroVar(11);D_00AF60B4=SlgGetMacroVar(21);D_00AF60B6=SlgGetMacroVar(31);D_00AF60B8=SlgGetMacroVar(51);D_00AF60BA=SlgGetMacroVar(61);D_00AF60BC=SlgGetMacroVar(41);D_00AF60A2=SlgGetMacroVar(10);D_00AF60A4=SlgGetMacroVar(20);D_00AF60A6=SlgGetMacroVar(30);D_00AF60A8=SlgGetMacroVar(50);D_00AF60AA=SlgGetMacroVar(60);D_00AF60AC=SlgGetMacroVar(40);}

void SlgRestoreCharacterVars(){SlgSetMacroVar(11,D_00AF60B2);SlgSetMacroVar(21,D_00AF60B4);SlgSetMacroVar(31,D_00AF60B6);SlgSetMacroVar(51,D_00AF60B8);SlgSetMacroVar(61,D_00AF60BA);SlgSetMacroVar(41,D_00AF60BC);SlgSetMacroVar(10,D_00AF60A2);SlgSetMacroVar(20,D_00AF60A4);SlgSetMacroVar(30,D_00AF60A6);SlgSetMacroVar(50,D_00AF60A8);SlgSetMacroVar(60,D_00AF60AA);SlgSetMacroVar(40,D_00AF60AC);}

/* The trust's effects, by its level (0-35; 6 bytes each, from 0x545010: [3] the critical hits' chance, [5] the kiai
 * a hit gives; text_0046A58C's data). */
extern unsigned char D_00545013, D_00545015;
#define TRUST_CRITICAL(n) ((&D_00545013)[(n)*6])
#define TRUST_KIAI(n) ((&D_00545015)[(n)*6])

/* The kiai the actor gains (the "kiai" command), by its trust. */
int SlgTrustKiai(short trust)
{
  return TRUST_KIAI(trust) + 0x14;
}

/* The actor's trust level (0-35): its character's trust (SlgGetTrust), 0 for Ogami and the others' sides. */
int SlgGetTrustLevel(SlgActor* actor){if(actor->side)return 0;if(!actor->character)return 0; int n=SlgGetTrust(actor->character);if(n<0)return 0;if(n>35)n=35;return n;}

/* Whether the attack is a critical hit: a roll below the trust's chance + 15 percent. */
int SlgRollCritical(SlgActor* actor){short n=SlgGetTrustLevel(actor);return (short)((SlgRand()>>3)%100)<TRUST_CRITICAL(n)+15;}

int func_004809C0(void) {
    return 1;
}

/* The damage an actor takes (unit.damage). */
#define SLG_DAMAGE(a) ((a)->unit.damage)

/* An action's effect on the actor's values (mode: SlgActor::state's numbers): 5 an attack's start (its power,
 * unit.field_25: the attack value attack, +specialBonus for a special, which empties the kiai; else a critical
 * hit by the trust, +5), 9 the damage it takes from its attacker (the actor attackKind names; from the attacker's
 * power and its defence defence, +8 with flags 64; and the kiai it gains, in unit.pair), 11 the kiai command,
 * 12 a heal by the actor attackKind names (healHp hp; Iris's second heal: the damage is minus her specialBonus;
 * one of the healer's heals, heals, used, but not by the Joki stand's), 19 a pair attack (her and Ogami's
 * kiai emptied; the power twice Ogami's attack value). */
void SlgApplyAction(SlgActor* actor, unsigned char mode) {
 int trust=SlgGetTrustLevel(actor);
 switch(mode) {
 case 12: {
 SlgActor* healer=&g_slgState.actors[actor->unit.attackKind];
 if(healer->character==4 && D_00AF609C==1) { SLG_DAMAGE(actor)=-(short)healer->unit.specialBonus;actor->unit.pair=0; }
 else actor->unit.hp+=actor->unit.healHp;
 if(actor->unit.hp>actor->unit.maxHp) actor->unit.hp=actor->unit.maxHp;
 if(healer->unitType!=UNIT_JOKI_STAND) --healer->unit.heals; break; }
 case 11:
 actor->unit.kiai+=(short)SlgTrustKiai((short)trust);
 if(actor->unit.kiai>actor->unit.maxKiai) actor->unit.kiai=actor->unit.maxKiai;
 break;
 case 5:
 actor->unit.field_25=actor->unit.attack;
 if(actor->unit.attackKind==ATTACK_SPECIAL) { actor->unit.kiai=0;actor->unit.field_25=actor->unit.specialBonus+actor->unit.attack; }
 else if(SlgRollCritical(actor)) { actor->unit.attackKind=ATTACK_CRITICAL;actor->unit.field_25+=5; }
 else actor->unit.attackKind=ATTACK_NORMAL;
 break;
 case 19:
 actor->unit.kiai=0;
 g_slgState.actors[SlgFindCharacterActor(0)].unit.kiai=0;
 actor->unit.field_25=g_slgState.actors[SlgFindCharacterActor(0)].unit.attack*2; break;
 case 9: {
 int func_004809C0(SlgActor*);
 SlgActor* attacker=&g_slgState.actors[actor->unit.attackKind];
 if(attacker->unit.attackKind!=ATTACK_SPECIAL && !func_004809C0(actor)) { SLG_DAMAGE(actor)=0;break; }
 short defense=actor->unit.defence;if((unsigned char)actor->flags&64) defense+=8;
 int diff=attacker->unit.field_25-defense;
 int factor=SlgFxDiv(0xa0000,diff<<16)+0x20000;
 if(factor<0) factor=0x10000;else if(factor>0xa0000)factor=0xa0000;
 int power=attacker->unit.field_25<<16;
 int damage=SlgFxMul(power,factor);
 damage=(short)(damage>>16)+(SlgRand()>>3)%8;
 SLG_DAMAGE(actor)=damage;
 int kiai=damage*100 / actor->unit.maxHp+5;
 short current=actor->unit.kiai;
 if(current==0 && actor->unit.maxKiai==0)kiai=0;
 if(current+kiai>actor->unit.maxKiai)kiai=actor->unit.maxKiai-current;
 actor->unit.pair=kiai;break; }
 }
}

#include "gamestate.h"   /* (GetSystemData; included here, where it is first needed) */

/* The game over screen ("Slg::GameOver"'s; sakura2\BG\GO_Koubu.spr or GO_Jinbu.spr, SlgLoadGameOverPicture): fades it
 * in with BGM 19, waits 30 frames, then asks with sprite set 16's animation (choices 0 and 1, g_slgGameOverChoice) until
 * button 0: the answer (g_slgGameOverChoice != 0: 1 to play the stage again, unclear), -1 while it runs. */
int SlgGameOverScreen(SlgTask* task)
{
short SlgBoxAtPointer(short*,void*,short);short SlgDialogButtons(short);
    int GetGameTime(...); int SlgFadeToBlack(...); int SlgScrollPlanes(...); int SlgIsFadeDone(...);
    int SlgLoadGameOverPicture(...); int SlgPlayGameOverBgm(...);
    int SlgPlayBgm(...); int SlgFadeFromBlack(...); int SlgCursorToMouse(...);
    int SlgDrawMousePointer(...);
    int SetRedraw(...); int IsButtonPressed(...); int SlgPlaySe(...);
    int SlgFadeBgmToHalfSlow(...); int RemoveSprBufVar(...); int func_0046BC10(...);
    short pos[2];
    int *boxes[2];
    int choice0[4], choice1[4];
    if (!(D_00AF60D8 & 1)) {
        D_00AF60D8 |= 1;
        D_00AF60E0 = g_slgGameOverChoice;
    }
    pos[0] = 0xe8; pos[1] = 0xb8;
    choice0[0] = 0x100000; choice0[1] = 0x100000; choice0[2] = 0xA20000; choice0[3] = 0x300000;
    choice1[0] = 0x100000; choice1[1] = 0x400000; choice1[2] = 0xA20000; choice1[3] = 0x600000;
    boxes[0] = choice0; boxes[1] = choice1;
    int now = GetGameTime();
    int elapsed = now >= D_00AF60DC ? now - D_00AF60DC : now - D_00AF60DC;
    int frames = elapsed * 60 / 1000;
    switch (task->state) {
    case 0:
        g_slgGameOverChoice = 1;
        *(unsigned short*)&g_slgFlags = ((*(unsigned int*)&g_slgFlags) & 0xfffb) | 0xa0;  /* (read as 32 bits, as the game does) */
        SlgFadeToBlack(0x20);
        D_00AF60D0 = 0;
        ++task->state;
        break;
    case 1:
        SlgScrollPlanes();
        if (SlgIsFadeDone()) {
            D_00AF60D0 = -255;
            SlgLoadGameOverPicture(0x60a0000);
            D_00AF60D4 = SlgPutSprite((int)"B", g_slgGameOverPicture, 0, 0, 4, 0, 0xfffffbb5, 0);
            if (GetSystemData()->slgStage == 0x13) {
                SlgPlayGameOverBgm();
            } else {
                SlgPlayBgm(0x13);
            }
            SlgFadeFromBlack(0x20);
            ++task->state;
        }
        break;
    case 2:
        if (SlgIsFadeDone()) {
            D_00AF60D0 = 0;
            D_00AF60C8 = 0x1e;
            D_00AF60DC = now;
            ++task->state;
        }
        break;
    case 3:
        if (D_00AF60C8 <= frames) ++task->state;
        break;
    case 4:
        D_00AF60C8 = 3000;
        ++task->state;
        SLG_SPRITE_SETS[16].anime.x = (pos[0] - 0x140) << 16;
        SLG_SPRITE_SETS[16].anime.y = (pos[1] - 0xf0) << 16;
        SLG_SPRITE_SETS[16].anime.depth = -1100;
        SlgPlayAnime(SLG_SPRITE_SETS[16].sprites, g_slgGameOverChoice, &SLG_SPRITE_SETS[16].anime, 4);
        break;
    case 5: {
        short v;
        SlgCursorToMouse();
        SlgDrawMousePointer(4);
        if (SlgCursorMoved()) {
            v = SlgBoxAtPointer(pos, boxes, 2);
            if (v < 0) {
                g_slgGameOverChoice = D_00AF60E0;
                goto L2;
            }
        } else {
            v = SlgDialogButtons(g_slgGameOverChoice);
        }
        if (v != D_00AF60E0) {
            g_slgGameOverChoice = v;
            SlgPlayAnime(SLG_SPRITE_SETS[16].sprites, v, &SLG_SPRITE_SETS[16].anime, 4);
            D_00AF60E0 = g_slgGameOverChoice;
        } else g_slgGameOverChoice = v;
    L2:
        SetRedraw(4, 1);
        if (IsButtonPressed(0)) {
            StopAnime(&SLG_SPRITE_SETS[16].anime.handle);
            SlgPlaySe(0xf);
            D_00AF60D0 = 0;
            ++task->state;
            SlgFadeToBlack(0x20);
            SlgFadeBgmToHalfSlow();
        }
        break;
    }
    case 6:
        if (SlgIsFadeDone()) {
            RemoveSprBufVar(&D_00AF60D4);
            func_0046BC10();
            D_00AF60D0 = -255;
            task->state = 100;
        }
        break;
    case 100:
        return g_slgGameOverChoice != 0;
    }
    return -1;
}

/* Loads the game over picture (sakura2\BG\GO_Koubu.spr, or GO_Jinbu.spr when D_00AE526B is set: unclear, the Jinbu
 * being the Koubu's second model) into g_slgGameOverPicture. */
void SlgLoadGameOverPicture(){char path[256];char rect[16];g_slgFlags&=0xfff9;g_slgGameOverPicture=0;if(!D_00AE526B)wsprintfA(path,"sakura2\\BG\\GO_Koubu.spr");else wsprintfA(path,"sakura2\\BG\\GO_Jinbu.spr");if(LoadPicture(path,0,0,0,12)==1){GetLastPictureRect(rect);g_slgGameOverPicture=NewSpriteFromSurface(0,0,GetSurface(12),rect,0);}}

/* Draws a system sprite set's sprite at (x, y) in the drawing order depth. */
#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void SlgDrawSystemSprite(int set,int sprite,int x,int y,int depth){SlgPutSprite(0,GetUnitSprId(SLG_SPRITE_SETS[set].sprites,sprite),x,y,4,1,depth,0);}
#pragma optimize("", on)

/* The same in the windows' order (-1100). */
int SlgDrawWindowSprite(int set, int sprite, int x, int y) {
    int SlgDrawSystemSprite(...);
    return SlgDrawSystemSprite(set, sprite, x, y, -1100);
}

/* The same, stretched to width x height pixels. */
int SlgDrawSystemSpriteSized(int set,int sprite,int x,int y,int width,int height){int GetSpriteSize(...);void SetSprBufScale(int,unsigned,unsigned);int h,w;int id=GetUnitSprId(SLG_SPRITE_SETS[set].sprites,sprite);GetSpriteSize(id,&w,&h);if(width<0)width=0;if(height<0)height=0;unsigned sx=((unsigned)width<<16)/(unsigned)w,sy=((unsigned)height<<16)/(unsigned)h;int p=SlgDrawWindowSprite(set,sprite,x,y);SetSprBufScale(p,sx,sy);return p;}

/* The same, stretched over a rectangle (left, top, right, bottom: 16.16); nothing if it is empty. */
int SlgDrawSystemSpriteInRect(int set,int sprite,int* rect){int GetSpriteSize(...);void SetSprBufScale(int,unsigned,unsigned);int h,w;int id=GetUnitSprId(SLG_SPRITE_SETS[set].sprites,sprite);GetSpriteSize(id,&w,&h);int x=(short)(rect[0]>>16);int y=(short)(rect[1]>>16);int width=rect[2]-rect[0],height=rect[3]-rect[1];if(width>0&&height>0){unsigned sx=(unsigned)((short)(width>>16)<<16)/(unsigned)w;unsigned sy=(unsigned)((short)(height>>16)<<16)/(unsigned)h;int p=SlgDrawWindowSprite(set,sprite,x,y);SetSprBufScale(p,sx,sy);return p;}return 0;}
void func_004812A0(void)
{
}

/* Runs an animation script's command (SlgAnimeSoundCommand). */
void SlgAnimeCommand(SlgAnime* anime, int command) {
    int SlgAnimeSoundCommand(...);
    SlgAnimeSoundCommand(command);
}

/* Runs the commands (negative values) at the animation's frame in its script, and keeps the frame's value. */
void SlgAnimeRunCommands(SlgAnime* anime)
{
  void SlgAnimeCommand(SlgAnime*, short);
  short value;
  while( true ) {
    value = anime->script[anime->frame * 2 + 1];
    if (value >= 0) break;
    SlgAnimeCommand(anime,value);
    anime->frame = anime->frame + 1;
  }
  anime->field_32 = value;
}

/* Sets the animation's bank (and starts it again). */
void SlgSetAnimeBank(SlgAnime* anime, unsigned char bank)
{
  anime->bank = bank;
  anime->timer = 0;
}

void SlgChangeAnimeBank(SlgAnime* anime, unsigned char bank)
{
  anime->bank = bank;
}

/* Moves the animation to pos (16.16). */
void SlgSetAnimePos(SlgAnime* anime,int* pos){void func_00481360(SlgAnime*,int*);void func_00481350(SlgAnime*,int*);anime->x=pos[0];anime->y=pos[1];if(anime->flags&1)func_00481360(anime,pos);else func_00481350(anime,pos);}

void func_00481350(void) {
}

void func_00481360(void) {
}

void func_00481370(void) {
}

/* The animations' pool (SlgAllocAnime): 128 of them from 0xAF6300 to g_slgAnimeAllocs (separate globals in the game's
 * data; this is a view). g_slgAnimeAllocs counts the allocations less the frees, g_slgAnimesInUse those in use. */
#define SLG_ANIME_POOL ((SlgAnime*)&D_00AF6300)

/* Empties the pool. */
void SlgClearAnimePool() {
SLG_ANIME_POOL[0].magic=0;
g_slgAnimeAllocs=0;
g_slgAnimesInUse=0;
memset(&D_00AF6300,0,0x48);
memset(&D_00AF6348,0,0x23b8);
}

/* Sets a new animation up: its bank and flip, stopped and hidden. */
void SlgSetUpAnime(SlgAnime* anime, unsigned char bank, short flip)
{
  anime->bank = bank;
  anime->flip = flip;
  anime->timer = 0;
  anime->flags = 0;
}

/* A new animation from the pool (SlgSetUpAnime's set-up; the third argument is unused). */
SlgAnime* SlgNewAnime(int bank,int flip,int c){
void SlgSetUpAnime(SlgAnime*,int,int,int);  /* (the game passes c on too, unread) */
SlgAnime* anime=SlgAllocAnime();SlgSetUpAnime(anime,bank,flip,c);return anime;}

/* Takes an unused animation of the pool ("alloc_anime is Fail": 0 when none is left). */
SlgAnime* SlgAllocAnime(void) {
 int DebugTrace0(...);
 ++g_slgAnimeAllocs;
 int i=0;
 SlgAnime* anime=SLG_ANIME_POOL;
 for(;i<0x80;i++) {
  if(anime->magic==0) goto found;
  anime++;
 }
 DebugTrace0("alloc_anime is Fail\n");
 return 0;
found:
 anime->magic=0x47455421;
 ++g_slgAnimesInUse;
 return anime;
}

/* Gives an animation of the pool back (stopping its handle): 0 if it isn't one in use. */
int SlgFreeAnime(SlgAnime* anime) {
 int StopAnime(...);
 --g_slgAnimeAllocs;
 if(anime>=SLG_ANIME_POOL && anime<(SlgAnime*)&g_slgAnimeAllocs && anime->magic==0x47455421) {
  if(anime->handle) StopAnime(&anime->handle);
  int* p=(int*)anime;
  for(int i=0x12;i;--i)*p++=0;
  --g_slgAnimesInUse;
  return 1;
 }
 return 0;
}

/* Sets flags of the animation (1: shown). */
void SlgSetAnimeFlags(SlgAnime* anime, unsigned char flags)
{
  anime->flags = anime->flags | flags;
}

int func_004814C0(void) {
    return 0;
}

int func_004814D0(void) {
    return 0;
}

/* Empties the pool (as SlgClearAnimePool). */
void SlgResetAnimePool(){ g_slgAnimeAllocs=0; g_slgAnimesInUse=0; memset(SLG_ANIME_POOL,0,0x2400); }

/* What StartDamageGauge (text_00481590) shows of an actor. */
struct SlgGaugeActor {
    short hp;                       /* +0x00 */
    short kiai;                     /* +0x02 */
    short maxHp;                    /* +0x04 */
    short maxKiai;                  /* +0x06 */
    int x, y;                       /* +0x08 its place on the map, 16.16 */
    short field_10;                 /* +0x10 (the caller's: unclear) */
    short field_12;                 /* +0x12 */
};

/* Shows the actor's damage gauge: its hp going down by its damage and its kiai up by what it gains (unit.pair). */
#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void SlgShowDamageGauge(short index,short a,short b,int c) {
 int StartDamageGauge(void*,short,unsigned short,int,int);
 SlgGaugeActor gauge;
 SlgActor* actor=&g_slgState.actors[index];
 gauge.hp=actor->unit.hp;
 gauge.maxHp=actor->unit.maxHp;
 gauge.kiai=actor->unit.kiai;
 gauge.maxKiai=actor->unit.maxKiai;
 gauge.x=actor->x;
 gauge.y=actor->y;
 gauge.field_12=b; gauge.field_10=a;
 StartDamageGauge(&gauge,-SLG_DAMAGE(actor),actor->unit.pair,c,0);
}
#pragma optimize("", on)

