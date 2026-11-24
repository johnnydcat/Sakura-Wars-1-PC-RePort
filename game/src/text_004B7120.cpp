/* 49 functions from 0x004B7120 to 0x004B99F0: one of the game's original objects (Kanna and Oogami's pair attack,
   entry point GattaiKanna; its .data from 0x5484E0: offsets, sprite and motion tables, then its strings). First,
   SlgCountSameTilesAhead and two map effects on an actor (SlgDestroyedFx, SlgDestroyedFx2: called from the map units'
   actions, text_0048A830; what they show is unclear) with their helpers. Then Kanna's part of the pair attack, in
   the letterbox, over two pictures cut in waving strips ("Gattai::Kanna::Line"): a fade in, Kanna and Ogami come
   across ("Gattai::Kanna:Oogami:..."); they come down and up under four white flashes ("...Oogami2:..."); the two
   together ("...Oogami3:"); the letterbox opens on the last picture ("...Oogami4"); a fade to white. */
#include "common.h"
#include <string.h>
#include <windows.h>
#include "slgact.h"
#include "gamestate.h"

/* The object's data, in the order the game has it. */
struct IPt_005484E0 { int x, y; };
/* SlgDestroyedFx's state (0x21C bytes, SlgAlloc's): its image set and sprites, their scales (16.16) and times
   (ms). */
struct State_004B7260 {
    int images;                     /* +0x000 the actor's attack's image set 21 */
    SlgAnime* glow;                /* +0x004 animation 0 over the actor (unclear what it shows) */
    int glowState;                  /* +0x008 0 growing, 1 flattening */
    SlgAnime* pieces[16];          /* +0x00C around it */
    SlgAnime* big;                 /* +0x04C animation 3, growing */
    SlgAnime* last;                /* +0x050 animation 3, shrinking */
    int field_54[2];                /* +0x054 */
    int fadeFrames, fadeSteps;      /* +0x05C the actor's fade in */
    int fadeStart;                  /* +0x064 */
    SlgPoint glowScale;             /* +0x068 */
    SlgPoint glowStartScale;        /* +0x070 */
    SlgPoint pieceScales[16];       /* +0x078 */
    SlgPoint pieceStartScales[16];  /* +0x0F8 */
    int pieceStarts[16];            /* +0x178 */
    unsigned short pieceAngles[16]; /* +0x1B8 */
    unsigned pieceCount;            /* +0x1D8 the pieces started */
    int pieceWait;                  /* +0x1DC frames to the next */
    int pieceTime;                  /* +0x1E0 the last's start */
    SlgPoint bigScale;              /* +0x1E4 */
    SlgPoint bigStartScale;         /* +0x1EC */
    int sounds;                     /* +0x1F4 left to play */
    int soundWait;                  /* +0x1F8 frames between */
    int soundTime;                  /* +0x1FC the last's */
    SlgPoint lastScale;             /* +0x200 */
    SlgPoint lastStartScale;        /* +0x208 */
    short field_210;                /* +0x210 (0 during the fade to white, 255 after) */
    char field_212[10];             /* +0x212 */
};
LAYOUT_CHECK(State_004B7260, sizeof(State_004B7260) == 0x21C && OFFSET_IS(State_004B7260, pieceStarts, 0x178) &&
             OFFSET_IS(State_004B7260, lastScale, 0x200) && OFFSET_IS(State_004B7260, field_210, 0x210));

IPt_005484E0 D_005484E0[4] = {{0x300000, -0x180000}, {0x300000, 0x180000}, {-0x300000, 0x180000}, {-0x300000, -0x180000}};
/* SlgDestroyedFx2's state (0x68 bytes, SlgAlloc's). */
struct State_004B7F90 {
    int images;                 /* +0x00 the actor's attack's image set 21 */
    SlgAnime* main;            /* +0x04 animation 3 over the actor */
    unsigned frame;             /* +0x08 its frame last seen (GetAnimeCycles) */
    SlgAnime* ring;            /* +0x0C animation 0 (unclear what it shows) */
    SlgAnime* pair[2];         /* +0x10 animations 1 and 2 */
    short flash;                /* +0x18 255 while the screen is white */
    short field_1A;             /* +0x1A */
    unsigned flashes;           /* +0x1C left */
    int flashWait;              /* +0x20 frames */
    int flashTime;              /* +0x24 */
    int field_28[2];            /* +0x28 */
    int fadeFrames, fadeSteps;  /* +0x30 the actor's fade in */
    int fadeStart;              /* +0x38 */
    SlgPoint ringScale;         /* +0x3C */
    SlgPoint pairScale;         /* +0x44 */
    SlgPoint ringStartScale;    /* +0x4C */
    SlgPoint pairStartScale;    /* +0x54 */
    int field_5C[2];            /* +0x5C */
    int wait;                   /* +0x64 frames */
};
LAYOUT_CHECK(State_004B7F90, sizeof(State_004B7F90) == 0x68 && OFFSET_IS(State_004B7F90, fadeFrames, 0x30) &&
             OFFSET_IS(State_004B7F90, wait, 0x64));

short D_00548500[27][8] = {{-1, 0, 0, 0, 0, 0, 0, 0}, {-1, 0, 0, 0, 0, 0, 0, 0}, {-1, 0, 0, 0, 0, 0, 0, 0}, {-1, 0, 0, 0, 0, 0, 0, 0}, {280, 0xbdc, -1, 0, 0, 0, 0, 0}, {285, 0xbdf, -1, 0, 0, 0, 0, 0}, {-1, 0, 0, 0, 0, 0, 0, 0}, {275, 0xbf4, -1, 0, 0, 0, 0, 0}, {-1, 0, 0, 0, 0, 0, 0, 0}, {-1, 0, 0, 0, 0, 0, 0, 0}, {-1, 0, 0, 0, 0, 0, 0, 0}, {-1, 0, 0, 0, 0, 0, 0, 0}, {-1, 0, 0, 0, 0, 0, 0, 0}, {296, 0xc57, -1, 0, 0, 0, 0, 0}, {-1, 0, 0, 0, 0, 0, 0, 0}, {301, 0xc64, -1, 0, 0, 0, 0, 0}, {306, 0xc74, -1, 0, 0, 0, 0, 0}, {-1, 0, 0, 0, 0, 0, 0, 0}, {-1, 0, 0, 0, 0, 0, 0, 0}, {-1, 0, 0, 0, 0, 0, 0, 0}, {-1, 0, 0, 0, 0, 0, 0, 0}, {258, 0xc28, -1, 0, 0, 0, 0, 0}, {-1, 0, 0, 0, 0, 0, 0, 0}, {-1, 0, 0, 0, 0, 0, 0, 0}, {-1, 0, 0, 0, 0, 0, 0, 0}, {-1, 0, 0, 0, 0, 0, 0, 0}, {285, 0xbdf, -1, 0, 0, 0, 0, 0}};
short D_005486B0[12] = {258, 0xc47, 258, 0xc48, 258, 0xc49, 258, 0xc45, -1, 0, 0, 0};
/* the 16 pieces' offsets (DestroyedFxStartPieces) and angles */
IPt_005484E0 D_005486C8[16] = {{0x100000, -0x200000}, {-0x80000, -0x80000}, {-0x80000, -0x280000}, {0x80000, -0x80000}, {-0x80000, -0x1c0000}, {0x40000, -0x280000}, {0x0, 0x0}, {-0x100000, -0xc0000}, {0x80000, -0x180000}, {0x40000, -0x80000}, {-0x100000, -0x240000}, {0x100000, -0xc0000}, {-0x40000, -0x280000}, {-0x80000, 0x0}, {0x0, -0x180000}, {-0x100000, -0x100000}};
short D_00548748[16] = {96, 320, 480, 192, 416, 32, 256, 352, 128, 224, 448, 160, 0, 288, 64, 384};
char D_00548768[8] = {3, 0, 2, 0, 2, 0, 3, 0}; /* (nothing refers to it by its address) */
unsigned short D_00548770[2] = {1, 2};
short D_00548774[6] = {-4, 4, 3, 2, 2, 3};
int D_00AFE1EC = 0;   /* SlgDestroyedFx2's first wait (frames) */
int D_00AFE1F0 = 0;   /* SlgDestroyedFx's */
int D_00AFE1F4 = 0;
short *D_00AFE1F8 = 0; /* SlgPlayStageLines's lines (pairs of shorts, -1 ends), the one at D_00AFE204 next */
int D_00AFE1FC = 0;
int D_00AFE200 = 0;
int D_00AFE204 = 0;
State_004B7260* D_00AFE208 = 0; /* SlgDestroyedFx's state */
State_004B7F90* D_00AFE20C = 0; /* SlgDestroyedFx2's state */
int D_00AFE210[2] = {0}; /* (nothing refers to it by its address) */
int D_00AFE218 = 0;   /* SlgPlayStageLines's step */
int g_gattaiKannaFlashes = 0;
int g_gattaiKannaFlashShown = 0;
int D_00AFE224 = 0; /* (nothing refers to it by its address) */
int g_gattaiKannaFlashPicture = 0;
int g_gattaiKannaImages[4] = {0};  /* the pair attack's image sets 13 to 16 */
int D_00AFE23C = 0;
int g_gattaiKannaWave0 = 0;
int D_00AFE244[480] = {0}; /* (nothing refers to it by its address) */
int *g_gattaiKannaStrips0 = 0;
int *g_gattaiKannaStrips1 = 0;
int g_gattaiKannaOogami1s = 0;
int g_gattaiKannaOogami2s = 0;
int g_gattaiKannaWave1 = 0;
int g_gattaiKannaFlashOn = 0;
int *g_gattaiKannaStripPictures0 = 0;
int *g_gattaiKannaStripPictures1 = 0;
int D_00AFE9E4[482] = {0}; /* (nothing refers to it by its address) */


