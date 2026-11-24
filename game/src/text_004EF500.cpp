/* 64 functions from 0x004EF500 to 0x004F1570: map 20's battle scene (SAKURA2/MAP/MAP20; its scenes EVS20nnn) (g_map20Events; StartMap20Events starts them), its script functions first. One original object: its data is its C's.
   Map 20 is the last battle, against Satan: the events show Satan's horns (Tsuno), its weak point (Jakuten), the
   sparks round it (BachiBachi) and its jewel (Houseki) as SLG tasks of their own, and change them as its strength
   falls ("HGU(GBO,UST,75);" ...: 75, 50, 25 and 0). */
#include "common.h"
#include "scene.h"
#include "event.h"
#include "slg.h"
#include "string.h"

/* The data of map 20's tasks (SlgTask::data[0], 0xC0 bytes, SlgAlloc'd and cleared): one of Satan's parts
   drawn over the map, with its own animation. Positions are on the map in 1/256 pixels. */
struct Map20Part {
    char field_00, field_01;    /* +0x00 (0) */
    unsigned char anime;        /* +0x02 its animation (BachiBachi's: 100 none shown) */
    char field_03;              /* +0x03 (0) */
    unsigned char state;        /* +0x04 the run function's step */
    char field_05, field_06;    /* +0x05 (0) */
    char pad_07;
    SlgPoint pos;               /* +0x08 */
    SlgPoint start;             /* +0x10 where its motion started */
    SlgPoint speed;             /* +0x18 a frame (the shards': speed.x their speed along angle) */
    SlgPoint startSpeed;        /* +0x20 */
    short z;                    /* +0x28 its drawing order */
    short angle;                /* +0x2A 0-511 */
    short pad_2C;
    short field_2E;             /* +0x2E (0) */
    int pad_30;
    int scale;                  /* +0x34 16.16 */
    int startScale;             /* +0x38 */
    int images;                 /* +0x3C its image set (SlgLoadNpcImages) */
    SlgAnime sprite;            /* +0x40 its animation (its x, y: from the screen's middle, 16.16) */
    char pad_88[0x34];
    int running;                /* +0xBC 0 while paused (Map20PartPaused) */
};
LAYOUT_CHECK(Map20Part, sizeof(Map20Part) == 0xC0 && OFFSET_IS(Map20Part, z, 0x28) && OFFSET_IS(Map20Part, sprite, 0x40) &&
             OFFSET_IS(Map20Part, running, 0xBC));

void Map20Unit5EProc(SlgActor* actor, SlgPoint* pos);
void Map20CharacterUnitProc(SlgActor* actor, SlgPoint* pos);
void EventUnitPlaceAndPlayOnceDepthDown();
void Map20Event110();
void Map20Event130(void);
void Map20Event140();
void Map20Event150();
void Map20Event160();
void Map20Event170(int a);
void Map20Event180(int a);
void Map20Event500(int arg);
void Map20Event501(int a);
void Map20Event502(int a);
void Map20Event503(int a);
void Map20Event504(int a);
void Map20Event505(int a);
void Map20Event600(int a);
void Map20Event601(int arg);
void Map20Event602(int a);
void Map20Event603(int a);
void Map20Event604(int a);
void Map20Event605(int a);
void Map20Event606(int a);
void Map20Event520(int a);
void Map20Event521(int a);
void Map20Event522(int a);
void Map20Event523(int a);
void Map20Event524(int a);
void Map20Event525(int a);
void Map20Event530(int a);
void Map20Event531(int a);
void Map20Event532(int a);
void Map20Event533(int a);
void Map20Event534(int a);
void Map20Event535(int a);

/* func_004F04F4 was its predecessor's jump table, not a function */

extern char D_0054B0E4[], D_0054B0F4[], D_0054B104[], D_0054B114[], D_0054B124[], D_0054B134[], D_0054B16C[], D_0054B178[], D_0054B184[], D_0054B190[], D_0054B19C[], D_0054B1A8[], D_0054B1B4[], D_0054B1C0[], D_0054B1CC[], D_0054B1D8[], D_0054B1E4[], D_0054B1F0[], D_0054B218[], D_0054B224[], D_0054B230[], D_0054B23C[], D_0054B248[], D_0054B254[], D_0054B260[], D_0054B27C[], D_0054B310[], D_0054CDF0[], D_0054CE64[], D_0054CE6C[];   /* conditions of earlier scenes */

