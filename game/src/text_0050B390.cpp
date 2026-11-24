/* 39 functions from 0x0050B390 to 0x0050DF80: map 04's battle scene (SAKURA2/MAP/MAP04; its scenes EVS04nnn) (g_map04Events; StartMap04Events starts them), its script functions first; it also defines globals the next scene's functions use (D_00B19EC0, D_00B1A1BC, D_00B1A1C0, D_00B1A1D8, D_00B1A1DC, D_00B2FB48). One original object: its data is its C's. */
#include "common.h"
#include "scene.h"
#include "slg.h"

extern "C" void PlayUnitOutRemark(int,int,const EventLine*);
extern "C" void PlayMostTrustedRemark(int,const EventLine*);
extern "C" void PlayActorRemark(int,int,int);
extern "C" void PlayMessageAddTrust(int,int,int);

/* A velocity or an acceleration: two separate globals the code reads as one (D_00B2FAF8 and D_00B2FAFC, D_00B1A038
   and D_00B1A03C). */
struct Pair0050BB40 { int x, y; };

void EventPlaceActor(SlgActor*);
void GetActorScreenOffset(int*, SlgActor*);
void SlgPlaySe(int);
void SlgRestartActorAnime(SlgActor*, int);
int SlgSin(int);
void SlgSetAnimeHandleDepth(int, int);
void SlgMoveAnime(int, int*);
short SlgGetPlanePriority(int);
int EventDeleteActor(void*);
int GetGameTime(...);
int SetBlendedActorsAlpha(char);
int EventDeleteUnit(int,short);
SlgActor* FindUnitActor(int, int);
void SlgTakeActorOffCell(SlgActor*);
void SlgTurnActor(SlgActor*, int);
void SlgSetActorState(SlgActor*, int);
void SlgSnapToCellHeight(short *, int, int);
void SlgPutActorOnCell(SlgActor*);
void Map03StartFallingSprites(void);

void Map04Unit50Proc(SlgActor* p,int* a);
void Map04Unit5FProc(SlgActor* a,int* b);
void Map04Unit60Proc(SlgActor* a,int* b);
void Map04Unit64Proc(SlgActor* p,int* a);
void Map04Unit62Proc(SlgActor* p, int* a);
void Map04Unit63Proc(SlgActor* p,int* a);
void Map04Unit61Proc(SlgActor* p, int* a);
void Map04Event99(void);
void Map04Event100(void);
void Map04Event101(int a);
void Map04Event102(int a);
void Map04Event103(int a);
void Map04Event104(void);
void Map04Event105(int a);
void Map04Event106(void);
void Map04Event500(int p);
void Map04Event501(int a0);
void Map04Event504(int a0);
void Map04Event505(int a0);
void Map04Event600(int a);
void Map04Event601(int a0);
void Map04Event602(int a0);
void Map04Event605(int a0);
void Map04Event606(int a0);
void Map04Event520(int a);
void Map04Event521(int a);
void Map04Event524(int a);
void Map04Event525(int a);
void Map04Event530(int a);
void Map04Event531(int a);
void Map04Event534(int a);
void Map04Event535(int a);
void EventUnitPlaceAndPlayOnceDepthDown();
void func_00518FE0();
extern char D_0054B0E4[], D_0054B0F4[], D_0054B124[], D_0054B134[], D_0054B144[], D_0054B16C[], D_0054B178[], D_0054B19C[], D_0054B1A8[], D_0054B1B4[], D_0054B1C0[], D_0054B1E4[], D_0054B1F0[], D_0054B218[], D_0054B224[], D_0054B248[], D_0054B254[], D_0054B260[], D_0054B27C[], D_0054CDF0[], D_0054EBBC[], D_0054ECC0[];   /* conditions of earlier scenes */