static __inline int elapsed_004B7260(int now, int start) { return now >= start ? now - start : now - start; }

#pragma optimize("g", on)
/* The tiles ahead of an actor (along its facing, D_005484E0's steps) of the same kind as its own (SlgCellAt's
   low 5 bits) and free of 0x400, 0x800 and 0x1000, up to max: their count. */
int SlgCountSameTilesAhead(SlgActor* actor,unsigned int facing,int max)
{
  int SlgSnapToCellHeightFx(...);
  int SlgCellAt(...);
  unsigned kind;
  int same;
  unsigned step;
  IPt_005484E0 pos;
  int count;
  int g;

  SlgSnapToCellHeightFx(&pos,actor->x,actor->y);
  kind = SlgCellAt(&pos,0xffffffff) & 0x1f;
  step = (facing & 0xff) * 8;
  count=0;
  same=1;
  pos.x = pos.x + *(int *)((char*)&D_005484E0[0].x + step);
  pos.y = pos.y + *(int *)((char*)&D_005484E0[0].y + step);
  while ((short)(pos.x >> 0x10)<=0x800) {
    if (((0x800 < (short)(pos.y >> 0x10)) || ((short)(pos.x >> 0x10) < 0)) || ((short)(pos.y >> 0x10) < 0)) {
      break;
    }
    SlgSnapToCellHeightFx(&pos,pos.x,pos.y);
    g = SlgCellAt(&pos,0xffffffff);
    if ((g & 0x400) != 0) {
      same = 0;
    }
    if ((g & 0x800) != 0) {
      same = 0;
    }
    if ((g & 0x1000) != 0) {
      same = 0;
    }
    if (kind != (g & 0x1f)) {
      same = 0;
    }
    else {
      if (same == 1) {
        count = count + 1;
      }
    }
    if (count >= max) break;
    if (same != 1) {
      break;
    }
    pos.x = pos.x + *(int *)((char*)&D_005484E0[0].x + step);
    pos.y = pos.y + *(int *)((char*)&D_005484E0[0].y + step);
  }
  return count;
}

/* A map effect on an actor (attack 27; unclear what it shows: the actions' table of text_0048A830 calls it), called
   every frame with the actor and its position, by its sprite's state: a wait (5 frames; while an actor with field_06
   1 or 4 is at action 15, up to 300); image set 21's animation 0 grows over it and flattens; 16 pieces around it
   appear one each 8 frames, growing; the actor fades in; the chapter's lines (SlgPlayStageLines); animation 3 grows (a
   sound each 24 frames, 4 times); a fade to white; animation 3 again, shrinking, while the screen fades back; the
   end (event flag 198). */
void SlgDestroyedFx(SlgActor* actor, SlgPoint* pos) {
int GetGameTime(...); int SlgGetEventFlag(...); int SlgSetActorState(...); int SlgMoveAnime(...);
State_004B7260* SlgAlloc(...); void DestroyedFxLoadImages(SlgActor*,SlgPoint*,State_004B7260*); void DestroyedFxStartGlow(SlgActor*,SlgPoint*,State_004B7260*); int DestroyedFxRunGlow(SlgActor*,SlgPoint*,State_004B7260*);
int SlgFreeAnimes(...); void DestroyedFxStartPieces(SlgActor*,SlgPoint*,State_004B7260*); int DestroyedFxRunPieces(SlgActor*,SlgPoint*,State_004B7260*); void DestroyedFxStartFade(SlgActor*,SlgPoint*,State_004B7260*);
int DestroyedFxFade(SlgActor*,SlgPoint*,State_004B7260*); int SlgPlayStageLines(...); void DestroyedFxStartBig(SlgActor*,SlgPoint*,State_004B7260*); int DestroyedFxGrowBig(SlgActor*,SlgPoint*,State_004B7260*);
int SlgFadeToWhite(...); int SlgIsFadeDone(...); void DestroyedFxStartLast(SlgActor*,SlgPoint*,State_004B7260*); int SlgFadeFromWhite(...);
int DestroyedFxFlattenLast(SlgActor*,SlgPoint*,State_004B7260*); int SlgTakeActorOffCell(...); int SlgFreeAnime(...); int SlgReleaseImages(...);
int SlgFree(...); int SlgSetEventFlag(...);

int now=GetGameTime();
switch(actor->anime->userState){
case 0:if(actor->unitType==27&&SlgGetEventFlag(150)==1){SlgSetActorState(actor,0);return;}D_00AFE1F0=5;++actor->anime->userState;actor->anime->userStartTime=now;
case 1:{SlgMoveAnime(actor->anime->handle,pos);if(D_00AFE1F0<=elapsed_004B7260(now,actor->anime->userStartTime)*60/1000){D_00AFE1F0=0;++actor->anime->userState;actor->anime->userStartTime=now;}return;}
case 2:{SlgMoveAnime(actor->anime->handle,pos);unsigned short i;for(i=0;i<(unsigned short)g_slgState.actorCount;++i)if((g_slgState.actors[i].side==1||g_slgState.actors[i].side==4)&&g_slgState.actors[i].state==15)break;SlgAnime* sprite=actor->anime;int t=elapsed_004B7260(now,sprite->userStartTime);if(i<(unsigned short)g_slgState.actorCount){if(t*60/1000<=300)return;}++sprite->userState;return;}
case 3:{State_004B7260* r=SlgAlloc(0x21c);D_00AFE208=r;DestroyedFxLoadImages(actor,pos,r);actor->anime->flags=2;DestroyedFxStartGlow(actor,pos,D_00AFE208);++actor->anime->userState;}
case 4:SlgMoveAnime(actor->anime->handle,pos);if(DestroyedFxRunGlow(actor,pos,D_00AFE208)==1){SlgFreeAnimes(&D_00AFE208->glow,1);DestroyedFxStartPieces(actor,pos,D_00AFE208);++actor->anime->userState;}return;
case 5:SlgMoveAnime(actor->anime->handle,pos);if(DestroyedFxRunPieces(actor,pos,D_00AFE208)==1){DestroyedFxStartFade(actor,pos,D_00AFE208);++actor->anime->userState;}return;
case 6:SlgMoveAnime(actor->anime->handle,pos);DestroyedFxRunPieces(actor,pos,D_00AFE208);if(DestroyedFxFade(actor,pos,D_00AFE208)==1){++actor->anime->userState;}return;
case 7:SlgMoveAnime(actor->anime->handle,pos);DestroyedFxRunPieces(actor,pos,D_00AFE208);if(SlgPlayStageLines()==1){DestroyedFxStartBig(actor,pos,D_00AFE208);++actor->anime->userState;}return;
case 8:SlgMoveAnime(actor->anime->handle,pos);DestroyedFxRunPieces(actor,pos,D_00AFE208);if(DestroyedFxGrowBig(actor,pos,D_00AFE208)==1){SlgFadeToWhite(0x20);D_00AFE208->field_210=0;++actor->anime->userState;}return;
case 9:SlgMoveAnime(actor->anime->handle,pos);DestroyedFxRunPieces(actor,pos,D_00AFE208);DestroyedFxGrowBig(actor,pos,D_00AFE208);if(SlgIsFadeDone()){D_00AFE208->field_210=0xff;SlgFreeAnimes(D_00AFE208->pieces,0x10);SlgFreeAnimes(&D_00AFE208->big,1);DestroyedFxStartLast(actor,pos,D_00AFE208);D_00AFE200=0;++actor->anime->userState;SlgFadeFromWhite(0x10);}return;
case 10:if(DestroyedFxFlattenLast(actor,pos,D_00AFE208)==1){SlgFreeAnimes(&D_00AFE208->last,1);++actor->anime->userState;}SlgIsFadeDone();return;
case 11:actor->step=255;actor->flags=0;actor->state=0;SlgTakeActorOffCell(actor);SlgFreeAnime(actor->anime);actor->anime=0;if(actor->effect){SlgFreeAnime(actor->effect);actor->effect=0;}SlgReleaseImages(D_00AFE208);SlgFree(D_00AFE208);SlgSetEventFlag(198);
}
}
#pragma optimize("", on)
/* Plays the chapter's lines (D_00548500 by the chapter, SystemData's +68; D_005486B0 in chapter 21 with event flag
   207), one by one through EventMessageNoWait; 1 when done (or none). */
