/* 115 functions from 0x0046A5A0 to 0x0046D500: the SLG's tables (one original object: its .data from 0x542A10, its .bss from
   0x89A778, its sin table in .rdata at 0x51E370). */
#include "common.h"
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "fileio.h"
#include "slg.h"
#include "slgact.h"
#include "anime.h"
#include "display.h"
#include "gamestate.h"
#include "input.h"
#include "sakurafunc.h"
#include "sprite.h"
#include "task.h"
#include "trace.h"
#include "event.h"

/* Its data, in the order the game has it. */
/* sin and, from [128] on, cos: 512 steps to a turn, 16384 = 1. */
extern const short D_0051E370[640] = {
    0, 201, 402, 603, 803, 1004, 1205, 1405, 1605, 1805, 2005, 2204, 2404, 2602, 2801, 2998,
    3196, 3393, 3589, 3785, 3980, 4175, 4369, 4563, 4756, 4948, 5139, 5329, 5519, 5708, 5896, 6083,
    6269, 6455, 6639, 6822, 7005, 7186, 7366, 7545, 7723, 7900, 8075, 8249, 8423, 8594, 8765, 8934,
    9102, 9268, 9434, 9597, 9759, 9920, 10079, 10237, 10393, 10548, 10701, 10853, 11002, 11150, 11297, 11442,
    11585, 11726, 11866, 12003, 12139, 12273, 12406, 12536, 12665, 12791, 12916, 13038, 13159, 13278, 13395, 13510,
    13622, 13733, 13842, 13948, 14053, 14155, 14255, 14353, 14449, 14543, 14634, 14723, 14810, 14895, 14978, 15058,
    15136, 15212, 15286, 15357, 15426, 15492, 15557, 15618, 15678, 15735, 15790, 15842, 15892, 15940, 15985, 16028,
    16069, 16107, 16142, 16175, 16206, 16234, 16260, 16284, 16305, 16323, 16339, 16353, 16364, 16372, 16379, 16382,
    16384, 16382, 16379, 16372, 16364, 16353, 16339, 16323, 16305, 16284, 16260, 16234, 16206, 16175, 16142, 16107,
    16069, 16028, 15985, 15940, 15892, 15842, 15790, 15735, 15678, 15618, 15557, 15492, 15426, 15357, 15286, 15212,
    15136, 15058, 14978, 14895, 14810, 14723, 14634, 14543, 14449, 14353, 14255, 14155, 14053, 13948, 13842, 13733,
    13622, 13510, 13395, 13278, 13159, 13038, 12916, 12791, 12665, 12536, 12406, 12273, 12139, 12003, 11866, 11726,
    11585, 11442, 11297, 11150, 11002, 10853, 10701, 10548, 10393, 10237, 10079, 9920, 9759, 9597, 9434, 9268,
    9102, 8934, 8765, 8594, 8423, 8249, 8075, 7900, 7723, 7545, 7366, 7186, 7005, 6822, 6639, 6455,
    6269, 6083, 5896, 5708, 5519, 5329, 5139, 4948, 4756, 4563, 4369, 4175, 3980, 3785, 3589, 3393,
    3196, 2998, 2801, 2602, 2404, 2204, 2005, 1805, 1605, 1405, 1205, 1004, 803, 603, 402, 201,
    0, -201, -402, -603, -803, -1004, -1205, -1405, -1605, -1805, -2005, -2204, -2404, -2602, -2801, -2998,
    -3196, -3393, -3589, -3785, -3980, -4175, -4369, -4563, -4756, -4948, -5139, -5329, -5519, -5708, -5896, -6083,
    -6269, -6455, -6639, -6822, -7005, -7186, -7366, -7545, -7723, -7900, -8075, -8249, -8423, -8594, -8765, -8934,
    -9102, -9268, -9434, -9597, -9759, -9920, -10079, -10237, -10393, -10548, -10701, -10853, -11002, -11150, -11297, -11442,
    -11585, -11726, -11866, -12003, -12139, -12273, -12406, -12536, -12665, -12791, -12916, -13038, -13159, -13278, -13395, -13510,
    -13622, -13733, -13842, -13948, -14053, -14155, -14255, -14353, -14449, -14543, -14634, -14723, -14810, -14895, -14978, -15058,
    -15136, -15212, -15286, -15357, -15426, -15492, -15557, -15618, -15678, -15735, -15790, -15842, -15892, -15940, -15985, -16028,
    -16069, -16107, -16142, -16175, -16206, -16234, -16260, -16284, -16305, -16323, -16339, -16353, -16364, -16372, -16379, -16382,
    -16384, -16382, -16379, -16372, -16364, -16353, -16339, -16323, -16305, -16284, -16260, -16234, -16206, -16175, -16142, -16107,
    -16069, -16028, -15985, -15940, -15892, -15842, -15790, -15735, -15678, -15618, -15557, -15492, -15426, -15357, -15286, -15212,
    -15136, -15058, -14978, -14895, -14810, -14723, -14634, -14543, -14449, -14353, -14255, -14155, -14053, -13948, -13842, -13733,
    -13622, -13510, -13395, -13278, -13159, -13038, -12916, -12791, -12665, -12536, -12406, -12273, -12139, -12003, -11866, -11726,
    -11585, -11442, -11297, -11150, -11002, -10853, -10701, -10548, -10393, -10237, -10079, -9920, -9759, -9597, -9434, -9268,
    -9102, -8934, -8765, -8594, -8423, -8249, -8075, -7900, -7723, -7545, -7366, -7186, -7005, -6822, -6639, -6455,
    -6269, -6083, -5896, -5708, -5519, -5329, -5139, -4948, -4756, -4563, -4369, -4175, -3980, -3785, -3589, -3393,
    -3196, -2998, -2801, -2602, -2404, -2204, -2005, -1805, -1605, -1405, -1205, -1004, -803, -603, -402, -201,
    0, 201, 402, 603, 803, 1004, 1205, 1405, 1605, 1805, 2005, 2204, 2404, 2602, 2801, 2998,
    3196, 3393, 3589, 3785, 3980, 4175, 4369, 4563, 4756, 4948, 5139, 5329, 5519, 5708, 5896, 6083,
    6269, 6455, 6639, 6822, 7005, 7186, 7366, 7545, 7723, 7900, 8075, 8249, 8423, 8594, 8765, 8934,
    9102, 9268, 9434, 9597, 9759, 9920, 10079, 10237, 10393, 10548, 10701, 10853, 11002, 11150, 11297, 11442,
    11585, 11726, 11866, 12003, 12139, 12273, 12406, 12536, 12665, 12791, 12916, 13038, 13159, 13278, 13395, 13510,
    13622, 13733, 13842, 13948, 14053, 14155, 14255, 14353, 14449, 14543, 14634, 14723, 14810, 14895, 14978, 15058,
    15136, 15212, 15286, 15357, 15426, 15492, 15557, 15618, 15678, 15735, 15790, 15842, 15892, 15940, 15985, 16028,
    16069, 16107, 16142, 16175, 16206, 16234, 16260, 16284, 16305, 16323, 16339, 16353, 16364, 16372, 16379, 16382};
/* The blend tables' levels (MakeBlendTables makes one 64K-entry colour table per level: D_0089A790), 0-16 of 16. */
int D_00542A10[18] = {0, 16, 1, 15, 2, 14, 3, 13, 4, 12, 5, 11, 6, 10, 7, 9, 8, 8};
/* The table to use for a level (BlitFadedPixels, BlitBlendedPixels): its index into D_0089A790. */
int D_00542A58[18] = {0, 2, 4, 6, 8, 10, 12, 14, 16, 15, 13, 11, 9, 7, 5, 3, 1, 1};
/* A name table's entry: {value, name}, up to {-1, 0} (SlgFindName looks a name up, SlgNameOf a value). */
struct SlgName { int value; const char* name; };
/* SE.TAB's load modes. */
SlgName g_slgSeModes[4] = {
    {0, ""}, {0, "STREAMING"}, {1, "STATIC"}, {-1, 0}};
/* VOICE.TAB's commands: when a unit's voices are played (its voice lists, g_slgVoiceLists). */
SlgName g_slgVoiceCommands[7] = {
    {0, "ATTACK"}, {1, "DAMAGE"}, {2, "CRITICAL"}, {3, "KAIHI"},
    {4, "SPECIAL"}, {5, "GATTAI"}, {-1, 0}};
/* UnitAnm.TAB's and EventAnm.TAB's SHADE: values ("Night": drawn darker at night). */
SlgName g_slgShades[2] = {
    {0, "Night"}, {-1, 0}};
SlgName D_00542B08[48] = {   /* (nothing refers to it by its address) */
    {0, "OOGAMI"}, {1, "SAKURA"}, {2, "SUMIRE"}, {3, "MARIA"},
    {4, "IRIS"}, {5, "KORAN"}, {6, "KANNA"}, {7, "TENKAI"},
    {8, "MIROKU"}, {9, "SETSUNA"}, {10, "RASETSU"}, {11, "SATAN"},
    {12, "WAKIJI"}, {13, "WAKIJI"}, {14, "WAKIJI"}, {15, "SATANBG"},
    {16, "SATSUJO"}, {17, "INO"}, {18, "SHIKA"}, {19, "CHO"},
    {20, ""}, {22, ""}, {23, ""}, {24, "ZOMBI"},
    {25, "HONTAIW"}, {26, ""}, {27, ""}, {28, "KOUMA"},
    {29, "KOUMA"}, {30, "KOUMA"}, {31, ""}, {32, ""},
    {33, ""}, {34, ""}, {-1, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0}};
/* A unit's image sets (UnitAnm.TAB's second column: SlgActor::animes, SlgLoadUnitImages(unitType, set)). */
SlgName g_slgImageSetNames[24] = {
    {0, "BASE_BODY"}, {1, "BASE_BODY2"}, {2, "BASE_BODY3"}, {3, "BASE_BODY4"},
    {4, "BASE_EFFECT"}, {5, "ATTACK_BODY"}, {6, "ATTACK_EFFECT"}, {7, "SPECIAL_BODY"},
    {8, "SPECIAL_EFFECT"}, {9, "SPECIAL_EFFECT2"}, {10, "SPECIAL_BG"}, {11, "GATTAI_BODY"},
    {12, "GATTAI_EFFECT"}, {13, "GATTAI_EXTEFFECT"}, {14, "GATTAI_EXTEFFECT2"}, {15, "GATTAI_EXTEFFECT3"},
    {16, "GATTAI_EXTEFFECT4"}, {17, "GATTAI_BG"}, {18, "TELEPORT_BODY"}, {19, "TELEPORT_EFFECT"},
    {20, "ZOOM_BODY"}, {21, "DEAD_EFFECT"}, {22, "ABILITY_EFFECT"}, {-1, 0}};
