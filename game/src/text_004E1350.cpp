/* 41 functions from 0x004E1350 to 0x004E27F0: map 27's battle scene (SAKURA2/MAP/MAP27; scenes EVS27xxx), with the
   table of every map's start (g_sceneStarts; StartSceneEvents runs one) and map 27's events (g_map27Events). One
   original object: its data is its C's. */
#include "common.h"
#include "scene.h"
#include "event.h"
#include "slg.h"

void StartMap26Events();
void StartMap25Events();
void StartMap24Events();
void StartMap23Events();
void StartMap22Events();
void StartMap21Events();
void StartMap20Events();
void StartMap19Events();
void StartMap18Events();
void StartMap17Events();
void StartMap16Events();
void StartMap15Events();
void StartMap14Events();
void StartMap13Events();
void StartMap12Events();
void StartMap11Events();
void StartMap10Events();
void StartMap09Events();
void StartMap08Events();
void StartMap07Events();
void StartMap06Events();
void StartMap05Events();
void StartMap04Events();
void StartMap03Events();
void StartMap02Events();
void StartMap01Events();
void EventUnitPlayOnceOnCell();
void func_00518FE0();
void func_00519130();
void func_005191A0();
void Map27Event150(void);
void Map27Event152(void);
void Map27Event155(void);
void Map27Event157(void);
void Map27Event160(void);
void Map27Event165();
void Map27Event185(void);
void Map27Event195(void);
void Map27Event196(void);
void Map27Event151(void);
void Map27Event153(void);
void Map27Event170();
void Map27Event500(int arg);
void Map27Event501(int a);
void Map27Event502(int a);
void Map27Event503(int a);
void Map27Event504(int a);
void Map27Event505(int a);
void Map27Event610(int a);
void Map27Event611(int arg);
void Map27Event612(int a);
void Map27Event613(int a);
void Map27Event614(int a);
void Map27Event615(int a);
void Map27Event616(int a);
void Map27Event520(int a);
void Map27Event521(int a);
void Map27Event522(int a);
void Map27Event523(int a);
void Map27Event524(int a);
void Map27Event525(int a);
void Map27Event530(int a);
void Map27Event531(int a);
void Map27Event532(int a);
void Map27Event533(int a);
void Map27Event534(int a);
void Map27Event535(int a);
void RunMap27Unit5C(SlgActor* actor, SlgPoint* pos);
void StartMap27Events(void);

/* The maps' starts, map 1 first. */
EventSceneProc g_sceneStarts[27] = {
    StartMap01Events,
    StartMap02Events,
    StartMap03Events,
    StartMap04Events,
    StartMap05Events,
    StartMap06Events,
    StartMap07Events,
    StartMap08Events,
    StartMap09Events,
    StartMap10Events,
    StartMap11Events,
    StartMap12Events,
    StartMap13Events,
    StartMap14Events,
    StartMap15Events,
    StartMap16Events,
    StartMap17Events,
    StartMap18Events,
    StartMap19Events,
    StartMap20Events,
    StartMap21Events,
    StartMap22Events,
    StartMap23Events,
    StartMap24Events,
    StartMap25Events,
    StartMap26Events,
    StartMap27Events,
};
EventLine D_0054AF98[8] = {
    {12, 10135}, {147, 10140}, {111, 10145}, {75, 10150}, {138, 10155}, {210, 10160}, {12, 10165}, {-1, 0},
};
short D_0054AFB8[6] = {
    239, 10205, 239, 10210, -1, 0,
};
short D_0054AFC4[16] = {
    15, 10220, 33, 10225, 78, 10230, 114, 10235, 150, 10250, 213, 10245, 141, 10240, -1, 0,
};
EventLine D_0054AFE4[5] = {
    {284, 10255}, {282, 10260}, {239, 10265}, {11, 10270}, {-1, 0},
};
EventLine D_0054AFF8[6] = {
    {282, 60090}, {282, 60100}, {282, 60110}, {282, 60120}, {282, 60125}, {-1, 0},
};
EventLine D_0054B010[3] = {
    {30, 60211}, {283, 60212}, {-1, 0},
};
EventLine D_0054B01C[3] = {
    {75, 60221}, {283, 60222}, {-1, 0},
};
EventLine D_0054B028[3] = {
    {111, 60231}, {283, 60232}, {-1, 0},
};
EventLine D_0054B034[3] = {
    {147, 60241}, {283, 60242}, {-1, 0},
};
EventLine D_0054B040[3] = {
    {210, 60251}, {283, 60252}, {-1, 0},
};
EventLine D_0054B04C[3] = {
    {138, 60261}, {283, 60262}, {-1, 0},
};
EventLine D_0054B058[3] = {
    {13, 60270}, {284, 60271}, {-1, 0},
};
EventLine D_0054B064[8] = {
    {110, 60000}, {209, 60010}, {11, 60020}, {209, 60030}, {209, 60040}, {15, 60050}, {209, 60060}, {-1, 0},
};
EventLine D_0054B084[3] = {
    {11, 60070}, {147, 60080}, {-1, 0},
};
EventLine D_0054B090[5] = {
    {239, 35000}, {147, 35001}, {147, 35002}, {240, 35004}, {-1, 0},
};
void (*g_map27UnitProcs[16])() = {
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())func_00519130,
    (void (*)())func_00519130,
    (void (*)())func_00519130,
    (void (*)())func_00519130,
    (void (*)())func_00519130,
    (void (*)())RunMap27Unit5C,
    (void (*)())EventUnitPlayOnceOnCell,
    (void (*)())func_005191A0,
    (void (*)())func_005191A0,
};
/* The conditions of the scene's events are char arrays: the object's .data has them after its globals (a const table's
   literals would be before them). */