int SlgPlayStageLines() {
   
 int SlgGetEventFlag(...); int EventMessageNoWait(short,short);
 int r = 0;
 switch(D_00AFE218) {
 case 0: {
 int i=GetSystemData()->slgStage;
 if(i==21 && SlgGetEventFlag(207)==1) D_00AFE1F8=D_005486B0;
 else D_00AFE1F8=D_00548500[i];
 D_00AFE204=0;
 if(*D_00AFE1F8==-1) r=1;
 else ++D_00AFE218;
 break;
 }
 case 1:
 if(EventMessageNoWait(D_00AFE1F8[D_00AFE204*2],D_00AFE1F8[D_00AFE204*2+1])==1) {
 ++D_00AFE204;
 if(D_00AFE1F8[D_00AFE204*2]==-1) {D_00AFE218=0; r=1;}
 }
 break;
 }
 return r;
}

/* The actor's attack's image set 21. */
void DestroyedFxLoadImages(SlgActor* actor, SlgPoint* pos, State_004B7260* r)
{
  int SlgLoadUnitImages(...);
  r->images = SlgLoadUnitImages(actor->unitType,0x15);
}

/* Animation 0 over the actor, a 16th of its size. */
void DestroyedFxStartGlow(SlgActor* actor,SlgPoint* pos,State_004B7260* r) {
 register SlgAnime** glow=&r->glow;
 int SlgNewAnimes(...); int SlgPlayAnime(...); int GetGameTime(...);
 SlgNewAnimes(glow,actor->anime,1);
 (*glow)->flags=0;
 (*glow)->depth=actor->anime->depth-8;
 (*glow)->x=pos->x; (*glow)->y=pos->y-0x200000;
 r->glowScale.x=4096; r->glowScale.y=4096;
 r->glowStartScale=r->glowScale;
 (*glow)->userStartTime=GetGameTime(); (*glow)->flags=0;
 SlgPlayAnime(r->images,0,*glow,4); r->glowState=0;
}

/* It grows to its size in 16 frames, then flattens in 16; 1 when flat. */
int DestroyedFxRunGlow(SlgActor* actor,SlgPoint* pos,State_004B7260* r) {
  int SlgScaleAnime(...), GetGameTime(...);
  int x;
  int* p=&r->glowScale.x;
  int ret=0;
  SlgScaleAnime(r->glow->handle,p);
  x=GetGameTime()<(unsigned)r->glow->userStartTime?GetGameTime()-r->glow->userStartTime:GetGameTime()-r->glow->userStartTime;
  x=x*60/1000;
  switch(r->glowState) {
  case 0:
    x=x*0x10000/16;
    r->glowScale.x=r->glowStartScale.x+x;
    r->glowScale.y=r->glowStartScale.y+x;
    if(r->glowScale.x>=0x10000){
      *(__int64*)&r->glowStartScale=*(__int64*)&r->glowScale;  /* (the game copies the two at once) */
      r->glow->userStartTime=GetGameTime();
      ++r->glowState;
    }
    break;
  case 1:
    x=x*0x10000/16;
    *p=x+r->glowStartScale.x;
    r->glowScale.y=r->glowStartScale.y-x;
    if(r->glowScale.y<=0)ret=1;
    break;
  }
  return ret;
}

#pragma optimize("l", off)
/* The 16 pieces around the actor (D_005486C8's offsets, doubled; facing out along D_00548748's angles),
   animation 1 or 2, a 16th of their size, stopped (SlgHideAnime); sound 0x86 (SlgPlaySe). */
void DestroyedFxStartPieces(SlgActor* actor,SlgPoint* pos,State_004B7260* r) {
int SlgNewAnimes(...),SlgRand(...),SlgPlayAnime(...),SlgHideAnime(...),GetGameTime(...),SlgPlaySe(...);
SlgNewAnimes(r->pieces,actor->anime,16);
int i=0;
int* off;
do {
off=&D_005486C8[i].y;
r->pieces[i]->flags=0;
r->pieces[i]->depth=actor->anime->depth-4;
r->pieces[i]->x=pos->x+off[-1]*2;
r->pieces[i]->y=pos->y+off[0]*2;
r->pieceScales[i].x=4096;r->pieceScales[i].y=4096;
r->pieceStartScales[i].x=r->pieceScales[i].x;r->pieceStartScales[i].y=r->pieceScales[i].y;
r->pieceAngles[i]=(D_00548748[i]+128)&511;
SlgPlayAnime(r->images,((SlgRand()>>16)&1)+1,r->pieces[i],4);
SlgHideAnime(r->pieces[i]->handle);
++i;
}while((int)(off+2)<(int)&D_005486C8[16].y);
r->pieceCount=0;r->pieceWait=1;r->pieceTime=GetGameTime();SlgPlaySe(0x86);
}

/* Starts a piece each 8 frames (SlgShowAnime); each grows to its size in 16 frames, turned by its angle; 1 when
   all 16 have. */
int DestroyedFxRunPieces(SlgActor* actor,SlgPoint* pos0,State_004B7260* r) {
int GetGameTime(...),SlgShowAnime(...),SlgScaleAnime(...),SlgRotateAnime(...);
int t,d;
int now=GetGameTime()<(unsigned)r->pieceTime?GetGameTime():GetGameTime();
if(r->pieceWait<=(now-r->pieceTime)*60/1000&&r->pieceCount<0x10){
SlgShowAnime(r->pieces[r->pieceCount]->handle);
r->pieceStarts[r->pieceCount]=GetGameTime();
r->pieceWait=8;
r->pieceCount=r->pieceCount+1;
r->pieceTime=GetGameTime();
}
int ret=0;
unsigned i=0;
if(r->pieceCount>0){
int* pos=&r->pieceScales[0].x;
unsigned short* id=r->pieceAngles;
int* tm=r->pieceStarts;
do{
t=GetGameTime()<*(unsigned*)tm?GetGameTime():GetGameTime();
t=(t-*tm)*60/1000;
SlgScaleAnime((*(SlgAnime**)((char*)tm-0x16c))->handle,pos);   /* (the piece, pieces[i], 0x16C before pieceStarts[i]: through the starts' pointer, as the game's; by index the loop changes) */
SlgRotateAnime((*(SlgAnime**)((char*)tm-0x16c))->handle,*id);
d=t*0x10000/16;
*(volatile int*)pos=pos[0x20]+d;   /* (pos[0x20]: its start scale) */
pos[1]=pos[0x21]+d;
int current=*(volatile int*)pos; if(current>=0x10000){pos[0]=0x10000;pos[1]=0x10000;++ret;}
++i;++id;++tm;pos+=2;
}while(i<r->pieceCount);
}
return ret==0x10;
}