/* The attacks' image sets by the attack's kind (ATTACK_...): {kind, body, effect} up to {-1}. */
int g_slgAttackImageSets[16] = {0, 5, 6, 2, 5, 6, 1, 7, 8, 5, 11, 12, -1, -1, -1, 0};
/* The unit types (slg.h's UNIT_*: UnitAnm.TAB's and VOICE.TAB's first column). */
SlgName g_slgUnitTypeNames[53] = {
    {0, "OOGAMI"}, {1, "SAKURA"}, {2, "SUMIRE"}, {3, "MARIA"},
    {4, "IRIS"}, {5, "KORAN"}, {6, "KANNA"}, {7, "GOOGAMI"},
    {8, "GSAKURA"}, {9, "GSUMIRE"}, {10, "GMARIA"}, {11, "GIRIS"},
    {12, "GKORAN"}, {13, "GKANNA"}, {14, "ASHIGARU"}, {15, "HINAWA"},
    {16, "OOZUTU"}, {17, "KAGIZUME"}, {18, "EKISYA"}, {19, "SANDAN"},
    {20, "KAMUI"}, {21, "KAGE"}, {22, "SAMURAI"}, {23, "SOUKAKU"},
    {24, "GINKAKU"}, {25, "KUJYAKU"}, {26, "AMATERAS"}, {27, "AMATERAS2"},
    {28, "KARIN"}, {29, "HYOJIN"}, {30, "SHIDEN"}, {31, "KAMUI_A"},
    {32, "KAMUI2"}, {33, "SATAN"}, {34, "BENIBACHI"}, {35, "KONOE"},
    {36, "BOMB_KOUMA"}, {37, "N_KOUMA"}, {38, "JOKIDAMA"}, {39, "DRUMCAN"},
    {40, "BOX"}, {41, "JOKI_3RIN"}, {42, "FAKE_WAKIJI"}, {43, "WAKIJI_FACTORY"},
    {44, "KOUMA_GEN"}, {45, "DENGEKI_BAKO"}, {46, "CAR2"}, {47, "ROCK"},
    {48, "SEIMAJO_KAGIZUME"}, {49, "SEIMAJO_EKISYA"}, {50, "SEIMAJO_SANDAN"}, {51, "JOKI_STAND"},
    {-1, 0}};
/* {unit type, unclear} (SlgUnitTypeCharacter looks the second up). */
int D_00542F30[52][2] = {{0, 0}, {1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}, {6, 6}, {7, 0}, {8, 1}, {9, 2}, {10, 3}, {11, 4}, {12, 5}, {13, 6}, {14, 12}, {15, 13}, {16, 14}, {17, 28}, {18, 29}, {19, 30}, {20, 11}, {21, 24}, {22, 25}, {23, 9}, {24, 10}, {25, 8}, {26, 7}, {27, 7}, {28, 17}, {29, 18}, {30, 19}, {31, 16}, {32, 11}, {33, 15}, {34, 22}, {35, 23}, {36, 31}, {37, 28}, {38, -1}, {39, -1}, {40, -1}, {41, -1}, {42, -1}, {43, -1}, {44, 32}, {45, -1}, {46, -1}, {47, -1}, {48, 28}, {50, 29}, {48, 30}, {51, -1}};
/* SlgDrawUnit's scale: 1.0 by 1.0 (16.16). */
int g_slgUnitScale[2] = {0x10000, 0x10000};

/* The blend functions' state (the assembly keeps its variables here). */
unsigned short* D_0089A778 = 0;
unsigned D_0089A77C = 0;
unsigned int D_0089A780 = 0;
unsigned int D_0089A784 = 0;
unsigned short* D_0089A788 = 0;
unsigned short* D_0089A78C = 0;
unsigned short D_0089A790[0x120000] = {0};   /* the blend tables: 9 of 64K colours (MakeBlendTables) */
unsigned short D_00ADA790[2] = {0};
unsigned int D_00ADA794 = 0;
int D_00ADA798 = 0;
unsigned int D_00ADA79C = 0;
unsigned int D_00ADA7A0 = 0;
unsigned short* D_00ADA7A4 = 0;
int D_00ADA7A8 = 0;
int D_00ADA7AC = 0;
unsigned short* D_00ADA7B0 = 0;
int D_00ADA7B4 = 0;
int D_00ADA7B8 = 0;
unsigned short* D_00ADA7BC = 0;
int D_00ADA7C0 = 0;
char* g_slgStaticSeFiles[512] = {0};            /* the static SEs' files (SeLoadStatic loads them) */
char* g_slgVoiceFiles[5000] = {0};           /* the voices' files by number (VOICE.TAB) */
int g_slgFade = 0;                     /* the screen fade's handle (SlgStartFade) */
/* An image set's file (UnitAnm.TAB's, EventAnm.TAB's): shared by the entries that name the same file. */
struct SlgAnimeFile {
    char* path;                 /* +0x00 under sakura2\ */
    int refs;                   /* +0x04 the entries using it */
    int shade;                  /* +0x08 g_slgShades's: 0 Night; -1 none (drawn at full brightness at night too) */
};
LAYOUT_CHECK(SlgAnimeFile, sizeof(SlgAnimeFile) == 12);
/* EventAnm.TAB's: the event NPCs' image sets by NPCID (80 + n: SlgLoadNpcImages), 64 of them (with D_00ADFEB8: the
   game's table is one array of 64; the loader looks for a file among the first 52 only). */
SlgAnimeFile* g_slgNpcImages[52] = {0};
SlgAnimeFile* D_00ADFEB8[12] = {0};
int D_00ADFEE8 = 0;                     /* set by SlgAnimeSoundCommand(-3) (unclear) */
SlgAnimeFile* g_slgUnitImages[52][23] = {0};  /* UnitAnm.TAB's: each unit type's image sets (g_slgImageSetNames) */
int g_slgLastSe = 0;                     /* the last SE played (SlgPlaySe) */
int g_slgAttackVoiceDue = 0;                     /* set by SlgAnimeSoundCommand(-2): the attack voice is due */
int g_slgAttackVoice = 0;                     /* the attack voice picked (-1: none) */
int g_slgStaticSeCount = 0;                     /* how many of g_slgStaticSeFiles */
int D_00AE11AC = 0;
char g_slgSavedPlanes[128] = {0};             /* the planes' flags saved (SlgSaveAndShowPlane) */
/* SE.TAB's SEs by number: three arrays to the analysis, one table of 512 entries of 3 ints to the game's code
   (SLG_SE: its view). */
struct SlgSeEntry {
    char* path;                 /* +0x00 its file (sakura2\SE\...) */
    int staticIndex;            /* +0x04 a STATIC one's index in g_slgStaticSeFiles; -1 */
    int mode;                   /* +0x08 0 STREAMING, 1 STATIC (g_slgSeModes) */
};
LAYOUT_CHECK(SlgSeEntry, sizeof(SlgSeEntry) == 12);
int g_slgSeTable[1] = {0};
int D_00AE1234[1] = {0};
int D_00AE1238[1534] = {0};
#define SLG_SE ((SlgSeEntry*)g_slgSeTable)
/* VOICE.TAB's: each unit type's voice lists, one per command (g_slgVoiceCommands): two arrays to the analysis (SLG_VOICES:
   the game's table's view). */
struct SlgVoiceList {
    short* voices;              /* +0x00 the voice numbers */
    short count;                /* +0x04 */
    short pad_06;
};
LAYOUT_CHECK(SlgVoiceList, sizeof(SlgVoiceList) == 8);
int g_slgVoiceLists[1] = {0};
short D_00AE2A34[1246] = {0};
#define SLG_VOICES ((SlgVoiceList(*)[6])g_slgVoiceLists)
int D_00AE33F0[2] = {0};
int g_slgEventCursor = 0;                     /* set while an event moves the cursor (g_slgState.cursorX/Y: SlgGetCursorPos) */
int g_slgTablesLoaded = 0;                     /* 1: the tables are loaded (SlgLoadTables) */
/* func_0046A58C was part of FillQuadRaster (the analysis cut it off) */