short D_0055048C[20] = {
    0, 0, -1, 0, -1, 0, -1, 0, -1, 0, -1, 0, -1, 0, -1, 0,
    -1, 0, -1, 0,
};
short D_005504B4[6] = {
    0, -25529, -1, 0, 0, 0,
};
int g_map04UnitSpots[14] = {
    1008, 504, 1106, 554, 1104, 604, 0, 0,
    0, 0, 910, 504, 1004, 556,
};
short D_005504F8[4] = {
    0, -25498, -1, 0,
};
void (*g_map04UnitProcs[21])() = {
    (void (*)())Map04Unit50Proc,
    (void (*)())Map04Unit50Proc,
    (void (*)())Map04Unit50Proc,
    (void (*)())Map04Unit50Proc,
    (void (*)())Map04Unit50Proc,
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
    (void (*)())Map04Unit5FProc,
    (void (*)())Map04Unit60Proc,
    (void (*)())Map04Unit61Proc,
    (void (*)())Map04Unit62Proc,
    (void (*)())Map04Unit63Proc,
    (void (*)())Map04Unit64Proc,
};
/* (the conditions are char arrays: see text_004E1350) */
char D_00550554[] = "XGU(GPL,IKA)=XF(1148,480)&YGU(GPL,IKA)=YF(1148,480);";
char D_0055058C[] = "XGU(GPL,IKA)=XF(1148,528)&YGU(GPL,IKA)=YF(1148,528);";
char D_005505C4[] = "XGU(GPL,IKA)=XF(1052,480)&YGU(GPL,IKA)=YF(1052,480);";
char D_005505FC[] = "XGU(GPL,IKA)=XF(1078,528)&YGU(GPL,IKA)=YF(1078,528);";
char D_00550634[] = "XGU(GPL,IKO)=XF(1148,480)&YGU(GPL,IKO)=YF(1148,480);";
char D_0055066C[] = "XGU(GPL,IKO)=XF(1148,528)&YGU(GPL,IKO)=YF(1148,528);";
char D_005506A4[] = "XGU(GPL,IKO)=XF(1052,480)&YGU(GPL,IKO)=YF(1052,480);";
char D_005506DC[] = "XGU(GPL,IKO)=XF(1078,528)&YGU(GPL,IKO)=YF(1078,528);";
char D_00550714[] = "XGU(GPL,ISU)=XF(1148,480)&YGU(GPL,ISU)=YF(1148,480);";
char D_0055074C[] = "XGU(GPL,ISU)=XF(1148,528)&YGU(GPL,ISU)=YF(1148,528);";
char D_00550784[] = "XGU(GPL,ISU)=XF(1052,480)&YGU(GPL,ISU)=YF(1052,480);";
char D_005507BC[] = "XGU(GPL,ISU)=XF(1078,528)&YGU(GPL,ISU)=YF(1078,528);";
char D_005507F4[] = "XGU(GPL,ISA)=XF(1148,480)&YGU(GPL,ISA)=YF(1148,480);";
char D_0055082C[] = "XGU(GPL,ISA)=XF(1148,528)&YGU(GPL,ISA)=YF(1148,528);";
char D_00550864[] = "XGU(GPL,ISA)=XF(1052,480)&YGU(GPL,ISA)=YF(1052,480);";
char D_0055089C[] = "XGU(GPL,ISA)=XF(1078,528)&YGU(GPL,ISA)=YF(1078,528);";
char D_005508D4[] = "XGU(GPL,IOG)=XF(1148,480)&YGU(GPL,IOG)=YF(1148,480);";
char D_0055090C[] = "XGU(GPL,IOG)=XF(1148,528)&YGU(GPL,IOG)=YF(1148,528);";
char D_00550944[] = "XGU(GPL,IOG)=XF(1052,480)&YGU(GPL,IOG)=YF(1052,480);";
char D_0055097C[] = "NP(IOG);";
char D_00550988[] = "XGU(GPL,IOG)=XF(1078,528)&YGU(GPL,IOG)=YF(1078,528);";
const EventLine D_00525550[2] = {
    {103, 40000}, {-1, 0},
};
const EventLine D_00525558[2] = {
    {103, 40001}, {-1, 0},
};
const EventLine D_00525560[2] = {
    {278, 40002}, {-1, 0},
};
const EventLine D_00525568[2] = {
    {279, 40041}, {-1, 0},
};
const EventLine D_00525570[2] = {
    {105, 40003}, {-1, 0},
};
const EventLine D_00525578[2] = {
    {137, 3337}, {-1, 0},
};
const EventLine D_00525580[2] = {
    {33, 40004}, {-1, 0},
};
const EventLine D_00525588[2] = {
    {15, 40005}, {-1, 0},
};
const EventLine D_00525590[3] = {
    {239, 40040}, {15, 40006}, {-1, 0},
};
const short D_0052559C[8] = {
    0, 29, 74, 0, 0, 209, 137, 0,
};
const short D_005255AC[4] = {
    239, -25528, -1, 0,
};
const short D_005255B4[4] = {
    239, -25527, -1, 0,
};
const short D_005255BC[4] = {
    239, -25526, -1, 0,
};
const EventLine D_005255C4[8] = {
    {15, 40011}, {33, 40012}, {78, 40013}, {0, 0}, {0, 0}, {213, 40015}, {141, 40014}, {-1, 0},
};
const short D_005255E4[4] = {
    239, -25520, -1, 0,
};
const EventLine D_005255EC[8] = {
    {15, 40017}, {33, 40018}, {78, 40019}, {0, 0}, {0, 0}, {213, 40021}, {141, 40020}, {-1, 0},
};
const EventLine D_0052560C[4] = {
    {13, 40022}, {278, 40023}, {15, 40024}, {-1, 0},
};
const EventLine D_0052561C[3] = {
    {278, 40025}, {276, 40026}, {-1, 0},
};
const EventLine D_00525628[3] = {
    {139, 40027}, {78, 40028}, {-1, 0},
};
const EventLine D_00525634[10] = {
    {74, 40029}, {29, 40030}, {139, 40031}, {13, 40032}, {33, 40033}, {13, 40034}, {11, 40035}, {213, 40036},
    {11, 40037}, {-1, 0},
};
const short D_0052565C[8] = {
    0, 33, 78, 0, 0, 213, 141, 0,
};
const EventLine D_0052566C[3] = {
    {36, 2029}, {36, 2027}, {31, 2028},
};
const short D_00525678[12] = {
    81, 2051, 81, 2049, 76, 2050, 108, 2073, 108, 2071, 103, 2072,
};
const short D_00525690[6] = {
    144, 2142, 144, 2140, 144, 2141,
};
const short D_0052569C[6] = {
    216, 2119, 216, 2117, 216, 2118,
};
const EventLine D_005256A8[14] = {
    {0, 0}, {0, 0}, {30, 2025}, {30, 2026}, {75, 2047}, {75, 2048}, {102, 2069}, {102, 2070}, {4, 2093},
    {4, 2094}, {210, 2115}, {210, 2116}, {138, 2138}, {138, 2139},
};
const short D_005256E0[10] = {
    36, 2023, 30, 2022, 29, 2019, 29, 2020, 29, 2021,
};
const short D_005256F4[20] = {
    81, 2045, 75, 2044, 74, 2041, 75, 2042, 74, 2043, 108, 2067, 102, 2066, 101, 2063,
    101, 2064, 101, 2065,
};
const short D_0052571C[10] = {
    144, 2136, 138, 2135, 137, 2132, 137, 2133, 137, 2134,
};
const short D_00525730[12] = {
    216, 2113, 210, 2112, 209, 2109, 209, 2110, 209, 2111, 0, 0,
};
const EventEntry g_map04Events[49] = {
    {4099, 0x8000, "", "", {99, 0}, "", {99, 0}, {0, 0}, Map04Event99},
    {4100, 0x8000, D_0054ECC0, "", {100, 0}, "", {100, 0}, {0, 0}, Map04Event100},
    {4101, 0x2, "", D_0054B27C, {101, 104}, "", {101, 0}, {102, 0}, (void (*)())Map04Event101},
    {4102, 0x2, "", D_0054B27C, {102, 104}, "", {102, 0}, {103, 0}, (void (*)())Map04Event102},
    {4103, 0x2, "", D_0054B27C, {103, 104}, "", {103, 0}, {101, 0}, (void (*)())Map04Event103},
    {4104, 0x4, "", D_00550988, {104, 0}, D_0055097C, {104, 0}, {0, 0}, Map04Event104},
    {4104, 0x4, "", D_00550944, {104, 0}, D_0055097C, {104, 0}, {0, 0}, Map04Event104},
    {4104, 0x4, "", D_0055090C, {104, 0}, D_0055097C, {104, 0}, {0, 0}, Map04Event104},
    {4104, 0x4, "", D_005508D4, {104, 0}, D_0055097C, {104, 0}, {0, 0}, Map04Event104},
    {4104, 0x4, "", D_0055089C, {104, 0}, D_0054B260, {104, 0}, {0, 0}, Map04Event104},
    {4104, 0x4, "", D_00550864, {104, 0}, D_0054B260, {104, 0}, {0, 0}, Map04Event104},
    {4104, 0x4, "", D_0055082C, {104, 0}, D_0054B260, {104, 0}, {0, 0}, Map04Event104},
    {4104, 0x4, "", D_005507F4, {104, 0}, D_0054B260, {104, 0}, {0, 0}, Map04Event104},
    {4104, 0x4, "", D_005507BC, {104, 0}, D_0054B248, {104, 0}, {0, 0}, Map04Event104},
    {4104, 0x4, "", D_00550784, {104, 0}, D_0054B248, {104, 0}, {0, 0}, Map04Event104},
    {4104, 0x4, "", D_0055074C, {104, 0}, D_0054B248, {104, 0}, {0, 0}, Map04Event104},
    {4104, 0x4, "", D_00550714, {104, 0}, D_0054B248, {104, 0}, {0, 0}, Map04Event104},
    {4104, 0x4, "", D_005506DC, {104, 0}, D_0054B218, {104, 0}, {0, 0}, Map04Event104},
    {4104, 0x4, "", D_005506A4, {104, 0}, D_0054B218, {104, 0}, {0, 0}, Map04Event104},
    {4104, 0x4, "", D_0055066C, {104, 0}, D_0054B218, {104, 0}, {0, 0}, Map04Event104},
    {4104, 0x4, "", D_00550634, {104, 0}, D_0054B218, {104, 0}, {0, 0}, Map04Event104},
    {4104, 0x4, "", D_005505FC, {104, 0}, D_0054B224, {104, 0}, {0, 0}, Map04Event104},
    {4104, 0x4, "", D_005505C4, {104, 0}, D_0054B224, {104, 0}, {0, 0}, Map04Event104},
    {4104, 0x4, "", D_0055058C, {104, 0}, D_0054B224, {104, 0}, {0, 0}, Map04Event104},
    {4104, 0x4, "", D_00550554, {104, 0}, D_0054B224, {104, 0}, {0, 0}, Map04Event104},
    {4105, 0x2, D_0054EBBC, D_0054B27C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map04Event105},
    {4106, 0x4, D_0054EBBC, D_00550988, {106, 0}, D_0055097C, {106, 0}, {0, 0}, Map04Event106},
    {4106, 0x4, D_0054EBBC, D_0055089C, {106, 0}, D_0054B260, {106, 0}, {0, 0}, Map04Event106},
    {4106, 0x4, D_0054EBBC, D_005507BC, {106, 0}, D_0054B248, {106, 0}, {0, 0}, Map04Event106},
    {4106, 0x4, D_0054EBBC, D_005506DC, {106, 0}, D_0054B218, {106, 0}, {0, 0}, Map04Event106},
    {4106, 0x4, D_0054EBBC, D_005505FC, {106, 0}, D_0054B224, {106, 0}, {0, 0}, Map04Event106},
    {500, 0x8000, "", D_0054B260, {500, 0}, D_0054B254, {500, 0}, {0, 0}, (void (*)())Map04Event500},
    {501, 0x8000, "", D_0054B248, {501, 0}, D_0054B254, {501, 0}, {0, 0}, (void (*)())Map04Event501},
    {504, 0x8000, "", D_0054B224, {504, 0}, D_0054B254, {504, 0}, {0, 0}, (void (*)())Map04Event504},
    {505, 0x8000, "", D_0054B218, {505, 0}, D_0054B254, {505, 0}, {0, 0}, (void (*)())Map04Event505},
    {520, 0x4, "", D_0054B1F0, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map04Event520},
    {521, 0x4, "", D_0054B1E4, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map04Event521},
    {524, 0x4, "", D_0054B1C0, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map04Event524},
    {525, 0x4, "", D_0054B1B4, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map04Event525},
    {530, 0x10, "", D_0054B1A8, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map04Event530},
    {531, 0x10, "", D_0054B19C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map04Event531},
    {534, 0x10, "", D_0054B178, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map04Event534},
    {535, 0x10, "", D_0054B16C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map04Event535},
    {600, 0x8, "", D_0054CDF0, {0, 0}, D_0054B144, {0, 0}, {0, 0}, (void (*)())Map04Event600},
    {601, 0x8, "", D_0054B134, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map04Event601},
    {602, 0x8, "", D_0054B124, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map04Event602},
    {605, 0x8, "", D_0054B0E4, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map04Event605},
    {606, 0x8, "", D_0054B0F4, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map04Event606},
    {0, 0, 0, 0, {0, 0}, 0, {0, 0}, {0, 0}, 0},
};

