/* 17 functions from 0x004947A0 to 0x00496A30: one of the game's original objects (Amateras's attack, entry point
   AmaterasAttack; its .data from 0x5472C0: animation tables, point tables (8-aligned structs), then its string).
   The normal attack: a beam from Amateras along the way it faces, its head, then a shot flying over up to ten
   tiles, a spark on each and a hit on each target there. The special: the screen's lines scrolling
   ("Amateras::LineScroll"), a glow growing over Amateras, coloured lines running round the screen's border, then an
   orb growing at the target, rays flying out of it, and hits on every target. (Amateras keeps the attack's step in
   its sprite's state.) */
#include "common.h"
#include <string.h>
#include "slgact.h"

#include <stdlib.h>
extern char D_0053C950;

/* A line of the special's running round the screen's border (16 frames each). */
struct AmaterasLine {
    short pos;                  /* +0x00 where it starts on the border (0-0x8C0 pixels round it) */
    short color;                /* +0x02 */
    unsigned frames;            /* +0x04 into its run */
};

/* The special's state (0xD70 bytes, operator new'd). */
struct AmaterasSpecial {
    int images;                 /* +0x000 image set 7 */
    int images2;                /* +0x004 image set 8 */
    SlgAnime* main;            /* +0x008 Amateras's */
    SlgAnime* glow;            /* +0x00C */
    SlgAnime* orb;             /* +0x010 */
    SlgAnime* rays[32];        /* +0x014 */
    SlgAnime* hits[8][4];      /* +0x094 four on each target */
    int glowScale[2];           /* +0x114 16.16 */
    int glowTime;               /* +0x11C (ms) */
    SlgPolygon polys[32];       /* +0x120 the lines drawn */
    AmaterasLine lines[32];     /* +0x7A0 */
    SlgPoint lineOrigin;        /* +0x8A0 */
    unsigned lineCount;         /* +0x8A8 started so far */
    int lineWait;               /* +0x8AC frames to the next */
    int lineTime;               /* +0x8B0 when the last started */
    int lineTimes[32];          /* +0x8B4 when each (re)started */
    int orbScale[2];            /* +0x934 */
    int orbStartScale[2];       /* +0x93C */
    int orbTime;                /* +0x944 */
    unsigned short rayAngles[32]; /* +0x948 0-511 */
    unsigned short rayAnimes[32]; /* +0x988 */
    int rayScales[32][2];       /* +0x9C8 */
    int rayTime;                /* +0xAC8 when the last started */
    int rayTimes[32];           /* +0xACC when each (re)started */
    SlgPoint rayStarts[32];     /* +0xB4C */
    SlgPoint rayOrigin;         /* +0xC4C */
    unsigned rayCount;          /* +0xC54 started so far */
    int rayWait;                /* +0xC58 frames to the next */
    unsigned hitFrames[8][4];   /* +0xC5C the hits' animations' frame they reposition at */
    int field_CDC[8][4];        /* +0xCDC (j * 12 + 1: unclear) */
    int pad_D5C[2];             /* +0xD5C */
    short fade;                 /* +0xD64 0 until the fade out is started, then 255 */
    short pad_D66;              /* +0xD66 */
    int pad_D68;                /* +0xD68 */
    int wait;                   /* +0xD6C frames (step 9) */
};
LAYOUT_CHECK(AmaterasSpecial, sizeof(AmaterasSpecial) == 0xD70 && OFFSET_IS(AmaterasSpecial, polys, 0x120) &&
             OFFSET_IS(AmaterasSpecial, lineTimes, 0x8B4) && OFFSET_IS(AmaterasSpecial, rayOrigin, 0xC4C) &&
             OFFSET_IS(AmaterasSpecial, fade, 0xD64));

/* The normal attack's state (0x178 bytes, operator new'd). */
struct AmaterasBeam {
    int images;                 /* +0x000 image set 5 */
    int images2;                /* +0x004 image set 6 */
    SlgAnime* main;            /* +0x008 Amateras's */
    SlgAnime* parts[3];        /* +0x00C */
    SlgAnime* head;            /* +0x018 the beam's head */
    SlgAnime* shot;            /* +0x01C */
    SlgAnime* sparks[10];      /* +0x020 one on each tile the shot crosses */
    SlgAnime* hits[10];        /* +0x048 on a target there */
    int hitTimes[10];           /* +0x070 */
    int sparkTimes[10];         /* +0x098 */
    SlgPolygon polys[2];        /* +0x0C0 the beam, its trail */
    int tiles;                  /* +0x128 the tiles the shot crosses */
    SlgPoint pos;               /* +0x12C the beam's end, then the shot's place */
    SlgPoint start;             /* +0x134 */
    SlgPoint end;               /* +0x13C */
    int onTarget[10];           /* +0x144 1: a target on the tile */
    int field_16C;              /* +0x16C */
    int field_170;              /* +0x170 */
    int pad_174;                /* +0x174 */
};
LAYOUT_CHECK(AmaterasBeam, sizeof(AmaterasBeam) == 0x178 && OFFSET_IS(AmaterasBeam, polys, 0xC0) &&
             OFFSET_IS(AmaterasBeam, tiles, 0x128) && OFFSET_IS(AmaterasBeam, onTarget, 0x144));