char D_0054B0E4[] = "PP(IKA)&R(20);";
char D_0054B0F4[] = "PP(IKO)&R(20);";
char D_0054B104[] = "PP(IIR)&R(20);";
char D_0054B114[] = "PP(IMA)&R(20);";
char D_0054B124[] = "PP(ISU)&R(20);";
char D_0054B134[] = "PP(ISA)&R(20);";
char D_0054B144[] = "HP(IOG,0)|NP(IMR());";
char D_0054B15C[] = "PP(IOG)&R(20);";
char D_0054B16C[] = "CP(IKO);";
char D_0054B178[] = "CP(IKA);";
char D_0054B184[] = "CP(IIR);";
char D_0054B190[] = "CP(IMA);";
char D_0054B19C[] = "CP(ISU);";
char D_0054B1A8[] = "CP(ISA);";
char D_0054B1B4[] = "KP(IKO);";
char D_0054B1C0[] = "KP(IKA);";
char D_0054B1CC[] = "KP(IIR);";
char D_0054B1D8[] = "KP(IMA);";
char D_0054B1E4[] = "KP(ISU);";
char D_0054B1F0[] = "KP(ISA);";
char D_0054B1FC[] = "NG(GZA)|(NP(IIR)&(T()>15));";
char D_0054B218[] = "NP(IKO);";
char D_0054B224[] = "NP(IKA);";
char D_0054B230[] = "NP(IIR);";
char D_0054B23C[] = "NP(IMA);";
char D_0054B248[] = "NP(ISU);";
char D_0054B254[] = "HP(IOG,0);";
char D_0054B260[] = "NP(ISA);";
char D_0054B26C[] = "F(157)&M(MAD);";
char D_0054B27C[] = "M(MAD);";
char D_0054B284[] = "HGU(GBO,UGK,0) & !F(407);";
char D_0054B2A0[] = "PP(IIR)&M(MAD)&(RI(IIR) >= 25);";
char D_0054B2C0[] = "!F(170);";
char D_0054B2CC[] = "F(409);";
char D_0054B2D4[] = "F(400)|F(401)|F(402)|F(403)|F(404)|F(405)|F(406);";
char D_0054B308[] = "F(159);";
char D_0054B310[] = "F(150);";
char D_0054B318[] = "(XGU(GPL,UIR) = XF(1584,792))&(YGU(GPL,UIR) = YF(1584,792));";
char D_0054B358[] = "PGU(GBO,UGK);";
const short g_map27Cells[8] = {
    480, 312, 504, 304, 504, 324, 532, 312,
};
const short D_0051EFF8[6] = {
    36, 2029, 36, 2027, 31, 2028,
};
const short D_0051F004[6] = {
    81, 2051, 81, 2049, 76, 2050,
};
const short D_0051F010[6] = {
    117, 2073, 117, 2071, 112, 2072,
};
const short D_0051F01C[6] = {
    153, 2097, 153, 2095, 153, 2096,
};
const short D_0051F028[6] = {
    144, 2142, 144, 2140, 144, 2141,
};
const short D_0051F034[6] = {
    216, 2119, 216, 2117, 216, 2118,
};
const EventLine D_0051F040[14] = {
    {0, 0}, {0, 0}, {30, 2025}, {30, 2026}, {75, 2047}, {75, 2048}, {111, 2069}, {111, 2070}, {147, 2093},
    {147, 2094}, {210, 2115}, {210, 2116}, {138, 2138}, {138, 2139},
};
const short D_0051F078[10] = {
    36, 2023, 30, 2022, 29, 2019, 29, 2020, 29, 2021,
};
const short D_0051F08C[10] = {
    81, 2045, 75, 2044, 74, 2041, 75, 2042, 74, 2043,
};
const short D_0051F0A0[10] = {
    117, 2067, 111, 2066, 110, 2063, 110, 2064, 110, 2065,
};
const short D_0051F0B4[10] = {
    150, 2091, 147, 2090, 146, 2087, 146, 2088, 146, 2089,
};
const short D_0051F0C8[10] = {
    216, 2113, 210, 2112, 209, 2109, 209, 2110, 209, 2111,
};
const short D_0051F0DC[10] = {
    144, 2136, 138, 2135, 137, 2132, 137, 2133, 137, 2134,
};
const EventEntry g_map27Events[38] = {
    {27150, 0x8000, "", "", {150, 0}, "", {150, 0}, {0, 0}, Map27Event150},
    {27151, 0x8, "", D_0054B358, {151, 0}, "", {151, 0}, {0, 0}, Map27Event151},
    {27152, 0x4, "", D_0054B318, {159, 0}, "", {159, 0}, {0, 0}, Map27Event152},
    {27153, 0x8000, D_0054B310, "", {153, 0}, "", {153, 0}, {0, 0}, Map27Event153},
    {27157, 0x8000, "", D_0054B308, {157, 0}, "", {157, 0}, {0, 0}, Map27Event157},
    {27160, 0x8000, "", D_0054B2D4, {0, 0}, "", {160, 0}, {0, 0}, Map27Event160},
    {27165, 0x8000, "", D_0054B2CC, {165, 159}, "", {165, 0}, {0, 0}, Map27Event165},
    {27170, 0x2, D_0054B2C0, D_0054B2A0, {159, 165}, "", {170, 0}, {0, 0}, Map27Event170},
    {27185, 0x8000, "", D_0054B284, {0, 0}, "", {185, 0}, {0, 0}, Map27Event185},
    {27195, 0x2, "", D_0054B27C, {157, 0}, "", {0, 0}, {0, 0}, Map27Event195},
    {27196, 0x2, "", D_0054B26C, {0, 0}, "", {0, 0}, {0, 0}, Map27Event196},
    {27500, 0x8000, "", D_0054B260, {500, 0}, D_0054B254, {500, 0}, {0, 0}, (void (*)())Map27Event500},
    {27501, 0x8000, "", D_0054B248, {501, 0}, D_0054B254, {501, 0}, {0, 0}, (void (*)())Map27Event501},
    {27502, 0x8000, "", D_0054B23C, {502, 0}, D_0054B254, {502, 0}, {0, 0}, (void (*)())Map27Event502},
    {27503, 0x8000, "", D_0054B230, {503, 0}, D_0054B254, {503, 0}, {0, 0}, (void (*)())Map27Event503},
    {27504, 0x8000, "", D_0054B224, {504, 0}, D_0054B254, {504, 0}, {0, 0}, (void (*)())Map27Event504},
    {27505, 0x8000, "", D_0054B218, {505, 0}, D_0054B254, {505, 0}, {0, 0}, (void (*)())Map27Event505},
    {27155, 0x8000, "", D_0054B1FC, {159, 0}, "", {159, 0}, {0, 0}, Map27Event155},
    {27520, 0x4, "", D_0054B1F0, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map27Event520},
    {27521, 0x4, "", D_0054B1E4, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map27Event521},
    {27522, 0x4, "", D_0054B1D8, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map27Event522},
    {27523, 0x4, "", D_0054B1CC, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map27Event523},
    {27524, 0x4, "", D_0054B1C0, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map27Event524},
    {27525, 0x4, "", D_0054B1B4, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map27Event525},
    {27530, 0x10, "", D_0054B1A8, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map27Event530},
    {27531, 0x10, "", D_0054B19C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map27Event531},
    {27532, 0x10, "", D_0054B190, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map27Event532},
    {27533, 0x10, "", D_0054B184, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map27Event533},
    {27534, 0x10, "", D_0054B178, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map27Event534},
    {27535, 0x10, "", D_0054B16C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map27Event535},
    {27610, 0x8, "", D_0054B15C, {0, 0}, D_0054B144, {0, 0}, {0, 0}, (void (*)())Map27Event610},
    {27611, 0x8, "", D_0054B134, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map27Event611},
    {27612, 0x8, "", D_0054B124, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map27Event612},
    {27613, 0x8, "", D_0054B114, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map27Event613},
    {27614, 0x8, "", D_0054B104, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map27Event614},
    {27615, 0x8, "", D_0054B0F4, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map27Event615},
    {27616, 0x8, "", D_0054B0E4, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map27Event616},
    {0, 0, 0, 0, {0, 0}, 0, {0, 0}, {0, 0}, 0},
};