int g_map04Walk = 0;
int D_00B19EBC = 0;   /* (nothing refers to it by its address) */
int D_00B19EC0[92] = {0};
char g_map04FadeAlpha = 0;
char D_00B1A031 = 0;   /* (nothing refers to it by its address) */
short D_00B1A032 = 0;   /* (nothing refers to it by its address) */
int D_00B1A034 = 0;   /* (nothing refers to it by its address) */
int D_00B1A038 = 0;
int D_00B1A03C = 0;
int D_00B1A040[92] = {0};   /* (nothing refers to it by its address) */
int D_00B1A1B0 = 0;
int D_00B1A1B4 = 0;
int D_00B1A1B8 = 0;   /* (nothing refers to it by its address) */
int D_00B1A1BC = 0;
int D_00B1A1C0 = 0;
SlgActor* D_00B1A1C4 = 0;
SlgActor* D_00B1A1C8 = 0;
int D_00B1A1CC = 0;   /* (nothing refers to it by its address) */
int D_00B1A1D0 = 0;
int D_00B1A1D4 = 0;
int D_00B1A1D8 = 0;
int D_00B1A1DC[22080] = {0};
int D_00B2FADC = 0;
SlgActor* D_00B2FAE0 = 0;
SlgActor* D_00B2FAE4 = 0;
int D_00B2FAE8 = 0;
int D_00B2FAEC = 0;
int D_00B2FAF0[2] = {0};   /* (nothing refers to it by its address) */
int D_00B2FAF8 = 0;
int D_00B2FAFC = 0;
int D_00B2FB00 = 0;   /* (nothing refers to it by its address) */
SlgActor* D_00B2FB04 = 0;
int D_00B2FB08 = 0;
int D_00B2FB0C = 0;
short D_00B2FB10 = 0;
int g_map04Event106Unit = 0;   /* the same for Map04Event106 */
int D_00B2FB18 = 0;
int D_00B2FB1C = 0;
int D_00B2FB20 = 0;   /* (nothing refers to it by its address) */
int g_map04Event104Unit = 0;   /* the unit (0-6) standing on one of the spots Map04Event104 tests: who speaks */
int D_00B2FB28 = 0;
int D_00B2FB2C = 0;
int g_map04Walk106 = 0;
int D_00B2FB34 = 0;   /* (nothing refers to it by its address) */
int D_00B2FB38 = 0;
int D_00B2FB3C = 0;
int D_00B2FB40[2] = {0};   /* (nothing refers to it by its address) */
int D_00B2FB48 = 0;
int D_00B2FB4C = 0;   /* (nothing refers to it by its address) */
int D_00B2FB50 = 0;
SlgActor* D_00B2FB54 = 0;
int D_00B2FB58[2] = {0};   /* (nothing refers to it by its address) */
char g_map04FadeStep = 0;
int g_map04FadeDone = 0;
int D_00B2FB68 = 0;
int D_00B2FB6C = 0;
int D_00B2FB70 = 0;
int D_00B2FB74 = 0;
int D_00B2FB78 = 0;
unsigned short D_00B2FB7C = 0;
unsigned short D_00B2FB7E = 0;


void Map04Unit50Proc(SlgActor* p,int* a){
int func_004CE3E0(...),EventPlaceActor(...),GetActorScreenOffset(...),SlgSetAnimeBank(...),SlgRestartActorAnime(...),PauseAnime(...),SlgSetAnimeAlpha(...),SlgMoveAnime(...);

SlgAnime* obj=p->anime;
switch(p->state){
case 0:func_004CE3E0(p);EventPlaceActor(p);GetActorScreenOffset(a,p);SlgSetAnimeBank(obj,0);SlgRestartActorAnime(p,4);PauseAnime(obj->handle,1);SlgSetAnimeAlpha(obj,0);p->state=1;break;
case 1:EventPlaceActor(p);if(g_map04FadeDone!=1){obj->field_1E=0x7800;SlgMoveAnime(obj->handle,a);return;}obj->field_1E=0;SlgMoveAnime(obj->handle,a);p->state=2;break;
case 2:EventPlaceActor(p);SlgMoveAnime(obj->handle,a);break;
}
}

void Map04Unit5FProc(SlgActor* a,int* b){int func_004CE3E0(...),EventPlaceActor(...),GetActorScreenOffset(...),SlgRestartActorAnime(...),SlgMoveAnime(...);SlgAnime* p=a->anime;switch(a->state){case 0:p->flags&=0xfd;func_004CE3E0(a);EventPlaceActor(a);GetActorScreenOffset(b,a);p->depth=(short)0xfbb6;SlgRestartActorAnime(a,4);a->state=1;case 1:SlgMoveAnime(p->handle,b);}}

void Map04Unit60Proc(SlgActor* a,int* b){int func_004CE3E0(...),EventPlaceActor(...),GetActorScreenOffset(...),SlgRestartActorAnime(...),SlgMoveAnime(...);SlgAnime* p=a->anime;switch(a->state){case 0:func_004CE3E0(a);EventPlaceActor(a);GetActorScreenOffset(b,a);SlgRestartActorAnime(a,4);a->state=1;case 1:SlgMoveAnime(p->handle,b);}}

void Map04Unit64Proc(SlgActor* p,int* a){
int func_004CE9E0(short);
int FindUnitActor(...),func_004CE3E0(...),EventPlaceActor(...),GetActorScreenOffset(...),SlgSetAnimeBank(...),SlgSetAnimeFlags(...),SlgRestartActorAnime(...),SlgSetAnimeHandleDepth(...),SlgMoveAnime(...),SlgIsAnimeFinished(...),EventRemoveActors(...);

SlgAnime* obj=p->anime;
switch(p->state){
case 0:func_004CE9E0(p->unitType);D_00B2FB54=(SlgActor*)FindUnitActor(0,3);if(!D_00B2FB54)for(;;){}
EventPlaceActor(p);func_004CE3E0(p);GetActorScreenOffset(a,p);SlgSetAnimeBank(obj,0);SlgSetAnimeFlags(obj,1);SlgRestartActorAnime(p,4);p->state=1;break;
case 1:EventPlaceActor(p);func_004CE3E0(p);GetActorScreenOffset(a,p);
short v=D_00B2FB54->anime->depth-1;obj->depth=v;SlgSetAnimeHandleDepth(obj->handle,(int)v);SlgMoveAnime(obj->handle,a);
if(SlgIsAnimeFinished(obj)==1){EventRemoveActors(100);p->state=2;}break;
}
}