#pragma optimize("", on)
/* The actor's fade in: 16 frames, by 2. */
void DestroyedFxStartFade(SlgActor* actor, SlgPoint* pos, State_004B7260* r)
{
  int GetGameTime(...);
  r->fadeFrames = 0x10;
  r->fadeSteps = 2;
  r->fadeStart = GetGameTime();
}

/* The actor's sprite comes in (SlgSetAnimeAlpha: unclear, 0x30000 and a 256th more each step, then 0x30100); 1 when
   done. */
int DestroyedFxFade(SlgActor* actor,SlgPoint* pos,State_004B7260* r) {
 int GetGameTime(...); int SlgSetAnimeAlpha(...);
 int x=GetGameTime()<r->fadeStart ? GetGameTime() : GetGameTime();
 x=(((x-r->fadeStart)*60/1000)*256)/(r->fadeFrames)/(r->fadeSteps);
 if(x<256) {SlgSetAnimeAlpha(actor->anime,x+0x30000); return 0;}
 SlgSetAnimeAlpha(actor->anime,0x30100); return 1;
}

/* Animation 3 over the actor, an 8th of its size; 4 sounds, one each 24 frames. */
void DestroyedFxStartBig(SlgActor* actor,SlgPoint* pos,State_004B7260* r) {
 int SlgNewAnimes(...); int SlgPlayAnime(...); int GetGameTime(...);
 SlgAnime** big=&r->big;
 SlgNewAnimes(big,actor->anime,1);
 (*big)->flags=0;
 (*big)->depth=actor->anime->depth-12;
 (*big)->x=pos->x; (*big)->y=pos->y-0x100000;
 r->bigScale.x=8192; r->bigScale.y=8192;
 r->bigStartScale=r->bigScale;
 r->sounds=4; r->soundWait=24;
 (*big)->userStartTime=GetGameTime();
 int t=GetGameTime();
 SlgAnime* d=r->big;
 r->soundTime=t;
 SlgPlayAnime(r->images,3,d,4);
}

/* It grows (an 8th a frame, and taller); 1 at 1.5 times its size. Sound 0x86 each 24 frames while any are left. */
int DestroyedFxGrowBig(SlgActor* actor,SlgPoint* pos0,State_004B7260* r) {
int GetGameTime(...),SlgScaleAnime(...),SlgPlaySe(...);
int ret=0; int* p=&r->bigScale.x;
SlgScaleAnime(r->big->handle,p);
int x=GetGameTime()<(unsigned)r->big->userStartTime?GetGameTime()-r->big->userStartTime:GetGameTime()-r->big->userStartTime;
x=x*60/1000;
int pos=r->bigStartScale.x+(x*0x20000)/16;
int posy=r->bigStartScale.y+0x2000+x;
r->bigScale.x=pos;r->bigScale.y=posy;
if(pos>=0x18000)ret=1;
if(r->sounds) {
int y=GetGameTime()<(unsigned)r->soundTime?GetGameTime():GetGameTime();
y=(y-r->soundTime)*60/1000;
int limit=r->soundWait;
if(limit<=y) {
SlgPlaySe(0x86);r->soundWait=24;r->soundTime=GetGameTime();--r->sounds;
}}
return ret;
}

/* Animation 3 again, at twice its size. */
void DestroyedFxStartLast(SlgActor* actor,SlgPoint* pos,State_004B7260* r) {
 register SlgAnime** last=&r->last;
 int SlgNewAnimes(...); int SlgPlayAnime(...); int GetGameTime(...);
 SlgNewAnimes(last,actor->anime,1);
 (*last)->flags=0;
 (*last)->depth=actor->anime->depth-12;
 (*last)->x=pos->x; (*last)->y=pos->y-0x100000;
 r->lastScale.x=0x20000; r->lastScale.y=0x20000;
 r->lastStartScale=r->lastScale;
 (*last)->userStartTime=GetGameTime();
 SlgPlayAnime(r->images,3,*last,4);
}

/* It flattens in 16 frames (and widens); 1 when flat. */
int DestroyedFxFlattenLast(SlgActor* actor,SlgPoint* pos,State_004B7260* r) {
 int SlgScaleAnime(...), GetGameTime(...);
 int ret=0; int* p=&r->lastScale.x;
 SlgScaleAnime(r->last->handle,p);
 int x=GetGameTime()<(unsigned)r->last->userStartTime ? GetGameTime()-r->last->userStartTime : GetGameTime()-r->last->userStartTime;
 x=x*60/1000;
 *p=r->lastStartScale.x+(x*0x20000)/16;
 r->lastScale.y=r->lastStartScale.y-(x*0x20000)/16;
 if(r->lastScale.y<=0) ret=1;
 return ret;
}

 int GattaiKannaLoadImages(...); int GattaiKannaLoadPictures(...);
int SlgNewAnimes(...); int SlgPlayAnimeFlip(int,int,SlgAnime*,int,short);
int SlgMoveAnime(...); unsigned int GetAnimeCycles(...); int SlgFadeToWhite(...);
int GetGameTime(...);
#define F89D0 DestroyedFx2GrowPair
int F89D0(SlgActor*,SlgPoint*,State_004B7F90*);

/* Another map effect on an actor (attacks 0x1F and 0x20 with event flags 195, 197; unclear what it shows), the same
   way: a wait; image set 21's animation 3 over it (with its facing) played to its end, the actor's sprite held;
   three flashes; the actor fades in; three flashes; animation 0 grows (to 3 times its size) and shrinks, with the
   pair (animations 1 and 2) growing (to 8 times) for 120 frames; animation 0 shrinks away; SlgIsSeStopped (unclear);
   the end (event flag 198). */