/* The object's data, in the order the game has it. */
/* the special's end: Amateras's animation and flip, by the facing */
unsigned short g_amaterasEndAnimes[4] = {2, 1, 1, 2};
unsigned short g_amaterasEndFlips[4] = {0, 0, 16, 16};
/* the orb's place from the target, by the facing */
SlgPoint g_amaterasOrbOffsets[4] = {{0x180000, -0x580000}, {0x180000, -0x400000}, {-0x180000, -0x400000}, {-0x180000, -0x580000}};
/* the normal attack: Amateras's animation, its three parts' animations and z (from her sprite's), by the facing */
unsigned short g_amaterasNormalAnimes[4] = {1, 0, 0, 1};
unsigned short g_amaterasNormalPartAnimes[12] = {8, 7, 7, 8, 0, 1, 1, 0, 2, 3, 3, 2};
unsigned short g_amaterasNormalPartZ[12] = {0, 0, 0, 0, 1, 0xffff, 0xffff, 1, 2, 0xfffd, 0xfffe, 2};
/* the beam's head and the shot: animation, z, flip, by the facing */
unsigned short g_amaterasHeadAnimes[4] = {12, 10, 10, 12};
unsigned short g_amaterasHeadZ[4] = {1, 0xffff, 0xffff, 1};
unsigned short g_amaterasHeadFlips[4] = {0, 0, 16, 16};
SlgPoint g_amaterasBeamEnds[4] = {{0x300000, -0x180000}, {0x300000, 0x180000}, {-0x300000, 0x180000}, {-0x300000, -0x180000}};
unsigned short g_amaterasShotAnimes[4] = {13, 11, 11, 13};
unsigned short g_amaterasShotZ[4] = {1, 0xffff, 0xffff, 1};
unsigned short g_amaterasShotFlips[4] = {0, 0, 16, 16};
/* a tile's step along each facing; the shot's speed (a frame); where the beam starts from Amateras */
SlgPoint g_amaterasTileSteps[4] = {{0x300000, -0x180000}, {0x300000, 0x180000}, {-0x300000, 0x180000}, {-0x300000, -0x180000}};
SlgPoint g_amaterasShotSpeeds[4] = {{0x60000, -0x30000}, {0x60000, 0x30000}, {-0x60000, 0x30000}, {-0x60000, -0x30000}};
SlgPoint g_amaterasBeamStarts[4] = {{0x180000, -0x580000}, {0x180000, -0x400000}, {-0x180000, -0x400000}, {-0x180000, -0x580000}};
int g_amaterasSpecialStart = 0;     /* when the special's step under way started (ms) */
AmaterasBeam *g_amaterasNormal = 0;
int g_amaterasStart = 0;            /* the normal's */
AmaterasSpecial *g_amaterasSpecial = 0;
int g_amaterasLineScroll = 0;       /* "Amateras::LineScroll" (SlgStartLineScroll's) */
int D_00AFA910[2] = {0}; /* (nothing refers to it by its address) */



void AmaterasSpecialAttack(SlgActor*,SlgPoint*);void AmaterasNormalAttack(SlgActor*,SlgPoint*);
extern signed char g_slgDamageCount;
extern signed char g_slgDamageMembers[];



void SlgNewAnimes(SlgAnime**,SlgAnime*,int);int SlgPlayAnime(int,int,SlgAnime*,int);void PauseAnime(int,int);void HideAnime(int);void SlgPlayAnimeOnce(int*);void SlgScaleAnime(int,int*);int SlgRand();

/* The attack: the special (kind 1), or the others. */
void AmaterasAttack(SlgActor* actor,SlgPoint* target) { if(actor->unit.attackKind==ATTACK_SPECIAL) { AmaterasSpecialAttack(actor,target); return; } AmaterasNormalAttack(actor,target); }



/* The special, by its step: loaded (0), Amateras at the screen's left (1), the glow (2-3), the lines (4) and the
   fade out, Amateras at the target (5-6), the orb (7-8), the rays (9: 32 frames), the hits (10), until the rays
   and the lines are over (11). */