void Map04Unit62Proc(SlgActor* p, int* a)
{
    int FindEventActor(...), FindUnitActor(...), EventPlaceActor(...), GetActorScreenOffset(...), SlgSetAnimeBank(...), SlgSetAnimeFlags(...);
    int SlgRestartActorAnime(...), ClearEventActorFlags(...), EventAddActors(...), SlgSetAnimeHandleDepth(...), SlgMoveAnime(...), SlgIsAnimeFinished(...);
    SlgAnime* obj = p->anime;
    switch (p->state) {
    case 0:
        D_00B1A1C8 = (SlgActor*)FindEventActor(0x62);
        D_00B2FAE4 = (SlgActor*)FindUnitActor(0, 0);
        D_00B1A1C4 = (SlgActor*)FindEventActor(0x61);
        p->x = D_00B2FAE4->x;
        p->y = D_00B2FAE4->y;
        EventPlaceActor(p);
        GetActorScreenOffset(a, p);
        D_00B2FB08 = 0x40000;
        D_00B2FB0C = -0x60000;
        D_00B1A1D4 = 0x4000;
        SlgSetAnimeBank(obj, 3);
        SlgSetAnimeFlags(obj, 1);
        SlgRestartActorAnime(p, 4);
        ClearEventActorFlags(0, 0x80);
        EventAddActors(0x63);
        D_00B2FB68 = 0;
        p->state = 1;
    case 1:
        EventPlaceActor(p);
        obj->depth = D_00B1A1C4->anime->depth - 1;
        GetActorScreenOffset(a, p);
        SlgSetAnimeHandleDepth(obj->handle, (int)obj->depth);
        SlgMoveAnime(obj->handle, a);
        if (SlgIsAnimeFinished(obj) == 1) {
            p->moveFrom[0] = p->x;
            p->state = 2;
            p->moveFrom[1] = p->y;
            D_00B2FB18 = D_00B2FB08;
            D_00B2FB1C = D_00B2FB0C;
            D_00B2FB38 = D_00B1A1D0;
            D_00B2FB3C = D_00B1A1D4;
            obj->userStartTime = obj->userNow;
            return;
        }
        break;
    case 2: {
        int i;
        p->x = p->moveFrom[0];
        p->y = p->moveFrom[1];
        D_00B2FB08 = D_00B2FB18;
        D_00B2FB0C = D_00B2FB1C;
        D_00B1A1D0 = D_00B2FB38;
        D_00B1A1D4 = D_00B2FB3C;
        for (i = 0; i < obj->userFrames; i++) {
            int x, y;
            D_00B2FB0C += D_00B1A1D4;
            p->x += D_00B2FB08;
            p->y += D_00B2FB0C;
            x = D_00B1A1C4->x - 0x180000;
            y = D_00B1A1C4->y - 0x500000;
            if (p->x >= x) {
                p->x = x;
                D_00B2FB08 = 0;
            }
            if (p->y >= y && D_00B2FB0C > 0) {
                p->y = y;
                D_00B2FB0C = 0;
                D_00B1A1D4 = 0;
            }
        }
        EventPlaceActor(p);
        obj->depth = D_00B1A1C4->anime->depth - 1;
        GetActorScreenOffset(a, p);
        SlgSetAnimeHandleDepth(obj->handle, (int)obj->depth);
        SlgMoveAnime(obj->handle, a);
        if (D_00B1A1D4 != 0) return;
        D_00B2FB6C = 1;
        SlgSetAnimeBank(obj, 5);
        SlgRestartActorAnime(p, 4);
        p->state = 3;
    }
    case 3: {
        int xy[2]; xy[0] = D_00B1A1C4->x;
        xy[1] = D_00B1A1C4->y;
        xy[0] -= 0x180000; xy[1] -= 0x500000;
        p->x = xy[0];
        p->y = xy[1];
        EventPlaceActor(p);
        obj->depth = D_00B1A1C4->anime->depth - 1;
        GetActorScreenOffset(a, p);
        SlgSetAnimeHandleDepth(obj->handle, (int)obj->depth);
        SlgMoveAnime(obj->handle, a);
        if (D_00B2FB70 == 1) {
            SlgSetAnimeBank(obj, 1);
            SlgSetAnimeFlags(obj, 0);
            obj->flip = 0x10;
            SlgRestartActorAnime(p, 4);
            p->state = 4;
            goto L4;
        }
        break;
    }
    case 4: L4: {
        int xy[2]; xy[0] = D_00B1A1C4->x;
        xy[1] = D_00B1A1C4->y;
        xy[0] -= 0x180000; xy[1] -= 0x500000;
        p->x = xy[0];
        p->y = xy[1];
        EventPlaceActor(p);
        obj->depth = D_00B1A1C4->anime->depth - 1;
        GetActorScreenOffset(a, p);
        SlgSetAnimeHandleDepth(obj->handle, (int)obj->depth);
        SlgMoveAnime(obj->handle, a);
        p->state = 5;
        break;
    }
    case 5: {
        int xy[2];
        D_00B2FB68 = 1;
        xy[0] = D_00B1A1C4->x - 0x180000;
        xy[1] = D_00B1A1C4->y - 0x500000;
        p->x = xy[0];
        p->y = xy[1];
        EventPlaceActor(p);
        obj->field_1E = 0x6000;
        obj->depth = D_00B1A1C4->anime->depth - 1;
        GetActorScreenOffset(a, p);
        SlgSetAnimeHandleDepth(obj->handle, (int)obj->depth);
        SlgMoveAnime(obj->handle, a);
        break;
    }
    }
}

void Map04Unit63Proc(SlgActor* p,int* a) {
int EventPlaceActor(...),GetActorScreenOffset(...),SlgSetAnimeFlags(...),SlgRestartActorAnime(...),SlgSetAnimeHandleDepth(...),SlgMoveAnime(...),SlgIsAnimeFinished(...),EventRemoveActors(...),StopAnime(...);
SlgAnime* obj=p->anime;
switch(p->state) {
case 0:
p->x=D_00B1A1C8->x;
p->y=D_00B1A1C8->y;
EventPlaceActor(p); GetActorScreenOffset(a,p); SlgSetAnimeFlags(obj,1);
D_00B2FB6C=0; D_00B2FB70=0; p->state=1;
case 1:
if(D_00B2FB6C!=1) break;
SlgRestartActorAnime(p,4); GetActorScreenOffset(a,D_00B1A1C8); p->state=2;
case 2: {
p->x=D_00B1A1C8->x;
p->y=D_00B1A1C8->y;
EventPlaceActor(p);
int *v=&obj->handle;
short s=D_00B1A1C8->anime->depth-1;
obj->depth=s;
SlgSetAnimeHandleDepth(*v,(int)s); SlgMoveAnime(*v,a);
if(SlgIsAnimeFinished(obj)==1) {StopAnime(v); p->state=3;}
break;
}
case 3: D_00B2FB70=1; EventRemoveActors(99); break;
}
}
static __inline void func_0050BB40_save(SlgAnime* o)
{
    D_00B2FB28 = D_00B2FAE8;
    D_00B2FB2C = D_00B2FAEC;
    D_00B1A1B0 = D_00B2FAF8;
    D_00B1A1B4 = D_00B2FAFC;
    D_00B2FB7E = D_00B2FB7C;
    o->userStartTime = o->userNow;
}