int D_00B0215C[2] = {0};   /* (nothing refers to it by its address) */
int D_00B02164 = 0;
int D_00B02168 = 0;
int g_map27Event160Flag = 0;   /* Map27Event160's: which of the flags 400-406 (0-6) */
int D_00B02170 = 0;   /* (nothing refers to it by its address) */
short D_00B02174 = 0;   /* Map27Event155's frame count (a unit every 8) */
int D_00B02178 = 0;
short D_00B0217C = 0;
SlgTask* g_map27FixSprite = 0;   /* the fix sprite Map27Event150 puts up (0x5F; 0x5E after the bombardment) */
int D_00B02184 = 0;   /* (nothing refers to it by its address) */
int D_00B02188 = 0;
int D_00B0218C = 0;   /* (nothing refers to it by its address) */
int g_map27Event185Timeout = 0;   /* Map27Event185's: frames left to wait for SlgIsSideOut */
int D_00B02194 = 0;   /* (nothing refers to it by its address) */
short g_map27Event152Added = 0;   /* Map27Event152's: the units 0x57-0x5B added so far */
short g_map27Event155Added = 0;   /* Map27Event155's */
int D_00B0219C[3] = {0};   /* (nothing refers to it by its address) */

/* The functions the scene calls that event.h and slg.h don't declare (or declare otherwise), as it calls them. */
int EventMessages(short* list);   /* (its lists are kept as shorts, face and message pairs: an overload of event.h's, one address) */
int func_004CE9F0(int);
SlgTask* AddFixSprite(int type, int sprites, int x, int y);   /* (void in its file: the scenes keep AddFixTask's task) */
void RemoveFixTask(SlgTask* task);
int EventFadeInFromBlack();
int EventFadeOutToWhite();
int EventFadeInFromWhite();
void EventTurnUnit(char unit, char facing);   /* turns a Flower Division unit */
void func_004D0AE0(int, int);   /* (void(void) in its file: the scenes pass two values it doesn't read) */
void EventResumeActors(unsigned short type);
int SlgPlaySe(int);
int SlgPlayBgm(int);
void SlgEventDone();
void SlgStartGameWin();
int SlgIsAnimeFinished(SlgAnime* anime);
void Map27ClearCellBits(void);
int func_00519750(const char* name);
void func_004CFD70(int);
void func_005196F0();
void func_00519700();
int EventLoadPcm(const char* name);
void EventPlaySound(int sound);
void SlgSnapToCellHeight(short* out, int x, int y);
void SlgPixelToCell(short* out, int x, int y);
int SlgGetEventFlag(int flag);    /* reads one of the flags */
void SlgSetEventFlag(int flag);   /* sets one */
void SlgClearEventFlag(int flag);   /* clears one */
void SlgMapPointToScreen(int* out, int* xy);
int SlgIsOnScreen(int x, int y);
void SlgSetActorState(SlgActor* actor, int state);
void SlgDeleteDeadActors();
int SlgIsSideOut(int);
int func_004CF320();
int EventLips(int message, int frames);   /* a LIPS choice: its answer in D_00AF2584 */
void EventAddTrust(short unit, char delta);
void PlayUnitOutRemark(int unused, int unit, const short* lines);
void PlayUnitRemark(int unused, int unit, const short* lines);
void PlayMostTrustedRemark(int unused, const EventLine* lines);
void PlayActorRemark(int unused, int face, int message);
void PlayMessageAddTrust(int unused, int face, int message);
void EventUnitPlaceAndPlayOnce(SlgActor* actor, SlgPoint* pos, short depth);
void SlgStartEvents(const EventEntry* events);
extern int D_00AF2584;   /* the answer of EventLips's choice (1-3) */