/* the game's hand-written assembly as an __asm body */
__declspec(naked) void MakeBlendTables(int mode)
{
__asm {
  push ebp
  mov ebp, esp
  sub esp, 8
  push ebx
  push esi
  push edi
  mov dword ptr [D_00ADA7A8], 1
  mov dword ptr [ebp - 8], offset D_00542A10
  mov dword ptr [ebp - 4], offset D_0089A790
L46a5c1:
  mov ecx, dword ptr [ebp - 8]
  mov eax, dword ptr [ebp - 4]
  mov dword ptr [D_0089A788], eax
  mov eax, dword ptr [ebp + 8]
  mov edx, dword ptr [ecx]
  shl edx, 8
  cmp eax, 0x10
  mov dword ptr [D_00ADA798], edx
  jne L46a63e
  pushad
  mov edi, dword ptr [D_0089A788]
  mov esi, dword ptr [D_00ADA798]
  mov ecx, 0
L46a5f1:
  mov eax, ecx
  mov ebx, ecx
  mov edx, ecx
  and eax, 0x1f
  and ebx, 0x7c0
  and edx, 0xf800
  shr ebx, 6
  shr edx, 0xb
  imul eax, esi
  imul ebx, esi
  imul edx, esi
  shr eax, 0xc
  shr ebx, 6
  shr edx, 1
  and eax, 0x1f
  and ebx, 0x7c0
  and edx, 0xf800
  or eax, ebx
  or eax, edx
  inc ecx
  stosw
  cmp ecx, 0x10000
  jne L46a5f1
  popad
  jmp L46a69c
L46a63e:
  pushad
  mov edi, dword ptr [D_0089A788]
  mov esi, dword ptr [D_00ADA798]
  mov ecx, 0
L46a650:
  mov eax, ecx
  mov ebx, ecx
  mov edx, ecx
  and eax, 0x1f
  and ebx, 0x3e0
  and edx, 0x7c00
  shr ebx, 5
  shr edx, 0xa
  imul eax, esi
  imul ebx, esi
  imul edx, esi
  shr eax, 0xc
  shr ebx, 7
  shr edx, 2
  and eax, 0x1f
  and ebx, 0x3e0
  and edx, 0x7c00
  or eax, ebx
  or eax, edx
  inc ecx
  stosw
  cmp ecx, 0x10000
  jne L46a650
  popad
L46a69c:
  mov eax, dword ptr [ebp - 4]
  mov edx, dword ptr [ebp - 8]
  add eax, 0x20000
  add edx, 4
  cmp eax, offset D_00ADA790
  mov dword ptr [ebp - 4], eax
  mov dword ptr [ebp - 8], edx
  jl L46a5c1
  pop edi
  pop esi
  pop ebx
  mov esp, ebp
  pop ebp
  ret
}
}
/* the game's hand-written assembly as an __asm body */
__declspec(naked) void BlitFadedPixels(int dst,unsigned int dp,int x,int y,int width,unsigned int height,int src,unsigned int sp,int sx,int sy,int level,int mode)
{
__asm {
  push ebp
  mov ebp, esp
  mov eax, dword ptr [D_00ADA7A8]
  push ebx
  push esi
  push edi
  test eax, eax
  jne L46a6eb
  mov eax, dword ptr [ebp + 0x34]
  push eax
  call MakeBlendTables
  add esp, 4
L46a6eb:
  mov ecx, dword ptr [ebp + 0x24]
  mov eax, dword ptr [ebp + 0x28]
  mov edx, ecx
  mov esi, dword ptr [ebp + 0xc]
  imul edx, dword ptr [ebp + 0x2c]
  mov dword ptr [D_00ADA794], ecx
  mov ecx, dword ptr [ebp + 0x30]
  lea eax, [edx + eax*2]
  mov dword ptr [D_00ADA79C], esi
  cdq
  sub eax, edx
  mov edx, dword ptr [ebp + 0x20]
  sar eax, 1
  lea eax, [edx + eax*2]
  mov edx, esi
  imul edx, dword ptr [ebp + 0x14]
  mov dword ptr [D_00ADA7A4], eax
  mov eax, dword ptr [ebp + 0x10]
  lea eax, [edx + eax*2]
  cdq
  sub eax, edx
  mov edx, dword ptr [ebp + 8]
  sar eax, 1
  lea eax, [edx + eax*2]
  mov dword ptr [D_0089A78C], eax
  lea eax, [ecx + 8]
  cdq
  and edx, 0xf
  add eax, edx
  sar eax, 4
  cmp eax, 0x10
  mov dword ptr [D_00ADA7A0], eax
  jbe L46a758
  mov eax, 0x10
  mov dword ptr [D_00ADA7A0], eax
L46a758:
  mov edx, dword ptr [eax*4 + D_00542A58]
  mov eax, dword ptr [ebp + 0x18]
  shl edx, 0x11
  mov dword ptr [D_0089A784], eax
  mov eax, dword ptr [ebp + 0x1c]
  add edx, offset D_0089A790
  mov dword ptr [D_0089A780], 0
  test eax, eax
  mov dword ptr [D_00ADA790], edx
  jbe L46a7ec
L46a787:
  pushad
  mov ecx, dword ptr [D_0089A784]
  mov esi, dword ptr [D_00ADA7A4]
  mov edi, dword ptr [D_0089A78C]
  mov ebx, dword ptr [D_00ADA790]
  xor eax, eax
L46a7a2:
  lodsw
  mov ax, word ptr [ebx + eax*2]
  dec ecx
  stosw
  jne L46a7a2
  popad
  mov ecx, dword ptr [D_00ADA794]
  mov edx, dword ptr [D_00ADA7A4]
  shr ecx, 1
  lea eax, [edx + ecx*2]
  mov ecx, dword ptr [D_00ADA79C]
  mov edx, dword ptr [D_0089A78C]
  mov dword ptr [D_00ADA7A4], eax
  shr ecx, 1
  lea eax, [edx + ecx*2]
  mov ecx, dword ptr [ebp + 0x1c]
  mov dword ptr [D_0089A78C], eax
  mov eax, dword ptr [D_0089A780]
  inc eax
  cmp eax, ecx
  mov dword ptr [D_0089A780], eax
  jb L46a787
L46a7ec:
  pop edi
  pop esi
  pop ebx
  pop ebp
  ret
}
}
/* the game's hand-written assembly as an __asm body */
__declspec(naked) void BlitBlendedPixels(int dst,unsigned dp,int x,int y,int width,unsigned height,int src,unsigned sp,int sx,int sy,int src2,unsigned sp2,int sx2,int sy2,int level,int mode)
{
__asm {
  push ebp
  mov ebp, esp
  mov eax, dword ptr [D_00ADA7A8]
  push ebx
  push esi
  push edi
  test eax, eax
  jne L46a81b
  mov eax, dword ptr [ebp + 0x44]
  push eax
  call MakeBlendTables
  add esp, 4
L46a81b:
  mov ecx, dword ptr [ebp + 0x40]
  lea eax, [ecx + 8]
  cdq
  and edx, 0xf
  add eax, edx
  mov ecx, eax
  sar ecx, 4
  cmp ecx, 0x10
  mov dword ptr [D_00ADA7A0], ecx
  jbe L46a83e
  mov ecx, 0x10
  jmp L46a847
L46a83e:
  cmp ecx, 8
  jbe L46a8c7
L46a847:
  mov esi, dword ptr [ebp + 0x24]
  mov edx, 0x10
  mov eax, esi
  sub edx, ecx
  imul eax, dword ptr [ebp + 0x2c]
  mov ecx, edx
  mov edx, dword ptr [ebp + 0x28]
  mov edi, dword ptr [ebp + 0xc]
  mov ebx, dword ptr [ebp + 0x34]
  lea eax, [eax + edx*2]
  mov dword ptr [D_00ADA7A0], ecx
  cdq
  sub eax, edx
  mov edx, dword ptr [ebp + 0x20]
  sar eax, 1
  mov dword ptr [D_00ADA794], esi
  mov dword ptr [D_00ADA79C], edi
  lea eax, [edx + eax*2]
  mov edx, edi
  imul edx, dword ptr [ebp + 0x14]
  mov dword ptr [D_00ADA7A4], eax
  mov eax, dword ptr [ebp + 0x10]
  mov dword ptr [D_0089A77C], ebx
  lea eax, [edx + eax*2]
  cdq
  sub eax, edx
  mov edx, dword ptr [ebp + 8]
  sar eax, 1
  lea eax, [edx + eax*2]
  mov edx, ebx
  imul edx, dword ptr [ebp + 0x3c]
  mov dword ptr [D_0089A78C], eax
  mov eax, dword ptr [ebp + 0x38]
  lea eax, [edx + eax*2]
  cdq
  sub eax, edx
  mov edx, dword ptr [ebp + 0x30]
  sar eax, 1
  lea eax, [edx + eax*2]
  mov dword ptr [D_0089A778], eax
  jmp L46a936
L46a8c7:
  mov esi, dword ptr [ebp + 0x24]
  mov eax, dword ptr [ebp + 0x28]
  mov edx, esi
  mov edi, dword ptr [ebp + 0xc]
  imul edx, dword ptr [ebp + 0x2c]
  mov ebx, dword ptr [ebp + 0x34]
  mov dword ptr [D_0089A77C], esi
  lea eax, [edx + eax*2]
  mov dword ptr [D_00ADA79C], edi
  cdq
  sub eax, edx
  mov edx, dword ptr [ebp + 0x20]
  sar eax, 1
  mov dword ptr [D_00ADA794], ebx
  lea eax, [edx + eax*2]
  mov edx, edi
  imul edx, dword ptr [ebp + 0x14]
  mov dword ptr [D_0089A778], eax
  mov eax, dword ptr [ebp + 0x10]
  lea eax, [edx + eax*2]
  cdq
  sub eax, edx
  mov edx, dword ptr [ebp + 8]
  sar eax, 1
  lea eax, [edx + eax*2]
  mov edx, ebx
  imul edx, dword ptr [ebp + 0x3c]
  mov dword ptr [D_0089A78C], eax
  mov eax, dword ptr [ebp + 0x38]
  lea eax, [edx + eax*2]
  cdq
  sub eax, edx
  mov edx, dword ptr [ebp + 0x30]
  sar eax, 1
  lea eax, [edx + eax*2]
  mov dword ptr [D_00ADA7A4], eax
L46a936:
  mov ecx, dword ptr [ecx*4 + D_00542A58]
  mov eax, dword ptr [ebp + 0x1c]
  mov edx, dword ptr [ebp + 0x18]
  mov dword ptr [D_0089A780], 0
  shl ecx, 0x11
  add ecx, offset D_0089A790
  mov dword ptr [D_0089A784], edx
  test eax, eax
  mov dword ptr [D_00ADA790], ecx
  jbe L46a9ff
L46a96a:
  pushad
  mov esi, dword ptr [D_00ADA7A4]
  mov edi, dword ptr [D_0089A78C]
  mov ecx, dword ptr [D_0089A778]
  mov ebx, dword ptr [D_00ADA790]
  mov ebp, dword ptr [D_0089A784]
  xor eax, eax
  xor edx, edx
L46a98d:
  lodsw
  mov dx, word ptr [ecx]
  mov ax, word ptr [ebx + eax*2]
  add ecx, 2
  add ax, word ptr [ebx + edx*2 + 0x20000]
  dec ebp
  stosw
  jne L46a98d
  popad
  mov eax, dword ptr [D_00ADA794]
  mov ecx, dword ptr [D_00ADA7A4]
  shr eax, 1
  lea edx, [ecx + eax*2]
  mov eax, dword ptr [D_00ADA79C]
  mov ecx, dword ptr [D_0089A78C]
  mov dword ptr [D_00ADA7A4], edx
  shr eax, 1
  lea edx, [ecx + eax*2]
  mov eax, dword ptr [D_0089A77C]
  mov ecx, dword ptr [D_0089A778]
  mov dword ptr [D_0089A78C], edx
  shr eax, 1
  lea edx, [ecx + eax*2]
  mov eax, dword ptr [D_0089A780]
  mov ecx, dword ptr [ebp + 0x1c]
  inc eax
  cmp eax, ecx
  mov dword ptr [D_0089A778], edx
  mov dword ptr [D_0089A780], eax
  jb L46a96a
L46a9ff:
  pop edi
  pop esi
  pop ebx
  pop ebp
  ret
}
}