void Map04Unit61Proc(SlgActor* p, int* a)
{
    SlgAnime* o = p->anime;
    int i;
    short s;
    switch (p->state) {
    case 0:
        p->x = 0x7600000;
        p->y = 0x2900000;
        D_00B2FAE8 = p->x;
        D_00B2FAEC = p->y;
        D_00B2FAF8 = 0xfffe0000;
        D_00B2FAFC = 0xffff0000;
        D_00B1A038 = 0x400;
        D_00B1A03C = 0x200;
        D_00B2FB7C = 0;
        D_00B2FB74 = 0;
        D_00B2FB78 = 0;
        EventPlaceActor(p);
        o->field_1E = 0x6000;
        GetActorScreenOffset(a, p);
        p->state = 1;
        return;
    case 1:
        SlgPlaySe(0xe2);
        D_00B2FB28 = D_00B2FAE8;
        D_00B2FB2C = D_00B2FAEC;
        p->state = 2;
        SlgRestartActorAnime(p, 4);
        func_0050BB40_save(o);
        o->userFrames = 0;
    case 2:
        D_00B2FAE8 = o->userFrames * D_00B2FAF8 + D_00B2FB28;
        D_00B2FAEC = o->userFrames * D_00B2FAFC + D_00B2FB2C;
        D_00B2FB7C = o->userFrames << 3;
        if ((*(unsigned int*)&D_00B2FB7C & 0x200) == 0x200)
            SlgSin(D_00B2FB7C);
        else
            SlgSin(D_00B2FB7C);
        p->x = D_00B2FAE8;
        p->y = D_00B2FAEC;
        EventPlaceActor(p);
        o->field_1E = 0x6000;
        o->depth = 0;
        SlgSetAnimeHandleDepth(o->handle, 0);
        SlgMoveAnime(o->handle, a);
        if (p->x <= 0x6100000) {
            p->state = 3;
            func_0050BB40_save(o);
            return;
        }
        break;
    case 3: {
        struct Pair0050BB40* v = (struct Pair0050BB40*)&D_00B2FAF8;
        struct Pair0050BB40* ac = (struct Pair0050BB40*)&D_00B1A038;
        D_00B2FAE8 = D_00B2FB28;
        D_00B2FAEC = D_00B2FB2C;
        v->x = D_00B1A1B0;
        v->y = D_00B1A1B4;
        D_00B2FB7C = D_00B2FB7E;
        for (i = 0; i < o->userFrames; i++) {
            v->y += ac->y;
            v->x += ac->x;
            if ((int)0xffff0000 <= v->x) {
                v->x = 0xffff0000;
                v->y = 0xffff8000;
            }
            D_00B2FAE8 += v->x;
            D_00B2FAEC += v->y;
            D_00B2FB7C = (D_00B2FB7C + 8) & 0x1ff;
        }
        if (D_00B2FB7C < 0x100)
            SlgSin(D_00B2FB7C);
        else
            SlgSin(D_00B2FB7C);
        p->x = D_00B2FAE8;
        p->y = D_00B2FAEC;
        EventPlaceActor(p);
        o->field_1E = 0x6000;
        o->depth = 0;
        SlgSetAnimeHandleDepth(o->handle, 0);
        SlgMoveAnime(o->handle, a);
        if (p->x <= 0x5800000) {
            p->x = 0x5800000;
            p->y = 0x1a00000;
            D_00B2FB74 = 1;
            p->state = 4;
            D_00B2FB7E = D_00B2FB7C;
            o->userStartTime = o->userNow;
            return;
        }
        break;
    }
    case 4:
        D_00B2FB7C = (o->userFrames * 4 + D_00B2FB7E) & 0x1ff;
        if (D_00B2FB7C < 0x100)
            i = -SlgSin(D_00B2FB7C) * 8;
        else
            i = -SlgSin(D_00B2FB7C) * 16;
        p->y = i + 0x1a00000;
        EventPlaceActor(p);
        o->field_1E = 0x6000;
        o->depth = 0;
        SlgSetAnimeHandleDepth(o->handle, 0);
        SlgMoveAnime(o->handle, a);
        if (D_00B2FB68 == 1) {
            SlgPlaySe(0xe2);
            D_00B2FAE8 = 0x5800000;
            D_00B2FAEC = 0x1a00000;
            D_00B2FAF8 = 0;
            D_00B2FAFC = 0;
            D_00B1A038 = -0x400;
            D_00B1A03C = -0x200;
            p->state = 5;
            func_0050BB40_save(o);
            return;
        }
        break;
    case 5: {
        struct Pair0050BB40* v = (struct Pair0050BB40*)&D_00B2FAF8;
        struct Pair0050BB40* ac = (struct Pair0050BB40*)&D_00B1A038;
        D_00B2FAE8 = D_00B2FB28;
        D_00B2FAEC = D_00B2FB2C;
        v->y = D_00B1A1B4;
        v->x = D_00B1A1B0;
        D_00B2FB7C = D_00B2FB7E;
        for (i = 0; i < o->userFrames; i++) {
            v->y += ac->y;
            v->x += ac->x;
            if ((int)0xfffe0000 >= v->x) {
                v->x = 0xfffe0000;
                v->y = 0xffff0000;
            }
            D_00B2FAE8 += v->x;
            D_00B2FAEC += v->y;
            D_00B2FB7C = (D_00B2FB7C + 8) & 0x1ff;
        }
        if (D_00B2FB7C < 0x100)
            SlgSin(D_00B2FB7C);
        else
            SlgSin(D_00B2FB7C);
        p->x = D_00B2FAE8;
        p->y = D_00B2FAEC;
        EventPlaceActor(p);
        o->field_1E = 0x6000;
        s = SlgGetPlanePriority(3) - 1;
        o->depth = s;
        SlgSetAnimeHandleDepth(o->handle, s);
        SlgMoveAnime(o->handle, a);
        if (D_00B2FAE8 <= 0x4f00000) {
            D_00B2FB78 = 1;
            p->state = 6;
            func_0050BB40_save(o);
            return;
        }
        break;
    }
    case 6: {
        struct Pair0050BB40* v = (struct Pair0050BB40*)&D_00B2FAF8;
        struct Pair0050BB40* ac = (struct Pair0050BB40*)&D_00B1A038;
        D_00B2FAE8 = D_00B2FB28;
        D_00B2FAEC = D_00B2FB2C;
        v->y = D_00B1A1B4;
        v->x = D_00B1A1B0;
        D_00B2FB7C = D_00B2FB7E;
        for (i = 0; i < o->userFrames; i++) {
            v->y += ac->y;
            v->x += ac->x;
            if ((int)0xfffe0000 >= v->x) {
                v->x = 0xfffe0000;
                v->y = 0xffff0000;
            }
            D_00B2FAE8 += v->x;
            D_00B2FAEC += v->y;
            D_00B2FB7C = (D_00B2FB7C + 8) & 0x1ff;
        }
        if (D_00B2FB7C < 0x100)
            SlgSin(D_00B2FB7C);
        else
            SlgSin(D_00B2FB7C);
        p->x = D_00B2FAE8;
        p->y = D_00B2FAEC;
        EventPlaceActor(p);
        o->field_1E = 0x6000;
        s = SlgGetPlanePriority(3) - 1;
        o->depth = s;
        SlgSetAnimeHandleDepth(o->handle, s);
        SlgMoveAnime(o->handle, a);
        break;
    }
    }
}