/* Starts the events of the map being played (the SLG core calls it with the map's index: 0 for map 1). */
void StartSceneEvents(int map)
{
    if (g_sceneStarts[map] != 0)
        g_sceneStarts[map]();
}

/* EVS27150.BIN (at the start): a fix sprite (0x5F) put up, D_0054AF98's lines, units 2, 3, 5 and 6 turned twice,
   the event units 0x50-0x56 appear (their flags 0x80 cleared: types 0-6 in the game's code), a line (0xBBC),
   then sound 0x82 and they go. */
void Map27Event150(void)
{
  int i;
  switch(g_eventStep) {
  case 0:
    func_004CE9F0(0x4f100);
    g_map27FixSprite = AddFixSprite(0,0x5f,0xfc800000,0x2000000);
    EventFadeInFromBlack();
    g_eventStep = 1;
    return;
  case 1:
    if (EventLoadBin("EVS27150.BIN",0x60c3000) == 1) { g_eventStep = 2; return; }
    break;
  case 2:
    if (EventMessages(D_0054AF98) == 1) { g_eventStep = 3; return; }
    break;
  case 3:
    if (EventFadeInFromBlack() == 1) {
      EventTurnUnit(2,2); EventTurnUnit(3,2); EventTurnUnit(5,2); EventTurnUnit(6,2);
      g_eventStep = 4; return;
    }
    break;
  case 4:
    if (EventWait(4) == 1) {
      EventTurnUnit(2,1); EventTurnUnit(3,1); EventTurnUnit(5,1); EventTurnUnit(6,1);
      g_eventStep = 5; return;
    }
    break;
  case 5:
    if (EventWait(0x28) == 1) {
      i = 0;
      do { EventAddActors(i + 0x50); i++; } while ((short)i < 7);
      g_eventStep = 6; return;
    }
    break;
  case 6:
    i = 0;
    do { ClearEventActorFlags(i, 0x80); i++; } while ((short)i < 7);
    g_eventStep = 7;
  case 7:
    if (EventWait(0x3c) == 1) { g_eventStep = 8; return; }
    break;
  case 8:
    if (EventMessage(0x93,0xbbc) == 1) { g_eventStep = 9; return; }
    break;
  case 9:
    i = 0;
    do { EventResumeActors(i + 0x50); i++; } while ((short)i < 7);
    SlgPlaySe(0x82);
    g_eventStep = 10;
  case 10:
    if (EventWait(0x78) == 1) {
      i = 0;
      do { SetEventActorFlags(i, 0x80); EventRemoveActors(i + 0x50); i++; } while ((short)i < 7);
      g_eventStep = 11; return;
    }
    break;
  case 11:
    SlgEventDone();
  }
}

/* EVS27152.BIN (Iris's unit at (1584, 792)): the view on unit 4, a line (0x27BF), the bombardment: unit 0x5D's
   animation, units 0x57-0x5B appear one by one (8 frames apart), then the fix sprite 0x5E for 0x5F, the cells
   opened (Map27ClearCellBits) and a line (0x27C4). */