short D_0054D204[18] = {   /* (nothing refers to it by its address) */
    -1, 0, -1, 0, -1, 0, -1, 0, -1, 0, -1, 0, -1, 0, -1, 0,
    -1, 0,
};
void (*g_map20UnitProcs[15])() = {
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())Map20CharacterUnitProc,
    (void (*)())Map20CharacterUnitProc,
    (void (*)())Map20CharacterUnitProc,
    (void (*)())Map20CharacterUnitProc,
    (void (*)())Map20CharacterUnitProc,
    (void (*)())Map20CharacterUnitProc,
    (void (*)())Map20CharacterUnitProc,
    (void (*)())Map20Unit5EProc,
};
/* (the conditions are char arrays: see text_004E1350) */
char D_0054D264[] = "HP(IOG,0)|HGU(GBO,UST,0);";
char D_0054D280[] = "HP(IOG,0)|HGU(GBO,UST,0)|NP(IMR());";
char D_0054D2A4[] = "HGU(GBO,UST,0);";
char D_0054D2B4[] = "HGU(GBO,UST,25);";
char D_0054D2C8[] = "HGU(GBO,UST,50);";
char D_0054D2DC[] = "HGU(GBO,UST,75);";
const unsigned char g_map20CharacterFrames[8] = {
    0, 1, 2, 3, 4, 5, 6, 0,
};
const unsigned short D_005202A8[8] = {
    0x0, 0x1, 0x2, 0x3, 0x6, 0x4, 0x5, 0x0,
};
const EventLine D_005202B8[2] = {
    {266, 3352}, {-1, 0},
};
const unsigned short D_005202C0[16] = {
    0x0, 0xc5b, 0x1d, 0xc5b, 0x4a, 0xc5b, 0x6e, 0xc5b, 0x9b, 0xc5b, 0xd1, 0xc5b, 0x89, 0xc5b, 0xffff, 0x0,
};
const EventLine D_005202E0[2] = {
    {265, 3353}, {-1, 0},
};
const EventLine D_005202E8[10] = {
    {307, 3354}, {266, 3355}, {307, 3356}, {307, 3357}, {307, 3358}, {267, 3359}, {307, 3360}, {266, 3361},
    {266, 3362}, {-1, 0},
};
const EventLine D_00520310[2] = {
    {307, 10010}, {-1, 0},
};
const EventLine D_00520318[3] = {
    {307, 10020}, {307, 10030}, {-1, 0},
};
const EventLine D_00520324[2] = {
    {269, 10040}, {-1, 0},
};
const EventLine D_0052032C[2] = {
    {269, 10050}, {-1, 0},
};
const EventLine D_00520334[2] = {
    {269, 10060}, {-1, 0},
};
const EventLine D_0052033C[3] = {
    {269, 40000}, {13, 40010}, {-1, 0},
};
const short D_00520348[4] = {
    307, 10070, -1, 0,
};
const short D_00520350[4] = {
    307, 10080, -1, 0,
};
const EventLine D_00520358[3] = {
    {36, 2029}, {36, 2027}, {31, 2028},
};
const EventLine D_00520364[3] = {
    {81, 2051}, {81, 2049}, {76, 2050},
};
const EventLine D_00520370[3] = {
    {117, 2073}, {117, 2071}, {112, 2072},
};
const EventLine D_0052037C[3] = {
    {162, 2097}, {162, 2095}, {162, 2096},
};
const EventLine D_00520388[3] = {
    {144, 2142}, {144, 2140}, {144, 2141},
};
const EventLine D_00520394[3] = {
    {216, 2119}, {216, 2117}, {216, 2118},
};
const EventLine D_005203A0[14] = {
    {0, 0}, {0, 0}, {30, 2025}, {30, 2026}, {75, 2047}, {75, 2048}, {111, 2069}, {111, 2070}, {156, 2093},
    {156, 2094}, {210, 2115}, {210, 2116}, {138, 2138}, {138, 2139},
};
const EventLine D_005203D8[5] = {
    {36, 2023}, {30, 2022}, {29, 2019}, {29, 2020}, {29, 2021},
};
const EventLine D_005203EC[5] = {
    {81, 2045}, {75, 2044}, {74, 2041}, {75, 2042}, {74, 2043},
};
const EventLine D_00520400[5] = {
    {117, 2067}, {111, 2066}, {110, 2063}, {110, 2064}, {110, 2065},
};
const EventLine D_00520414[5] = {
    {159, 2091}, {156, 2090}, {155, 2087}, {155, 2088}, {155, 2089},
};
const EventLine D_00520428[5] = {
    {144, 2136}, {138, 2135}, {137, 2132}, {137, 2133}, {137, 2134},
};
const EventLine D_0052043C[5] = {
    {216, 2113}, {210, 2112}, {209, 2109}, {209, 2110}, {209, 2111},
};
const EventEntry g_map20Events[33] = {
    {20110, 0x8000, "", "", {110, 0}, "", {110, 0}, {0, 0}, Map20Event110},
    {20130, 0x8000, "", D_0054D2DC, {130, 0}, "", {130, 0}, {0, 0}, Map20Event130},
    {20140, 0x8000, D_0054CE6C, D_0054D2C8, {140, 0}, "", {140, 0}, {0, 0}, Map20Event140},
    {20150, 0x8000, D_0054CE64, D_0054D2B4, {150, 0}, "", {150, 0}, {0, 0}, Map20Event150},
    {20160, 0x8000, D_0054B310, D_0054D2A4, {160, 0}, "", {160, 0}, {0, 0}, Map20Event160},
    {20170, 0x2, "", D_0054B27C, {170, 0}, "", {170, 0}, {180, 0}, (void (*)())Map20Event170},
    {20180, 0x2, "", D_0054B27C, {180, 0}, "", {180, 0}, {170, 0}, (void (*)())Map20Event180},
    {500, 0x8000, "", D_0054B260, {500, 0}, D_0054B254, {500, 0}, {0, 0}, (void (*)())Map20Event500},
    {501, 0x8000, "", D_0054B248, {501, 0}, D_0054B254, {501, 0}, {0, 0}, (void (*)())Map20Event501},
    {502, 0x8000, "", D_0054B23C, {502, 0}, D_0054B254, {502, 0}, {0, 0}, (void (*)())Map20Event502},
    {503, 0x8000, "", D_0054B230, {503, 0}, D_0054B254, {503, 0}, {0, 0}, (void (*)())Map20Event503},
    {504, 0x8000, "", D_0054B224, {504, 0}, D_0054B254, {504, 0}, {0, 0}, (void (*)())Map20Event504},
    {505, 0x8000, "", D_0054B218, {505, 0}, D_0054B254, {505, 0}, {0, 0}, (void (*)())Map20Event505},
    {520, 0x4, "", D_0054B1F0, {0, 0}, D_0054D2A4, {0, 0}, {0, 0}, (void (*)())Map20Event520},
    {521, 0x4, "", D_0054B1E4, {0, 0}, D_0054D2A4, {0, 0}, {0, 0}, (void (*)())Map20Event521},
    {522, 0x4, "", D_0054B1D8, {0, 0}, D_0054D2A4, {0, 0}, {0, 0}, (void (*)())Map20Event522},
    {523, 0x4, "", D_0054B1CC, {0, 0}, D_0054D2A4, {0, 0}, {0, 0}, (void (*)())Map20Event523},
    {524, 0x4, "", D_0054B1C0, {0, 0}, D_0054D2A4, {0, 0}, {0, 0}, (void (*)())Map20Event524},
    {525, 0x4, "", D_0054B1B4, {0, 0}, D_0054D2A4, {0, 0}, {0, 0}, (void (*)())Map20Event525},
    {530, 0x10, "", D_0054B1A8, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map20Event530},
    {531, 0x10, "", D_0054B19C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map20Event531},
    {532, 0x10, "", D_0054B190, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map20Event532},
    {533, 0x10, "", D_0054B184, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map20Event533},
    {534, 0x10, "", D_0054B178, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map20Event534},
    {535, 0x10, "", D_0054B16C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map20Event535},
    {600, 0x8, "", D_0054CDF0, {0, 0}, D_0054D280, {0, 0}, {0, 0}, (void (*)())Map20Event600},
    {601, 0x8, "", D_0054B134, {0, 0}, D_0054D264, {0, 0}, {0, 0}, (void (*)())Map20Event601},
    {602, 0x8, "", D_0054B124, {0, 0}, D_0054D264, {0, 0}, {0, 0}, (void (*)())Map20Event602},
    {603, 0x8, "", D_0054B114, {0, 0}, D_0054D264, {0, 0}, {0, 0}, (void (*)())Map20Event603},
    {604, 0x8, "", D_0054B104, {0, 0}, D_0054D264, {0, 0}, {0, 0}, (void (*)())Map20Event604},
    {605, 0x8, "", D_0054B0E4, {0, 0}, D_0054D264, {0, 0}, {0, 0}, (void (*)())Map20Event605},
    {606, 0x8, "", D_0054B0F4, {0, 0}, D_0054D264, {0, 0}, {0, 0}, (void (*)())Map20Event606},
    {0, 0, 0, 0, {0, 0}, 0, {0, 0}, {0, 0}, 0},
};