void Map04Event99(void)
{
extern int g_eventStep,D_00AF2390,D_00AF2394;


SlgActor *FindEventActorOf(...),*FindUnitActor(...);
int func_004CF4F0(...),EventPlayMusic(...),SlgFadeFromBlack(...),ClearEventActorFlags(...),ClearActorFlags(...),func_004CE9F0(...),EventLoadBin(...),NewEventWalk(...),func_0047A310(...),SlgSnapToCellHeight(...);
int EventWalkUnit(int,int,short,short,short,int),EventWalkActorOf(int,int,int,short,short,int);
int EventFocusUnit(...),EventMessages(...),SlgTurnActor(...),EventWait(...),SlgSetActorState(...),SetEventActorStateOf(...),EventLoadAll(...),EventScrollTo(...),EventAddActors(...),Map04FadeOutBlended(...),Map04FadeOutBlendedSlow(...),EventRemoveActors(...);
int SetActorFlags(...),SetEventActorFlags(...),SlgSetActorsFlag8(...),func_0047AC10(...),SlgFadeToBlack(...),EventFadeOutMusic(...),SlgIsFadeDone(...),SlgPlaySe(...);
int DeleteEventWalk(...),EventDeleteActorOf(...),EventDeleteUnit(...),SlgPixelToCell(...),SlgEventDone(...);
short pt[2];
short m[2];
int i,n;
SlgActor* p;
switch(g_eventStep){
case 0:
func_004CF4F0(0,3);
func_004CF4F0(2,9);
EventPlayMusic(0x1e);
g_eventStep=1;return;
case 1:
SlgFadeFromBlack(0x40);
ClearEventActorFlags(0,0x80);
ClearEventActorFlags(1,0x80);
ClearEventActorFlags(2,0x80);
ClearEventActorFlags(5,0x80);
ClearEventActorFlags(6,0x80);
for(i=0x300;i<0x700;i+=0x100){p=FindEventActorOf(0xe,i);ClearActorFlags(p,0x80);}
ClearEventActorFlags(0x17,0x80);
func_004CE9F0(0x4f100);
D_00AF2390=1;
g_eventStep=2;return;
case 2:
if(EventLoadBin("EVS04099.BIN",0x60c0000)==1){g_eventStep=3;return;}
break;
case 3:
g_map04Walk=NewEventWalk();
if(g_map04Walk!=0){func_0047A310();g_eventStep=4;return;}
break;
case 4:
if(g_map04Walk==0){g_eventStep=5;return;}
SlgSnapToCellHeight(pt,0x270,0x2ea);
n=EventWalkUnit(g_map04Walk,0,3,pt[0],pt[1],0);
if(EventFocusUnit(0,3)+n>=2){g_eventStep=5;return;}
break;
case 5:
if(EventMessages(D_00525550)==1){g_eventStep=6;return;}
break;
case 6:
SlgSnapToCellHeight(pt,0x2d0,0x2ba);
if(g_map04Walk==0||EventWalkActorOf(g_map04Walk,0xe,0x100,pt[0],pt[1],1)==1){
p=FindEventActorOf(0xe,0x100);
SlgTurnActor(p,2);
g_eventStep=7;return;}
break;
case 7:
if(EventWait(0x3c)==1){g_eventStep=8;return;}
break;
case 8:
if(func_004CF4F0(0,3)==1){
p=FindUnitActor(0,3);
if(p!=0)SlgSetActorState(p,5);
g_eventStep=9;return;}
break;
case 9:
if(EventWait(0x3c)==1){g_eventStep=10;return;}
break;
case 10:
SetEventActorStateOf(0xe,0x100,0xf);
g_eventStep=0xb;return;
case 11:
if(EventWait(0x78)==1){g_eventStep=0xc;return;}
break;
case 12:
func_0047A310();
func_004CF4F0(0,3);
g_eventStep=0xd;return;
case 13:
if(g_map04Walk==0){g_eventStep=0xc;return;}
SlgSnapToCellHeight(pt,0x35c,0x272);
n=EventWalkUnit(g_map04Walk,0,3,pt[0],pt[1],0);
if(EventFocusUnit(0,3)+n>=2){g_eventStep=0xe;return;}
break;
case 14:
if(EventMessages(D_00525558)==1){g_eventStep=0xf;return;}
break;
case 15:
SlgSnapToCellHeight(pt,0x3be,0x240);
if(g_map04Walk==0||EventWalkActorOf(g_map04Walk,0xe,0x200,pt[0],pt[1],1)==1){
p=FindEventActorOf(0xe,0x200);
SlgTurnActor(p,2);
g_eventStep=0x10;return;}
break;
case 16:
if(EventWait(0x3c)==1){g_eventStep=0x11;return;}
break;
case 17:
if(func_004CF4F0(0,3)==1){
p=FindUnitActor(0,3);
if(p!=0)SlgSetActorState(p,5);
g_eventStep=0x12;return;}
break;
case 18:
if(EventWait(0x3c)==1){g_eventStep=0x13;return;}
break;
case 19:
SetEventActorStateOf(0xe,0x200,0xf);
g_eventStep=0x14;return;
case 20:
if(EventWait(0x78)==1){g_eventStep=0x15;return;}
break;
case 21:
EventLoadAll("SEBE03.ALL");
g_eventStep=0x16;return;
case 22:
SlgSnapToCellHeight(pt,0x3ec,0x22a);
if(g_map04Walk==0||EventWalkUnit(g_map04Walk,0,3,pt[0],pt[1],0)==1){g_eventStep=0x17;return;}
break;
case 23:
SlgSnapToCellHeight(pt,0x44c,0x1f8);
if(g_map04Walk==0||EventWalkUnit(g_map04Walk,0,3,pt[0],pt[1],0)==1){g_eventStep=0x18;return;}
break;
case 24:
if(EventMessages(D_00525560)==1){g_eventStep=0x19;return;}
break;
case 25:
if(EventScrollTo(0x33c0000,0xf00000,0x80000)==1){g_eventStep=0x1a;return;}
break;
case 26:
if(EventWait(0xf)==1){g_eventStep=0x1b;return;}
break;
case 27:
if(EventLoadAll("SEBE03.ALL")==1){
EventAddActors(0x50);
EventAddActors(0x51);
EventAddActors(0x52);
EventAddActors(0x53);
g_map04FadeStep=0;
Map04FadeOutBlended();
func_0047A310();
func_004CF4F0(2,9);
SlgPlaySe(0xe7);
g_eventStep=0x1c;return;}
break;
case 28:
if(Map04FadeOutBlended()==1){g_eventStep=0x1d;return;}
break;
case 29:
if(EventLoadAll("SEBE03.ALL")==1){
EventAddActors(0x54);
g_map04FadeStep=0;
Map04FadeOutBlendedSlow();
SlgPlaySe(0xe7);
g_eventStep=0x1e;return;}
break;
case 30:
if(Map04FadeOutBlendedSlow()==1){
EventRemoveActors(0x50);
EventRemoveActors(0x51);
EventRemoveActors(0x52);
EventRemoveActors(0x53);
EventRemoveActors(0x54);
for(i=0x300;i<0x700;i+=0x100){p=FindEventActorOf(0xe,i);SetActorFlags(p,0x80);}
SetEventActorFlags(0x17,0x80);
g_eventStep=0x1f;return;}
break;
case 31:
if(EventMessages(D_00525568)==1){g_eventStep=0x20;return;}
break;
case 32:
if(func_004CF4F0(2,9)==1){
D_00B2FB04=FindUnitActor(2,9);
D_00B2FAE0=FindUnitActor(0,3);
D_00B2FB04->unit.attackKind=0;   /* (as SceneStartAttack: D_00B2FB04 attacks D_00B2FAE0) */
D_00B2FB04->unit.targetIndex=D_00B2FAE0->index;
D_00B2FB04->unit.field_25=0;
D_00B2FAE0->flags|=1;
SlgSetActorsFlag8();
SlgSetActorState(D_00B2FB04,5);
SlgSetActorState(D_00B2FAE0,9);
g_eventStep=0x21;return;}
break;
case 33:
if(D_00B2FB04->state==0||D_00B2FB04->state==8){
D_00B2FAE0->unit.hp=10;
func_0047AC10();
g_eventStep=0x22;return;}
break;
case 34:
if(EventMessages(D_00525570)==1){g_eventStep=0x23;return;}
break;
case 35:
EventAddActors(100);
g_eventStep=0x24;return;
case 36:
if(EventWait(0x3c)==1){g_eventStep=0x25;return;}
break;
case 37:
p=FindUnitActor(0,3);
if(p!=0&&p->step!=0xff)SlgSetActorState(p,0xf);
g_eventStep=0x26;return;
case 38:
if(EventWait(0x5a)==1){g_eventStep=0x27;return;}
break;
case 39:
SlgFadeToBlack(0x40);
EventFadeOutMusic();
g_eventStep=0x28;return;
case 40:
if(SlgIsFadeDone()!=0){g_eventStep=0x29;return;}
break;
case 41:
DeleteEventWalk(g_map04Walk);
for(i=0x300;i<0x700;i+=0x100)EventDeleteActorOf(0xe,i);
EventDeleteUnit(2,9);
EventAddActors(0x60);
SlgSnapToCellHeight(pt,0x44c,0x1f8);
SlgPixelToCell(m,pt[0],pt[1]);
D_00AF2390=0;
D_00AF2394=0;
g_slgState.mapCells[m[1]][m[0]]|=0x400;
SlgEventDone();
break;
}
}
/* Fades the blended actors out (SetBlendedActorsAlpha, 31 to 0, a step every 3 frames); 1 when done, which
   g_map04FadeDone tells the units 0x50-0x54 (Map04Unit50Proc). */
int Map04FadeOutBlended(void)
{
    switch (g_map04FadeStep) {
    case 0:
        g_map04FadeDone = 0;
        D_00B2FB10 = 0;
        g_map04FadeAlpha = 0x1f;
        g_map04FadeStep = 1;
        D_00B2FADC = GetGameTime();
    case 1:
        /* (both arms alike: the game's, a wrap of the millisecond clock not handled) */
        if ((GetGameTime() >= D_00B2FADC ? GetGameTime() - D_00B2FADC : GetGameTime() - D_00B2FADC) * 60 / 1000 > 2) {
            if (g_map04FadeAlpha-- <= 0) {
                g_map04FadeAlpha = 0;
                g_map04FadeStep = 2;
            }
            D_00B2FB10 = 0;
        }
        SetBlendedActorsAlpha(g_map04FadeAlpha);
        break;
    case 2:
        g_map04FadeDone = 1;
        return 1;
    }
    return 0;
}

/* The same, a step every 5 frames. */
int Map04FadeOutBlendedSlow() {
switch(g_map04FadeStep){
case 0:
g_map04FadeDone=0; D_00B2FB10=0; g_map04FadeAlpha=31; g_map04FadeStep=1;
D_00B2FB50=GetGameTime();
case 1: {
int el=GetGameTime()>=D_00B2FB50?GetGameTime()-D_00B2FB50:GetGameTime()-D_00B2FB50;
el=el*60/1000;
if(el>4){ if(g_map04FadeAlpha--<=0){g_map04FadeAlpha=0;g_map04FadeStep=2;} D_00B2FB10=0; }
SetBlendedActorsAlpha(g_map04FadeAlpha);
break; }
case 2: g_map04FadeDone=1; return 1;
}
return 0;
}