/* the game's hand-written assembly as an __asm body */
__declspec(naked) void BlitShadowPixels(int dst,int dp,int x,int y,int width,int height,int src,int sp,int sx,int sy,int mode)
{
__asm {
  push ebp
  mov ebp, esp
  mov ecx, dword ptr [ebp + 0x24]
  mov edx, dword ptr [ebp + 0x28]
  mov eax, ecx
  push ebx
  imul eax, dword ptr [ebp + 0x2c]
  push esi
  mov esi, dword ptr [ebp + 0xc]
  lea eax, [eax + edx*2]
  push edi
  cdq
  sub eax, edx
  mov edx, dword ptr [ebp + 0x20]
  sar eax, 1
  mov edi, dword ptr [ebp + 0x1c]
  mov dword ptr [D_00ADA7B4], ecx
  lea eax, [edx + eax*2]
  mov edx, esi
  imul edx, dword ptr [ebp + 0x14]
  mov dword ptr [D_00ADA7BC], eax
  mov eax, dword ptr [ebp + 0x10]
  mov dword ptr [D_00ADA7B8], esi
  lea eax, [edx + eax*2]
  cdq
  sub eax, edx
  mov edx, dword ptr [ebp + 8]
  sar eax, 1
  lea eax, [edx + eax*2]
  mov edx, dword ptr [ebp + 0x18]
  mov dword ptr [D_00ADA7B0], eax
  mov eax, dword ptr [ebp + 0x30]
  cmp eax, 0x10
  mov dword ptr [D_00ADA7AC], edx
  jne L46ab01
  test edi, edi
  jle L46ab81
  mov eax, ecx
  mov dword ptr [ebp + 0x2c], edi
  cdq
  sub eax, edx
  sar eax, 1
  shl eax, 1
  mov dword ptr [ebp + 0x1c], eax
  mov eax, esi
  cdq
  sub eax, edx
  sar eax, 1
  shl eax, 1
  mov dword ptr [ebp + 0x24], eax
L46aa9b:
  pushad
  mov ecx, dword ptr [D_00ADA7AC]
  mov esi, dword ptr [D_00ADA7BC]
  mov edi, dword ptr [D_00ADA7B0]
  sub edi, 2
L46aab1:
  mov ax, word ptr [esi]
  add edi, 2
  add esi, 2
  cmp ax, 0x7ff
  je L46aacd
  mov ax, word ptr [edi]
  shr ax, 1
  and ax, 0x7bcf
  mov word ptr [edi], ax
L46aacd:
  dec ecx
  jne L46aab1
  popad
  mov eax, dword ptr [ebp + 0x1c]
  mov esi, dword ptr [D_00ADA7BC]
  mov ecx, dword ptr [ebp + 0x24]
  mov edx, dword ptr [D_00ADA7B0]
  add esi, eax
  mov eax, dword ptr [ebp + 0x2c]
  add edx, ecx
  dec eax
  mov dword ptr [D_00ADA7BC], esi
  mov dword ptr [D_00ADA7B0], edx
  mov dword ptr [ebp + 0x2c], eax
  jne L46aa9b
  pop edi
  pop esi
  pop ebx
  pop ebp
  ret
L46ab01:
  test edi, edi
  jle L46ab81
  mov eax, ecx
  mov dword ptr [ebp + 0x2c], edi
  cdq
  sub eax, edx
  sar eax, 1
  shl eax, 1
  mov dword ptr [ebp + 0x1c], eax
  mov eax, esi
  cdq
  sub eax, edx
  sar eax, 1
  shl eax, 1
  mov dword ptr [ebp + 0x24], eax
L46ab20:
  pushad
  mov ecx, dword ptr [D_00ADA7AC]
  mov esi, dword ptr [D_00ADA7BC]
  mov edi, dword ptr [D_00ADA7B0]
  sub edi, 2
L46ab36:
  mov ax, word ptr [esi]
  add edi, 2
  add esi, 2
  cmp ax, 0x3ff
  je L46ab52
  mov ax, word ptr [edi]
  shr ax, 1
  and ax, 0x3def
  mov word ptr [edi], ax
L46ab52:
  dec ecx
  jne L46ab36
  popad
  mov eax, dword ptr [ebp + 0x24]
  mov ecx, dword ptr [D_00ADA7B0]
  mov edx, dword ptr [ebp + 0x1c]
  mov esi, dword ptr [D_00ADA7BC]
  add ecx, eax
  mov eax, dword ptr [ebp + 0x2c]
  add esi, edx
  dec eax
  mov dword ptr [D_00ADA7BC], esi
  mov dword ptr [D_00ADA7B0], ecx
  mov dword ptr [ebp + 0x2c], eax
  jne L46ab20
L46ab81:
  pop edi
  pop esi
  pop ebx
  pop ebp
  ret
}
}

/* The engine's functions the SLG calls that no header declares yet (their definitions' types). */
int PutPoly(const char* name, int plane, int priority);
void SetSprBufPosPt(int id, int* xy);
void SetPolyColor(int id, int color);
void SetPolyPoint(int id, int index, int* xy);
void SetPolyAngle(int id, int index, int value);
void SetPolyDepth(int id, int value);
void SetSprBufScale(int id, int x, int y);
void SavePlaneFlags(int* flags);
void RestorePlaneFlags(int* flags);
void SetClearBack(int on);
void ClearPlaneSurface(int plane, int colorKey);
int StartScreenFade(int from, int to, int frames, int mode);

/* The depth of a point of the map's screen (from its y: the lower, the nearer), -1536 to 511. */
int SlgDepthOfY(int x, int y)
{
    int depth = -(y / 2);
    if (depth < -1536) return -1536;
    if (depth > 511) return 511;
    return depth;
}

/* Draws a sprite on a plane at a depth (PutSpriteEx's priority from 1536 on); its drawn sprite. */
int SlgPutSprite(const char* name, int sprite, int x, int y, int plane, int colorKey, int depth, int flags)
{
    SetRedraw(plane, 1);
    return PutSpriteEx(name, sprite, x, y, plane, 0, colorKey, depth + 1536, flags);
}

/* Draws a polygon (its corners round its position, in its colour) on a plane; with a name, the one drawn before is
   taken away. Its drawn sprite. */
int SlgPutPolygon(const char* name, SlgPolygon* poly, int plane)
{
    int xy[2];
    int depth = poly->z + 1536;
    int r = (int)(poly->color >> 10 & 31) * 255 / 31;
    int g = (int)(poly->color >> 5 & 31) * 255 / 31;
    int b = (int)(poly->color & 31) * 255 / 31;
    int color = (((r << 8) | g) << 8) | b;
    int old = poly->shown;
    poly->shown = PutPoly(name, plane, depth);
    xy[0] = (short)(poly->pos.x >> 16) + 320;
    poly->plane = plane;
    xy[1] = (short)(poly->pos.y >> 16) + 240;
    SetSprBufPosPt(poly->shown, xy);
    SetPolyColor(poly->shown, color);
    SetPolyPoint(poly->shown, 0, &poly->corners[0].x);
    SetPolyPoint(poly->shown, 1, &poly->corners[1].x);
    SetPolyPoint(poly->shown, 2, &poly->corners[2].x);
    SetPolyPoint(poly->shown, 3, &poly->corners[3].x);
    SetRedraw(plane, 1);
    if (name) RemoveSprBufVar(&old);
    return poly->shown;
}

/* Takes a polygon away. */
void SlgRemovePolygon(SlgPolygon* poly)
{
    if (poly->shown != 0) {
        RemoveSprBufVar(&poly->shown);
        SetRedraw(poly->plane, 1);
    }
}

/* Turns a polygon's corner (an angle of 512 to the turn). */
void SlgTurnPolygonCorner(SlgPolygon* poly, int index, int angle)
{
    SetPolyAngle(poly->shown, index, (angle * 804) / 256);
}

void SlgSetPolygonDepth(SlgPolygon* poly, int depth)
{
    SetPolyDepth(poly->shown, depth);
}

/* Scales a polygon (16.16: x, y). */
void SlgScalePolygon(SlgPolygon* poly, int* scale)
{
    SetSprBufScale(poly->shown, scale[0], scale[1]);
}

/* Starts an animation of a resource (its bank) for an SlgAnime, at its position and depth, mirrored by its flip;
   flags 0 loops it, 2 starts it paused. Its handle. */
int SlgPlayAnime(int resource, int bank, SlgAnime* anime, int surface)
{
    if (anime->handle) StopAnime(&anime->handle);
    int depth = anime->depth + 1536;
    int loop = anime->flags == 0;
    anime->bank = (unsigned char)bank;
    anime->resource = resource;
    int handle = PlayAnimeEx((SprAnimeSet*)resource, bank, (anime->x >> 16) + 320, (anime->y >> 16) + 240, depth, loop,
                             surface, 1, (unsigned short)anime->flip);
    anime->handle = handle;
    anime->bank = (unsigned char)bank;
    if (anime->flags == 2) PauseAnime(handle, 1);
    return handle;
}

/* SlgPlayAnime with the flip given. */
#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void SlgPlayAnimeFlip(int resource, int bank, SlgAnime* anime, int surface, short flip)
{
    anime->flip = flip;
    SlgPlayAnime(resource, bank, anime, surface);
}
#pragma optimize("", on)

/* Sets an anime handle's depth. */
void SlgSetAnimeHandleDepth(int handle, int depth)
{
    SetAnimePriority(handle, depth + 0x600);
}

void SlgSetAnimeAlpha(SlgAnime* anime, int alpha)
{
    SetAnimeObjectAlpha(anime->handle, alpha);
}

int SlgGetAnimeAlpha(SlgAnime* anime)
{
    return GetAnimeAlpha(anime->handle);
}

/* Moves an anime handle to a point of the map's screen (16.16, from its centre). */
void SlgMoveAnime(int handle, int* pos)
{
    MoveAnime(handle, (short)(pos[0] >> 16) + 320, (short)(pos[1] >> 16) + 240);
}

void SlgScaleAnime(int handle, int* scale)
{
    SetAnimeScale(handle, scale[0], scale[1]);
}

/* Turns an anime handle (an angle of 512 to the turn). */
void SlgRotateAnime(int handle, int angle)
{
    SetAnimeRotation(handle, (((angle % 512) & 511) * 804) / 256);
}

int SlgZoomAnime(int handle, int* zoom)
{
    int SetAnimeZoom4(...);   /* (anime.h's is void: the game returns its result, called as returning int) */
    if (zoom == 0) return 0;
    return SetAnimeZoom4(handle, zoom[0], zoom[1], zoom[2], zoom[3]);
}

void SlgTurnAnime(int handle, int angle, int width, int distance)
{
    TurnAnime(handle, (((angle % 512) & 511) * 804) / 256, width, distance);
}

void SlgDrawUnitScaled(int resource, int unit, int depth, int* pos, int surface, int field_10, int* scale);

/* Draws a unit of a resource at a point of the map's screen, at its size. */
void SlgDrawUnit(int resource, int unit, int depth, int* pos, int surface, int field_10)
{
    SlgDrawUnitScaled(resource, unit, depth, pos, surface, field_10, g_slgUnitScale);
}

/* Draws a unit of a resource at a point of the map's screen (16.16, from its centre), scaled (16.16: x, y). */
void SlgDrawUnitScaled(int resource, int unit, int depth, int* pos, int surface, int field_10, int* scale)
{
    int scaleX = scale[0];
    int scaleY = scale[1];
    SprUnitSet* set = GetAnimeUnitSet((SprAnimeSet*)resource);
    DrawUnitScaled(set, unit, (short)(pos[0] >> 16) + 0x140, (short)(pos[1] >> 16) + 0xf0, surface, field_10, 0,
                   depth + 0x600, scaleX, scaleY);
}

/* Plays an anime handle once, holding its last frame; the variable is cleared when it ends. */
void SlgPlayAnimeOnce(int* handle)
{
    SetAnimeLoop(*handle, 0);
    SetAnimeHold(*handle, 1);
    SetHandleAutoClear(handle);
}

void SlgShowAnime(int handle);

/* Hides an anime handle: pauses it (PauseAnime(h, 1)) and takes its sprites away (HideAnime). */
void SlgHideAnime(int handle)
{
    PauseAnime(handle, 1);
    HideAnime(handle);
}

/* Shows an SlgAnime (SlgShowAnime; with flag 2, ShowAnime instead, without unpausing it). */
void SlgShowActorAnime(SlgAnime* anime)
{
    if (anime != 0) {
        if ((anime->flags & 2) == 0) {
            SlgShowAnime(anime->handle);
            return;
        }
        ShowAnime(anime->handle);
    }
}

/* Shows an anime handle: unpauses it (PauseAnime(h, 0) draws it again). */
void SlgShowAnime(int handle)
{
    PauseAnime(handle, 0);
}