int D_00B0DD00 = 0;
int g_map20Event160Sound = 0;
int D_00B0DD08 = 0;   /* (nothing refers to it by its address) */
char g_map20SatanDamage = 0;
char D_00B0DD0D = 0;   /* (nothing refers to it by its address) */
short D_00B0DD0E = 0;   /* (nothing refers to it by its address) */
int D_00B0DD10 = 0;   /* (nothing refers to it by its address) */
int g_map20Event140Sound = 0;
int D_00B0DD18 = 0;   /* (nothing refers to it by its address) */
int g_map20Event140Frames = 0;
int g_map20Event160SoundDone = 0;
char g_map20JakutenDamage = 0;
char g_map20BachiBachiShown = 0;
short D_00B0DD26 = 0;   /* (nothing refers to it by its address) */
int D_00B0DD28 = 0;   /* (nothing refers to it by its address) */
char D_00B0DD2C = 0;
char D_00B0DD2D = 0;   /* (nothing refers to it by its address) */
short D_00B0DD2E = 0;   /* (nothing refers to it by its address) */
int D_00B0DD30 = 0;   /* (nothing refers to it by its address) */
SlgTask* g_map20BachiBachiTask = 0;   /* the BachiBachi task */
int g_map20Character = 0;
int D_00B0DD3C = 0;   /* (nothing refers to it by its address) */
int D_00B0DD40 = 0;
int D_00B0DD44[2] = {0};   /* (nothing refers to it by its address) */
SlgTask* g_map20JakutenTask = 0;   /* the SatanJakuten task */
char D_00B0DD50 = 0;
unsigned int g_map20Event130Sound = 0;
int D_00B0DD58 = 0;   /* (nothing refers to it by its address) */
char D_00B0DD5C = 0;
char g_map20BachiBachiDamage = 0;
int D_00B0DD60 = 0;
int g_map20Event140SoundDone = 0;
SlgTask* g_map20HousekiTask = 0;   /* the SatanHouseki task */
SlgTask* g_map20TsunoTask = 0;   /* the SatanTsuno task */
int D_00B0DD70 = 0;   /* (nothing refers to it by its address) */
int D_00B0DD74 = 0;
int D_00B0DD78 = 0;   /* (nothing refers to it by its address) */
int g_map20Event150Sound = 0;
int D_00B0DD80 = 0;   /* (nothing refers to it by its address) */
unsigned int g_map20Event130SoundDone = 0;
int D_00B0DD88[2] = {0};   /* (nothing refers to it by its address) */
int g_map20Event150SoundDone = 0;
int D_00B0DD94[3] = {0};   /* (nothing refers to it by its address) */
int g_map20BgShown = 0;
int D_00B0DDA4 = 0;   /* (nothing refers to it by its address) */


/* The functions the scene calls that event.h and slg.h don't declare (or declare otherwise), as it calls them. */
extern int g_slgMainState;      /* the owners of the scene's tasks (unclear which tasks they are) */
extern int g_slgTaskOwner;
extern short g_slgOrderCount;
int EventFadeInBg(int number, int frames, int percent);
int EventFadeOutBg(int frames, int percent);
int func_004CE9F0(int);
int func_004D1550(int frames);
int func_004D1620(int frames);
int EventPlayMovieFullScreen(int, int);
void func_004CE3E0(SlgActor* actor);
void GetActorScreenOffset(int* out, SlgActor* actor);
void PlayMessages(int unused, const short* list);
void PlayUnitRemark(int unused, int unit, const EventLine* lines);
void PlayMostTrustedRemark(int unused, const EventLine* lines);
void PlayUnitOutRemark(int unused, int unit, const EventLine* lines);
void PlayActorRemark(int unused, int face, int message);
void PlayMessageAddTrust(int unused, int face, int message);
int SlgGetMacroVar(int);
void SlgEventDone();
void SlgStartGameWin();
int SlgHasEvents();        /* (bool: 1 while an event plays; undeclared in the game's C, its result read as an int) */
int SlgPlaySe(int);
int SlgPlaySe400(short n);
int SlgIsSeStopped();        /* (void in its file: the scenes read the result, 1 once the sound is over) */
void SlgFadeFromBlack(int frames);
void SlgFadeToWhite(int frames);
void SlgFadeFromWhite(int frames);
int SlgIsFadeDone();
void SlgStopSounds();
SlgTask* SlgStartTask(int owner, SlgTaskProc proc, const char* name);
int SlgStartTasks(SlgTask* owner, SlgTaskProc proc, int n, const char* name);
void SlgEndTask(SlgTask* task);
void* SlgAlloc(int size);
int SlgLoadNpcImages(int type);
void SlgReleaseNpcImages(int* images);
int SlgPlayAnime(int images, int bank, SlgAnime* anime, int mode);
void SlgMoveAnime(int handle, SlgPoint* at);
void SlgScaleAnime(int handle, int* scale);
void SlgSetAnimeAlpha(SlgAnime* anime, int alpha);
int StopAnime(int* handle);
void SetAnimeBlink(int id, int period);
void SetAnimeFrame(int id, int frame);
void SlgHideAnime(int handle);
void SlgShowAnime(int handle);
int SlgIsAnimeFinished(SlgAnime* anime);
void SlgRestartActorAnime(SlgActor* actor, int mode);
void SlgSetAnimeBank(SlgAnime* anime, int bank);
void SlgSetAnimePos(SlgAnime* anime, SlgPoint* pos);
void SlgSetAnimeFlags(SlgAnime* anime, int flags);
int SlgRand();
int SlgCos(int angle);
int SlgSin(int angle);

int Map20PartPaused(Map20Part* part);
void Map20SatanTsunoStart(SlgTask* task);
void func_004EFD50();
void Map20SatanTsunoRun(SlgTask* task);
void Map20SatanJakutenStart(SlgTask* task);
void Map20SatanJakutenRun(SlgTask* task);
void Map20BachiBachiStart(SlgTask* task);
void Map20BachiBachiRun(SlgTask* task);
unsigned short Map20GetCharacter();
void func_004F02B0();
void func_004F02C0();
void func_004F02D0();
void Map20SatanTsuno(SlgTask* task);
void Map20BachiBachi(SlgTask* task);
void Map20SatanJakuten(SlgTask* task);
void Map20SatanHouseki(SlgTask* task);
void Map20SatanHousekiStart(SlgTask* task);
void Map20SatanHousekiRun(SlgTask* task);
void Map20HousekiHahen(SlgTask* task);
void Map20HousekiHahenStart(SlgTask* task);
void Map20HousekiHahenRun(SlgTask* task);
void Map20SatanTsunoBakuhatsu(SlgTask* task);
void Map20SatanTsunoBakuhatsuStart(SlgTask* task);
void Map20SatanTsunoBakuhatsuRun(SlgTask* task);
void Map20TsunoBakuhatu(SlgTask* task);
void Map20TsunoBakuhatuStart(SlgTask* task);
void Map20TsunoBakuhatuRun(SlgTask* task);
void Map20DeleteUnitsOfType(unsigned short type);
void func_004F11E0(void);