void Map04Event100(void)
{
  extern int g_eventStep;
  int func_004CE9F0(...),EventLoadBin(...),EventLoadAll(...),EventPlaceUnitOf(...),EventScrollTo(...),SlgFadeFromBlack(...),SlgIsFadeDone(...),EventWait(...),SlgPlaySe(...),EventAddActors(...),EventRemoveActors(...),EventMessages(...),EventResumeActors(...),SlgPlayBgm(...),func_00477A40(...),EventFadeOutMusic(...),SetEventActorFlags(...),SlgEventDone(...);
  extern short g_slgOrderCount;
  int n;
  switch(g_eventStep) {
  case 0:
    func_004CE9F0(0x4f100);
    g_eventStep = 1;
  case 1:
    if (EventLoadBin("EVS04100.BIN",0x60c0000) == 1) {
      g_eventStep = 2;
    }
    break;
  case 2:
    EventLoadAll("SEBE03.ALL");
    g_eventStep = 3;
    return;
  case 3:
    n = 0x700;
    do {
      EventPlaceUnitOf(0xe,n);
      EventPlaceUnitOf(0xf,n);
      EventPlaceUnitOf(0x10,n);
      n += 0x100;
    } while (n < 0x1c00);
    g_eventStep = 4;
    return;
  case 4:
    if (EventScrollTo(0x1a40000,0x60a0000,0x280000) == 1) {
      g_eventStep = 5;
      return;
    }
    break;
  case 5:
    if (EventLoadAll("SEBE03.ALL") == 1) {
      SlgFadeFromBlack(0x40);
      g_eventStep = 6;
      return;
    }
    break;
  case 6:
    if (SlgIsFadeDone() != 0) {
      g_eventStep = 7;
      return;
    }
    break;
  case 7:
    if (EventWait(0x1e) == 1) {
      g_eventStep = 8;
      return;
    }
    break;
  case 8:
    if (EventLoadAll("SEBE03.ALL") == 1) {
      g_eventStep = 9;
      return;
    }
    break;
  case 9:
    SlgPlaySe(0x86);
    EventAddActors(0x55);
    EventAddActors(0x56);
    EventAddActors(0x57);
    EventAddActors(0x58);
    EventAddActors(0x59);
    g_eventStep = 10;
    return;
  case 10:
    if (EventWait(0xf) == 1) {
      g_eventStep = 0xb;
      return;
    }
    break;
  case 0xb:
    EventAddActors(0x5a);
    EventAddActors(0x5b);
    EventAddActors(0x5c);
    EventAddActors(0x5d);
    EventAddActors(0x5e);
    g_eventStep = 0xc;
    return;
  case 0xc:
    if (EventWait(0x4b) == 1) {
      EventRemoveActors(0x55);
      EventRemoveActors(0x56);
      EventRemoveActors(0x57);
      EventRemoveActors(0x58);
      EventRemoveActors(0x59);
      g_eventStep = 0xd;
      return;
    }
    break;
  case 0xd:
    g_eventStep = 0xe;
    return;
  case 0xe:
    if (EventMessages(D_00525578) == 1) {
      g_eventStep = 0xf;
      return;
    }
    break;
  case 0xf:
    SlgPlaySe(0x83);
    EventResumeActors(0x5a);
    EventResumeActors(0x5b);
    EventResumeActors(0x5c);
    EventResumeActors(0x5d);
    EventResumeActors(0x5e);
    g_eventStep = 0x10;
    return;
  case 0x10:
    if (EventWait(0x5a) == 1) {
      SlgPlayBgm(0xc);
      g_eventStep = 0x11;
      return;
    }
    break;
  case 0x11:
    if (EventMessages(D_00525580) == 1) {
      g_eventStep = 0x12;
      return;
    }
    break;
  case 0x12:
    if (EventScrollTo(0x30c0000,0x1080000,0x80000) == 1) {
      g_eventStep = 0x13;
      return;
    }
    break;
  case 0x13:
    if (EventMessages(D_00525588) == 1) {
      g_eventStep = 0x14;
      return;
    }
    break;
  case 0x14:
    if (EventScrollTo(0x1a40000,0x60a0000,0x80000) == 1) {
      g_eventStep = 0x15;
      return;
    }
    break;
  case 0x15:
    if (EventMessages(D_00525590) == 1) {
      g_eventStep = 0x16;
      return;
    }
    break;
  case 0x16:
    n = func_00477A40();
    if (n == 3 || n == 4) n = 1;
    D_005504B4[0] = D_0052559C[n];
  case 0x17:
    if (EventMessages(D_005504B4) == 1) {
      EventFadeOutMusic();
      g_eventStep = 0x18;
      return;
    }
    break;
  case 0x18:
    SlgPlayBgm(0x1b);
    EventRemoveActors(0x5a);
    EventRemoveActors(0x5b);
    EventRemoveActors(0x5c);
    EventRemoveActors(0x5d);
    EventRemoveActors(0x5e);
    SetEventActorFlags(0,0x80);
    SetEventActorFlags(1,0x80);
    SetEventActorFlags(2,0x80);
    SetEventActorFlags(5,0x80);
    SetEventActorFlags(6,0x80);
    g_slgState.orderPlace = g_slgOrderCount;
    SlgEventDone();
    return;
  }
  return;
}

void Map04Event101(int a){
int PlayMessages(...);
PlayMessages(a,D_005255AC);
}

void Map04Event102(int a){
int PlayMessages(...);
PlayMessages(a,D_005255B4);
}

void Map04Event103(int a){
int PlayMessages(...);
PlayMessages(a,D_005255BC);
}

void Map04Event104(void) {
extern int g_eventStep;
int SlgFindSideUnitTypeCellX(...),SlgSnapToCellHeightX(...),SlgFindSideUnitTypeCellY(...),SlgSnapToCellHeightY(...),func_004CE9F0(...),EventFadeOutMusic(...),EventLoadAll(...),EventLoadBin(...),EventScrollTo(...),EventMessage(short,unsigned short),EventAddActors(...),SlgPlaySe(...),EventWait(...);void SlgEventDone();
int i;
switch(g_eventStep) {
case 0:
 g_map04Event104Unit=0;
 for(i=0;i<=6;i++){
  if(i==3||i==4) continue;
  if(SlgFindSideUnitTypeCellX(0,i)==SlgSnapToCellHeightX(0x436,0x210)) if(SlgFindSideUnitTypeCellY(0,i)==SlgSnapToCellHeightY(0x436,0x210)) goto found;
  if(SlgFindSideUnitTypeCellX(0,i)==SlgSnapToCellHeightX(0x41c,0x1e0)) if(SlgFindSideUnitTypeCellY(0,i)==SlgSnapToCellHeightY(0x41c,0x1e0)) goto found;
  if(SlgFindSideUnitTypeCellX(0,i)==SlgSnapToCellHeightX(0x47c,0x210)) if(SlgFindSideUnitTypeCellY(0,i)==SlgSnapToCellHeightY(0x47c,0x210)) goto found;
  if(SlgFindSideUnitTypeCellX(0,i)==SlgSnapToCellHeightX(0x47c,0x1e0)) if(SlgFindSideUnitTypeCellY(0,i)==SlgSnapToCellHeightY(0x47c,0x1e0)) goto found;
 }
 goto done;
found:
 g_map04Event104Unit=i;
done:
 func_004CE9F0(0x4f100);
 EventFadeOutMusic();
 EventLoadAll("SEBE03.ALL");
 g_eventStep=1;
case 1:
 if(EventLoadBin("EVS04104.BIN",0x60c0000)==1){g_eventStep=2; return;}
 return;
case 2:
 if(EventScrollTo(0x30c0000,0x1080000,0x80000)==1){g_eventStep=3; return;}
 return;
case 3:
 if(EventMessage(D_005255C4[g_map04Event104Unit].face,D_005255C4[g_map04Event104Unit].message)==1){g_eventStep=4; return;}
 return;
case 4:
 if(EventLoadAll("SEBE03.ALL")==1){
  EventAddActors(0x5f);
  SlgPlaySe(0xe3);
  g_eventStep=5;
  return;
 }
 return;
case 5:
 if(EventWait(0x3c)!=0){g_eventStep=6; return;}
 return;
case 6: SlgEventDone(); return;
} }

void Map04Event105(int a){
int PlayMessages(...);
PlayMessages(a,D_005255E4);
}