void AmaterasSpecialAttack(SlgActor *actor, SlgPoint *pos)
{
    extern unsigned short g_slgFlags;
    extern int D_00AFE200;
    int GetGameTime();
    int SlgLoadUnitImages(int,int);
    void SlgSaveAndShowPlane(int,int);
    void SlgPickAttackVoice(SlgActor*);
    void SlgPlayAttackVoice();
    void SlgReleaseImages(int*);
    void SlgSkipAttack(SlgActor*);
    int SlgPlayAnimeFlip(int, int, SlgAnime*, int, short);
    int SlgHideDamageMembers(short);
    void SlgFadeFromBlack(int);
    int SlgIsFadeDone();
    void SlgNextTaskState(int);
    void AmaterasStartLineScroll(SlgActor*,SlgPoint*,AmaterasSpecial*);
    void AmaterasStartGlow(SlgActor*,SlgPoint*,AmaterasSpecial*);
    int AmaterasGrowGlow(SlgActor*,SlgPoint*,AmaterasSpecial*);
    void AmaterasStartLines(SlgActor*,SlgPoint*,AmaterasSpecial*);
    int AmaterasLines(SlgActor*,SlgPoint*,AmaterasSpecial*);
    void SlgFadeToWhite(int);
    void SlgFreeAnimes(SlgAnime**,int);
    void SlgRemovePolygon(SlgPolygon*);
    void SlgRestorePlanes();
    void SlgStopTask(int);
    void func_0046BBA0();
    int SlgShowDamageMembers(short);
    void SlgFadeFromWhite(int);
    void AmaterasStartOrb(SlgActor*,SlgPoint*,AmaterasSpecial*);
    int AmaterasGrowOrb(SlgActor*,SlgPoint*,AmaterasSpecial*);
    void AmaterasStartRays(SlgActor*,SlgPoint*,AmaterasSpecial*);
    void AmaterasRays(SlgActor*,SlgPoint*,AmaterasSpecial*);
    void AmaterasStartHits(SlgActor*,SlgPoint*,AmaterasSpecial*);
    int AmaterasHits(SlgActor*,SlgPoint*,AmaterasSpecial*);
    int AmaterasEndRays(SlgActor*,SlgPoint*,AmaterasSpecial*);
    int AmaterasEndLines(SlgActor*,SlgPoint*,AmaterasSpecial*);
    void SlgSetActorState(SlgActor*,int);
    int now = GetGameTime();
    int elapsed = (now >= g_amaterasSpecialStart ? now - g_amaterasSpecialStart : now - g_amaterasSpecialStart) * 60 / 1000;
    int i;
    int n;
    char c;
    switch (actor->anime->userState) {
    case 0:
        g_amaterasSpecial = (AmaterasSpecial *)::operator new(0xd70);
        g_amaterasSpecial->images = SlgLoadUnitImages(actor->unitType, 7);
        g_amaterasSpecial->images2 = SlgLoadUnitImages(actor->unitType, 8);
        if (g_amaterasSpecial->images != 0 && g_amaterasSpecial->images2 != 0) {
            AmaterasStartLineScroll(actor, pos, g_amaterasSpecial);
            SlgSaveAndShowPlane(4, 2);
            SlgPickAttackVoice(actor);
            SlgPlayAttackVoice();
            break;
        }
        SlgReleaseImages(&g_amaterasSpecial->images);
        SlgReleaseImages(&g_amaterasSpecial->images2);
        ::operator delete((void*)g_amaterasSpecial);
        SlgSkipAttack(actor);
        return;
    case 1:
        g_slgFlags &= 0xfff9;
        SlgNewAnimes(&g_amaterasSpecial->main, actor->anime, 1);
        i = 0;
        g_amaterasSpecial->main->flags = 1;
        g_amaterasSpecial->main->x = 0xff780000;
        g_amaterasSpecial->main->y = 0x400000;
        SlgPlayAnimeFlip(g_amaterasSpecial->images, i, g_amaterasSpecial->main, 4, 0x10);
        SlgHideDamageMembers(g_slgDamageCount);
        D_00AFE200 = i;
        SlgFadeFromBlack(0x20);
        g_amaterasSpecial->fade = i;
        break;
    case 2:
        if (SlgIsFadeDone() == 0) return;
        SlgNextTaskState(g_amaterasLineScroll);
        AmaterasStartGlow(actor, pos, g_amaterasSpecial);
        break;
    case 3:
        if (AmaterasGrowGlow(actor, pos, g_amaterasSpecial) != 1) return;
        g_amaterasSpecial->lineOrigin.x = 0;
        g_amaterasSpecial->lineOrigin.y = 0;
        AmaterasStartLines(actor, &g_amaterasSpecial->lineOrigin, g_amaterasSpecial);
        break;
    case 4:
        AmaterasGrowGlow(actor, pos, g_amaterasSpecial);
        if (AmaterasLines(actor, &g_amaterasSpecial->lineOrigin, g_amaterasSpecial) != 1) return;
        if (g_amaterasSpecial->fade == 0)
            SlgFadeToWhite(0x20);
        g_amaterasSpecial->fade = 0xff;
        if (SlgIsFadeDone() == 0) return;
        SlgFreeAnimes(&g_amaterasSpecial->glow, 1);
        for (i = 0; i < 32; i++)
            SlgRemovePolygon(&g_amaterasSpecial->polys[i]);
        g_amaterasSpecial->fade = 0xff;
        break;
    case 5:
        SlgRestorePlanes();
        SlgStopTask(g_amaterasLineScroll);
        func_0046BBA0();
        g_slgFlags |= 6;
        SlgShowDamageMembers(g_slgDamageCount);
        g_amaterasSpecial->main->flags = 1;
        g_amaterasSpecial->main->x = pos->x;
        g_amaterasSpecial->main->y = pos->y;
        SlgPlayAnimeFlip(g_amaterasSpecial->images, g_amaterasEndAnimes[actor->facing], g_amaterasSpecial->main, 4, g_amaterasEndFlips[actor->facing]);
        break;
    case 6:
        SlgFadeFromWhite(0x20);
        break;
    case 7:
        if (SlgIsFadeDone() == 0) return;
        D_00AFE200 = 1;
        AmaterasStartOrb(actor, pos, g_amaterasSpecial);
        break;
    case 8:
        if (AmaterasGrowOrb(actor, pos, g_amaterasSpecial) != 1) return;
        SlgFreeAnimes(&g_amaterasSpecial->orb, 1);
        g_amaterasSpecial->rayOrigin.x = g_amaterasOrbOffsets[actor->facing].x + pos->x;
        g_amaterasSpecial->rayOrigin.y = g_amaterasOrbOffsets[actor->facing].y + pos->y;
        g_amaterasSpecial->lineOrigin.x = g_amaterasSpecial->rayOrigin.x;
        g_amaterasSpecial->lineOrigin.y = g_amaterasSpecial->rayOrigin.y;
        AmaterasStartRays(actor, &g_amaterasSpecial->rayOrigin, g_amaterasSpecial);
        AmaterasStartLines(actor, &g_amaterasSpecial->lineOrigin, g_amaterasSpecial);
        g_amaterasSpecial->wait = 0x20;
        g_amaterasSpecialStart = now;
        break;
    case 9:
        AmaterasRays(actor, &g_amaterasSpecial->rayOrigin, g_amaterasSpecial);
        AmaterasLines(actor, &g_amaterasSpecial->lineOrigin, g_amaterasSpecial);
        if (elapsed < g_amaterasSpecial->wait) return;
        AmaterasStartHits(actor, pos, g_amaterasSpecial);
        break;
    case 10:
        AmaterasRays(actor, &g_amaterasSpecial->rayOrigin, g_amaterasSpecial);
        AmaterasLines(actor, &g_amaterasSpecial->lineOrigin, g_amaterasSpecial);
        if (AmaterasHits(actor, pos, g_amaterasSpecial) != 1) return;
        for (c = 0; c < g_slgDamageCount; c++)
            SlgFreeAnimes(g_amaterasSpecial->hits[c], 4);
        break;
    case 11:
        n = 0;
        if (AmaterasEndRays(actor, &g_amaterasSpecial->rayOrigin, g_amaterasSpecial) == 1) n = 1;
        if (AmaterasEndLines(actor, &g_amaterasSpecial->lineOrigin, g_amaterasSpecial) == 1) n++;
        if (n != 2) return;
        SlgFreeAnimes(&g_amaterasSpecial->main, 1);
        SlgFreeAnimes(g_amaterasSpecial->rays, 0x20);
        SlgReleaseImages(&g_amaterasSpecial->images);
        SlgReleaseImages(&g_amaterasSpecial->images2);
        ::operator delete((void*)g_amaterasSpecial);
        SlgSetActorState(actor, 7);
        break;
    default:
        return;
    }
    actor->anime->userState++;
}

/* Starts the line scroll (plane 4, from the attack's image 0), and hides plane 4 (SlgClearPlane). */
void AmaterasStartLineScroll(SlgActor* actor,SlgPoint* pos,AmaterasSpecial* s)
{
  int SlgLoadAttackBg(SlgActor*,int,int);
  int SlgStartLineScroll(int,int,int,int,int,int,int,int,int,const char*);
  void SlgSetLineScrollAmplitude(int,int,int,int);
  void SlgSetLineScrollWave(int,int,int);
  void SlgClearPlane(int);
  g_amaterasLineScroll = 0;
  if (SlgLoadAttackBg(actor,0,4) != 0) {
    g_amaterasLineScroll = SlgStartLineScroll(4,0x20,0,0x280,0x1e0,2,4,0,0x1fe,"Amateras::LineScroll");
    SlgSetLineScrollAmplitude(g_amaterasLineScroll,0x20000,0x200000,0x10000);
    SlgSetLineScrollWave(g_amaterasLineScroll,2,4);
  }
  SlgClearPlane(4);
  return;
}

/* Starts the glow over Amateras (32 pixels up, behind her), from a scale of 1/64. */
void AmaterasStartGlow(SlgActor* actor, SlgPoint* pos, AmaterasSpecial* s)
{
  int SlgPlayAnimeFlip(int,int,SlgAnime*,int,int);
  int GetGameTime();
  SlgAnime** glow;

  glow = &s->glow;
  SlgNewAnimes(glow,actor->anime,1);
  (*glow)->depth = actor->anime->depth - 2;
  (*glow)->x = 0;
  (*glow)->y = 0xffe00000;
  SlgPlayAnimeFlip(s->images2,0,*glow,4,0x10);
  s->glowScale[1] = 0x400;
  s->glowScale[0] = 0x400;
  SlgScaleAnime(s->glow->handle,s->glowScale);
  s->glowTime = GetGameTime();
}