/* Unit 94's proc (Event160's): its first animation once, then its second, hidden (unclear what it shows). */
void Map20Unit5EProc(SlgActor* actor, SlgPoint* pos) {
 SlgAnime* anime=actor->anime;
 switch(actor->state) {
 case 0:
 func_004CE3E0(actor);EventPlaceActor(actor);GetActorScreenOffset(&pos->x,actor);SlgSetAnimeBank(anime,0);SlgSetAnimeFlags(anime,1);SlgRestartActorAnime(actor,4);actor->state=1;
 case 1:
 SlgSetAnimePos(anime,pos);SlgMoveAnime(anime->handle,pos);
 if(SlgIsAnimeFinished(anime)==1){SlgSetAnimeBank(anime,1);anime->flags=0;SlgRestartActorAnime(actor,4);actor->state=2;}break;
 case 2:SlgSetAnimePos(anime,pos);SlgMoveAnime(anime->handle,pos);break;
 }
}

/* Units 87-93's proc (Event110's): shown at the frame of its character (g_map20CharacterFrames). */
void Map20CharacterUnitProc(SlgActor* actor, SlgPoint* pos)
{
  SlgAnime* anime = actor->anime;
  switch (actor->state) {
  case 0:
    func_004CE3E0(actor);
    EventPlaceActor(actor);
    GetActorScreenOffset(&pos->x,actor);
    SlgSetAnimeFlags(anime,0);
    SlgRestartActorAnime(actor,4);
    SetAnimeFrame(anime->handle,g_map20CharacterFrames[actor->character]);
    actor->state = 1;
  case 1:
    SlgSetAnimePos(anime,pos);
    SlgMoveAnime(anime->handle,pos);
  }
}

/* EVS20110.BIN, the battle's start: Satan's horns and sparks put up, the units 80-86 then 87-93 appear, a line by
   the character Map20GetCharacter gives, a background (213) with its lines, then the weak point's task. */
void Map20Event110(){
switch(g_eventStep){
case 0:SlgFadeFromBlack(64);D_00B0DD5C=0;g_map20BgShown=0;func_004CE9F0(0x4f100);
ClearEventActorFlags(7,128);ClearEventActorFlags(8,128);ClearEventActorFlags(9,128);ClearEventActorFlags(10,128);ClearEventActorFlags(11,128);ClearEventActorFlags(12,128);ClearEventActorFlags(13,128);
g_map20Character=Map20GetCharacter();
g_map20TsunoTask=0;g_map20JakutenTask=0;g_map20BachiBachiTask=0;g_map20HousekiTask=0;
g_map20TsunoTask=SlgStartTask(g_slgMainState,Map20SatanTsuno,"Slg::Map20:SatanTsuno");
g_map20BachiBachiTask=SlgStartTask(g_slgTaskOwner,Map20BachiBachi,"Slg::Map20:BachiBachi");
g_map20BachiBachiDamage=0;EventLoadAll("SEBE10.ALL");g_eventStep=1;break;
case 1:if(EventLoadBin("EVS20110.BIN",0x60c0000)==1)g_eventStep=2;break;
case 2:if(SlgIsFadeDone())g_eventStep=3;break;
case 3:if(EventMessages(D_005202B8)==1)g_eventStep=4;break;
case 4:if(EventWait(60)==1)g_eventStep=5;break;
case 5:if(EventScrollTo(0x4780000,0xd80000,0x100000)==1)g_eventStep=6;break;
case 6:if(EventLoadAll("SEBE10.ALL")==1){SlgPlaySe(296);EventAddActors(80);EventAddActors(81);EventAddActors(82);EventAddActors(83);EventAddActors(84);EventAddActors(85);EventAddActors(86);g_eventStep=7;}break;
case 7:if(EventWait(16)==1)g_eventStep=8;break;
case 8:D_00B0DD2C=0;EventAddActors(87);EventAddActors(88);EventAddActors(89);EventAddActors(90);EventAddActors(91);EventAddActors(92);EventAddActors(93);g_eventStep=9;break;
case 9:if(EventWait(120)==1)g_eventStep=10;break;
case 10:if(EventMessage(D_005202C0[g_map20Character*2],D_005202C0[g_map20Character*2+1])==1)g_eventStep=11;break;
case 11:SlgPlaySe(31);EventRemoveActors(80);EventRemoveActors(81);EventRemoveActors(82);EventRemoveActors(83);EventRemoveActors(84);EventRemoveActors(85);EventRemoveActors(86);g_eventStep=12;break;
case 12:if(EventMessages(D_005202E0)==1)g_eventStep=13;break;
case 13:if(func_004D1550(120))g_eventStep=14;break;
case 14:func_004F02B0();g_slgFlags|=128;g_map20BgShown=1;g_eventStep=15;
case 15:if(EventFadeInBg(213,60,70))g_eventStep=16;break;
case 16:func_004F02C0();if(EventMessages(D_005202E8)==1){D_00B0DD40=0;g_eventStep=17;}break;
case 17:if(EventFadeOutBg(60,70))g_eventStep=18;break;
case 18:func_004F02D0();g_slgFlags&=0xff7f;g_map20BgShown=0;g_eventStep=19;break;
case 19:if(func_004D1620(120))g_eventStep=20;break;
case 20:if(EventMessages(D_00520310)==1)g_eventStep=21;break;
case 21:SlgPlaySe(138);g_map20JakutenTask=SlgStartTask(g_slgMainState,Map20SatanJakuten,"Slg::Map20:SatanJakuten");g_map20SatanDamage=0;g_eventStep=22;break;
case 22:if(EventMessages(D_00520318)==1)g_eventStep=23;break;
case 23:EventRemoveActors(87);EventRemoveActors(88);EventRemoveActors(89);EventRemoveActors(90);EventRemoveActors(91);EventRemoveActors(92);EventRemoveActors(93);SetEventActorFlags(7,128);SetEventActorFlags(8,128);SetEventActorFlags(9,128);SetEventActorFlags(10,128);SetEventActorFlags(11,128);SetEventActorFlags(12,128);SetEventActorFlags(13,128);g_eventStep=24;break;
case 24:g_slgState.orderPlace=g_slgOrderCount;SlgEventDone();break;
}}

/* "Slg::Map20:SatanTsuno": Satan's horns, until the event ends (or another task sets its state to 100). */
void Map20SatanTsuno(SlgTask* task) {
 if(Map20PartPaused((Map20Part*)task->data[0]))return;
 if(!SlgHasEvents())task->state=100;
 switch(task->state){
 case 0:Map20SatanTsunoStart(task);++task->state;
 case 1:Map20SatanTsunoRun(task);break;
 default:StopAnime(&((Map20Part*)task->data[0])->sprite.handle);SlgReleaseNpcImages(&((Map20Part*)task->data[0])->images);SlgEndTask(task);
 }
}