/* Whether an SlgAnime's anime has finished (1 without one). */
int SlgIsAnimeFinished(SlgAnime* anime)
{
    if (anime->handle != 0) return IsAnimeFinished(anime->handle);
    return 1;
}

/* An actor's position on the screen (from its centre), raised by its height. */
void SlgActorScreenPos(int* out, SlgActor* actor)
{
    out[0] = actor->x - (g_slgState.scrollX + 0x140) * 0x10000;
    out[1] = (actor->y - (g_slgState.scrollY + 0xd8) * 0x10000) - actor->height;
}

void SlgSavePlaneFlags(int* flags)
{
    SavePlaneFlags(flags);
}

void SlgRestorePlaneFlags(int* flags)
{
    RestorePlaneFlags(flags);
}

/* Shows a plane (1: shown, 2: enabled but hidden, 0: neither). */
void SlgShowPlaneMode(int plane, unsigned mode)
{
    SetPlaneEnabled(plane, mode != 0);
    SetPlaneShown(plane, mode & 1);
}

void SlgSetClearBack(int on)
{
    SetClearBack(on);
}

/* Saves the planes' flags (SlgRestorePlanes puts them back), then shows a plane as SlgShowPlaneMode does; plane 4 hidden
   gets its background cleared. */
void SlgSaveAndShowPlane(int plane, unsigned mode)
{
    SlgSavePlaneFlags((int*)g_slgSavedPlanes);
    SlgShowPlaneMode(plane, mode);
    if (((mode & 1) == 0) && (plane == 4)) {
        SlgSetClearBack(1);
    }
}

void SlgRestorePlanes(void)
{
    SlgRestorePlaneFlags((int*)g_slgSavedPlanes);
}

/* Clears a plane's surface (plane 4 to colour 0, the others to their colour key: unclear). */
void SlgClearPlane(int plane)
{
    if (plane == 4) {
        ClearPlaneSurface(4, 0);
        return;
    }
    ClearPlaneSurface(plane, 1);
}

/* The screen fades (StartScreenFade's levels 0 to 256, in frames; mode 0 or 1): */
void SlgStartFade(int from, int to, int frames, int mode);

void SlgFadeToBlack(int frames)
{
    SlgStartFade(0, 256, frames, 0);
}

/* Starts a screen fade, ending the one before; its handle in g_slgFade until it ends. */
void SlgStartFade(int from, int to, int frames, int mode)
{
    EndHandleVar(&g_slgFade);
    g_slgFade = StartScreenFade(from, to, frames, mode);
    SetHandleAutoClear(&g_slgFade);
}

void SlgFadeToHalfBlack(int frames)
{
    SlgStartFade(0, 128, frames, 0);
}

void SlgFadeFromBlack(int frames)
{
    SlgStartFade(256, 0, frames, 0);
}

void SlgFadeFromHalfBlack(int frames)
{
    SlgStartFade(128, 0, frames, 0);
}

void SlgFadeToWhite(int frames)
{
    SlgStartFade(0, 256, frames, 1);
}

void SlgFadeToHalfWhite(int frames)
{
    SlgStartFade(0, 128, frames, 1);
}

void SlgFadeFromWhite(int frames)
{
    SlgStartFade(256, 0, frames, 1);
}

void SlgFadeFromHalfWhite(int frames)
{
    SlgStartFade(128, 0, frames, 1);
}

/* Whether the screen fade is over. */
int SlgIsFadeDone()
{
    return g_slgFade == 0;
}

int GetGameTime();   /* the clock (ms) */

/* The CGameTask procedure of every SLG task: its SlgTask's clock (now, and the frames since it started), then its
   proc. */
void SlgRunTask(CGameTask* gameTask)
{
    SlgTask* task = (SlgTask*)gameTask->data;
    int t = GetGameTime();
    task->now = t;
    if (t >= task->startTime) task->frames = t - task->startTime;
    else task->frames = t - task->startTime;
    task->frames = task->frames * 60 / 1000;
    task->proc(task);
}

/* Starts an SLG task: a CGameTask named name under owner, its SlgTask running proc. */
SlgTask* SlgStartTask(int owner, SlgTaskProc proc, const char* name)
{
    SlgTask* task = (SlgTask*)::operator new(sizeof(SlgTask));
    memset(task, 0, sizeof(SlgTask));
    task->owner = (SlgTask*)owner;
    task->child = 0;
    task->name = (char*)::operator new(lstrlen(name) + 1);
    lstrcpy(task->name, name);
    task->state = 0;
    task->arg = 0;
    task->proc = proc;
    task->field_10 = 0;
    task->startTime = GetGameTime();
    StartTask((CGameTask*)owner, SlgRunTask, name, task, 0);
    return task;
}

/* Starts n tasks name0, name1 ... (each its number in arg); how many started. */
int SlgStartTasks(int owner, SlgTaskProc proc, int n, const char* name)
{
    char buf[256];
    int i = 0;
    while (n--) {
        wsprintfA(buf, "%s%d", name, i);
        SlgTask* task = SlgStartTask(owner, proc, buf);
        if (!SlgIsTaskAlive(task)) break;
        task->arg = (char)i;
        ++i;
    }
    return i;
}

/* Whether a task still runs (its CGameTask is found by its name). */
int SlgIsTaskAlive(SlgTask* task)
{
    if (!task) return 0;
    return FindTask(task->name) != 0;
}

/* Ends a task: what its data[] points to freed, its name, its CGameTask. */
void SlgEndTask(SlgTask* task)
{
    char buf[256];
    if (task) {
        strcpy(buf, task->name);
        int i = 0x40;
        void** q = task->data;
        do { if (*q) ::operator delete(*q); *q = 0; ++q; } while (--i);
        if (task->name) ::operator delete((void*)task->name);
        EndTask(FindTask(buf));
    }
}

void* SlgAlloc(int size)
{
    return ::operator new(size);
}

void SlgFree(void* p)
{
    ::operator delete(p);
}

/* The cosine and sine of an angle (512 to the turn), 16384 = 1. */
int SlgCos(unsigned angle)
{
    return D_0051E370[128 + (angle & 0x1ff)];
}

int SlgSin(unsigned angle)
{
    return D_0051E370[angle & 0x1ff];
}

/* The angle (512 to the turn) of the point (b, a). */
int SlgAtan2(int a, int b)
{
    return (int)(atan2((double)a, (double)b) * 81.48733086305042) & 0x1ff;
}

/* A random number of 31 bits (three rand()s). */
unsigned SlgRand(void)
{
    unsigned high = rand();
    unsigned middle = rand();
    unsigned low = rand();
    return low & 0x7fffffff ^ ((middle & 0x7FFFFFu) ^ (high & 0x7fff) * 256) * 256;
}

/* A random number of 27 bits (SlgRand's top ones). */
int SlgRand27(void)
{
    return (int)SlgRand() >> 4;
}

/* The sound's (text_00411E80; unnamed yet). */
void BgmPlay(const char* path);     /* plays a music file */
int BgmIsStopped();                      /* 1: no music playing */
void BgmStop();                     /* stops the music */
void BgmSetVolume(int volume, int frames);   /* fades the music's volume */
int BgmFadeDone();                      /* whether the music's fade is over */
void VoicePlay(const char* path);     /* plays a voice file */
void VoiceStop();                     /* stops the voice */
void SePlay(const char* path);     /* plays a streamed SE */
void SeStop();                     /* stops the streamed SE */
void SeLoadStatic(char** paths, int n);  /* loads the static SEs */
void SeRemoveStatic();                     /* frees them */
void SePlayStatic(int n);                /* plays a static SE */
void SeStopStatic(int n);                /* stops one */

/* Plays (command 1) or stops (2) an SE of SE.TAB. */
void SlgSeCommand(int se, int command)
{
    switch (command) {
    case 1:
        switch (SLG_SE[se].mode) {
        case 0:
            if (SLG_SE[se].path) {
                SePlay(SLG_SE[se].path);
                DebugTrace2("SePlay: No%d %s\n", se, SLG_SE[se].path);
            } else DebugTrace1("SePlay: SeNo %d is no file!\n", se);
            break;
        case 1:
            DebugTrace1("SePlayStatic: SeNo %d.\n", se);
            SePlayStatic(SLG_SE[se].staticIndex);
            break;
        }
        break;
    case 2:
        switch (SLG_SE[se].mode) {
        case 0:
            if (SLG_SE[se].path) {
                DebugTrace1("SeStop: SeNo %d.\n", se);
                SeStop();
            }
            break;
        case 1:
            DebugTrace1("SeStopStatic: SeNo %d.\n", se);
            SeStopStatic(SLG_SE[se].staticIndex);
            break;
        }
        break;
    }
}

void SlgPlaySe(int se)
{
    g_slgLastSe = se;
    SlgSeCommand(se, 1);
}

void func_004727E0();

/* An animation's sound command (unclear whose): -1 func_004727E0, -2 the attack voice is due, -3 D_00ADFEE8,
   -9 stops the last SE, below -9 plays SE -n. */
void SlgAnimeSoundCommand(short n)
{
    if (n < 0) {
        switch (n) {
        case -1:
            func_004727E0();
            return;
        case -2:
            DebugTrace1("Attack Voice %d.\n", g_slgAttackVoice);
            g_slgAttackVoiceDue = 1;
            return;
        case -3:
            D_00ADFEE8 = 1;
            return;
        case -9:
            SlgSeCommand(g_slgLastSe, 2);
            return;
        default:
            if (n < -9) SlgPlaySe(~(int)n + 1);
        }
    }
}

void SlgPlayVoice(int voice);

void SlgPlayAttackVoice(void)
{
    if (g_slgAttackVoice >= 0) SlgPlayVoice(g_slgAttackVoice);
}

/* Plays a voice of VOICE.TAB (sakura2\Voice\...), stopping the one before. */
void SlgPlayVoice(int voice)
{
    char buf[256];
    VoiceStop();
    if (voice >= 0 && g_slgVoiceFiles[voice]) {
        wsprintfA(buf, "%s%s", "sakura2\\Voice\\", g_slgVoiceFiles[voice]);
        DebugTrace1("Voice = %s\n", buf);
        VoicePlay(buf);
    }
}

/* 1 before chapter 8, 2 from it on (unclear what for). */
int func_0046B900()
{
    GameState* state = GetGameState();
    return (state->scene & 0xff00) < 0x800 ? 1 : 2;
}

/* Picks the attack voice of an actor's attack (its unit type's VOICE.TAB lists: a random ATTACK one, the first
   CRITICAL, the D_00AF2362th SPECIAL, the first GATTAI). */