void SlgDestroyedFx2(SlgActor* actor,SlgPoint* pos){
void DestroyedFx2LoadImages(SlgActor*,SlgPoint*,State_004B7F90*);void DestroyedFx2StartMain(SlgActor*,SlgPoint*,State_004B7F90*);int DestroyedFx2RunMain(SlgActor*,SlgPoint*,State_004B7F90*);void DestroyedFx2StartFlashes(SlgActor*,SlgPoint*,State_004B7F90*);int DestroyedFx2Flashes(SlgActor*,SlgPoint*,State_004B7F90*);void DestroyedFx2StartFade(SlgActor*,SlgPoint*,State_004B7F90*);int DestroyedFx2Fade(SlgActor*,SlgPoint*,State_004B7F90*);void DestroyedFx2StartRing(SlgActor*,SlgPoint*,State_004B7F90*);void DestroyedFx2StartPair(SlgActor*,SlgPoint*,State_004B7F90*);int DestroyedFx2RunRing(SlgActor*,SlgPoint*,State_004B7F90*);int DestroyedFx2GrowPair(SlgActor*,SlgPoint*,State_004B7F90*);int DestroyedFx2ShrinkRing(SlgActor*,SlgPoint*,State_004B7F90*);
int SlgGetEventFlag(...),SlgSetActorState(...),PauseAnime(...),SlgPlayStageLines(...),SlgFreeAnimes(...),SlgPlaySe400(...),StopAnime(...),SlgIsSeStopped(...),SlgReleaseImages(...),SlgFree(...),SlgTakeActorOffCell(...),SlgFreeAnime(...),SlgSetEventFlag(...);
State_004B7F90* SlgAlloc(...);

int now=GetGameTime();SlgAnime* q=actor->anime;int start=q->userStartTime;int n=(now>=start?now-start:now-start)*60/1000;
switch(q->userState){
case 0:if(actor->unitType==27&&SlgGetEventFlag(150)==1){SlgSetActorState(actor,0);return;}D_00AFE1EC=5;n=0;actor->anime->userStartTime=now;++actor->anime->userState;
case 1:SlgMoveAnime(actor->anime->handle,pos);if(D_00AFE1EC<=n){D_00AFE1EC=0;++actor->anime->userState;actor->anime->userStartTime=now;}return;
case 2:{SlgMoveAnime(q->handle,pos);unsigned short i;for(i=0;i<(unsigned short)g_slgState.actorCount;++i)if((g_slgState.actors[i].side==1||g_slgState.actors[i].side==4)&&g_slgState.actors[i].state==15)break;if(i<(unsigned short)g_slgState.actorCount){if(n<=300)return;++actor->anime->userState;return;}goto advance;}
case 3:D_00AFE20C=SlgAlloc(104);DestroyedFx2LoadImages(actor,pos,D_00AFE20C);actor->anime->flags=2;PauseAnime(actor->anime->handle,1);DestroyedFx2StartMain(actor,pos,D_00AFE20C);++actor->anime->userState;
case 4:SlgMoveAnime(actor->anime->handle,pos);DestroyedFx2RunMain(actor,pos,D_00AFE20C);D_00AFE20C->frame=GetAnimeCycles(D_00AFE20C->main->handle);if(SlgPlayStageLines()==1){++actor->anime->userState;return;}return;
case 5:SlgMoveAnime(q->handle,pos);if(DestroyedFx2RunMain(actor,pos,D_00AFE20C)!=1)return;SlgFreeAnimes(&D_00AFE20C->main,1);D_00AFE20C->wait=32;actor->anime->userStartTime=now;++actor->anime->userState;return;
case 6:SlgMoveAnime(q->handle,pos);if(D_00AFE20C->wait<=n){DestroyedFx2StartFlashes(actor,pos,D_00AFE20C);{++actor->anime->userState;return;}}return;
case 7:SlgMoveAnime(q->handle,pos);if((DestroyedFx2Flashes)(actor,pos,D_00AFE20C)==1){DestroyedFx2StartFade(actor,pos,D_00AFE20C);{++actor->anime->userState;return;}}return;
case 8:SlgMoveAnime(q->handle,pos);if(DestroyedFx2Fade(actor,pos,D_00AFE20C)!=1)return;DestroyedFx2StartFlashes(actor,pos,D_00AFE20C);DestroyedFx2StartRing(actor,pos,D_00AFE20C);DestroyedFx2StartPair(actor,pos,D_00AFE20C);D_00AFE1F4=SlgPlaySe400(5);D_00AFE20C->wait=0;
reset:actor->anime->userStartTime=now;
advance:++actor->anime->userState;return;
case 9:DestroyedFx2Flashes(actor,pos,D_00AFE20C);if(!DestroyedFx2RunRing(actor,pos,D_00AFE20C))SlgMoveAnime(actor->anime->handle,pos);else D_00AFE200=0;if(F89D0(actor,pos,D_00AFE20C)==1&&n>=120){SlgFreeAnimes(D_00AFE20C->pair,2);StopAnime(&actor->anime->handle);{++actor->anime->userState;return;}}return;
case 10:if((DestroyedFx2ShrinkRing)(actor,pos,D_00AFE20C)==1){SlgFreeAnimes(&D_00AFE20C->ring,1);{++actor->anime->userState;return;}}return;
case 11:D_00AFE1FC=SlgIsSeStopped();if(D_00AFE1FC==1){++actor->anime->userState;return;}return;
case 12:SlgReleaseImages(D_00AFE20C);SlgFree(D_00AFE20C);actor->step=255;actor->flags=0;actor->state=0;SlgTakeActorOffCell(actor);SlgFreeAnime(actor->anime);actor->anime=0;if(actor->effect){SlgFreeAnime(actor->effect);actor->effect=0;}SlgSetEventFlag(198);
}
}

/* The actor's attack's image set 21. */
void DestroyedFx2LoadImages(SlgActor* actor, SlgPoint* pos, State_004B7F90* r)
{
  int SlgLoadUnitImages(...);
  r->images = SlgLoadUnitImages(actor->unitType,0x15);
}

/* Animation 3 over the actor, with its facing. */
void DestroyedFx2StartMain(SlgActor* actor,SlgPoint* pos,State_004B7F90* r) { SlgAnime** main=&r->main; SlgNewAnimes(main,actor->anime,1); (*main)->flags=0; (*main)->depth=actor->anime->depth-8; (*main)->x=pos->x; (*main)->y=pos->y; SlgPlayAnimeFlip(r->images,3,*main,4,actor->anime->flip); }

/* Plays it; 1 once its frame (GetAnimeCycles) has gone back below the last one seen. */
int DestroyedFx2RunMain(SlgActor* actor,SlgPoint* pos,State_004B7F90* r) { SlgMoveAnime(r->main->handle,&r->main->x); unsigned int value=GetAnimeCycles(r->main->handle); return r->frame<value; }

/* Three flashes (SlgFadeToWhite(0), 8 frames, SlgFadeFromWhite(0) and 32 frames between). */
void DestroyedFx2StartFlashes(SlgActor* actor,SlgPoint* pos,State_004B7F90* r) { SlgFadeToWhite(0); r->flash=255; r->flashes=3; r->flashWait=8; r->flashTime=GetGameTime(); }

/* The flashes; 1 when done. */
int DestroyedFx2Flashes(SlgActor* actor,SlgPoint* pos,State_004B7F90* r) {
 int GetGameTime(...);int SlgFadeFromWhite(...);int SlgFadeToWhite(...);
 int now=GetGameTime(); int start=r->flashTime; int elapsed=now>=start ? now-start : now-start;
 if(r->flashes>0 && r->flashWait<=elapsed*60/1000) {
 if(r->flash==255) {
 r->flash=0;r->flashWait=32;r->flashTime=now;
 SlgFadeFromWhite(0);--r->flashes;goto done;
 }
 if(--r->flashes) {
 SlgFadeToWhite(0);r->flash=255;r->flashTime=now;r->flashWait=8;
 }
 }
 done: return r->flashes==0;
}

/* The actor's fade in: 16 frames, by 2. */
void DestroyedFx2StartFade(SlgActor* actor, SlgPoint* pos, State_004B7F90* r)
{
  int GetGameTime(...);
  r->fadeFrames = 0x10;
  r->fadeSteps = 2;
  r->fadeStart = GetGameTime();
}

/* The actor's sprite comes in (as DestroyedFxFade); 1 when done. */
int DestroyedFx2Fade(SlgActor* actor,SlgPoint* pos,State_004B7F90* r) {
 int GetGameTime(...);int SlgSetAnimeAlpha(...);
 int x=GetGameTime()<r->fadeStart ? GetGameTime() : GetGameTime();
 x=(((x-r->fadeStart)*60/1000)*256)/(r->fadeFrames)/(r->fadeSteps);
 if(x<256) {SlgSetAnimeAlpha(actor->anime,x+0x30000); return 0;}
 SlgSetAnimeAlpha(actor->anime,0x30100); return 1;
}

/* Animation 0 over the actor, at 3/32 of its size. */
void DestroyedFx2StartRing(SlgActor* actor,SlgPoint* pos,State_004B7F90* r) {
 int SlgNewAnimes(...);int GetGameTime(...);int SlgPlayAnime(...);
 SlgAnime** ring=&r->ring;SlgNewAnimes(ring,actor->anime,1);(*ring)->flags=0;
 (*ring)->depth=actor->anime->depth-8;
 (*ring)->x=pos->x;(*ring)->y=pos->y;
 int s=0x1800;
 (*ring)->userState=0;
 r->ringScale.x=s;r->ringScale.y=s;
 r->ringStartScale=r->ringScale;
 (*ring)->userStartTime=GetGameTime();SlgPlayAnime(r->images,0,*ring,4);
}

/* Animation 0, by its sprite's state: grows to 3 times its size in 32 frames; shrinks back (1 from then on);
   holds. */