/* 1 (the task skips its frame) while g_slgFlags' 0x20 is set, its animation paused (SlgHideAnime pauses it,
   SlgShowAnime lets it run again: their names say otherwise). */
int Map20PartPaused(Map20Part* part) {
 if(part){
  if((g_slgFlags&0x20)==0){
   if(part->running==0)SlgShowAnime(part->sprite.handle);
   part->running=1;return 0;
  }
  if(part->running==1)SlgHideAnime(part->sprite.handle);
  part->running=0;return 1;
 }
 return 0;
}

void Map20SatanTsunoStart(SlgTask* task){
Map20Part* part=(Map20Part*)SlgAlloc(0xc0);task->data[0]=part;if(!part)func_004EFD50();memset(part,0,0xc0);
int images=SlgLoadNpcImages(0x5f);part->images=images;
part->field_01=0;part->field_00=0;part->anime=0;part->field_03=0;part->field_06=0;part->field_05=0;part->state=0;
part->pos.x=0x5c300;
part->pos.y=0x10300;
part->field_2E=0;part->z=0;
part->sprite.x=(0x483-g_slgState.scrollX)*65536;
part->sprite.y=(0x13-g_slgState.scrollY)*65536;
part->sprite.depth=0;
part->sprite.flags=1;
SlgPlayAnime(images,0,&part->sprite,4);
}

/* (called when the tasks' allocation fails: nothing) */
void func_004EFD50(void) {
}

void Map20SatanTsunoRun(SlgTask* task)
{
  Map20Part* part = (Map20Part*)task->data[0];
  if (part->state == 0) part->state = 1;
  part->sprite.x = ((part->pos.x >> 8) - g_slgState.scrollX - 0x140) * 65536;
  part->sprite.y = ((part->pos.y >> 8) - g_slgState.scrollY - 0xf0) * 65536;
  SlgMoveAnime(part->sprite.handle, (SlgPoint*)&part->sprite.x);
}

/* "Slg::Map20:SatanJakuten": Satan's weak point, its animation by Satan's damage (g_map20SatanDamage). */
void Map20SatanJakuten(SlgTask* task) {
 if(Map20PartPaused((Map20Part*)task->data[0]))return;
 if(!SlgHasEvents())task->state=100;
 switch(task->state){
 case 0:Map20SatanJakutenStart(task);++task->state;
 case 1:Map20SatanJakutenRun(task);break;
 default:StopAnime(&((Map20Part*)task->data[0])->sprite.handle);SlgReleaseNpcImages(&((Map20Part*)task->data[0])->images);SlgEndTask(task);
 }
}

void Map20SatanJakutenStart(SlgTask* task){
Map20Part* part=(Map20Part*)SlgAlloc(192);task->data[0]=part;if(!part)func_004EFD50();memset(part,0,192);
part->images=SlgLoadNpcImages(97);part->field_01=0;part->field_00=0;part->anime=0;part->field_03=0;part->field_06=0;part->field_05=0;part->state=0;
part->pos.x=0x64000;part->pos.y=0x1d400;part->z=0;part->scale=0;
g_map20JakutenDamage=0;g_map20SatanDamage=0;D_00B0DD60=0;D_00B0DD74=0;D_00B0DD50=4;
part->sprite.x=((part->pos.x>>8)-g_slgState.scrollX-320)*65536;
part->sprite.y=((part->pos.y>>8)-g_slgState.scrollY-240)*65536;
part->sprite.depth=part->z;SlgPlayAnime(part->images,part->anime,&part->sprite,4);
int scale[2];scale[0]=scale[1]=part->scale;SlgScaleAnime(part->sprite.handle,scale);
}

/* It grows to its size (in 64 frames), then shows the animation of Satan's damage when it changes. */
void Map20SatanJakutenRun(SlgTask* task){
Map20Part* part=(Map20Part*)task->data[0];int scale[2];
switch(part->state){
case 0:++part->state;part->startScale=part->scale;task->startTime=task->now;break;
case 1:part->scale=(task->frames<<10)+part->startScale;if(part->scale>=65536){part->scale=65536;++part->state;}break;
}
if(g_map20JakutenDamage!=g_map20SatanDamage){g_map20JakutenDamage=g_map20SatanDamage;switch(g_map20SatanDamage){
case 0:D_00B0DD60=0;D_00B0DD50=4;SlgPlayAnime(part->images,0,&part->sprite,4);break;
case 1:D_00B0DD60=1024;D_00B0DD50=3;SlgPlayAnime(part->images,1,&part->sprite,4);break;
case 2:D_00B0DD60=2048;D_00B0DD50=2;SlgPlayAnime(part->images,2,&part->sprite,4);break;
default:D_00B0DD60=3072;D_00B0DD50=1;SlgPlayAnime(part->images,3,&part->sprite,4);break;}}
part->sprite.x=((part->pos.x>>8)-g_slgState.scrollX-320)*65536;part->sprite.y=((part->pos.y>>8)-g_slgState.scrollY-240)*65536;
SlgMoveAnime(part->sprite.handle,(SlgPoint*)&part->sprite.x);
scale[0]=scale[1]=part->scale;SlgScaleAnime(part->sprite.handle,scale);SlgSetAnimeAlpha(&part->sprite,128);
}

/* "Slg::Map20:BachiBachi": the sparks round Satan, by its damage (g_map20BachiBachiDamage: 0 none). */
void Map20BachiBachi(SlgTask* task) {
 if(Map20PartPaused((Map20Part*)task->data[0]))return;
 if(!SlgHasEvents())task->state=100;
 switch(task->state){
 case 0:Map20BachiBachiStart(task);++task->state;
 case 1:Map20BachiBachiRun(task);break;
 default:StopAnime(&((Map20Part*)task->data[0])->sprite.handle);SlgReleaseNpcImages(&((Map20Part*)task->data[0])->images);SlgEndTask(task);
 }
}

void Map20BachiBachiStart(SlgTask* task)
{
  Map20Part* part = (Map20Part*)SlgAlloc(0xc0);
  task->data[0] = part;
  if (!part) {
    func_004EFD50();
  }
  memset(part, 0, 0xc0);
  part->images = SlgLoadNpcImages(0x62);
  part->field_01 = 0;
  part->field_00 = 0;
  part->anime = 100;
  part->field_03 = 0;
  part->field_06 = 0;
  part->field_05 = 0;
  part->state = 0;
  part->pos.x = 0x64000;
  part->pos.y = 0x19000;
  part->field_2E = 0;
  part->z = 0;
  part->scale = 0;
  g_map20BachiBachiShown = 0;
  g_map20BachiBachiDamage = 0;
}