/* Grows the glow by 1/64 a frame up to 1.25; says 1 when it is there. */
int AmaterasGrowGlow(SlgActor* actor,SlgPoint* pos,AmaterasSpecial* s) {
int GetGameTime();
int *pi;
int t;
int now=GetGameTime();
int start=s->glowTime;
pi=s->glowScale;
t=(now>=start?now-start:now-start)*60/1000;
/* (the test on t and the volatile reads: steering) */
if ((t>=0 ? *(volatile int*)pi : *(volatile int*)pi)<0x14000) {s->glowScale[1]=*pi=(t+1)*0x400;} else {*pi=s->glowScale[1]=0x14000;}
SlgScaleAnime(s->glow->handle,pi);
return *pi>=0x14000;
}

int GetGameTime();
/* Readies the 32 lines' polygons at a point (behind Amateras), none started. */
void AmaterasStartLines(SlgActor* actor, SlgPoint* origin, AmaterasSpecial* s)
{
  int i;
  for (i = 0; i < 0x20; i++) {
    s->polys[i].pos.x = origin->x;
    s->polys[i].pos.y = origin->y;
    s->polys[i].color = 0xffff;
    s->polys[i].z = s->main->depth - 1;
    s->polys[i].corners[1].x = 0;
    s->polys[i].corners[1].y = 0;
    s->polys[i].shown = 0;
  }
  s->lineWait = 1;
  s->lineCount = 0;
  s->lineTime = GetGameTime();
}

/* The lines: one more every 4 frames up to 32, each running 16 frames round the border, then again from 16 pixels
   on in another colour; says 1 when all 32 are running. */
int AmaterasLines(SlgActor* actor, SlgPoint* origin, AmaterasSpecial* s) {
void AmaterasDrawLine(SlgActor*,SlgPoint*,AmaterasSpecial*,unsigned);
int t=GetGameTime(); int last=s->lineTime;
int f=(t>=last?t-last:t-last)*60/1000;
if(s->lineWait<=f && s->lineCount<32) {
unsigned i=s->lineCount;
s->lines[i].pos=(SlgRand()>>16)%0x8c0;
s->lines[i].color=((SlgRand()>>16)&15)+0x310;
s->lineWait=4; s->lineTime=t; s->lineTimes[i]=t; ++s->lineCount;
}
unsigned i=0;
if(i<s->lineCount){
AmaterasLine *ps=s->lines; int *pi=s->lineTimes;
do { int d=*pi; int n=(t>=d?t-d:t-d)*60/1000;
ps->frames=n; AmaterasDrawLine(actor,origin,s,i);
if(n>=16){*pi=t; ps->pos=(short)(ps->pos+16)%0x8c0; ps->color=((SlgRand()>>16)&15)+0x310;}
++i; ++pi; ++ps;
}while(i<s->lineCount);
}
return s->lineCount>=32;
}

/* Draws a line: its two ends (8 frames growing, then 8 shrinking, 16 pixels long) placed on the screen's border,
   as a polygon from the origin. */
void AmaterasDrawLine(SlgActor* actor,SlgPoint* origin,AmaterasSpecial* s,unsigned i){
int SlgPutPolygon(char*,SlgPolygon*,int);

unsigned t=s->lines[i].frames;
int v1,v2;
if(t<8){v1=s->lines[i].pos;v2=v1+t;}
else{int q=s->lines[i].pos;v1=q+t*2-0x10;v2=q+0x10;}
if(v1>=0&&v1<0x280){s->polys[i].corners[0].x=v1-0x140;s->polys[i].corners[0].y=-0xf0;}
else if(v1>=0x280&&v1<0x460){s->polys[i].corners[0].x=0x140;s->polys[i].corners[0].y=v1-0x370;}
else if(v1>=0x460&&v1<0x6e0){s->polys[i].corners[0].x=0x5a0-v1;s->polys[i].corners[0].y=0xf0;}
else{s->polys[i].corners[0].x=-0x140;s->polys[i].corners[0].y=0x7d0-v1;}
if(v2>=0&&v2<0x280){s->polys[i].corners[3].x=v2-0x140;s->polys[i].corners[3].y=-0xf0;}
else if(v2>=0x280&&v2<0x460){s->polys[i].corners[3].x=0x140;s->polys[i].corners[3].y=v2-0x370;}
else if(v2>=0x460&&v2<0x6e0){s->polys[i].corners[3].x=0x5a0-v2;s->polys[i].corners[3].y=0xf0;}
else{s->polys[i].corners[3].x=-0x140;s->polys[i].corners[3].y=0x7d0-v2;}
s->polys[i].corners[0].x-=(short)(origin->x>>16);s->polys[i].corners[0].y-=(short)(origin->y>>16);
s->polys[i].corners[3].x-=(short)(origin->x>>16);
s->polys[i].corners[3].y-=(short)(origin->y>>16);
int delta[2];
delta[0]=s->polys[i].corners[3].x-s->polys[i].corners[0].x;
delta[1]=s->polys[i].corners[3].y-s->polys[i].corners[0].y;
s->polys[i].corners[2].x=s->polys[i].corners[1].x+delta[0]/4;
s->polys[i].corners[2].y=s->polys[i].corners[1].y+delta[1]/4;
s->polys[i].color=s->lines[i].color;
SlgPutPolygon(&D_0053C950,&s->polys[i],4);
}

/* The lines' end: each runs out its 16 frames and goes; says 1 when they all have. */
int AmaterasEndLines(SlgActor* actor,SlgPoint* origin,AmaterasSpecial* s) {
 void AmaterasDrawLine(SlgActor*,SlgPoint*,AmaterasSpecial*,unsigned);void SlgRemovePolygon(SlgPolygon*);
 int now=GetGameTime(); unsigned i=0; int count=0;
 if(i<s->lineCount) do {
 int start=s->lineTimes[i]; int v=(now>=start?now-start:now-start)*60/1000;
 if(v<16){s->lines[i].frames=v;AmaterasDrawLine(actor,origin,s,i);}
 else {SlgRemovePolygon(&s->polys[i]);++count;}
 }while(++i<s->lineCount);
 return count==(int)s->lineCount;
}