void Map27Event152(void){
int v;
int i;
switch(g_eventStep){
case 0:
func_004CE9F0(0x4f100);
g_eventStep=1;
case 1:
v=EventLoadBin("EVS27152.BIN",0x60d0000);
if(v!=1)return;
g_eventStep=4;
return;
case 2: case 3:
return;
case 4:
v=EventFocusUnit(0,4);
if(v!=1)return;
EventLoadAll("SEBE04.ALL");
EventTurnUnit(4,3);
g_eventStep=5;
return;
case 5:
v=EventLoadAll("SEBE04.ALL");
if(v!=1)return;
g_eventStep=6;
return;
case 6:
v=EventMessage(0x93,0x27bf);
if(v!=1)return;
EventLoadBin("MPK06_01.BIN",0x60c0000);
SlgPlaySe(0xe9);
D_00B02164=0;
EventAddActors(0x5d);
g_eventStep=7;
return;
case 7:
EventScrollTo(0x14a0000,0xc00000,0x30000);
g_slgFlags&=0xffdf;
v=SlgIsAnimeFinished(FindEventActor(0x5d)->anime);
if(v==0)return;
EventRemoveActors(0x5d);
g_map27Event152Added=0;
D_00B0217C=0;
g_eventStep=8;
return;
case 8:
EventScrollTo(0x2940000,0x1800000,0x80000);
v=EventWait(8);
if(v!=1)return;
SlgPlaySe(0x87);
EventAddActors(*(int*)&g_map27Event152Added+0x57);   /* (read as 32 bits: the game's) */
++g_map27Event152Added;
if(g_map27Event152Added<5)return;
g_eventStep=9;
return;
case 9:
v=EventFadeOutToWhite();
if(v!=1)return;
g_eventStep=10;
return;
case 10:
v=EventScrollTo(0x2940000,0x1800000,0x80000);
if(v!=1)return;
g_eventStep=0xb;
return;
case 0xb:
v=EventLoadBin("MPK06_01.BIN",0x60c0000);
if(v!=1)return;
D_00B02178=0x60c0000;
func_004D0AE0(0x60c0000,0x25e3d880);
RemoveFixTask(g_map27FixSprite);
g_map27FixSprite=AddFixSprite(0,0x5e,0xfc800000,0x2000000);
g_eventStep=0xc;
return;
case 0xc:
i=0;
do{
EventRemoveActors(i+0x57);
++i;
}while((short)i<5);
Map27ClearCellBits();
g_eventStep=0xd;
return;
case 0xd:
v=EventFadeInFromWhite();
if(v!=1)return;
g_eventStep=0xe;
return;
case 0xe:
v=EventMessage(0xb,0x27c4);
if(v!=1)return;
g_eventStep=0xf;
return;
case 0xf:
SlgEventDone();
return;
}
}

/* Map27Event152's code again, written otherwise (no event of the table plays it: unclear). */
void func_004E1590(void)
{
    
  int i;
  switch(g_eventStep) {
  case 0:
    func_004CE9F0(0x4f100);
    g_eventStep = 1;
  case 1:
    if (EventLoadBin("EVS27152.BIN",0x60d0000) != 1) return;
    g_eventStep = 4;
    return;
  case 2:
  case 3:
    return;
  case 4:
    if (EventFocusUnit(0,4) != 1) return;
    EventLoadAll("SEBE04.ALL");
    EventTurnUnit(4,3);
    g_eventStep = 5;
    return;
  case 5:
    if (EventLoadAll("SEBE04.ALL") != 1) return;
    g_eventStep = 6;
    return;
  case 6:
    if (EventMessage(0x93,0x27bf) != 1) return;
    EventLoadBin("MPK06_01.BIN",0x60c0000);
    SlgPlaySe(0xe9);
    D_00B02164 = 0;
    EventAddActors(0x5d);
    g_eventStep = 7;
    return;
  case 7:
    EventScrollTo(0x14a0000,0xc00000,0x30000);
    g_slgFlags &= 0xffdf;
    if (SlgIsAnimeFinished(FindEventActor(0x5d)->anime) == 0) return;
    EventRemoveActors(0x5d);
    g_map27Event152Added = 0;
    D_00B0217C = 0;
    g_eventStep = 8;
    return;
  case 8:
    EventScrollTo(0x2940000,0x1800000,0x80000);
    if (EventWait(8) != 1) return;
    SlgPlaySe(0x87);
    EventAddActors(*(int*)&g_map27Event152Added+0x57);   /* (read as 32 bits: the game's) */
    if (++g_map27Event152Added < 5) return;
    g_eventStep = 9;
    return;
  case 9:
    if (EventFadeOutToWhite() != 1) return;
    g_eventStep = 10;
    return;
  case 10:
    if (EventScrollTo(0x2940000,0x1800000,0x80000) != 1) return;
    g_eventStep = 11;
    return;
  case 11:
    if (EventLoadBin("MPK06_01.BIN",0x60c0000) != 1) return;
    D_00B02178 = 0x60c0000;
    func_004D0AE0(0x60c0000,0x25e3d880);
    RemoveFixTask(g_map27FixSprite);
    g_map27FixSprite = AddFixSprite(0,0x5e,0xfc800000,0x2000000);
    g_eventStep = 12;
    return;
  case 12:
    i = 0;
    do { EventRemoveActors(i + 0x57); i++; } while ((short)i < 5);
    Map27ClearCellBits();
    g_eventStep = 13;
    return;
  case 13:
    if (EventFadeInFromWhite() != 1) return;
    g_eventStep = 14;
    return;
  case 14:
    if (EventMessage(0xb,0x27c4) != 1) return;
    g_eventStep = 15;
    return;
  case 15:
    SlgEventDone();
    return;
  }
}