void Map20BachiBachiRun(SlgTask* task){
Map20Part* part=(Map20Part*)task->data[0];
if(g_map20BachiBachiShown!=g_map20BachiBachiDamage){g_map20BachiBachiShown=g_map20BachiBachiDamage;
switch(g_map20BachiBachiDamage){
case 0:part->anime=100;break;
case 1:part->anime=0;part->sprite.depth=part->z;SlgPlayAnime(part->images,0,&part->sprite,4);break;
case 2:part->anime=1;part->sprite.depth=part->z;SlgPlayAnime(part->images,1,&part->sprite,4);break;
default:part->anime=2;part->sprite.depth=part->z;SlgPlayAnime(part->images,2,&part->sprite,4);break;
}part->field_01=0;part->field_00=0;
}
if(part->anime<=2){part->sprite.x=((part->pos.x>>8)-g_slgState.scrollX-320)*65536;part->sprite.y=((part->pos.y>>8)-g_slgState.scrollY-240)*65536;SlgMoveAnime(part->sprite.handle,(SlgPoint*)&part->sprite.x);}
}

/* The game's variable 0x53 (1-6) through D_005202A8, 1 if out of range (as Map15GetCharacter: which character it is
   isn't sure, unclear). */
unsigned short Map20GetCharacter() {
 unsigned short v=SlgGetMacroVar(0x53);
 unsigned short r;
 if(v>=1 && v<=6) r = D_005202A8[v];
 else r = 1;
 return r;
}

/* Around Map20Event110's background: before it (D_00B0DD40 to 0), during, after (nothing). */
void func_004F02B0(void) {
    D_00B0DD40 = 0;
}

void func_004F02C0(void) {
}

void func_004F02D0(void) {
}

/* Satan down to 75%: the weak point's and the sparks' first damage, a sound (SlgPlaySe400(0)), a line. */
void Map20Event130(void){
switch(g_eventStep){
case 0:g_eventStep=1;break;
case 1:if(EventScrollTo(0x5380000,0x680000,0x200000)==1)g_eventStep=2;break;
case 2:g_map20SatanDamage=1;g_map20BachiBachiDamage=1;g_map20Event130Sound=SlgPlaySe400(0);g_eventStep=3;break;
case 3:g_map20Event130SoundDone=SlgIsSeStopped();if(!g_map20Event130Sound||g_map20Event130SoundDone==1)g_eventStep=4;break;
case 4:if(EventMessages(D_00520324)==1)g_eventStep=5;break;
case 5:SlgEventDone();break;
}
}

/* Satan down to 50%: the second damage, then its jewel (the SatanHouseki task, a sound at its 15th frame), a line. */
void Map20Event140(){
switch(g_eventStep){
case 0:g_map20Event140Frames=0;g_eventStep=1;break;
case 1:if(EventScrollTo(0x5380000,0x680000,0x200000)==1)g_eventStep=2;break;
case 2:g_map20SatanDamage=2;g_map20BachiBachiDamage=2;g_map20Event140Sound=SlgPlaySe400(0);g_eventStep=3;break;
case 3:g_map20Event140SoundDone=SlgIsSeStopped();if(!g_map20Event140Sound||g_map20Event140SoundDone==1)g_eventStep=4;break;
case 4:if(EventLoadAll("SEBE10.ALL")==1)g_eventStep=5;break;
case 5:g_map20HousekiTask=SlgStartTask(g_slgTaskOwner,Map20SatanHouseki,"Slg::Map20:SatanHouseki");g_eventStep=6;break;
case 6:if(++g_map20Event140Frames==15)SlgPlaySe(0x123);if(EventWait(180)==1)g_eventStep=7;break;
case 7:if(EventMessages(D_0052032C)==1)g_eventStep=8;break;
case 8:SlgEventDone();break;
}}

/* "Slg::Map20:SatanHouseki": Satan's jewel, which breaks into 30 shards ("Slg::Satan::HousekiHahen"). */
void Map20SatanHouseki(SlgTask* task) {
 if(Map20PartPaused((Map20Part*)task->data[0]))return;
 if(!SlgHasEvents())task->state=100;
 switch(task->state){
 case 0:Map20SatanHousekiStart(task);++task->state;
 case 1:Map20SatanHousekiRun(task);break;
 default:StopAnime(&((Map20Part*)task->data[0])->sprite.handle);SlgReleaseNpcImages(&((Map20Part*)task->data[0])->images);SlgEndTask(task);
 }
}

void Map20SatanHousekiStart(SlgTask* task){
Map20Part* part=(Map20Part*)SlgAlloc(0xc0);task->data[0]=part;if(!part)func_004EFD50();memset(part,0,0xc0);
int images=SlgLoadNpcImages(99);part->images=images;
part->field_01=0;part->field_00=0;part->anime=0;part->field_06=0;part->field_05=0;part->state=0;
part->pos.x=0x64000;
part->pos.y=0x19000;
part->field_2E=0;part->z=0;
part->sprite.flags=1;
part->sprite.x=(0x500-g_slgState.scrollX)*65536;
part->sprite.y=(0xa0-g_slgState.scrollY)*65536;
part->sprite.depth=0;
SlgPlayAnime(images,0,&part->sprite,4);
}

/* At its 46th frame the shards' tasks start; once its animation is over, the broken jewel (image set 100). */
void Map20SatanHousekiRun(SlgTask* task){
Map20Part* part=(Map20Part*)task->data[0];
switch(part->state){
case 0:++part->state;task->startTime=task->now;break;
case 1:if(task->frames>=46){task->field_10=0;SlgStartTasks(task,Map20HousekiHahen,30,"Slg::Satan::HousekiHahen");++part->state;}break;
case 2:if(SlgIsAnimeFinished(&part->sprite)){SlgReleaseNpcImages(&part->images);int images=SlgLoadNpcImages(100);part->images=images;part->sprite.flags=0;part->pos.x=0x64e00;part->pos.y=0x11700;SlgPlayAnime(images,0,&part->sprite,4);++part->state;}break;
}
part->sprite.x=((part->pos.x>>8)-g_slgState.scrollX-320)*65536;
part->sprite.y=((part->pos.y>>8)-g_slgState.scrollY-240)*65536;
SlgMoveAnime(part->sprite.handle,(SlgPoint*)&part->sprite.x);
}

/* "Slg::Satan::HousekiHahen": one shard of the jewel, flying off at a random angle and speed, shrinking. */
void Map20HousekiHahen(SlgTask* task) {
 if(Map20PartPaused((Map20Part*)task->data[0]))return;
 if(!SlgHasEvents())task->state=100;
 switch(task->state){
 case 0:Map20HousekiHahenStart(task);++task->state;
 case 1:Map20HousekiHahenRun(task);break;
 default:StopAnime(&((Map20Part*)task->data[0])->sprite.handle);SlgReleaseNpcImages(&((Map20Part*)task->data[0])->images);SlgEndTask(task);
 }
}