/* Starts the orb at the target (in front of everything), from a scale of 1/16. */
void AmaterasStartOrb(SlgActor* actor,SlgPoint* pos,AmaterasSpecial* s)
{
  void SlgMapPointToScreen(int*,int*);
  void SetAnimeAlpha(int,int,int);
  int *scale;

  SlgNewAnimes(&s->orb,actor->anime,1);
  s->orb->depth = 0;
  SlgMapPointToScreen(&s->orb->x,&actor->x);
  SlgPlayAnime(s->images2,5,s->orb,4);
  scale = s->orbScale;
  s->orbScale[1] = 0x1000;
  scale[0] = 0x1000;
  *(__int64 *)s->orbStartScale = *(volatile __int64 *)&scale[0];    /* (volatile: steering) */
  int t = GetGameTime();
  SlgAnime *orb = s->orb;
  s->orbTime = t;
  SlgScaleAnime(orb->handle,scale);
  SetAnimeAlpha(s->images2,5,0x10100);
}

/* Grows the orb by 1/16 a frame up to 4; says 1 when it is there. */
int AmaterasGrowOrb(SlgActor* actor,SlgPoint* pos,AmaterasSpecial* s) {
int now=GetGameTime();
int start=s->orbTime;
int dt=(now>=start?now-start:now-start)*60/1000;
if(s->orbScale[0]<0x40000) { int y=s->orbStartScale[1]+dt*0x1000; int x=s->orbStartScale[0]+dt*0x1000; s->orbScale[0]=x; s->orbScale[1]=y; }
else { s->orbScale[1]=0x40000; s->orbScale[0]=0x40000; }
SlgScaleAnime(s->orb->handle,s->orbScale);
return s->orbScale[0]>=0x40000;
}

/* Readies the 32 rays, none started. */
void AmaterasStartRays(SlgActor* actor, SlgPoint* origin, AmaterasSpecial* s)
{
  SlgNewAnimes(s->rays,actor->anime,0x20);
  s->rayWait = 3;
  s->rayCount = 0;
  s->rayTime = GetGameTime();
}


/* The rays: one more every 3 frames up to 32, each flying out of the origin at a random angle (2 pixels a frame
   along it) until off the screen, then again from the origin. */
void AmaterasRays(SlgActor* actor,SlgPoint* origin,AmaterasSpecial* s) {
 int SlgSin(int),SlgCos(int);void SlgMoveAnime(int,int*);void SlgRotateAnime(int,int);
 int now=GetGameTime();
 int start=s->rayTime;
 int elapsed=now>=start ? now-start : now-start;
 unsigned i;
 if(s->rayWait<=elapsed*60/1000 && (i=s->rayCount)<32){
 s->rayAnimes[i]=((int)SlgRand()>>16)%3+2;
 s->rays[i]->depth=0;
 s->rays[i]->x=origin->x;
 s->rays[i]->y=origin->y;
 SlgPlayAnime(s->images2,s->rayAnimes[i],s->rays[i],4);
 s->rayScales[i][0]=65536;s->rayScales[i][1]=65536;
 unsigned short angle=((int)SlgRand()>>16)&511;
 s->rayAngles[i]=angle;
 SlgRotateAnime(s->rays[i]->handle,(unsigned)angle);
 s->rayWait=3;s->rayTime=now;s->rayTimes[i]=now;
 SlgAnime* p=s->rays[i];
 *(__int64*)&s->rayStarts[i]=*(__int64*)&p->x;
 ++s->rayCount;
 }
 i=0;
 if(s->rayCount>0) {
 /* (three pointers walk the rays' arrays and reach the others, as the game's: p[0x2AE] the ray's rayTimes,
    scale[0x61] its rayStarts, angle[32] its rayAnimes) */
 SlgAnime** p=s->rays;unsigned short* angle=s->rayAngles;int* scale=s->rayScales[0];
 do {
 int start=*(int*)&p[0x2ae];
 int elapsed=now>=start?now-start:now-start;
 elapsed*=60;elapsed/=1000;
 int r=SlgSin((unsigned)*angle); (*p)->x=(r*elapsed<<6)+scale[0x61];
 r=SlgCos(*angle); (*p)->y=scale[0x62]-(r*elapsed<<6);
 SlgMoveAnime((*p)->handle,&(*p)->x);SlgRotateAnime((*p)->handle,*angle);
 SlgAnime* t=*p;
 if(t->x<-0x1400000||t->x>0x1400000||t->y<-0xf00000||t->y>0xf00000) {
 angle[32]=((int)SlgRand()>>16)%3+2;
 (*p)->x=origin->x;(*p)->y=origin->y;
 scale[0]=65536;scale[1]=65536;
 int* q=(int*)((char*)p+0xab8);
 *q=now;
 t=*p;
 *(__int64*)(scale+0x61)=*(__int64*)&t->x;   /* (its rayStarts point, through the scale pointer as above: by index, s->rayStarts[i], the loop changes) */
 SlgPlayAnime(s->images2,angle[32],*p,4);
 unsigned short a=((int)SlgRand()>>16)&511;
 *angle=a;SlgRotateAnime((*p)->handle,(unsigned)a);
 }
 ++i;++angle;++p;scale+=2;
 }while(i<s->rayCount);
 }
}

/* The rays' end: each flies on until off the screen and stops; says 1 when they all have. */
int AmaterasEndRays(SlgActor* actor,SlgPoint* origin,AmaterasSpecial* s) {
void StopAnime(int*);int SlgSin(int);int SlgCos(int);void SlgMoveAnime(int,int*);void SlgRotateAnime(int,int);
GetGameTime();unsigned i=0;int count=0;
if(s->rayCount>0){SlgAnime **p=s->rays;unsigned short *angle=s->rayAngles;int *pos=&s->rayStarts[0].y;   /* (pos[-1] its x) */
do{SlgAnime* t=*p;
if(t->x<-0x1400000 || t->x>0x1400000 || t->y<-0xf00000 || t->y>0xf00000){StopAnime(&t->handle);++count;}
else {int r=SlgSin(*angle);(*p)->x=(pos[-1]+r*2)*32;r=SlgCos(*angle);r <<= 1; int y=*pos-r;(*p)->y=y*32;SlgMoveAnime((*p)->handle,&(*p)->x);SlgRotateAnime((*p)->handle,*angle);}
++i;++angle;++p;pos+=2;
}while(i<s->rayCount);}
return count==(int)s->rayCount;
}