int DestroyedFx2RunRing(SlgActor* actor,SlgPoint* pos,State_004B7F90* p){
int SlgScaleAnime(...);
SlgPoint* v; int result=0; int now=GetGameTime(); SlgAnime* obj=p->ring; int start=obj->userStartTime;
int n=(now>=start?now-start:now-start)*60/1000;
switch(obj->userState){
case 0:{
SlgMoveAnime(obj->handle,&obj->x);
v=&p->ringScale;
SlgScaleAnime(p->ring->handle,v);
int delta=(n*0x30000)/32;
int x=p->ringStartScale.x+delta,y=p->ringStartScale.y+delta;
p->ringScale.x=x;p->ringScale.y=y;
if(p->ringScale.x>=0x30000){
SlgAnime* target=p->ring;
p->ringScale.x=0x30000;p->ringScale.y=0x30000;
int yy=v->y, xx=v->x; p->ringStartScale.y=yy; p->ringStartScale.x=xx;
target->userStartTime=now;
++p->ring->userState;
}result=0;break;
}case 1:{
SlgMoveAnime(obj->handle,&obj->x);
v=&p->ringScale;
SlgScaleAnime(p->ring->handle,v);
int delta=(n*0x30000)/32;
int x=p->ringStartScale.x-delta,y=p->ringStartScale.y-delta;
p->ringScale.x=x;p->ringScale.y=y;
if(p->ringScale.x<=0x10000){
p->ringScale.x=0x10000;p->ringScale.y=0x10000;
SlgScaleAnime(p->ring->handle,v);
++p->ring->userState;
}result=1;break;
}
case 2:
SlgMoveAnime(obj->handle,&obj->x);
p->ringStartScale=*&p->ringScale;
p->ring->userStartTime=now;result=1;break;

}
return result;
}

/* Animation 0 shrinks away (in 16 frames); 1 when gone. */
int DestroyedFx2ShrinkRing(SlgActor* actor,SlgPoint* pos,State_004B7F90* c) {
int GetGameTime(...);int SlgMoveAnime(...);int SlgScaleAnime(...);
int el;
if(GetGameTime()<(unsigned)c->ring->userStartTime)el=GetGameTime()-c->ring->userStartTime;else el=GetGameTime()-c->ring->userStartTime;
int n=el*60/1000;SlgAnime* p=n>=0?c->ring:c->ring;
SlgMoveAnime(p->handle,&p->x);int *v=&c->ringScale.x;SlgScaleAnime(c->ring->handle,v);
int d=(n<<16)/16;int x=c->ringStartScale.x-d;int y=c->ringStartScale.y-d;*v=x;c->ringScale.y=y;return x<=0;
}

/* The pair: animations 1 and 2 (D_00548770) over the actor (z offsets D_00548774), an 8th of their size. */
void DestroyedFx2StartPair(SlgActor* a,SlgPoint* b,State_004B7F90* c) {
int SlgNewAnimes(...);int GetGameTime(...);int SlgPlayAnime(...);
SlgAnime** p=c->pair;SlgNewAnimes(p,a->anime,2);int i=0;do {
(*p)->flags=0;(*p)->depth=*(short*)(((char*)&D_00548774)+i)+a->anime->depth;   /* (i counts bytes) */
(*p)->x=b->x;(*p)->y=b->y;(*p)->userStartTime=GetGameTime();
SlgPlayAnime(c->images,*(unsigned short*)(((char*)&D_00548770)+i),*p,4);i+=2;++p;
}while(i<4);SlgPoint v;v.x=0x2000;v.y=0x2000;c->pairScale.x=v.x;c->pairScale.y=v.x;c->pairStartScale=v;
}

/* The pair grows to its full size (8 times) in 64 frames; 1 then. */
int DestroyedFx2GrowPair(SlgActor* a,SlgPoint* b,State_004B7F90* p) {
int SlgScaleAnime(...);
SlgAnime** first=p->pair;int t;
if((unsigned)GetGameTime()<(unsigned)(*first)->userStartTime)t=GetGameTime()-(*first)->userStartTime;else t=GetGameTime()-(*first)->userStartTime;
int n=t*60/1000;int* v=&p->pairScale.x;
{SlgAnime** q=first;int count=2;
do {SlgMoveAnime((*q)->handle,&(*q)->x);SlgScaleAnime((*q)->handle,v);++q;}while(--count);}
int d=(n*0x80000)/64;
int x=p->pairScale.x=p->pairStartScale.x+d;p->pairScale.y=p->pairStartScale.y+d;
if(x>=0x80000){v[0]=8192;p->pairScale.y=8192;*(__int64*)&p->pairStartScale=*(volatile __int64*)v;(*first)->userStartTime=GetGameTime();return 1;}return 0;
}

/* ---- Kanna and Ogami's pair attack ---- */
int StopAnime(int*), SlgIsFadeDone(...);
int SlgPlayAnime(int,int,SlgAnime*,int);

/* The partner's task (GattaiAttack's "Gattai::EachCharacter"). */
void GattaiKanna(SlgTask* task){
void GattaiKannaOpen(SlgTask*),GattaiKannaRun(SlgTask*),GattaiKannaLine(SlgTask*);
int func_0046BC10(...),SlgSaveAndShowPlane(...),SlgPickAttackVoice(...),SlgPlayAttackVoice(...),FreeSpriteVar(...),SlgRestorePlanes(...);
SlgTask* SlgStartTask(...);
void SlgReleaseImages(int*);
int* v;
char state=task->state;
switch(state){
case 0:func_0046BC10();g_gattaiEndParts=0;++task->state;return;
case 1:
SlgStartTask(task,GattaiWindow,"Gattai::Kanna::Window");
SlgStartTask(task,GattaiKannaLine,"Gattai::Kanna::Line");
SlgSaveAndShowPlane(4,2);GattaiKannaOpen(task);
for(v=g_gattaiKannaImages;(int)v<(int)&g_gattaiKannaImages[4];++v){if(!*v){task->state=100;return;}}
++task->state;
case 2:SlgPickAttackVoice(g_gattaiActor);SlgPlayAttackVoice();++task->state;
case 3:++task->state;return;
case 4:GattaiKannaRun(task);return;
case 5:g_gattaiEndParts=1;state=task->state;
case 6:task->state=state+1;return;
default:for(v=g_gattaiKannaImages;(int)v<(int)&g_gattaiKannaImages[4];++v)SlgReleaseImages(v);
FreeSpriteVar(&g_gattaiKannaFlashPicture);SlgEndTask(task);g_gattaiWindowClose=1;g_gattaiDone=1;SlgRestorePlanes();return;
}}

/* The data, the images and the pictures. */
void GattaiKannaOpen(SlgTask* task) { GattaiPart* data=(GattaiPart*)::operator new(184); task->data[0]=data; memset(data,0,184); GattaiKannaLoadImages(); GattaiKannaLoadPictures(); }

/* The scenes, by the data's state. */
void GattaiKannaRun(SlgTask* task)
{
  void GattaiKannaScene0(SlgTask*);
  void GattaiKannaScene1(SlgTask*);
  void GattaiKannaScene2(SlgTask*);
  void GattaiKannaScene3(SlgTask*);
  GattaiPart* data = (GattaiPart*)task->data[0];
  unsigned char state = data->state;
  if (data->lastState != state) {
    data->phase = 0;
  }
  data->lastState = state;
  switch (data->state) {
  case 0:
    GattaiKannaScene0(task);
    return;
  case 1:
    GattaiKannaScene1(task);
    return;
  case 2:
    GattaiKannaScene2(task);
    return;
  case 3:
    GattaiKannaScene3(task);
    return;
  default:
    task->state = task->state + 1;
    return;
  }
}

/* A fade in; Kanna comes across after 64 frames, Ogami after 145 (field_07: those done). */
void GattaiKannaScene0(SlgTask* task) {
int SlgFadeFromBlack(...);int SlgIsFadeDone(...);SlgTask* SlgStartTask(...);void GattaiKannaOogami1(SlgTask*);

GattaiPart* s=(GattaiPart*)task->data[0];
switch(s->phase) {
case 0:s->field_07=0;++s->phase;SlgFadeFromBlack(16);task->startTime=task->now;break;
case 1:if(SlgIsFadeDone()){++s->phase;g_gattaiKannaOogami1s=0;task->startTime=task->now;}break;
case 2:if(task->frames>=64 && g_gattaiKannaOogami1s==0){SlgStartTask(task,GattaiKannaOogami1,"Gattai::Kanna:Oogami:Kanna");g_gattaiKannaOogami1s=1;}
else if(task->frames>=145 && g_gattaiKannaOogami1s==1){SlgTask* c=SlgStartTask(task,GattaiKannaOogami1,"Gattai::Kanna:Oogami:Oogami");c->arg=1;g_gattaiKannaOogami1s=2;}
if(s->field_07>=2)s->state=1;break;
}
}