void Map20HousekiHahenStart(SlgTask* task){
Map20Part* part=(Map20Part*)SlgAlloc(192);task->data[0]=part;if(!part)func_004EFD50();memset(part,0,192);
part->images=SlgLoadNpcImages(99);part->field_01=0;part->field_00=0;part->anime=((SlgRand()&0x10000)?2:1);part->field_03=0;part->field_06=0;part->field_05=0;part->state=0;
part->pos.x=0x64800;part->pos.y=0x11800;part->field_2E=0;part->z=0;part->scale=0x10000;
part->angle=(SlgRand()>>8)&511;part->speed.x=((SlgRand()>>8)&2047)+2048;
part->sprite.x=((part->pos.x>>8)-g_slgState.scrollX-320)*65536;
part->sprite.y=((part->pos.y>>8)-g_slgState.scrollY-240)*65536;
part->sprite.depth=part->z;SlgPlayAnime(part->images,part->anime,&part->sprite,4);
}

/* Its position, speed and scale recomputed from the start each frame, for the frames since it started; it ends
   when its speed is gone. */
void Map20HousekiHahenRun(SlgTask* task) {
Map20Part* part=(Map20Part*)task->data[0]; int scale[2];
switch(part->state){
case 0:
++part->state;
part->start.x=part->pos.x; part->start.y=part->pos.y; part->startSpeed.x=part->speed.x;
part->startSpeed.y=part->speed.y; part->startScale=part->scale;
task->startTime=task->now;break;
case 1:
part->pos.x=part->start.x;part->pos.y=part->start.y;
part->speed.x=part->startSpeed.x;part->speed.y=part->startSpeed.y;part->scale=part->startScale;
for(int i=0;i<task->frames;++i){
part->pos.x+=(SlgCos(part->angle)*part->speed.x)>>14;
part->pos.y+=(part->speed.x*SlgSin(part->angle))>>14;
part->scale-=1024;part->speed.x-=128;
if(part->speed.x<=0){++task->state;break;}
}break;
}
part->sprite.x=((part->pos.x>>8)-g_slgState.scrollX-320)*65536;
part->sprite.y=((part->pos.y>>8)-g_slgState.scrollY-240)*65536;
SlgMoveAnime(part->sprite.handle,(SlgPoint*)&part->sprite.x);
scale[0]=scale[1]=part->scale;SlgScaleAnime(part->sprite.handle,scale);
}

/* Satan down to 25%: the third damage, then its horns blow up (the horns' task ends; SatanTsunoBakuhatsu). */
void Map20Event150(){
switch(g_eventStep){
case 0:g_eventStep=1;break;
case 1:if(EventScrollTo(0x5380000,0x680000,0x200000)==1)g_eventStep=2;break;
case 2:g_map20SatanDamage=3;g_map20BachiBachiDamage=3;g_map20Event150Sound=SlgPlaySe400(0);g_eventStep=3;break;
case 3:g_map20Event150SoundDone=SlgIsSeStopped();if(!g_map20Event150Sound||g_map20Event150SoundDone==1)g_eventStep=4;break;
case 4:if(EventLoadAll("SEBE10.ALL")==1)g_eventStep=5;break;
case 5:g_map20TsunoTask->state=100;SlgStartTask(g_slgTaskOwner,Map20SatanTsunoBakuhatsu,"Slg::Map20:SatanTsunoBakuhatsu");SlgPlaySe(299);g_eventStep=6;break;
case 6:if(EventWait(120)==1)g_eventStep=7;break;
case 7:if(EventMessages(D_00520334)==1)g_eventStep=8;break;
case 8:SlgEventDone();break;
}}

/* "Slg::Map20:SatanTsunoBakuhatsu": the horn falling off (blinking), with its explosion ("Slg::Satan::TsunoBakuhatu"). */
void Map20SatanTsunoBakuhatsu(SlgTask* task) {
 if(Map20PartPaused((Map20Part*)task->data[0]))return;
 if(!SlgHasEvents())task->state=100;
 switch(task->state){
 case 0:Map20SatanTsunoBakuhatsuStart(task);++task->state;
 case 1:Map20SatanTsunoBakuhatsuRun(task);break;
 default:StopAnime(&((Map20Part*)task->data[0])->sprite.handle);SlgReleaseNpcImages(&((Map20Part*)task->data[0])->images);SlgEndTask(task);
 }
}

void Map20SatanTsunoBakuhatsuStart(SlgTask* task){
Map20Part* part=(Map20Part*)SlgAlloc(192);task->data[0]=part;if(!part)func_004EFD50();memset(part,0,192);
int images=SlgLoadNpcImages(0x5f);part->images=images;
part->field_01=0;part->field_00=0;part->anime=0;part->field_03=0;part->field_06=0;part->field_05=0;part->state=0;
part->pos.x=0x5c000;
part->pos.y=0xfe00;
part->field_2E=0;part->z=0;
part->sprite.x=(0x480-g_slgState.scrollX)*65536;
part->sprite.y=(0xe-g_slgState.scrollY)*65536;
part->sprite.depth=0;
SlgPlayAnime(images,0,&part->sprite,4);
SetAnimeBlink(part->sprite.handle,2);
}

/* It falls: thrown left and up, under gravity, for 40 frames. */
void Map20SatanTsunoBakuhatsuRun(SlgTask* task){
Map20Part* part=(Map20Part*)task->data[0];
switch(part->state){
case 0:part->speed.x=-256;part->speed.y=-1024;part->startSpeed.x=-256;part->startSpeed.y=-1024;part->start.x=part->pos.x;part->start.y=part->pos.y;
SlgStartTask((int)task,Map20TsunoBakuhatu,"Slg::Satan::TsunoBakuhatu");++part->state;task->startTime=task->now;break;
case 1:part->pos.x=part->start.x;part->pos.y=part->start.y;part->speed.y=part->startSpeed.y;
for(int i=0;i<task->frames;++i){part->pos.x+=part->speed.x;part->speed.y+=64;part->pos.y+=part->speed.y;if(i>=40){++task->state;break;}}break;
}
part->sprite.x=((part->pos.x>>8)-g_slgState.scrollX-320)*65536;
part->sprite.y=((part->pos.y>>8)-g_slgState.scrollY-240)*65536;SlgMoveAnime(part->sprite.handle,(SlgPoint*)&part->sprite.x);
}

/* "Slg::Satan::TsunoBakuhatu": the explosion where the horn was, until its animation is over. */
void Map20TsunoBakuhatu(SlgTask* task) {
 if(Map20PartPaused((Map20Part*)task->data[0]))return;
 if(!SlgHasEvents())task->state=100;
 switch(task->state){
 case 0:Map20TsunoBakuhatuStart(task);++task->state;
 case 1:Map20TsunoBakuhatuRun(task);break;
 default:StopAnime(&((Map20Part*)task->data[0])->sprite.handle);SlgReleaseNpcImages(&((Map20Part*)task->data[0])->images);SlgEndTask(task);
 }
}