/* Starts four hits on every target, scattered round it, behind it. */
void AmaterasStartHits(SlgActor* actor,SlgPoint* pos,AmaterasSpecial* s) {
void SlgMapPointToScreen(int*,int*);
signed char i=0;
if(g_slgDamageCount>0) do {
 int index=i; SlgAnime** p=s->hits[index];
 SlgNewAnimes(p,actor->anime,4);
 int offset=g_slgDamageMembers[index]*212;   /* (the target's actor, as a byte offset: the game's) */
 for(int j=0;j<4;j++) {
 p[j]->flags=0;
 p[j]->depth=((SlgActor*)((char*)g_slgState.actors+offset))->anime->depth-1;
 SlgMapPointToScreen(&p[j]->x,&((SlgActor*)((char*)g_slgState.actors+offset))->x);
 p[j]->x+=(SlgRand()&0x1f0000)-0x100000;
 p[j]->y+=(SlgRand()&0x3f0000)-0x300000;
 SlgPlayAnime(s->images2,1,p[j],4);
 /* (hitFrames[index][j] and field_CDC[index][j], reached from p as the game's) */
 ((unsigned*)p)[j+0x2f2]=5; ((int*)p)[j+0x312]=j*12+1;
 }
 ++i;
}while(i<g_slgDamageCount);
}

/* The hits: until each one's animation passes its frame, it is moved elsewhere round its target whenever it is
   over; says 1 when they all have. */
int AmaterasHits(SlgActor* actor,SlgPoint* pos,AmaterasSpecial* s) {
unsigned GetAnimeCycles(int); void SlgMapPointToScreen(int*,int*);
int count=0;signed char i=0;
if(g_slgDamageCount>0)do {int index=i;SlgAnime **p=s->hits[index];int n=4;do {
/* (p[0x2F2]: its hitFrames, reached from p as the game's) */
if(*(unsigned*)&p[0x2f2]>GetAnimeCycles((*p)->handle)) {
if(!(*p)->handle){
SlgMapPointToScreen(&(*p)->x,&g_slgState.actors[g_slgDamageMembers[index]].x);
SlgAnime* t=*p;unsigned r=SlgRand();t->x+=(r&0x1f0000)-0x100000;
t=*p;r=SlgRand();t->y+=(r&0x3f0000)-0x300000;
}}else ++count;
++p;}while(--n);
++i;}while(i<g_slgDamageCount);
return count==g_slgDamageCount*4;
}


/* The normal attack: loaded (step 0), Amateras and her three parts, the two polygons readied (1), the beam's start
   (2), the beam growing over 16 frames (3), its head and the shot, a spark on each tile and a hit on each target
   there (4), the shot flying until its end, the sparks and hits shown in turn, the end once they are over (5). */