void SlgPickAttackVoice(SlgActor* actor)
{
    extern signed char D_00AF2362;
    g_slgAttackVoice = -1;
    SlgVoiceList* lists = SLG_VOICES[actor->unitType];
    if (lists) {
        short n = lists[0].count;
        short index;
        short* voices;
        switch (actor->unit.attackKind) {
        case ATTACK_CRITICAL:
            voices = lists[2].voices;
            index = 0;
            break;
        case ATTACK_NORMAL:
            if (n <= 0) return;
            index = (SlgRand27() >> 1) % n;
            voices = lists[0].voices;
            break;
        case ATTACK_SPECIAL:
            index = D_00AF2362;
            voices = lists[4].voices;
            break;
        case ATTACK_GATTAI:
            index = 0;
            voices = lists[5].voices;
            break;
        default:
            return;
        }
        if (voices) g_slgAttackVoice = voices[index];
    }
}

/* Picks one of the SPECIAL voices of an actor's unit type. */
void SlgSelectAttackVoice(SlgActor* actor, short index)
{
    g_slgAttackVoice = -1;
    SlgVoiceList* lists = SLG_VOICES[actor->unitType];
    if (lists) {
        short* voices = lists[4].voices;
        if (voices && lists[4].count > index && index >= 0) g_slgAttackVoice = voices[index];
    }
}

void func_0046BA10(void)
{
}

/* The music's volume fades. */
#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void SlgFadeBgmToHalfSlow(void)
{
    BgmSetVolume(50, 200);
}
#pragma optimize("", on)

void SlgFadeBgmToFullSlow(void)
{
    BgmSetVolume(100, 128);
}

void SlgFadeBgmTo87(void)
{
    BgmSetVolume(87, 30);
}

void SlgFadeBgmToFull(void)
{
    BgmSetVolume(100, 30);
}

void SlgStopBgm(void)
{
    BgmStop();
}

void SlgPlayBgm(int bgm);

void SlgPlayGameOverBgm(void)
{
    SlgPlayBgm(15);
}

void SlgDecodeMusicTask(SlgTask* task);

/* Plays a battle music (sakura1\bgm\SMnn.wav) by a task, after the one playing has faded out. */
void SlgPlayBgm(int bgm)
{
    extern int g_slgMainState;   /* the SLG's main task (text_0046D500) */
    D_00ADA7C0 = bgm;
    SlgStartTask(g_slgMainState, SlgDecodeMusicTask, "SakuraSlgFunc::decodeMusic");
    DebugTrace1("SLG:BGMPlayStart: BGMNo %d\n", bgm);
}

/* "SakuraSlgFunc::decodeMusic": fades the music playing out, then plays D_00ADA7C0's. */
void SlgDecodeMusicTask(SlgTask* task)
{
    char buf[256];
    switch (task->state) {
    case 0:
        if (!BgmIsStopped()) {
            BgmSetVolume(50, 25);
            ++task->state;
        } else task->state = 2;
        break;
    case 1:
        if (BgmFadeDone()) ++task->state;
        break;
    case 2:
        wsprintfA(buf, "%sSM%02d%s", "sakura1\\bgm\\", D_00ADA7C0, ".wav");
        DebugTrace1("SLG:BGMPlay: %s\n", buf);
        BgmPlay(buf);
        BgmSetVolume(100, 0);
        ++task->state;
        break;
    case 3:
        if (BgmFadeDone()) SlgEndTask(task);
        break;
    }
}

void SlgShowActor(SlgActor* actor);

/* Shows the actors with flag 0x8000 again (flag 0x80 set; SlgShowActor), with g_slgFlags' 0x60 cleared and 6 set (unclear what
   0x8000 is: func_004747B0 hides them). */
void func_0046BBA0()
{
    *(unsigned short*)&g_slgFlags = (*(unsigned*)&g_slgFlags & 0xff9f) | 6;
    int i = 0;
    if (i < (unsigned short)*(unsigned*)&g_slgState.actorCount) {
        unsigned* flags = &g_slgState.actors[0].flags;   /* (the game's: a pointer to the member, the actor 11 ints before it) */
        do {
            unsigned f = *flags;
            if (f != 255 && (f & 32768)) {
                *flags = f | 128;
                SlgShowActor((SlgActor*)(flags - 11));
            }
            ++i;
            flags += sizeof(SlgActor) / 4;
        } while (i < (int)SLG_ACTOR_COUNT32);
    }
}

void func_0046BC00(void)
{
}

#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void func_0046BC10(void)
{
}
#pragma optimize("", on)

/* Stops the music, the SE and the voice. */
void SlgStopSounds()
{
    BgmStop();
    SeStop();
    VoiceStop();
}

/* Whether the cursor moved (always while an event moves it). */
int SlgCursorMoved(void)
{
    if (g_slgEventCursor != 0) {
        return 1;
    }
    return MouseMoved();
}

/* The cursor's position, from the screen's centre (the event's while it moves it). */
void SlgGetCursorPos(int* xy)
{
       /* the event's cursor (16.16, from the centre) */
    if (!g_slgEventCursor) {
        xy[0] = GetCursorX() - 320;
        xy[1] = GetCursorY() - 240;
        return;
    }
    xy[0] = (short)(g_slgState.cursorX >> 16);
    xy[1] = (short)(g_slgState.cursorY >> 16);
}

/* Moves the cursor (from the screen's centre). */
void SlgMoveCursor(int x, int y)
{
    MoveCursor(x + 0x140, y + 0xf0);
}

/* A line scroll ("Kamui::LineScroll", "Amateras::LineScroll" ...: SlgStartLineScroll's task's data): a picture cut into
   lines, each shifted sideways along a sine wave, the lines scrolling down. */
struct SlgLineScroll {
    int surface;            /* +0x00 the picture's */
    int margin;             /* +0x04 the picture's left edge (cut from -margin, width + 2 margins wide) */
    int top;                /* +0x08 */
    int width;              /* +0x0C */
    int height;             /* +0x10 */
    int lineHeight;         /* +0x14 */
    int lines;              /* +0x18 height / lineHeight */
    int amplitude;          /* +0x1C the wave's, 16.16 */
    int amplitudeStart;     /* +0x20 */
    int amplitudeGrowth;    /* +0x24 a frame */
    int amplitudeMax;       /* +0x28 */
    int scroll;             /* +0x2C 16.16 */
    int scrollSpeed;        /* +0x30 a frame */
    int shownHeight;        /* +0x34 the lines drawn: shownHeight / lineHeight */
    int wrapHeight;         /* +0x38 the scroll wraps round at it */
    int lineAngle;          /* +0x3C the wave's angle from a line to the next (512 to the turn) */
    int angleSpeed;         /* +0x40 a frame */
    int plane;              /* +0x44 */
    int depth;              /* +0x48 */
    int colorKey;           /* +0x4C */
    int* sprites;           /* +0x50 the lines' */
    int* shown;             /* +0x54 their drawn sprites */
    int alpha;              /* +0x58 */
};
LAYOUT_CHECK(SlgLineScroll, sizeof(SlgLineScroll) == 0x5C && OFFSET_IS(SlgLineScroll, sprites, 0x50));

void SlgLineScrollTask(SlgTask* task);
int FreeSpriteVar(int* id);
void SlgEndDataTask(SlgTask* task);         /* ends an SLG task */
void SetSprBufPos(int id, int x, int y);
void SetSprBufAlpha(int id, int alpha);
int SlgFxMul(int a, int b);
SlgTask* SlgStartDataTask(SlgTaskProc proc, int size, const char* name);
int NewSpriteFromSurface(int x, int y, IDirectDrawSurface* surface, RECT* src, int video);

/* Starts a line scroll of a surface's picture (its state 0: SlgNextTaskState starts it, SlgStopTask ends it). */
SlgTask* SlgStartLineScroll(int surface, int margin, int top, int width, int height, int lineHeight, int plane, int colorKey,
                       int depth, const char* name)
{
    RECT rect;
    SlgTask* task = SlgStartDataTask(SlgLineScrollTask, sizeof(SlgLineScroll), name);
    SlgLineScroll* ls = (SlgLineScroll*)task->data[0];
    ls->surface = surface;
    ls->margin = margin;
    ls->top = top;
    ls->width = width + margin * 2;
    ls->height = height;
    ls->lineHeight = lineHeight;
    int lines = height / lineHeight;
    ls->lines = lines;
    ls->amplitude = 0x100000;
    ls->amplitudeStart = 0x100000;
    ls->amplitudeGrowth = 0;
    ls->amplitudeMax = 0x100000;
    ls->scroll = 0;
    ls->scrollSpeed = 0;
    ls->shownHeight = height;
    ls->wrapHeight = height;
    ls->lineAngle = 4;
    ls->angleSpeed = 4;
    ls->plane = plane;
    ls->depth = depth;
    ls->colorKey = colorKey;
    ls->alpha = 256;
    ls->sprites = (int*)::operator new(lines * 4);
    ls->shown = (int*)::operator new(ls->lines * 4);
    if (ls->lines > 0) {
        int n = 0;
        do {
            int lineTop = ls->lineHeight * n;
            int lineBottom = lineTop + ls->lineHeight;
            SetRect(&rect, 0, lineTop, ls->width, lineBottom);
            int id = ls->surface;
            int x = -ls->margin;
            ls->sprites[n] = NewSpriteFromSurface(x, 0, GetSurface(id), &rect, 0);
            ++n;
        } while (n < ls->lines);
    }
    return task;
}

/* The line scroll's task: 1 draws the lines, 2 moves them every frame; 100 (or any other) frees them and ends. */
void SlgLineScrollTask(SlgTask* task)
{
    SlgLineScroll* ls = (SlgLineScroll*)task->data[0];
    int i;
    switch (task->state) {
    default:
        for (i = 0; i < ls->lines; ++i) {
            RemoveSprBufVar(&ls->shown[i]);
            FreeSpriteVar(&ls->sprites[i]);
        }
        ::operator delete(ls->shown);
        ::operator delete(ls->sprites);
        SlgEndDataTask(task);
        return;
    case 2: {
        ls->amplitude = ls->amplitudeGrowth * task->frames + ls->amplitudeStart;
        if (ls->amplitude > ls->amplitudeMax) ls->amplitude = ls->amplitudeMax;
        ls->scroll = ls->scrollSpeed * task->frames;
        short angle = ((short)ls->angleSpeed * (short)task->frames) & 511;
        for (i = 0; i < ls->shownHeight / ls->lineHeight; ++i) {
            int x = (short)(SlgFxMul(ls->amplitude, SlgSin((int)angle) << 2) >> 16);
            int y = ((short)(ls->scroll >> 16) + ls->lineHeight * i) % ls->wrapHeight + ls->top;
            SetSprBufPos(ls->shown[i], x, y);
            SetSprBufAlpha(ls->shown[i], ls->alpha);
            angle = ((short)ls->lineAngle * (short)ls->lineHeight + angle) & 511;
        }
        SetRedraw(ls->plane, 1);
        return;
    }
    case 1: {
        for (i = 0; i < ls->shownHeight / ls->lineHeight; ++i) {
            int y = ls->lineHeight * i + ls->top;
            ls->shown[i] = SlgPutSprite("B", ls->sprites[i], 0, y, ls->plane, ls->colorKey, ls->depth, 0);
            SetSprBufAlpha(ls->shown[i], ls->alpha);
        }
        char state = task->state + 1;
        task->startTime = task->now;
        task->state = state;
    }
    case 0:
        return;
    }
}