void Map20TsunoBakuhatuStart(SlgTask* task){
Map20Part* part=(Map20Part*)SlgAlloc(192);task->data[0]=part;if(!part)func_004EFD50();memset(part,0,192);
int images=SlgLoadNpcImages(0x60);part->images=images;
part->field_01=0;part->field_00=0;part->anime=0;part->field_06=0;part->field_05=0;part->state=0;
part->pos.x=0x62c00;
part->pos.y=0xea00;
part->field_2E=0;part->z=0;
part->sprite.flags=1;
part->sprite.x=(0x4ec-g_slgState.scrollX)*65536;
part->sprite.y=(-6-g_slgState.scrollY)*65536;
part->sprite.depth=0;
SlgPlayAnime(images,0,&part->sprite,4);
}
void Map20TsunoBakuhatuRun(SlgTask* task)
{
  Map20Part* part = (Map20Part*)task->data[0];
  SlgPoint* at;
  switch (part->state) {
  case 0:
    part->state += 1;
  case 1:
    if (SlgIsAnimeFinished(&part->sprite) != 0) {
      task->state += 1;
    }
  }
  at = (SlgPoint*)&part->sprite.x;
  at->x = ((part->pos.x >> 8) - g_slgState.scrollX - 0x140) * 0x10000;
  part->sprite.y = ((part->pos.y >> 8) - g_slgState.scrollY - 0xf0) * 0x10000;
  SlgMoveAnime(part->sprite.handle, at);
}

/* EVS20160.BIN, Satan defeated: unit 94 appears with a sound and its lines, the screen fades, the scene's tasks and
   the units of types 48-50 go, the music stops, then EventPlayMovieFullScreen and the battle is won (SlgStartGameWin). */
void Map20Event160(){
switch(g_eventStep){
case 0:D_00B0DD00=0;func_004CE9F0(0x4f100);g_eventStep=1;break;
case 1:if(EventLoadBin("EVS20160.BIN",0x60c0000)==1)g_eventStep=2;break;
case 2:if(EventScrollTo(0x5380000,0x680000,0x200000)==1)g_eventStep=3;break;
case 3:EventAddActors(94);g_map20Event160Sound=SlgPlaySe400(5);g_eventStep=4;break;
case 4:g_map20Event160SoundDone=SlgIsSeStopped();if(!g_map20Event160Sound||g_map20Event160SoundDone==1)g_eventStep=5;break;
case 5:if(EventMessages(D_0052033C)==1)g_eventStep=6;break;
case 6:SlgFadeToWhite(32);g_eventStep=7;break;
case 7:if(SlgIsFadeDone())g_eventStep=8;break;
case 8:Map20DeleteUnitsOfType(48);Map20DeleteUnitsOfType(49);Map20DeleteUnitsOfType(50);
ClearEventActorFlags(7,128);ClearEventActorFlags(8,128);ClearEventActorFlags(9,128);ClearEventActorFlags(10,128);ClearEventActorFlags(11,128);ClearEventActorFlags(12,128);ClearEventActorFlags(13,128);
g_map20JakutenTask->state=100;g_map20BachiBachiTask->state=100;g_map20HousekiTask->state=100;EventRemoveActors(94);g_eventStep=9;break;
case 9:EventStopMusic();SlgStopSounds();g_eventStep=10;break;
case 10:g_eventStep=11;break;case 11:g_eventStep=12;break;
case 12:SlgFadeFromWhite(128);func_004F11E0();g_eventStep=13;break;
case 13:func_004F11E0();if(EventPlayMovieFullScreen(1,20)==1){g_eventStep=14;g_slgFlags=(*(unsigned int*)&g_slgFlags&0xfffd)|0xa0;}break;   /* (read as 32 bits: the game's) */
case 14:SlgEventDone();SlgStartGameWin();break;
}}

/* Deletes the actors of a unit type. */
void Map20DeleteUnitsOfType(unsigned short type) {
 short i=0; if((unsigned short)*(unsigned*)&g_slgState.actorCount>i) do {
 SlgActor* actor=&g_slgState.actors[i];
 if(type==(unsigned short)actor->unitType)EventDeleteActor(actor);
 ++i; }while((int)i<(int)SLG_ACTOR_COUNT32);
}

void func_004F11E0(void) {
}

/* The scene's shared play functions with its lists: Ogami's two lines (170, 180), the characters' (500-505,
   520-525, 530-535, 600-606). */
void Map20Event170(int a){
PlayMessages(a,D_00520348);
}

void Map20Event180(int a){
PlayMessages(a,D_00520350);
}
void Map20Event500(int arg){ PlayUnitOutRemark(arg,1,D_00520358); }
void Map20Event501(int a){PlayUnitOutRemark(a,2,D_00520364);}
void Map20Event502(int a){PlayUnitOutRemark(a,3,D_00520370);}
void Map20Event503(int a){PlayUnitOutRemark(a,4,D_0052037C);}
void Map20Event504(int a){PlayUnitOutRemark(a,6,D_00520388);}
void Map20Event505(int a){PlayUnitOutRemark(a,5,D_00520394);}

void Map20Event600(int a){
PlayMostTrustedRemark(a,D_005203A0);
}
void Map20Event601(int arg){ PlayUnitRemark(arg,1,D_005203D8); }
void Map20Event602(int a){ PlayUnitRemark(a,2,D_005203EC);}
void Map20Event603(int a){ PlayUnitRemark(a,3,D_00520400);}
void Map20Event604(int a){ PlayUnitRemark(a,4,D_00520414);}
void Map20Event605(int a){ PlayUnitRemark(a,6,D_00520428);}
void Map20Event606(int a){ PlayUnitRemark(a,5,D_0052043C);}
void Map20Event520(int a){PlayActorRemark(a,0x1e,0xd0a);}

void Map20Event521(int a){PlayActorRemark(a,0x4b,0xd0b);}

void Map20Event522(int a){PlayActorRemark(a,0x6f,0xd0c);}

void Map20Event523(int a){PlayActorRemark(a,0x9c,0xd0e);}

void Map20Event524(int a){PlayActorRemark(a,0x8a,0x96e);}

void Map20Event525(int a){PlayActorRemark(a,0xd2,0xd0d);}
void Map20Event530(int a){PlayMessageAddTrust(a,0x1e,0x7e8);}

void Map20Event531(int a){PlayMessageAddTrust(a,0x4b,0x7fe);}

void Map20Event532(int a){PlayMessageAddTrust(a,0x6f,0x814);}

void Map20Event533(int a){PlayMessageAddTrust(a,0x9c,0x82c);}

void Map20Event534(int a){PlayMessageAddTrust(a,0x8a,0x859);}

void Map20Event535(int a){PlayMessageAddTrust(a,0xd2,0x842);}

/* Map 20's scene: hands its events to the SLG's event check (SlgStartEvents) and its units' procs to SetEventActorProcs;
   EventPlayMusic first (with an id of the map's: unclear). */
void StartMap20Events(void)
{
    void SlgStartEvents(const EventEntry* events);
    EventPlayMusic(0xf);
    SlgStartEvents(g_map20Events);
    SetEventActorProcs((EventActorProc*)g_map20UnitProcs);
}