/* Kanna comes down after 95 frames, Ogami after 180; four white flashes of 6 frames. */
void GattaiKannaScene1(SlgTask* task){

extern char D_0053C950;
void GattaiKannaOogami2(SlgTask*);SlgTask* SlgStartTask(...);int SlgPutSprite(...),RemoveSprBufVar(...);
GattaiPart* s=(GattaiPart*)task->data[0];
switch(s->phase){
case 0:
s->field_07=0;++s->phase;
g_gattaiKannaOogami2s=0;g_gattaiKannaFlashes=0;g_gattaiKannaFlashOn=0;
task->startTime=task->now;break;
case 1:
if(task->frames>=95&&g_gattaiKannaOogami2s==0){
SlgStartTask(task,GattaiKannaOogami2,"Gattai::Kanna:Oogami2:Kanna");g_gattaiKannaOogami2s=1;
}else if(task->frames>=180&&g_gattaiKannaOogami2s==1){
SlgTask* c=SlgStartTask(task,GattaiKannaOogami2,"Gattai::Kanna:Oogami2:Oogami");c->arg=1;g_gattaiKannaOogami2s=2;
}
int t=task->frames;
if(g_gattaiKannaFlashOn==0){
if((t>=24&&g_gattaiKannaFlashes==0)||(t>=54&&g_gattaiKannaFlashes==1)||(t>=123&&g_gattaiKannaFlashes==2)||(t>=162&&g_gattaiKannaFlashes==3)){
g_gattaiKannaFlashShown=SlgPutSprite(&D_0053C950,g_gattaiKannaFlashPicture,0,0,4,0,-1097,0);g_gattaiKannaFlashOn=1;
}
}else if(((t>=30&&g_gattaiKannaFlashes==0)||(t>=60&&g_gattaiKannaFlashes==1)||(t>=129&&g_gattaiKannaFlashes==2)||(t>=168&&g_gattaiKannaFlashes==3))&&g_gattaiKannaFlashOn==1){
g_gattaiKannaFlashOn=0;++g_gattaiKannaFlashes;RemoveSprBufVar(&g_gattaiKannaFlashShown);
}
if(s->field_07>=2){RemoveSprBufVar(&g_gattaiKannaFlashShown);s->state=2;return;}
break;
}
}

/* The two together ("Oogami3:", Kanna 0 and Ogami 1). */
void GattaiKannaScene2(SlgTask* task) {
 int SlgStartTasks(...); void GattaiKannaOogami3(SlgTask*);
 GattaiPart* s=(GattaiPart*)task->data[0];
 switch(s->phase) {case 0:SlgStartTasks(task,GattaiKannaOogami3,2,"Gattai::Kanna:Oogami3:");s->field_07=0;++s->phase;break;
 case 1:if(s->field_07>=2)s->state=3;break;}
}



SlgTask* SlgStartTask(...);
void GattaiKannaOogami1Move(SlgTask*), GattaiKannaOogami1Init(SlgTask*);

/* The letterbox opens; the last picture ("Oogami4"); after 90 frames, a fade to white; then the attack goes on. */
void GattaiKannaScene3(SlgTask* task) {
void GattaiKannaOogami4(SlgTask*);
GattaiPart* s=(GattaiPart*)task->data[0];
switch(s->phase) {
case 0: g_gattaiWindowClose=1; task->field_10=0; SlgStartTask(task,&GattaiKannaOogami4,"Gattai::Kanna:Oogami4"); s->field_07=0; ++s->phase; task->startTime=task->now; break;
case 1: if(task->frames>=90) { SlgFadeToWhite(64); ++s->phase; } break;
case 2: if(SlgIsFadeDone()) ++task->state; break;
}}

/* Kanna (number 0, animation 0) or Ogami (1, animation 1) coming across in the first scene. */
void GattaiKannaOogami1(SlgTask* task) {
if(g_gattaiEndParts) task->state=100;
switch(task->state) {
case 0: GattaiKannaOogami1Init(task); ++task->state; break;
case 1: GattaiKannaOogami1Move(task); break;
default: if(task->data[0]) StopAnime(&((GattaiPart*)task->data[0])->sprite.handle); SlgEndTask(task); break;
}}

/* Kanna from the right, Ogami from far left. */
void GattaiKannaOogami1Init(SlgTask* task) {
GattaiPart* s=(GattaiPart*)::operator new(184); task->data[0]=s;
memset(s,0,184);
if(task->arg==0) { s->anime=0; s->x=0x1400000; s->y=0xff700000; s->vx=0xffd857c6; }
else { s->anime=1; s->x=0xfc400000; s->y=0xff700000; s->vx=0x249249; }
s->vy=0; s->z=-1098; s->sprite.x=s->x; s->sprite.y=s->y; s->sprite.depth=s->z;
s->sprite.handle=SlgPlayAnime(g_gattaiKannaImages[0],s->anime,&s->sprite,4);
s->startX=s->x; s->startY=s->y; task->startTime=task->now;
}

/* 35 frames across; then counts for the scene and ends. */
void GattaiKannaOogami1Move(SlgTask* task) {
GattaiPart* s=(GattaiPart*)task->data[0];
switch(s->state) {
case 0: s->x=s->vx* task->frames+s->startX; if(task->frames>=35) ++s->state; break;
case 1: { GattaiPart* owner=(GattaiPart*)task->owner->data[0]; ++owner->field_07; ++task->state; } break;
}
s->sprite.x=s->x; s->sprite.y=s->y; SlgMoveAnime(s->sprite.handle,&s->sprite.x);
}

void GattaiKannaOogami2Move(SlgTask*), GattaiKannaOogami2Init(SlgTask*);
/* Kanna (number 0) or Ogami (1) in the second scene. */
void GattaiKannaOogami2(SlgTask* task) {
if(g_gattaiEndParts) task->state=100;
switch(task->state) {
case 0: GattaiKannaOogami2Init(task); ++task->state; break;
case 1: GattaiKannaOogami2Move(task); break;
default: if(task->data[0]) StopAnime(&((GattaiPart*)task->data[0])->sprite.handle); SlgEndTask(task); break;
}}

/* Kanna (image set 14's animation 0) dropping in, Ogami (1) rising. */
void GattaiKannaOogami2Init(SlgTask* task){GattaiPart* s=(GattaiPart*)::operator new(184);task->data[0]=s;memset(s,0,184);if(task->arg==0){s->anime=0;s->x=0;s->y=0xff600000;s->vx=0;s->vy=0x80000;s->z=-1098;}else{s->anime=1;s->x=0xfec00000;s->y=0xffe00000;s->vx=0;s->vy=0xfff2aaab;s->z=-1098;}s->sprite.x=s->x;s->sprite.y=s->y;s->sprite.depth=s->z;s->sprite.handle=SlgPlayAnime(g_gattaiKannaImages[1],s->anime,&s->sprite,4);s->startX=s->x;s->startY=s->y;task->startTime=task->now;}

/* 6 frames to y -112; counts for the scene; ends with it. */
void GattaiKannaOogami2Move(SlgTask* task) {
GattaiPart* s=(GattaiPart*)task->data[0];
switch(s->state) {
case 0: s->y=s->vy* task->frames+s->startY; if(task->frames>=6) { s->y=0xff900000; ++s->state; } break;
case 1: { GattaiPart* owner=(GattaiPart*)task->owner->data[0]; ++owner->field_07; ++s->state; } break;
case 2: if(((GattaiPart*)task->owner->data[0])->state!=1) { ++task->state; return; } break;
}
s->sprite.x=s->x; s->sprite.y=s->y; SlgMoveAnime(s->sprite.handle,&s->sprite.x);
}