/* EVS27155.BIN ("NG(GZA)|..."): a picture (BBG002.BIN), D_0054AFB8's lines, the view moves, the bombardment
   (HOUGEKI.PCM, unit 0x5C, sound 0x134, unit 0x5D, units 0x57-0x5B), the fix unit 0x5E for 0x5F, the cells
   opened and a line (0x27C4). */
void Map27Event155(void){
int v;
switch(g_eventStep){
case 0:
func_004CE9F0(0x4f100);
g_eventStep=1;
case 1:
v=EventLoadBin("EVS27155.BIN",0x60d0000);
if(v!=1)return;
g_eventStep=2;
return;
case 2:
D_00B02178=func_00519750("BBG002.BIN");
func_004CFD70(D_00B02178);
func_005196F0();
D_00B02188=0;
EventLoadPcm("HOUGEKI.PCM");
g_eventStep=3;
return;
case 3:
v=EventWait(1);
if(v!=1)return;
g_eventStep=4;
return;
case 4:
v=EventMessages(D_0054AFB8);
if(v!=1)return;
func_00519700();
g_eventStep=5;
return;
case 5:
v=EventScrollTo(0x4bc0000,0x22a0000,0x80000);
if(v!=1)return;
g_eventStep=6;
return;
case 6:
v=EventLoadPcm("HOUGEKI.PCM");
if(v!=1)return;
EventAddActors(0x5c);
EventPlaySound(0x134);
EventLoadBin("MPK06_01.BIN",0x60c0000);
g_eventStep=7;
return;
case 7:
v=EventWait(0x3c);
if(v!=1)return;
EventAddActors(0x5d);
g_eventStep=8;
return;
case 8:
EventScrollTo(0x2940000,0x1800000,0x60000);
g_slgFlags&=0xffdf;
v=SlgIsAnimeFinished(FindEventActor(0x5d)->anime);
if(v==0)return;
EventRemoveActors(0x5d);
g_map27Event155Added=0;
D_00B02174=0;
g_eventStep=9;
return;
case 9:
EventScrollTo(0x2940000,0x1800000,0x80000);
if((D_00B02174++&7)!=0)return;
SlgPlaySe(0x87);
EventAddActors(g_map27Event155Added+0x57);
g_map27Event155Added++;
if(g_map27Event155Added<5)return;
g_eventStep=0xa;
return;
case 0xa:
v=EventFadeOutToWhite();
if(v!=1)return;
g_eventStep=0xb;
return;
case 0xb:
v=EventScrollTo(0x2940000,0x1800000,0x80000);
if(v!=1)return;
g_eventStep=0xc;
return;
case 0xc:
v=EventLoadBin("MPK06_01.BIN",0x60c0000);
if(v!=1)return;
D_00B02178=0x60c0000;
func_004D0AE0(0x60c0000,0x25e3d880);
EventRemoveActors(0x5f);
EventAddActors(0x5e);
g_eventStep=0xd;
return;
case 0xd:
for(v=0;(short)v<5;v++)
EventRemoveActors(v+0x57);
Map27ClearCellBits();
g_eventStep=0xe;
return;
case 0xe:
v=EventFadeInFromWhite();
if(v!=1)return;
g_eventStep=0xf;
return;
case 0xf:
v=EventMessage(0xb,0x27c4);
if(v!=1)return;
g_eventStep=0x10;
return;
case 0x10:
SlgEventDone();
return;
}
}

/* func_004E1BE4 was its predecessor's jump table, not a function */

/* Clears bits 0x1C00 of the four cells of g_map27Cells (x, y pixels; unclear what the bits are). */
void Map27ClearCellBits(void)
{
  short a[2], b[2];
  const short *p = g_map27Cells;
  short x, y;
  int n = 4;
  do {
    x = *p++;
    y = *p++;
    SlgSnapToCellHeight(a, x * 2, y * 2);
    SlgPixelToCell(b, a[0], a[1]);
    SLG_CELL(b[0] + b[1] * 22) &= 0xffffe3ff;
    n--;
  } while (n);
}

/* F(159): a line (0xBDE), then music 0x10. */
void Map27Event157(void) {
switch(g_eventStep) {
case 0: g_eventStep=1; return;
case 1: if(EventMessage(0x11a,0xbde)==1) g_eventStep=2; return;
case 2: if(EventWait(0x1e)==1) {SlgPlayBgm(0x10); g_eventStep=3;} return;
case 3: SlgEventDone(); return;
} }

/* One of the flags 400-406 set (F(400)|...|F(406)): the last one cleared, and its line (D_0054AFC4's pair). */
void Map27Event160(void) {
switch(g_eventStep) {
case 0:
 for(g_map27Event160Flag=6; g_map27Event160Flag>=0; --g_map27Event160Flag) {
  if(SlgGetEventFlag(g_map27Event160Flag+400)==1) {
   SlgClearEventFlag(g_map27Event160Flag+400);
   g_eventStep=1;
   return;
  }
 }
 return;
case 1:
 if(EventMessage(D_0054AFC4[g_map27Event160Flag*2],(D_0054AFC4+1)[g_map27Event160Flag*2])==1) SlgEventDone();
 return;
} }