/* The line scroll's settings: */
void SlgSetLineScrollAlpha(SlgTask* task, int alpha)
{
    if (task != 0) {
        ((SlgLineScroll*)task->data[0])->alpha = alpha;
    }
}

void SlgSetLineScrollWave(SlgTask* task, int lineAngle, int angleSpeed)
{
    if (task != 0) {
        SlgLineScroll* ls = (SlgLineScroll*)task->data[0];
        ls->lineAngle = lineAngle;
        ls->angleSpeed = angleSpeed;
    }
}

void SlgSetLineScrollAmplitude(SlgTask* task, int amplitude, int max, int growth)
{
    if (task != 0) {
        SlgLineScroll* ls = (SlgLineScroll*)task->data[0];
        ls->amplitude = amplitude;
        ls->amplitudeGrowth = growth;
        ls->amplitudeStart = amplitude;
        ls->amplitudeMax = max;
    }
}

void SlgSetLineScrollScroll(SlgTask* task, int shownHeight, int wrapHeight, int scrollSpeed)
{
    if (task != 0) {
        SlgLineScroll* ls = (SlgLineScroll*)task->data[0];
        ls->shownHeight = shownHeight;
        ls->scroll = 0;
        ls->wrapHeight = wrapHeight;
        ls->scrollSpeed = scrollSpeed;
    }
}

/* Starts a line scroll's next state (0 to 1: drawn). */
void SlgNextTaskState(SlgTask* task)
{
    if (task != 0) {
        task->state = task->state + 1;
    }
}

/* Ends a line scroll. */
void SlgStopTask(SlgTask* task)
{
    if (task != 0) {
        task->state = 100;
    }
}

/* A name's value in a name table (-1: none). */
int SlgFindName(SlgName* table, const char* name)
{
    int value = -1;
    int i;
    for (i = 0; table[i].name; ++i) {
        if (strcmp(table[i].name, name) == 0) {
            value = table[i].value;
            break;
        }
    }
    return value;
}

/* A value's name in a name table (0: none). */
const char* SlgNameOf(SlgName* table, int value)
{
    const char* name = 0;
    int i = 0;
    for (i = 0; table[i].name; ++i) {
        if (table[i].value == value) {
            name = table[i].name;
            break;
        }
    }
    return name;
}

/* D_00542F30's second value for a unit type (-1: none). */
int SlgUnitTypeCharacter(int unitType)
{
    int i;
    for (i = 0; i < 52; ++i)
        if (D_00542F30[i][0] == unitType) return D_00542F30[i][1];
    return -1;
}

/* The image set (g_slgImageSetNames's) of an attack's body, by the attack's kind ("GetAtkBodyUnitAnmfromAtkType"). */
int SlgGetAttackBodySet(int kind)
{
    int i;
    for (i = 0; g_slgAttackImageSets[i * 3] >= 0; ++i) {
        if (g_slgAttackImageSets[i * 3] == kind) return g_slgAttackImageSets[i * 3 + 1];
    }
    DebugTrace0("GetAtkBodyUnitAnmfromAtkType: ATK TYPE %d is not installed!\n");   /* (the game passes no number) */
    return 0;
}

/* The image set of an attack's effect ("GetAtkEffectUnitAnmfromAtkType"). */
int SlgGetAttackEffectSet(int kind)
{
    int i;
    for (i = 0; g_slgAttackImageSets[i * 3] >= 0; ++i) {
        if (g_slgAttackImageSets[i * 3] == kind) return g_slgAttackImageSets[i * 3 + 2];
    }
    DebugTrace0("GetAtkEffectUnitAnmfromAtkType: ATK TYPE %d is not installed!\n");
    return 0;
}

int SlgLoadAttackBgRect(SlgActor* actor, int index, int surface, RECT* rect);

int SlgLoadAttackBg(SlgActor* actor, int index, int surface)
{
    return SlgLoadAttackBgRect(actor, index, surface, 0);
}

int SlgLoadUnitPicture(int unitType, int set, int index, int surface, int flags);

/* Loads an actor's attack's background (SPECIAL_BG, GATTAI_BG) onto a surface; its rectangle into rect. 1: loaded. */
int SlgLoadAttackBgRect(SlgActor* actor, int index, int surface, RECT* rect)
{
    int set;
    switch (actor->unit.attackKind) {
    case ATTACK_SPECIAL:
        set = 10;
        break;
    case ATTACK_GATTAI:
        set = 17;
        break;
    default:
        return 0;
    }
    int result = SlgLoadUnitPicture(actor->unitType, set, index, surface, 0);
    if (result == 1 && rect) GetLastPictureRect(rect);
    return result;
}

int ResizePlane(int plane, int field_04, unsigned width, unsigned height);
void DrawSpriteOn(int id, int x, int y, int surface, int colorKey);

/* Loads an actor's attack's background onto a surface, then tiles it nx by ny (unclear: the loops go to height
   and width). */
int SlgLoadAttackBgTiled(SlgActor* actor, int index, int surface, unsigned width, unsigned height, int nx, int ny)
{
    RECT rect;
    if (SlgLoadAttackBg(actor, index, surface)) {
        SetRect(&rect, 0, 0, width, height);
        int sprite = NewSpriteFromSurface(0, 0, GetSurface(surface), &rect, 0);
        ResizePlane(surface, 1, width * nx, height * ny);
        for (unsigned y = 0; y < height; ++y)
            for (unsigned x = 0; x < width; ++x) DrawSpriteOn(sprite, x * width, y * height, surface, 0);
        FreeSpriteVar(&sprite);
        return 1;
    }
    return 0;
}

int SlgIsNight();   /* (bool: called as returning int) */

/* Loads one of a unit type's image sets (UnitAnm.TAB's; darker at night unless its SHADE says otherwise). */
int SlgLoadUnitImages(int unitType, int set)
{
    char buf[256];
    SlgAnimeFile* file = g_slgUnitImages[unitType][set];
    int result = 0;
    if (file) {
        strcpy(buf, "sakura2\\");
        strcat(buf, file->path);
        int alpha = 256;
        if (SlgIsNight() && !g_slgUnitImages[unitType][set]->shade) alpha = 204;
        result = LoadAnimeSetAlpha(buf, alpha);
    } else
        DebugTrace2("UID:%d %s is not described in UnitAnm Table!\n", unitType, g_slgImageSetNames[set].name);
    return result;
}

int SlgReleaseImages(int* set)
{
    return ReleaseSpriteSet(set);
}

/* Loads a picture of a unit type's image set (LoadSpx's index) onto a surface. */
int SlgLoadUnitPicture(int unitType, int set, int index, int surface, int flags)
{
    char buf[256];
    SlgAnimeFile* file = g_slgUnitImages[unitType][set];
    int result = 0;
    if (file) {
        strcpy(buf, "sakura2\\");
        strcat(buf, file->path);
        result = LoadSpx(buf, index, surface, flags);
    } else
        DebugTrace2("UID:%d %s is not described in UnitAnm Table!\n", unitType, g_slgImageSetNames[set].name);
    return result;
}

void SlgFreeEventAnmTable();
void SlgFreeUnitAnmTable();
void SlgFreeVoiceTable();
void SlgFreeSeTable();

/* Loads an event NPC's image set (EventAnm.TAB's; its unit type 80 + NPCID). */
int SlgLoadNpcImages(int unitType)
{
    char buf[256];
    int result = 0;
    unitType -= 0x50;
    SlgAnimeFile* file = g_slgNpcImages[unitType];
    if (file) {
        strcpy(buf, "sakura2\\");
        strcat(buf, file->path);
        int alpha = 256;
        if (SlgIsNight() && !g_slgNpcImages[unitType]->shade) alpha = 204;
        result = LoadAnimeSetAlpha(buf, alpha);
    }
    return result;
}

int SlgReleaseNpcImages(int* set)
{
    return ReleaseSpriteSet(set);
}

void SlgLoadSeTable();
void SlgLoadVoiceTable();
void SlgLoadUnitAnmTable();
void SlgLoadEventAnmTable();

/* Loads the SLG's tables once: SE.TAB, VOICE.TAB, UnitAnm.TAB, EventAnm.TAB (SlgFreeTables frees them). */
void SlgLoadTables(void)
{
    if (g_slgTablesLoaded == 0) {
        SlgLoadSeTable();
        SlgLoadVoiceTable();
        SlgLoadUnitAnmTable();
        SlgLoadEventAnmTable();
        g_slgTablesLoaded = 1;
    }
}

extern int D_00AEAF1C;   /* 1: the battle is already set up (text_0046D500): the static SEs stay loaded */

/* Loads SE.TAB (" No file LOADMODE" a line), then the STATIC SEs' files, each once. */
void SlgLoadSeTable()
{
    int id, n = 0;
    TextFile f;
    char path[256], type[256], name[256], line[256];
    strcpy(path, "sakura2\\");
    g_slgStaticSeCount = 0;
    strcat(path, "SE.TAB");
    if (f.Open((int)path)) {
        while (!f.AtEnd()) {
            f.ReadLine(line, 256);
            type[0] = 0;
            name[0] = 0;
            int fields = sscanf(line, " %d %s %s", &id, name, type);
            ++n;
            if (fields >= 2) {
                if (id >= 512) DebugTrace2("SeTable: Se No(%d >= %d) is to large!\n", id, 512);
                wsprintfA(path, "%s%s", "sakura2\\SE\\", name);
                _strupr(path);
                int mode = SlgFindName(g_slgSeModes, type);
                if (mode < 0) {
                    DebugTrace3("%s:%d: Error: No match LOADMODE '%s'.\n", "SE.TAB", n, type);
                    break;
                }
                char* copy = (char*)::operator new(lstrlen(path) + 1);
                SLG_SE[id].path = copy;
                strcpy(copy, path);
                SLG_SE[id].mode = mode;
                switch (mode) {
                case 0:
                    SLG_SE[id].staticIndex = -1;
                    break;
                case 1: {
                    int i = 0;
                    for (; i < g_slgStaticSeCount; ++i)
                        if (!lstrcmp(g_slgStaticSeFiles[i], SLG_SE[id].path)) break;
                    if (i == g_slgStaticSeCount) {
                        g_slgStaticSeFiles[i] = SLG_SE[id].path;
                        ++g_slgStaticSeCount;
                    }
                    SLG_SE[id].staticIndex = i;
                    break;
                }
                }
            }
        }
    }
    if (!D_00AEAF1C) {
        DebugTrace1("Slg::Now Loading Slg Static SE Data (Num:%d)...\n", g_slgStaticSeCount);
        SeLoadStatic(g_slgStaticSeFiles, g_slgStaticSeCount);
    }
}

/* The stream is a class with a destructor (an istrstream). Both tests are inverted in the game (`== 0`), so each
   delete happens only for a null pointer: the char buffer's still calls operator delete(0), the stream's folds to
   nothing but leaves the copy VC6 makes of a delete operand in its stack slot. */