void GattaiKannaOogami3Run(SlgTask*), GattaiKannaOogami3Init(SlgTask*);
/* Kanna (number 0) or Ogami (1) in the third scene. */
void GattaiKannaOogami3(SlgTask* task) {
if(g_gattaiEndParts) task->state=100;
switch(task->state) {
case 0: GattaiKannaOogami3Init(task); ++task->state; break;
case 1: GattaiKannaOogami3Run(task); break;
default: if(task->data[0]) StopAnime(&((GattaiPart*)task->data[0])->sprite.handle); SlgEndTask(task); break;
}}

/* Image set 15's animation 0 (Kanna) or 1 (Ogami, to the left), standing. */
void GattaiKannaOogami3Init(SlgTask* task){GattaiPart* s=(GattaiPart*)::operator new(184);task->data[0]=s;memset(s,0,184);if(task->arg==0){s->anime=0;s->x=0;}else{s->anime=1;s->x=0xfec00000;}s->y=0xff600000;s->vx=0;s->vy=0;s->z=-1098;s->sprite.x=s->x;s->sprite.y=0xff600000;s->sprite.depth=-1098;s->sprite.handle=SlgPlayAnime(g_gattaiKannaImages[2],s->anime,&s->sprite,4);task->startTime=task->now;}

void GattaiKannaOogami4Init(SlgTask*);
/* 80 frames; then counts for the scene and ends. */
void GattaiKannaOogami3Run(SlgTask* task) {
GattaiPart* s=(GattaiPart*)task->data[0];
switch(s->state) {
case 0: if(task->frames>=80) ++s->state; break;
case 1: { GattaiPart* owner=(GattaiPart*)task->owner->data[0]; ++owner->field_07; ++task->state; } break;
}}

void GattaiKannaOogami4Run(SlgTask*);
/* The last picture (image set 16's animation 0). */
void GattaiKannaOogami4(SlgTask* task) {
if(g_gattaiEndParts) task->state=100;
switch(task->state) {
case 0: GattaiKannaOogami4Init(task); ++task->state; break;
case 1: GattaiKannaOogami4Run(task); break;
default: if(task->data[0]) StopAnime(&((GattaiPart*)task->data[0])->sprite.handle); SlgEndTask(task); break;
}}

void GattaiKannaOogami4Init(SlgTask* task) {

GattaiPart* s=(GattaiPart*)::operator new(0xb8);
task->data[0]=s;
memset(s,0,0xb8);
s->anime=0;
s->x=0xfec00000;s->y=0xff200000;
s->z=-1098;
s->vx=0;s->vy=0;
s->sprite.x=0xfec00000;s->sprite.y=0xff200000;
s->sprite.depth=-1098;
s->sprite.handle=SlgPlayAnime(g_gattaiKannaImages[3],0,&s->sprite,4);
task->startTime=task->now;
}

/* (does nothing: it stays) */
void GattaiKannaOogami4Run(SlgTask* task) {
}

/* The background (the pictures cut in 88 strips 4 pixels high): picture 1's strips over picture 0's, both waving
   across (sines, 16 and 8 pixels) until the third scene; then picture 0 alone, still; in the last, moved down 64. */
void GattaiKannaLine(SlgTask* task) {
int SlgSin(...),SetRedraw(...);
void SetSprBufPos(...),RemoveSprBufVar(...),FreeSpriteVar(...);


int i;
if(g_gattaiEndParts) task->state=100;
switch(task->state) {
case 0:
  g_gattaiKannaWave1=0; g_gattaiKannaWave0=0;
  ++task->state;
  task->startTime=task->now;
  return;
case 1:
  if(((GattaiPart*)task->owner->data[0])->state!=2) {
    g_gattaiKannaWave1=(task->frames*3)&0x1ff;
    g_gattaiKannaWave0=(task->frames*2)&0x1ff;
    for(i=0;i<88;i++) {
      SetSprBufPos(g_gattaiKannaStrips1[i],(SlgSin((i*16+g_gattaiKannaWave1)&511)<<4)>>0xe,0);
      SetSprBufPos(g_gattaiKannaStrips0[i],(SlgSin((i*12+g_gattaiKannaWave0)&511)<<3)>>0xe,0);
    }
    SetRedraw(4,1);
    return;
  }
  for(i=0;i<88;i++) {
    RemoveSprBufVar(&g_gattaiKannaStrips1[i]);
    SetSprBufPos(g_gattaiKannaStrips0[i],0,0);
  }
  SetRedraw(4,1);
  ++task->state;
  return;
case 2:
  if(((GattaiPart*)task->owner->data[0])->state==3) {
    for(i=0;i<88;i++) SetSprBufPos(g_gattaiKannaStrips0[i],0,0x40);
    SetRedraw(4,1);
    ++task->state;
    return;
  }
  break;
case 3:
  break;
default:
  for(i=0;i<88;i++) {
    RemoveSprBufVar(&g_gattaiKannaStrips1[i]);
    RemoveSprBufVar(&g_gattaiKannaStrips0[i]);
    FreeSpriteVar(&g_gattaiKannaStripPictures1[i]);
    FreeSpriteVar(&g_gattaiKannaStripPictures0[i]);
  }
  ::operator delete(g_gattaiKannaStrips1);
  ::operator delete(g_gattaiKannaStrips0);
  ::operator delete(g_gattaiKannaStripPictures1);
  ::operator delete(g_gattaiKannaStripPictures0);
  SlgEndTask(task);
  break;
}}

/* The attack's image sets 13 to 16. */
void GattaiKannaLoadImages(void) {


int SlgLoadUnitImages(int,short);
unsigned int i=0; int *p=g_gattaiKannaImages;
do { *p=SlgLoadUnitImages(g_gattaiActor->unitType,i+13); ++p; ++i; } while((int)p<(int)&g_gattaiKannaImages[4]);
}

/* The two pictures (plane 4's images 0 and 1, 672 x 352) in strips, picture 1's half transparent; the flash's
   (white, plane 12). */
void GattaiKannaLoadPictures(){
extern char D_0053C950;
int SlgLoadAttackBg(...),GetSurface(...),NewSpriteFromSurface(...),SlgPutSprite(...),SetSpriteAlpha(...),SlgClearPlane(...),PaintRect(int,int,RECT,int),func_0046BC10(...),func_0046BC00(...);
RECT r;
g_gattaiKannaStrips0=(int*)::operator new(352);g_gattaiKannaStrips1=(int*)::operator new(352);g_gattaiKannaStripPictures0=(int*)::operator new(352);g_gattaiKannaStripPictures1=(int*)::operator new(352);
memset(g_gattaiKannaStrips0,0,352);memset(g_gattaiKannaStrips1,0,352);memset(g_gattaiKannaStripPictures0,0,352);memset(g_gattaiKannaStripPictures1,0,352);
if(SlgLoadAttackBg(g_gattaiActor,0,4)){for(int i=0;i<88;++i){SetRect(&r,0,i*4,672,i*4+4);g_gattaiKannaStripPictures0[i]=NewSpriteFromSurface(-16,i*4+64,GetSurface(4),&r,0);g_gattaiKannaStrips0[i]=SlgPutSprite(&D_0053C950,g_gattaiKannaStripPictures0[i],0,0,4,0,-1095,0);}}
if(SlgLoadAttackBg(g_gattaiActor,1,4)){for(int i=0;i<88;++i){SetRect(&r,0,i*4,672,i*4+4);g_gattaiKannaStripPictures1[i]=NewSpriteFromSurface(-16,i*4+64,GetSurface(4),&r,0);g_gattaiKannaStrips1[i]=SlgPutSprite(&D_0053C950,g_gattaiKannaStripPictures1[i],0,0,4,1,-1096,0);SetSpriteAlpha(g_gattaiKannaStripPictures1[i],0x90000);}}
SlgClearPlane(4);SetRect(&r,0,0,640,480);PaintRect(12,0xffffff,r,0);g_gattaiKannaFlashPicture=NewSpriteFromSurface(0,0,GetSurface(12),&r,0);SetSpriteAlpha(g_gattaiKannaFlashPicture,0x10080);func_0046BC10();func_0046BC00();
}