/* F(409): D_0054AFE4's lines. */
void Map27Event165(){
if(EventMessages(D_0054AFE4)!=1)return;SlgEventDone();
}

/* "HGU(GBO,UGK,0) & !F(407)": with flag 0xC6, the enemies (side 1) on screen are set to state 15 and the others
   deleted, a picture (BBG104.BIN), music 0x12, two lines and a background (0x68), and the battle is won
   (SlgStartGameWin). */
void Map27Event185(void) {
int local[2];
switch(g_eventStep) {
case 0:
 if(SlgGetEventFlag(0xc6)!=1) return;
 {int i=0;
 if((unsigned short)g_slgState.actorCount>0) {
  SlgActor* a=&g_slgState.actors[i];
  do {
   if(a->side==1) {
    SlgMapPointToScreen(local,&a->x);
    if(SlgIsOnScreen(local[0]>>16,local[1]>>16)==1) {
     if(a->step!=0xff) SlgSetActorState(a,0xf);
    } else EventDeleteActor(a);
   }
   i+=1;a++;
  } while(i<(int)SLG_ACTOR_COUNT32);
 }}
 SlgDeleteDeadActors();
 g_map27Event185Timeout=0x12c;
 g_eventStep=1;
 return;
case 1:
 if(SlgIsSideOut(1)==1 || --g_map27Event185Timeout<=0) {
  D_00B02168=func_00519750("BBG104.BIN");
  func_004CFD70(D_00B02168);
  SlgPlayBgm(0x12);
  g_eventStep=2;
 }
 return;
case 2: if(EventWait(0x3c)==1) g_eventStep=3; return;
case 3: g_eventStep=4; return;
case 4:
 if(EventMessage(0x93,0x24a)==1) {func_005196F0(); EventLoadBg(0x68); g_eventStep=5;}
 return;
case 5: if(EventMessage(0x93,0x24b)==1) g_eventStep=6; return;
case 6: func_00519700(); EventFreeBg(); SlgStartGameWin(); SlgEventDone(); return;
} }

/* M(MAD): a line (40000). */
void Map27Event195(void) {
if(EventMessage(0xef,40000)==1) SlgEventDone();
}

/* F(157)&M(MAD): a line (0x285A). */
void Map27Event196(void) {
if(EventMessage(0xef,0x285a)==1) SlgEventDone();
}

/* PGU(GBO,UGK): the view moves, D_0054AFF8's lines, then up to three LIPS choices (EventLips: 0xEAE2 ...);
   each answer sets a flag (0x1AF-0x1B4), raises a unit's trust (EventAddTrust(unit, 5)) and shows its lines, or
   none (flag 0x1AE, D_0054B058). */
void Map27Event151(void)
{
  int r;
  switch (g_eventStep) {
  case 0:
    r = EventScrollTo(0x5080000,0x580000,0xc0000);
    if (r == 1) g_eventStep = r;
    return;
  case 1: if (EventMessages(D_0054AFF8) == 1) g_eventStep = 2; return;
  case 2: if (func_004CF320() == 1) g_eventStep = 3; return;
  case 3:
    if (EventLips(0xeae2,0xf0) == 1) {
      if (D_00AF2584 == 1) g_eventStep = 6;
      else if (D_00AF2584 == 2) g_eventStep = 8;
      else g_eventStep = D_00AF2584 == 3 ? 4 : 0x12;
    }
    return;
  case 4:
    if (EventLips(0xeae3,0xf0) == 1) {
      if (D_00AF2584 == 1) g_eventStep = 10;
      else if (D_00AF2584 == 2) g_eventStep = 0xc;
      else g_eventStep = D_00AF2584 == 3 ? 5 : 0x12;
    }
    return;
  case 5:
    if (EventLips(0xeae4,0xf0) == 1) {
      if (D_00AF2584 == 1) g_eventStep = 0xe;
      else g_eventStep = D_00AF2584 == 2 ? 0x10 : 0x12;
    }
    return;
  case 6:
    if (EventMessage(0xd,0xeb32) == 1) { SlgSetEventFlag(0x1af); EventAddTrust(1,5); SlgPlaySe(0x14); g_eventStep = 7; }
    return;
  case 7: if (EventMessages(D_0054B010) == 1) g_eventStep = 0x13; return;
  case 8:
    if (EventMessage(0xd,0xeb3c) == 1) { SlgSetEventFlag(0x1b0); EventAddTrust(2,5); SlgPlaySe(0x14); g_eventStep = 9; }
    return;
  case 9: if (EventMessages(D_0054B01C) == 1) g_eventStep = 0x13; return;
  case 10:
    if (EventMessage(0xd,0xeb46) == 1) { SlgSetEventFlag(0x1b1); EventAddTrust(3,5); SlgPlaySe(0x14); g_eventStep = 0xb; }
    return;
  case 0xb: if (EventMessages(D_0054B028) == 1) g_eventStep = 0x13; return;
  case 0xc:
    if (EventMessage(0xd,0xeb50) == 1) { SlgSetEventFlag(0x1b2); EventAddTrust(4,5); SlgPlaySe(0x14); g_eventStep = 0xd; }
    return;
  case 0xd: if (EventMessages(D_0054B034) == 1) g_eventStep = 0x13; return;
  case 0xe:
    if (EventMessage(0xd,0xeb5a) == 1) { SlgSetEventFlag(0x1b3); EventAddTrust(5,5); SlgPlaySe(0x14); g_eventStep = 0xf; }
    return;
  case 0xf: if (EventMessages(D_0054B040) == 1) g_eventStep = 0x13; return;
  case 0x10:
    if (EventMessage(0xd,0xeb64) == 1) { SlgSetEventFlag(0x1b4); EventAddTrust(6,5); SlgPlaySe(0x14); g_eventStep = 0x11; }
    return;
  case 0x11: if (EventMessages(D_0054B04C) == 1) g_eventStep = 0x13; return;
  case 0x12:
    if (EventMessages(D_0054B058) == 1) { SlgSetEventFlag(0x1ae); g_eventStep = 0x13; }
    return;
  case 0x13: SlgEventDone(); return;
  }
}