struct Stream_0046C8F0 { ~Stream_0046C8F0(); };
struct CFile_0046C8F0 { int handle,size; char *buffer; Stream_0046C8F0 *stream; void func_0046C8F0(); };
void CFile_0046C8F0::func_0046C8F0() { if(handle!=-1) FileClose(handle); if(buffer==0) delete buffer; if(stream==0) delete stream; }

/* Loads VOICE.TAB: "number file" lines name the voices' files; "UNIT COMMAND number ..." lines a unit type's voice
   list for a command (g_slgVoiceCommands's). */
void SlgLoadVoiceTable()
{
    int id, n = 0;
    TextFile f;
    char type[256], name[256], path[256], line[256];
    short ids[256];
    char tail[4096], rest[4096];
    memset(g_slgVoiceFiles, 0, sizeof(g_slgVoiceFiles));
    strcpy(path, "sakura2\\");
    id = 5000;
    strcat(path, "VOICE.TAB");
    if (f.Open((int)path)) {
        while (!f.AtEnd()) {
            f.ReadLine(line, 256);
            type[0] = 0;
            sscanf(line, " %s %s %[^\n]", type, name, rest);
            ++n;
            if (type[0] == '#' || !type[0]) continue;
            int unitType = SlgFindName(g_slgUnitTypeNames, type);
            if (unitType < 0) {
                if (sscanf(type, " %d ", &id) == 1) {
                    if (id < 0 || id >= 5000) goto badid;
                } else goto badtype;
                g_slgVoiceFiles[id] = (char*)::operator new(strlen(name) + 1);
                strcpy(g_slgVoiceFiles[id], name);
            } else {
                int command = SlgFindName(g_slgVoiceCommands, name);
                if (command < 0) goto badname;
                int count = 0;
                id = -1;
                tail[0] = 0;
                sscanf(rest, " %d %[^\n] ", &id, tail);
                while (id != -1) {
                    ids[count++] = (short)id;
                    strcpy(rest, tail);
                    if (id == -1) break;
                    id = -1;
                    tail[0] = 0;
                    sscanf(rest, " %d %[^\n] ", &id, tail);
                }
                /* (the game's form: the list's byte offset in the table, with the count's and the voices' arrays
                   addressed apart; SLG_VOICES[unitType][command] gives the registers in the other order) */
                command = (command + unitType * 6) * 8;
                *(short*)((char*)D_00AE2A34 + command) = (short)count;
                if (count > 0) {
                    *(short**)((char*)g_slgVoiceLists + command) = (short*)::operator new(count * 2);
                    for (int i = 0; i < count; ++i) (*(short**)((char*)g_slgVoiceLists + command))[i] = ids[i];
                }
            }
        }
    }
    goto done;
badid:
    DebugTrace3("%s:%d: Error: VoiceNo %d is Illegal.\n", "VOICE.TAB", n, id);
    goto done;
badtype:
    DebugTrace3("%s:%d: Error: No match UnitID '%s'.\n", "VOICE.TAB", n, type);
    goto done;
badname:
    DebugTrace3("%s%d : Error: No match Command '%s'.\n", "VOICE.TAB", n, name);
done:;
}

/* Loads UnitAnm.TAB ("UNIT SET file SHADE: shade" a line): each unit type's image sets, a file named twice
   loaded once. */
void SlgLoadUnitAnmTable()
{
    int n = 0;
    TextFile f;
    int unitType, set, shade, i, j;
    SlgAnimeFile **slot, **row, **scan;
    char path[256], type[256], name[256], group[256], line[256];
    memset(g_slgUnitImages, 0, sizeof(g_slgUnitImages));
    strcpy(path, "sakura2\\");
    strcat(path, "UnitAnm.TAB");
    if (f.Open((int)path)) {
        while (!f.AtEnd()) {
            f.ReadLine(line, 256);
            path[0] = 0;
            group[0] = 0;
            type[0] = 0;
            sscanf(line, " %s %s %s SHADE: %s ", type, name, path, group);
            _strupr(path);
            ++n;
            if (type[0] == '#' || type[0] == 0) continue;
            unitType = SlgFindName(g_slgUnitTypeNames, type);
            set = SlgFindName(g_slgImageSetNames, name);
            shade = SlgFindName(g_slgShades, group);
            if (unitType < 0) goto badrow;
            if (set < 0) goto badcol;
            slot = &g_slgUnitImages[unitType][set];
            if (*slot) goto duplicate;
            row = g_slgUnitImages[0];
            i = 0;
            do {
                scan = row;
                j = 0;
                do {
                    if (*scan && !strcmp((*scan)->path, path)) goto found;
                    ++j;
                    ++scan;
                } while (j < 23);
                ++i;
                row += 23;
            } while ((int)row < (int)&g_slgLastSe);   /* (the table's end: a signed comparison, as the game's) */
            goto create;
        found:
            *slot = g_slgUnitImages[i][j];
            ++(*slot)->refs;
            continue;
        create:
            {
                SlgAnimeFile* file = (SlgAnimeFile*)::operator new(sizeof(SlgAnimeFile));
                *slot = file;
            }
            (*slot)->path = (char*)::operator new(strlen(path) + 1);
            {
                SlgAnimeFile* file = *slot;   /* (the game's: a local of its own, else a stack slot more) */
                strcpy(file->path, path);
            }
            (*slot)->refs = 1;
            (*slot)->shade = shade;
        }
    }
    goto done;
badrow:
    DebugTrace3("%s:%d: Error: No match ID '%s'.\n", "UnitAnm.TAB", n, type);
    goto done;
badcol:
    DebugTrace3("%s:%d: Error: No match Command '%s'.\n", "UnitAnm.TAB", n, name);
    goto done;
duplicate:
    DebugTrace4("%s:%d: Error: %s %s is defined multiplily.\n", "UnitAnm.TAB", n, g_slgUnitTypeNames[unitType].name,
                g_slgImageSetNames[set].name);
done:
    return;
}

/* Loads EventAnm.TAB's lines of this battle ("MAP: n NPCID: id file SHADE: shade"): the event NPCs' image sets. */
void SlgLoadEventAnmTable()
{
    int id, n = 0, map;
    TextFile f;
    int shade, current, i, fields;
    char path[256], type[256], line[256];
    current = GetSystemData()->slgStage + 1;
    memset(g_slgNpcImages, 0, 256);
    strcpy(path, "sakura2\\");
    strcat(path, "EventAnm.TAB");
    if (f.Open((int)path)) {
        while (!f.AtEnd()) {
            f.ReadLine(line, 256);
            id = -1;
            map = -1;
            type[0] = 0;
            path[0] = 0;
            fields = sscanf(line, " MAP: %d NPCID: %d  %s SHADE: %s", &map, &id, path, type);
            _strupr(path);
            ++n;
            if (fields >= 3 && map == current) {
                shade = SlgFindName(g_slgShades, type);
                if (id < 0 || id >= 64) {
                    DebugTrace3("%s:%d: Error: Illegal NPCID %d.\n", "EventAnm.TAB", n, id);
                    break;
                }
                if (g_slgNpcImages[id]) {
                    DebugTrace3("%s:%d: Error: NPCID %d is defined multiplily.\n", "EventAnm.TAB", n, id);
                    break;
                }
                for (i = 0; i < 52; ++i) {
                    if (g_slgNpcImages[i] && !strcmp(g_slgNpcImages[i]->path, path)) goto found;
                }
                g_slgNpcImages[id] = (SlgAnimeFile*)::operator new(sizeof(SlgAnimeFile));
                g_slgNpcImages[id]->path = (char*)::operator new(strlen(path) + 1);
                strcpy(g_slgNpcImages[id]->path, path);
                g_slgNpcImages[id]->refs = 1;
                g_slgNpcImages[id]->shade = shade;
            }
        next:;
        }
    }
    return;
found:
    g_slgNpcImages[id] = g_slgNpcImages[i];
    ++g_slgNpcImages[id]->refs;
    goto next;
}

/* Frees the SLG's tables (SlgLoadTables's). */
void SlgFreeTables(void)
{
    if (g_slgTablesLoaded == 1) {
        SlgFreeEventAnmTable();
        SlgFreeUnitAnmTable();
        SlgFreeVoiceTable();
        SlgFreeSeTable();
        g_slgTablesLoaded = 0;
    }
}

/* Frees SE.TAB's (and the static SEs, unless the battle stays set up). */
void SlgFreeSeTable()
{
    if (!D_00AEAF1C) {
        DebugTrace1("Slg::Free Slg Static SE Data (Num:%d)...\n", g_slgStaticSeCount);
        SeRemoveStatic();
    }
    g_slgStaticSeCount = 0;
    SlgSeEntry* se = SLG_SE;
    do {
        if (se->path) {
            ::operator delete(se->path);
            se->path = 0;
        }
        ++se;
    } while ((int)se < (int)g_slgVoiceLists);
}

/* Frees VOICE.TAB's: the voice lists, the voices' files. */
void SlgFreeVoiceTable()
{
    SlgVoiceList* list = SLG_VOICES[0];
    do {
        int n = 6;
        do {
            short* voices;
            if (list && (voices = list->voices) != 0 && list->count) {
                ::operator delete(voices);
                list->voices = 0;
                list->count = 0;
            }
            ++list;
        } while (--n);
    } while ((int)list < (int)D_00AE33F0);
    char** voice = g_slgVoiceFiles;
    do {
        ::operator delete(*voice);
        ++voice;
    } while ((int)voice < (int)&g_slgFade);
}

/* Frees UnitAnm.TAB's (a file when its last entry goes). */
void SlgFreeUnitAnmTable()
{
    SlgAnimeFile** p = g_slgUnitImages[0];
    do {
        int n = 0x17;
        do {
            SlgAnimeFile* file = *p;
            if (file) {
                file->refs--;
                if ((*p)->refs == 0) {
                    ::operator delete((*p)->path);
                    ::operator delete(*p);
                    *p = 0;
                }
            }
            ++p;
        } while (--n);
    } while ((int)p < (int)&g_slgLastSe);
}

/* Frees EventAnm.TAB's. */
void SlgFreeEventAnmTable()
{
    SlgAnimeFile** p = g_slgNpcImages;
    do {
        SlgAnimeFile* file = *p;
        if (file) {
            file->refs--;
            if ((*p)->refs == 0) {
                ::operator delete((*p)->path);
                ::operator delete(*p);
                *p = 0;
            }
        }
        ++p;
    } while ((int)p < (int)D_00ADFEB8);
}

/* Gives the Flower Division's Koubu (side 0, characters 0-6) their full hp and kiai. */
void SlgRestoreFlowerUnits()
{
    for (int i = 0; i <= 6; ++i) {
        SlgActor* actor = FindUnitActor(0, i);
        if (actor) {
            short hp = actor->unit.maxHp, kiai = actor->unit.maxKiai;
            actor->unit.hp = hp;
            actor->unit.kiai = kiai;
        }
    }
}