void Map04Event106(void){
extern int g_eventStep;
int NewEventWalk(...),SlgFindSideUnitTypeCellX(...),SlgSnapToCellHeightX(...),SlgFindSideUnitTypeCellY(...),SlgSnapToCellHeightY(...),EventScrollTo(...),func_004CF9F0(...),Map04BlendActorsOfType(...),EventFadeBlendedActors(...),Map04DeleteActorsOfType(...),func_004CFA00(...),EventRemoveActors(...),EventLoadBg(...),EventFreeBg(...),SlgPlayBgm(...),EventMessages(...),Map04ReplaceUnit(...),Map04PlaceUnits(...),func_004CE9F0(...),EventLoadBin(...),EventLoadAll(...),EventAddActors(...),SlgSnapToCellHeight(...),EventWalkUnit(...),SlgFadeToBlack(...),SlgIsFadeDone(...),DeleteEventWalk(...);
int EventMessage(short,short);
short func_00477A40(...);
void SlgEventDone(),SlgStartGameWin();
short pt[3];
short r;
int i;
switch(g_eventStep){
case 0:
g_map04Event106Unit=0;
for(i=0;i<=6;i++){
if(i==3||i==4)continue;
if(SlgFindSideUnitTypeCellX(0,i)!=SlgSnapToCellHeightX(0x436,0x210))continue;
if(SlgFindSideUnitTypeCellY(0,i)==SlgSnapToCellHeightY(0x436,0x210)){g_map04Event106Unit=i;break;}
}
g_map04Walk106=NewEventWalk();
g_eventStep=1;return;
case 1:if(EventScrollTo(0x30c0000,0x1080000,0x80000)==1)g_eventStep=2;return;
case 2:func_004CF9F0(5);Map04BlendActorsOfType(0xe);Map04BlendActorsOfType(0xf);Map04BlendActorsOfType(0x10);g_eventStep=3;return;
case 3:if(EventFadeBlendedActors(0,0x1f,2)==1){g_eventStep=4;Map04DeleteActorsOfType(0xe);Map04DeleteActorsOfType(0xf);Map04DeleteActorsOfType(0x10);}return;
case 4:g_eventStep=5;return;
case 5:func_004CFA00();g_eventStep=6;return;
case 6:EventRemoveActors(0x5f);g_eventStep=7;return;
case 7:EventLoadBg(4);g_eventStep=8;return;
case 8:g_eventStep=9;return;
case 9:if(EventMessage(D_005255EC[g_map04Event106Unit].face,D_005255EC[g_map04Event106Unit].message)==1)g_eventStep=0xa;return;
case 10:EventFreeBg();g_eventStep=0xb;return;
case 11:SlgPlayBgm(0x1e);g_eventStep=0xc;return;
case 12:if(EventMessages(D_0052560C)==1)g_eventStep=0xd;return;
case 13:EventLoadBg(3);Map04ReplaceUnit(1,0);Map04ReplaceUnit(2,0);Map04ReplaceUnit(5,0);Map04ReplaceUnit(6,0);g_eventStep=0xe;return;
case 14:Map04PlaceUnits();g_eventStep=0xf;return;
case 15:if(EventMessages(D_0052561C)==1)g_eventStep=0x10;return;
case 16:EventFreeBg();func_004CE9F0(0x4f100);g_eventStep=0x11;return;
case 17:if(EventLoadBin("EVS04106.BIN",0x60c0000)==1)g_eventStep=0x12;return;
case 18:if(EventLoadAll("SEBE03.ALL")==1)g_eventStep=0x13;return;
case 19:if(EventMessages(D_00525628)==1){EventAddActors(0x61);g_eventStep=0x14;}return;
case 20:if(EventScrollTo(0x3f80000,0x8E0000,0x40000)==1&&D_00B2FB74==1)g_eventStep=0x15;return;
case 21:if(EventMessages(D_00525634)==1)g_eventStep=0x16;return;
case 22:SlgSnapToCellHeight(pt,0x480,0x1b0);if(!g_map04Walk106||EventWalkUnit(g_map04Walk106,0,0,*(int*)&pt[0],*(int*)&pt[1],1)==1)g_eventStep=0x17;return;
case 23:SlgSnapToCellHeight(pt,0x4e0,0x180);if(!g_map04Walk106||EventWalkUnit(g_map04Walk106,0,0,*(int*)&pt[0],*(int*)&pt[1],1)==1)g_eventStep=0x18;return;
case 24:EventAddActors(0x62);r=func_00477A40();if(r==3||r==4)r=1;g_eventStep=0x19;D_005504F8[0]=D_0052565C[r];return;
case 25:if(D_00B2FB78==1)g_eventStep=0x1a;return;
case 26:if(EventMessages(D_005504F8)==1)g_eventStep=0x1d;return;
case 27:SlgFadeToBlack(0x100);g_eventStep=0x1c;return;
case 28:if(SlgIsFadeDone())g_eventStep=0x1d;return;
case 29:DeleteEventWalk(g_map04Walk106);SlgEventDone();SlgStartGameWin();break;
}}

/* Sets field_1E (unclear: the drawing mode?) of the animes of the actors of this unit type to 0x6000. */
void Map04BlendActorsOfType(unsigned short a) {short i=0;if((unsigned short)SLG_ACTOR_COUNT32>i) {int n=0;unsigned count;do {SlgActor* p=&g_slgState.actors[n];if(a==p->unitType) {SlgAnime* q=p->anime;if(q)q->field_1E=0x6000;}count=*(unsigned*)&g_slgState.actorCount;++i;n=i;}while(n<(int)(count&65535));}}

/* Deletes every actor of this unit type. */
void Map04DeleteActorsOfType(unsigned short value) {
 short i=0; if((unsigned short)SLG_ACTOR_COUNT32>i) do {
 SlgActor* p=&g_slgState.actors[i];
 if(value==p->unitType)EventDeleteActor(p);
 ++i; }while((int)i<(int)SLG_ACTOR_COUNT32);
}
/* If the Flower Division's unit a is there: deletes it and places the map's units of type a + b instead (unclear). */
void Map04ReplaceUnit(short a,short b){
int SlgIsCharacterOut(...),SlgNewActor(...),SlgPlaceActor(...);
if(SlgIsCharacterOut(0,a)==1){
EventDeleteUnit(0,a);
short s= a-(-b);
int i=0;SlgMapData* base=g_slgState.mapData;if(base->numUnits>(unsigned short)i){do{if(s==base->unitTable[base->units[i].unitEntry].unitType){int n=SlgNewActor(&base->units[i],i);SlgPlaceActor(&g_slgState.actors[n],&g_slgState.mapData->units[i]);base=g_slgState.mapData;}++i;}while(i<base->numUnits);}}}
/* Puts the Flower Division's units 0, 1, 2, 5 and 6 on their spots (g_map04UnitSpots, map pixels), facing up right. */
void Map04PlaceUnits() {
 int i; int *t; short pt[2];
 for(i=0,t=g_map04UnitSpots;(short)i<=6;i++,t+=2){
  if((short)i==3||(short)i==4) continue;
  SlgActor* p=FindUnitActor(0,i);
  if(!p) continue;
  SlgTakeActorOffCell(p);SlgTurnActor(p,0);SlgSetActorState(p,0);
  SlgSnapToCellHeight(pt,t[0],t[1]);
  int v[2]; v[0]=pt[0]<<16;v[1]=pt[1]<<16;
  p->x=v[0];p->y=v[1];
  EventPlaceActor(p);SlgPutActorOnCell(p);
 }
}
void Map04Event500(int p){
int PlayUnitOutRemark(...);
PlayUnitOutRemark(p,1,D_0052566C);
}

void Map04Event501(int a0) {
    int PlayUnitOutRemark(...);
    PlayUnitOutRemark(a0, 2, D_00525678);
}

void Map04Event504(int a0) {
    int PlayUnitOutRemark(...);
    PlayUnitOutRemark(a0, 6, D_00525690);
}

void Map04Event505(int a0) {
    int PlayUnitOutRemark(...);
    PlayUnitOutRemark(a0, 5, D_0052569C);
}

void Map04Event600(int a){
int PlayMostTrustedRemark(...);
PlayMostTrustedRemark(a,D_005256A8);
}

void Map04Event601(int a0) {
    int PlayUnitRemark(...);
    PlayUnitRemark(a0, 1, D_005256E0);
}

void Map04Event602(int a0) {
    int PlayUnitRemark(...);
    PlayUnitRemark(a0, 2, D_005256F4);
}

void Map04Event605(int a0) {
    int PlayUnitRemark(...);
    PlayUnitRemark(a0, 6, D_0052571C);
}

void Map04Event606(int a0) {
    int PlayUnitRemark(...);
    PlayUnitRemark(a0, 5, D_00525730);
}
void Map04Event520(int a){PlayActorRemark(a,0x1e,0xd0a);}

void Map04Event521(int a){PlayActorRemark(a,0x4b,0xd0b);}

void Map04Event524(int a){PlayActorRemark(a,0x8a,0x96e);}

void Map04Event525(int a){PlayActorRemark(a,0xd2,0xd0d);}
void Map04Event530(int a){PlayMessageAddTrust(a,0x1e,0x7e8);}

void Map04Event531(int a){PlayMessageAddTrust(a,0x4b,0x7fe);}

void Map04Event534(int a){void PlayMessageAddTrust(int,int,int);PlayMessageAddTrust(a,0x8a,0x859);}

void Map04Event535(int a){void PlayMessageAddTrust(int,int,int);PlayMessageAddTrust(a,0xd2,0x842);}
/* Map 04's scene: hands its events to the SLG's event check (SlgStartEvents) and its units' procs to SetEventActorProcs;
   EventPlayMusic first (with an id of the map's: unclear). */
void StartMap04Events(void)
{
    void SlgStartEvents(const EventEntry* events);
    void SetEventActorProcs(void (**procs)());
    void EventDelayCall(void (*proc)());
    SlgStartEvents(g_map04Events);
    SetEventActorProcs(g_map04UnitProcs);
    EventDelayCall(Map03StartFallingSprites);
}