/* F(150): D_0054B064's lines, the view moves, D_0054B084's, and the view moves again. */
void Map27Event153(void)
{
  
  int r;
  switch (g_eventStep) {
  case 0:
    r = EventMessages(D_0054B064);
    if (r == 1) g_eventStep = r;
    return;
  case 1:
    r = EventScrollTo(0x4e80000,0x2180000,0x80000);
    if (r == 1) g_eventStep = 2;
    return;
  case 2:
    r = EventMessages(D_0054B084);
    if (r == 1) g_eventStep = 3;
    return;
  case 3:
    r = EventScrollTo(0x1080000,0x2880000,0x100000);
    if (r == 1) SlgEventDone();
    return;
  }
}

/* "PP(IIR)&M(MAD)&(RI(IIR) >= 25)" while !F(170): D_0054B090's lines. */
void Map27Event170(){
if(EventMessages(D_0054B090)!=1)return;SlgEventDone();
}
/* The characters' events (500-505: NP(ISA) ... while HP(IOG,0) doesn't hold; 610-616 PP(...)&R(20); 520-525 KP,
   530-535 CP): each calls region G's command with its unit and lines, or its face and message (the argument is
   unused). */
void Map27Event500(int arg){ PlayUnitOutRemark(arg,1,D_0051EFF8); }
void Map27Event501(int a){PlayUnitOutRemark(a,2,D_0051F004);}
void Map27Event502(int a){PlayUnitOutRemark(a,3,D_0051F010);}
void Map27Event503(int a){PlayUnitOutRemark(a,4,D_0051F01C);}
void Map27Event504(int a){PlayUnitOutRemark(a,6,D_0051F028);}
void Map27Event505(int a){PlayUnitOutRemark(a,5,D_0051F034);}

void Map27Event610(int a){

PlayMostTrustedRemark(a,D_0051F040);
}
void Map27Event611(int arg){PlayUnitRemark(arg,1,D_0051F078); }
void Map27Event612(int a){PlayUnitRemark(a,2,D_0051F08C);}
void Map27Event613(int a){PlayUnitRemark(a,3,D_0051F0A0);}
void Map27Event614(int a){PlayUnitRemark(a,4,D_0051F0B4);}
void Map27Event615(int a){PlayUnitRemark(a,5,D_0051F0C8);}
void Map27Event616(int a){PlayUnitRemark(a,6,D_0051F0DC);}
void Map27Event520(int a){PlayActorRemark(a,0x1e,0xd0a);}

void Map27Event521(int a){PlayActorRemark(a,0x4b,0xd0b);}

void Map27Event522(int a){PlayActorRemark(a,0x6f,0xd0c);}

void Map27Event523(int a){PlayActorRemark(a,0x93,0xd0e);}

void Map27Event524(int a){PlayActorRemark(a,0x8a,0x96e);}

void Map27Event525(int a){PlayActorRemark(a,0xd2,0xd0d);}
void Map27Event530(int a){PlayMessageAddTrust(a,0x1e,0x7e8);}

void Map27Event531(int a){PlayMessageAddTrust(a,0x4b,0x7fe);}

void Map27Event532(int a){PlayMessageAddTrust(a,0x6f,0x814);}

void Map27Event533(int a){PlayMessageAddTrust(a,0x93,0x82c);}

void Map27Event534(int a){PlayMessageAddTrust(a,0x8a,0x859);}

void Map27Event535(int a){PlayMessageAddTrust(a,0xd2,0x842);}

/* Unit 0x5C's proc (Map27Event155 adds it with the bombardment's sound): its anime's field_1E 0x6000, then EventUnitPlaceAndPlayOnce's
   (drawn 1100 behind). */
void RunMap27Unit5C(SlgActor* actor, SlgPoint* pos)
{
  actor->anime->field_1E = 0x6000;
  EventUnitPlaceAndPlayOnce(actor,pos,-1100);
  return;
}

/* Map 27's scene: hands its events to the SLG's event check (SlgStartEvents) and its units' procs to SetEventActorProcs;
   EventPlayMusic first (with an id of the map's: unclear). */
void StartMap27Events(void)
{
    EventPlayMusic(0xd);
    SlgStartEvents(g_map27Events);
    SetEventActorProcs((EventActorProc*)g_map27UnitProcs);
}