void AmaterasNormalAttack(SlgActor *actor, SlgPoint *pos)
{
  extern char D_0052BA10;
  int SlgLoadUnitImages(int,int);
  void SlgReleaseImages(int*);
  void SlgSkipAttack(SlgActor*);
  void DebugTrace1(char*,...);
  int SlgPlayAnimeFlip(int, int, SlgAnime*, int, short);
  int IsAnimeFinished(int);
  void SlgFreeAnimes(SlgAnime**,int);
  int SlgPutPolygon(char*,SlgPolygon*,int);
  void SlgMapPointToScreen(int*,int*);
  int SlgAtan2(int,int);
  int SlgCos(int);
  int SlgSin(int);
  int SlgCountSameTilesAhead(SlgActor *, unsigned char, int);
  void SlgMoveAnime(int,int*);
  void SlgRemovePolygon(SlgPolygon*);
  void SlgSetActorState(SlgActor*,int);
  void SlgScrollTo(SlgPoint*,int);
  int now;
  int elapsed;
  int i, cnt;
  SlgPoint cur, start;
  int a, s, c, ab;
  int sample[2];

  now = GetGameTime();
  elapsed = (now >= g_amaterasStart ? now-g_amaterasStart : now-g_amaterasStart)*60/1000;
  switch(actor->anime->userState) {
  case 0:
    g_amaterasNormal = (AmaterasBeam *)::operator new(0x178);
    g_amaterasNormal->images = SlgLoadUnitImages(actor->unitType,5);
    g_amaterasNormal->images2 = SlgLoadUnitImages(actor->unitType,6);
    if (g_amaterasNormal->images != 0) {
      if (g_amaterasNormal->images2 != 0) {
        actor->anime->userState++;
        return;
      }
    }
    SlgReleaseImages(&g_amaterasNormal->images);
    SlgReleaseImages(&g_amaterasNormal->images2);
    ::operator delete((void*)g_amaterasNormal);
    SlgSkipAttack(actor);
    return;
  case 1:
    SlgNewAnimes(&g_amaterasNormal->main,actor->anime,1);
    g_amaterasNormal->main->flags = 1;
    DebugTrace1(&D_0052BA10,(unsigned short)actor->anime->flip);
    SlgPlayAnimeFlip(g_amaterasNormal->images,g_amaterasNormalAnimes[actor->facing],g_amaterasNormal->main,4,actor->anime->flip);
    SlgNewAnimes(g_amaterasNormal->parts,actor->anime,3);
    for (i = 0; i < 3; i++) {
      g_amaterasNormal->parts[i]->flags = 1;
      g_amaterasNormal->parts[i]->depth = g_amaterasNormalPartZ[actor->facing + i * 4] + actor->anime->depth;
      SlgPlayAnimeFlip(g_amaterasNormal->images2,g_amaterasNormalPartAnimes[actor->facing + i * 4],g_amaterasNormal->parts[i],4,actor->anime->flip);
    }
    for (i = 0; i < 2; i++) {
      g_amaterasNormal->polys[i].pos.x = 0;
      g_amaterasNormal->polys[i].pos.y = 0;
      g_amaterasNormal->polys[i].color = 0xffff;
      g_amaterasNormal->polys[i].z = g_amaterasShotZ[actor->facing] + actor->anime->depth + 1;
      g_amaterasNormal->polys[i].shown = 0;
    }
    actor->anime->userState++;
    return;
  case 2:
    if (IsAnimeFinished(g_amaterasNormal->main->handle) != 0) {
      SlgFreeAnimes(g_amaterasNormal->parts,3);
      g_amaterasNormal->polys[0].corners[3].x = (short)((pos->x + g_amaterasBeamStarts[actor->facing].x) >> 16);
      g_amaterasNormal->polys[0].corners[2].x = g_amaterasNormal->polys[0].corners[3].x;
      g_amaterasNormal->polys[0].corners[1].x = g_amaterasNormal->polys[0].corners[2].x;
      g_amaterasNormal->polys[0].corners[0].x = g_amaterasNormal->polys[0].corners[1].x;
      g_amaterasNormal->polys[0].corners[3].y = (short)((pos->y + g_amaterasBeamStarts[actor->facing].y) >> 16);
      g_amaterasNormal->polys[0].corners[2].y = g_amaterasNormal->polys[0].corners[3].y;
      g_amaterasNormal->polys[0].corners[1].y = g_amaterasNormal->polys[0].corners[2].y;
      g_amaterasNormal->polys[0].corners[0].y = g_amaterasNormal->polys[0].corners[1].y;
      g_amaterasNormal->field_16C = 0;
      g_amaterasStart=now;
      actor->anime->userState++;
      return;
    }
    break;
  case 3:
    SlgPutPolygon(&D_0053C950,&g_amaterasNormal->polys[0],4);
    if (elapsed >= 0x10) {
      SlgSnapToCellHeightFx(&g_amaterasNormal->pos.x,g_amaterasTileSteps[actor->facing].x + actor->x,g_amaterasTileSteps[actor->facing].y + actor->y);
      SlgMapPointToScreen(sample,&g_amaterasNormal->pos.x);
      g_amaterasNormal->polys[0].corners[3].x = (short)(sample[0] >> 16);
      g_amaterasNormal->polys[0].corners[0].x = g_amaterasNormal->polys[0].corners[3].x;
      g_amaterasNormal->polys[0].corners[3].y = (short)(sample[1] >> 16);
      g_amaterasNormal->polys[0].corners[0].y = g_amaterasNormal->polys[0].corners[3].y;
      SlgNewAnimes(&g_amaterasNormal->head,actor->anime,1);
      g_amaterasNormal->head->depth = g_amaterasHeadZ[actor->facing] + actor->anime->depth;
      SlgMapPointToScreen(&g_amaterasNormal->head->x,&g_amaterasNormal->pos.x);
      g_amaterasNormal->head->flags = 1;
      SlgPlayAnimeFlip(g_amaterasNormal->images2,g_amaterasHeadAnimes[actor->facing],g_amaterasNormal->head,4,g_amaterasHeadFlips[actor->facing]);
      SlgPlayAnimeOnce(&g_amaterasNormal->head->handle);
      actor->anime->userState++;
      return;
    }
    g_amaterasNormal->polys[0].corners[3].x = (short)(((g_amaterasBeamEnds[actor->facing].x - g_amaterasBeamStarts[actor->facing].x) * elapsed / 16 + g_amaterasBeamStarts[actor->facing].x + pos->x) >> 16);
    g_amaterasNormal->polys[0].corners[0].x = g_amaterasNormal->polys[0].corners[3].x;
    g_amaterasNormal->polys[0].corners[3].y = (short)(((g_amaterasBeamEnds[actor->facing].y - g_amaterasBeamStarts[actor->facing].y) * elapsed / 16 + pos->y + g_amaterasBeamStarts[actor->facing].y) >> 16);
    g_amaterasNormal->polys[0].corners[0].y = g_amaterasNormal->polys[0].corners[3].y;
    a = SlgAtan2(g_amaterasNormal->polys[0].corners[1].y - g_amaterasNormal->polys[0].corners[0].y,g_amaterasNormal->polys[0].corners[1].x - g_amaterasNormal->polys[0].corners[0].x);
    s = SlgCos(a) * 2;
    c = SlgSin(a) * 2;
    if (s != 0 && (ab = abs(s)) < 0x4000) s = (s << 14) / ab;
    if (c != 0 && (ab = abs(c)) < 0x4000) c = (c << 14) / ab;
    g_amaterasNormal->polys[0].corners[3].x = g_amaterasNormal->polys[0].corners[0].x + (s >> 14);
    g_amaterasNormal->polys[0].corners[3].y = g_amaterasNormal->polys[0].corners[0].y + (c >> 14);
    g_amaterasNormal->polys[0].corners[2].x = g_amaterasNormal->polys[0].corners[1].x + (s >> 14);
    g_amaterasNormal->polys[0].corners[2].y = g_amaterasNormal->polys[0].corners[1].y + (c >> 14);
    return;
  case 4:
    SlgPutPolygon(&D_0053C950,&g_amaterasNormal->polys[0],4);
    if (g_amaterasNormal->head->handle == 0) {
      SlgFreeAnimes(&g_amaterasNormal->head,1);
      g_amaterasNormal->tiles = SlgCountSameTilesAhead(actor,actor->facing,10);
      SlgSnapToCellHeightFx(&g_amaterasNormal->end.x,
                    g_amaterasTileSteps[actor->facing].x * g_amaterasNormal->tiles + g_amaterasNormal->pos.x,
                    g_amaterasTileSteps[actor->facing].y * g_amaterasNormal->tiles + g_amaterasNormal->pos.y);
      SlgNewAnimes(&g_amaterasNormal->shot,actor->anime,1);
      g_amaterasNormal->shot->depth = g_amaterasShotZ[actor->facing] + actor->anime->depth;
      SlgMapPointToScreen(&g_amaterasNormal->shot->x,&g_amaterasNormal->pos.x);
      SlgPlayAnimeFlip(g_amaterasNormal->images2,g_amaterasShotAnimes[actor->facing],g_amaterasNormal->shot,4,g_amaterasShotFlips[actor->facing]);
      SlgNewAnimes(g_amaterasNormal->sparks,actor->anime,10);
      SlgNewAnimes(g_amaterasNormal->hits,actor->anime,10);
      for (i = 0; (unsigned)i < (unsigned)g_amaterasNormal->tiles; i++) {
        SlgSnapToCellHeightFx(sample,g_amaterasTileSteps[actor->facing].x * (i + 1) + actor->x,g_amaterasTileSteps[actor->facing].y * (i + 1) + actor->y);
        if (SlgIsTargetAt(sample) == 1) {
          int k = SlgTargetAt(sample);
          g_amaterasNormal->sparks[i]->flags = 1;
          k *= 0xd4;      /* (the target's actor as a byte offset: the game's) */
#define TARGET ((SlgActor*)((char*)g_slgState.actors + k))
          g_amaterasNormal->sparks[i]->depth = TARGET->anime->depth - 1;
          SlgMapPointToScreen(&g_amaterasNormal->sparks[i]->x,&TARGET->x);
          SlgPlayAnime(g_amaterasNormal->images2,9,g_amaterasNormal->sparks[i],4);
          SlgPlayAnimeOnce(&g_amaterasNormal->sparks[i]->handle);
          g_amaterasNormal->hits[i]->flags = 1;
          g_amaterasNormal->hits[i]->depth = TARGET->anime->depth - 1;
          SlgMapPointToScreen(&g_amaterasNormal->hits[i]->x,&TARGET->x);
          g_amaterasNormal->hits[i]->y -= 0x200000;
          g_amaterasNormal->hits[i]->wait = i * 8 + 0xc;
          g_amaterasNormal->hitTimes[i] = now;
          SlgPlayAnime(g_amaterasNormal->images2,4,g_amaterasNormal->hits[i],4);
          SlgPlayAnimeOnce(&g_amaterasNormal->hits[i]->handle);
          PauseAnime(g_amaterasNormal->hits[i]->handle,1);
          HideAnime(g_amaterasNormal->hits[i]->handle);
          g_amaterasNormal->onTarget[i] = 1;
#undef TARGET
        }
        else {
          g_amaterasNormal->sparks[i]->flags = 1;
          g_amaterasNormal->sparks[i]->depth = g_amaterasShotZ[actor->facing] + actor->anime->depth;
          SlgMapPointToScreen(&g_amaterasNormal->sparks[i]->x,sample);
          SlgPlayAnime(g_amaterasNormal->images2,9,g_amaterasNormal->sparks[i],4);
          SlgPlayAnimeOnce(&g_amaterasNormal->sparks[i]->handle);
          g_amaterasNormal->onTarget[i] = 0;
        }
        PauseAnime(g_amaterasNormal->sparks[i]->handle,1);
        HideAnime(g_amaterasNormal->sparks[i]->handle);
        g_amaterasNormal->sparks[i]->wait = i * 8 + 1;      /* (its delay, frames) */
        g_amaterasNormal->sparkTimes[i] = now;
      }
      SlgMapPointToScreen(sample,&g_amaterasNormal->pos.x);
      g_amaterasNormal->polys[1].corners[2].x = (short)(sample[0] >> 16);
      g_amaterasNormal->polys[1].corners[1].x = g_amaterasNormal->polys[1].corners[2].x;
      g_amaterasNormal->polys[1].corners[2].y = (short)(sample[1] >> 16);
      g_amaterasNormal->polys[1].corners[1].y = g_amaterasNormal->polys[1].corners[2].y;
      g_amaterasNormal->field_170 = 0;
      *(__int64*)&g_amaterasNormal->start=*(__int64*)&g_amaterasNormal->pos;
      g_amaterasStart=now;
      actor->anime->userState++;
      break;
    }
    break;
  case 5:
    g_amaterasNormal->pos.x = g_amaterasShotSpeeds[actor->facing].x * elapsed + g_amaterasNormal->start.x;
    g_amaterasNormal->pos.y = g_amaterasShotSpeeds[actor->facing].y * elapsed + g_amaterasNormal->start.y;
    cur.x = g_amaterasNormal->pos.x - g_amaterasNormal->end.x;
    cur.y = g_amaterasNormal->pos.y - g_amaterasNormal->end.y;
    start.x = g_amaterasNormal->start.x - g_amaterasNormal->end.x;
    start.y = g_amaterasNormal->start.y - g_amaterasNormal->end.y;
    if (start.x * cur.x >= 0 && start.y * cur.y >= 0) {
      SlgMapPointToScreen(&g_amaterasNormal->shot->x,&g_amaterasNormal->pos.x);
      SlgMoveAnime(g_amaterasNormal->shot->handle,&g_amaterasNormal->shot->x);
      SlgMapPointToScreen(sample,&g_amaterasNormal->pos.x);
      g_amaterasNormal->polys[1].corners[3].x = (short)(sample[0] >> 16);
      g_amaterasNormal->polys[1].corners[0].x = g_amaterasNormal->polys[1].corners[3].x;
      g_amaterasNormal->polys[0].corners[3].x = g_amaterasNormal->polys[1].corners[0].x;
      g_amaterasNormal->polys[0].corners[0].x = g_amaterasNormal->polys[0].corners[3].x;
      g_amaterasNormal->polys[1].corners[3].y = (short)(sample[1] >> 16);
      g_amaterasNormal->polys[1].corners[0].y = g_amaterasNormal->polys[1].corners[3].y;
      g_amaterasNormal->polys[0].corners[3].y = g_amaterasNormal->polys[1].corners[0].y;
      g_amaterasNormal->polys[0].corners[0].y = g_amaterasNormal->polys[0].corners[3].y;
      g_amaterasNormal->polys[0].corners[3].y = g_amaterasNormal->polys[0].corners[0].y + 1;
      g_amaterasNormal->polys[0].corners[2].y = g_amaterasNormal->polys[0].corners[1].y + 1;
      g_amaterasNormal->polys[1].corners[3].y = g_amaterasNormal->polys[1].corners[0].y + 1;
      g_amaterasNormal->polys[1].corners[2].y = g_amaterasNormal->polys[1].corners[1].y + 1;
      SlgPutPolygon(&D_0053C950,&g_amaterasNormal->polys[0],4);
      SlgPutPolygon(&D_0053C950,&g_amaterasNormal->polys[1],4);
    }
    cnt = 0;
    for (i = 0; (unsigned)i < (unsigned)g_amaterasNormal->tiles; i++) {
      if (g_amaterasNormal->sparks[i]->wait == 0) {
        if (g_amaterasNormal->sparks[i]->handle == 0 && (g_amaterasNormal->onTarget[i] != 1 || g_amaterasNormal->hits[i]->handle == 0))
          cnt++;
      }
      else if (g_amaterasNormal->sparks[i]->wait <= ((now >= g_amaterasNormal->sparkTimes[i] ? now - g_amaterasNormal->sparkTimes[i] : now - g_amaterasNormal->sparkTimes[i]) * 0x3c) / 1000) {
        PauseAnime(g_amaterasNormal->sparks[i]->handle,0);
        if (g_amaterasNormal->onTarget[i] != 0)
          PauseAnime(g_amaterasNormal->hits[i]->handle,0);
        g_amaterasNormal->sparks[i]->wait = 0;
      }
    }
    if (cnt == g_amaterasNormal->tiles) {
      SlgFreeAnimes(&g_amaterasNormal->main,1);
      SlgFreeAnimes(&g_amaterasNormal->shot,1);
      SlgFreeAnimes(g_amaterasNormal->sparks,10);
      SlgFreeAnimes(g_amaterasNormal->hits,10);
      SlgRemovePolygon(&g_amaterasNormal->polys[1]);
      SlgRemovePolygon(&g_amaterasNormal->polys[0]);
      SlgReleaseImages(&g_amaterasNormal->images);
      SlgReleaseImages(&g_amaterasNormal->images2);
      ::operator delete((void*)g_amaterasNormal);
      g_amaterasNormal = 0;
      SlgSetActorState(actor,7);
      actor->anime->userState++;
    }
    if (g_amaterasNormal != 0)
      SlgScrollTo(&g_amaterasNormal->pos,0);
    break;
  }
  return;
}
