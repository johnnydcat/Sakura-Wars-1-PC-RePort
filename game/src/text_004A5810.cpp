/* 14 functions from 0x004A5810 to 0x004A6C70: one of the game's original objects (Gsumire's attacks, entry point
   GsumireAttack; its .data from 0x547E0C: the attack table, animation tables, then its strings). Sumire's Koubu:
   the normal (and critical) attack, a hit on the first target; the special, over the map: a picture cut in waving
   strips ("Gsumire::LineScroll") and poles scrolling up ("...PoleScroll"); a feather ("...hane") grows, turns and
   flies up; a phoenix ("...Hinotori") flies across and swoops on the targets, where blasts ("...bomb%d") go off
   ("Gsumie::Bomb"). */
#include "common.h"
#include <windows.h>
#include <string.h>
#include "slgact.h"

SlgTask* GsumireStartTask(SlgTask* owner, void (*run)(SlgTask*), SlgAnime* from, SlgPoint* at, const char* name);
void GsumireHit(SlgTask* task);
int GeneralManeger(...);
#include "stdlib.h"
extern signed char g_slgDamageMembers[];

/* The object's data, in the order the game has it. */
void GsumireNormalAttack(SlgActor* actor,SlgPoint* target);
void GsumireSpecialAttack(SlgActor* actor,SlgPoint* target);
/* the attacks, by the attack's kind (normal, special, critical, 3) */
SlgAttackFn g_gsumireAttacks[4] = {GsumireNormalAttack, GsumireSpecialAttack, GsumireNormalAttack, GsumireNormalAttack};
/* the normal attack's two parts' animations, by the kind (normal, critical, the others) */
char g_gsumirePartsNormal[8] = {0, 2, 0, 0, 0, 2, 0, 0};
char g_gsumirePartsCritical[8] = {1, 3, 0, 0, 1, 3, 0, 0};
char g_gsumirePartsOther[8] = {0, 2, 0, 0, 0, 2, 0, 0};
char g_gsumireSpecialEnd[4] = {1, 1, 0, 0};    /* the special's end's part */
int g_gsumireHitStarted = 0;
SlgActor* g_gsumireActor = 0;
int g_gsumirePolePicture = 0;       /* the poles' sprite (plane 12's image 1, half transparent) */
int g_gsumireHinotoriSpeed = 0;     /* the phoenix's speed (slowing 16 a frame) */
SlgTask* g_gsumirePoleScroll = 0;
int g_gsumireSpecialStart = 0;
SlgPoint g_gsumireHinotoriScale = {0};
SlgPoint g_gsumireHanePos = {0};    /* the feather's position when its motion changed */
SlgAttackAnime* g_gsumireAnime = 0;
int* g_gsumireStripPictures = 0;    /* the strips of plane 4's image 0 (120, 4 pixels high) */
int g_gsumireStart = 0;
SlgPoint* g_gsumireTarget = 0;
SlgPoint g_gsumireHinotoriStartScale = {0};
int g_gsumireBombStarted = 0;
int* g_gsumireStrips = 0;           /* their drawn sprites (SlgPutSprite's) */
SlgTask* g_gsumireLineScroll = 0;
int g_gsumireBlasts = 0;            /* the blasts started */
SlgPoint g_gsumireHinotoriStart = {0};  /* the phoenix's position and speed when its motion changed */
int g_gsumirePoles[4] = {0};        /* the poles' drawn sprites */
SlgPoint g_gsumireHaneScale = {0};
int g_gsumireHinotoriStartSpeed = 0;
int D_00AFAFC4[2] = {0}; /* (nothing refers to it by its address) */
char g_gsumireSpecialParts[8] = {0};    /* the special's two parts' animations */


void GsumireBomb(SlgTask*);


/* The attack: by its kind. */
void GsumireAttack(SlgActor* actor,SlgPoint* target) {
g_gsumireAttacks[actor->unit.attackKind](actor,target); return;
}
/* The normal (and critical) attack: the parts' animation, and at the first part's frame 15 the hit; then it ends
   with the parts. */
void GsumireNormalAttack(SlgActor* actor,SlgPoint* target) {
 int GetGameTime(...); SlgAttackAnime* SlgNewAttackFx(SlgActor*); void SlgNewAnimes(SlgAnime**,SlgAnime*,int); void SlgStartFxParts(SlgAnime**,char*,int,char,SlgAttackAnime*,int); void SetAnimeLoop(int,int); void SlgFindDamageMembers();
 void SlgFreeAnimes(SlgAnime**,int); void SlgFreeAttackFx(SlgAttackAnime*); void SlgSetActorState(SlgActor*,int); short SlgCountFxParts(SlgPoint*,SlgAttackAnime*); unsigned int GetAnimeCurrentFrame(int);

 int now=GetGameTime();
 int elapsed=now>=g_gsumireStart ? now-g_gsumireStart : now-g_gsumireStart;
 switch(actor->step) {
 case 0: g_gsumireAnime=SlgNewAttackFx(actor); if(g_gsumireAnime) ++actor->step; break;
 case 1:
  SlgFindDamageMembers();
  g_gsumireHitStarted=0;
  g_gsumireActor=actor; g_gsumireTarget=target;
  if(actor->unit.attackKind==ATTACK_NORMAL){
   g_gsumireAnime->partCount=2;
   SlgNewAnimes(g_gsumireAnime->parts,actor->anime,2);
   SlgStartFxParts(g_gsumireAnime->parts,g_gsumirePartsNormal,2,actor->facing,g_gsumireAnime,4);
  } else if(actor->unit.attackKind==ATTACK_CRITICAL){
   g_gsumireAnime->partCount=2;
   SlgNewAnimes(g_gsumireAnime->parts,actor->anime,2);
   SlgStartFxParts(g_gsumireAnime->parts,g_gsumirePartsCritical,2,actor->facing,g_gsumireAnime,4);
  } else {
   g_gsumireAnime->partCount=2;
   SlgNewAnimes(g_gsumireAnime->parts,actor->anime,2);
   SlgStartFxParts(g_gsumireAnime->parts,g_gsumirePartsOther,2,actor->facing,g_gsumireAnime,4);
  }
  g_gsumireAnime->parts[1]->flags=1;
  SetAnimeLoop(g_gsumireAnime->parts[1]->handle,0);
  ++actor->step;
 case 2:
  if(SlgCountFxParts(target,g_gsumireAnime)==0) { g_gsumireAnime->wait=0; g_gsumireStart=now; ++actor->step; }
  else if(GetAnimeCurrentFrame(g_gsumireAnime->parts[0]->handle)>=15 && g_gsumireHitStarted==0) {
   GsumireStartTask((SlgTask*)GeneralManeger,GsumireHit,actor->anime,target,"Gsumire::Hit");
   g_gsumireHitStarted=1;
  }
  break;
 default: if(g_gsumireAnime->wait<=elapsed*60/1000) { SlgFreeAnimes(g_gsumireAnime->parts,g_gsumireAnime->partCount); SlgFreeAttackFx(g_gsumireAnime); SlgSetActorState(actor,7); } break;
 }
}

/* Starts one of the attack's tasks at a point, with a sprite of its own drawn at another sprite's z. */
SlgTask* GsumireStartTask(SlgTask* owner, void (*run)(SlgTask*), SlgAnime* from, SlgPoint* at, const char* name)
{
  SlgTask* SlgStartTask(...);
  void SlgEndTask(SlgTask*);
  SlgTask* task = SlgStartTask(owner,run,name);
  if (task == 0) {
    return 0;
  }
  SlgAnime* s = (SlgAnime*)::operator new(0x48);
  task->sprite = s;
  if (s == 0) {
    SlgEndTask(task);
    return 0;
  }
  memset(s, 0, sizeof(SlgAnime));
  s->x = at->x;
  s->y = at->y;
  short z = from->depth;
  s->flags = 0;
  s->depth = z;
  s->timer = 0;
  s->userState = 0;
  return task;
}

/* The normal attack's hit, on the first target (animation 4, the critical's 5), until its animation is over. */
void GsumireHit(SlgTask* task)
{
    void SlgMapPointToScreen(SlgPoint*,int*); int EndAnimeVar(int*), IsAnimeFinished(int);
    void SlgEndTask(SlgTask*); int SlgPlayAnime(int,int,SlgAnime*,int);
    SlgPoint pos;

    SlgAnime* o = task->sprite;
    switch (task->state) {
    case 0: {
        SlgActor* e = &g_slgState.actors[g_slgDamageMembers[0]];
        SlgMapPointToScreen(&pos, &e->x);
        o->x = pos.x;
        o->y = pos.y;
        o->depth = e->anime->depth - 10;
        o->flags = 1;
        if (g_gsumireActor->unit.attackKind == ATTACK_CRITICAL)
            SlgPlayAnime(g_gsumireAnime->images2, 5, o, 4);
        else
            SlgPlayAnime(g_gsumireAnime->images2, 4, o, 4);
        task->state++;
    }
    case 1:
        if (IsAnimeFinished(o->handle))
            task->state++;
        break;
    case 2:
        EndAnimeVar(&o->handle);
        SlgEndTask(task);
        break;
    }
}

/* The special: in the letterbox, the pictures, the strips' and the poles' tasks; after 112 frames the feather;
   when it has flown, the end's part and the phoenix; 30 frames after it is done, the end. The targets' marks are
   hidden meanwhile (SlgHideDamageMembers, SlgShowDamageMembers; g_slgFlags' 6). */
void GsumireSpecialAttack(SlgActor* actor,SlgPoint* target){
int GetGameTime(...),SlgSaveAndShowPlane(...),SlgPickAttackVoice(...),SlgPlayAttackVoice(...),SlgFadeFromBlack(...),SlgRestorePlanes(...),func_0046BBA0(...),SlgSetPlaneAlpha(...);
SlgAttackAnime* SlgNewAttackFx(SlgActor*);void SlgFindDamageMembers();void SlgNewAnimes(SlgAnime**,SlgAnime*,int);void SetAnimeLoop(int,int);SlgTask* SlgStartTask(...);
void SlgFreeAnimes(SlgAnime**,int);void SlgFreeAttackFx(SlgAttackAnime*);void SlgSetActorState(SlgActor*,int);
void SlgStartFxParts(SlgAnime**,void*,int,char,SlgAttackAnime*,int);int SlgHideDamageMembers(short);int SlgShowDamageMembers(short);
void GsumireEndLineScroll(void),GsumireEndPoleScroll(void),GsumireLineScroll(SlgTask*),GsumirePoleScroll(SlgTask*),GsumireHane(SlgTask*),GsumireHinotori(SlgTask*),GsumireLoadPictures(SlgActor*);



extern unsigned short g_slgFlags;extern signed char g_slgDamageCount;
int now=GetGameTime();int elapsed=now>=g_gsumireSpecialStart?now-g_gsumireSpecialStart:now-g_gsumireSpecialStart;int frames=elapsed*60/1000;
switch(actor->step){
case 0:
g_gsumireAnime=SlgNewAttackFx(actor);
if(g_gsumireAnime){SlgSaveAndShowPlane(4,2);GsumireLoadPictures(actor);SlgPickAttackVoice(actor);SlgPlayAttackVoice();actor->step=1;}
break;
case 1:
SlgFindDamageMembers();
g_gsumireActor=actor;g_gsumireTarget=target;
g_gsumireAnime->partCount=2;
SlgNewAnimes(g_gsumireAnime->parts,actor->anime,2);
g_gsumireAnime->parts[0]->x=0;g_gsumireAnime->parts[0]->y=0;
g_gsumireAnime->parts[1]->x=0;g_gsumireAnime->parts[1]->y=0;
SlgStartFxParts(g_gsumireAnime->parts,g_gsumireSpecialParts,2,0,g_gsumireAnime,4);
g_gsumireAnime->parts[0]->flags=1;g_gsumireAnime->parts[1]->flags=1;
SetAnimeLoop(g_gsumireAnime->parts[1]->handle,0);
g_gsumireAnime->wait=0;
SlgHideDamageMembers((short)g_slgDamageCount);
g_slgFlags&=0xfff9;
g_gsumireLineScroll=SlgStartTask(&GeneralManeger,&GsumireLineScroll,"Gsumire::LineScroll");
SlgFadeFromBlack(0);
g_gsumireSpecialStart=now;actor->step=2;
break;
case 2:
if(frames>=0x4b){
g_gsumirePoleScroll=SlgStartTask(&GeneralManeger,&GsumirePoleScroll,"Gsumire::PoleScroll");
actor->step=3;g_gsumireSpecialStart=now;}
break;
case 3:
g_gsumireAnime->wait=0;actor->step=4;
break;
case 4:
if(frames>=0x25)
actor->step=GsumireStartTask((SlgTask*)&GeneralManeger,&GsumireHane,actor->anime,target,"Gsumire::hane")?5:6;
break;
case 5:break;   /* (the feather moves it on) */
case 6:
SlgRestorePlanes();GsumireEndLineScroll();GsumireEndPoleScroll();func_0046BBA0();
SlgShowDamageMembers((short)g_slgDamageCount);
g_slgFlags|=6;
SlgFreeAnimes(g_gsumireAnime->parts,(int)g_gsumireAnime->partCount);
g_gsumireAnime->partCount=1;
SlgNewAnimes(g_gsumireAnime->parts,actor->anime,1);
SlgStartFxParts(g_gsumireAnime->parts,g_gsumireSpecialEnd,1,actor->facing,g_gsumireAnime,4);
g_gsumireSpecialStart=now;
g_gsumireAnime->wait=0;
SlgSetPlaneAlpha(2,0x40080);
SlgSetPlaneAlpha(0,0x40080);
SlgSetPlaneAlpha(3,0x40080);
actor->step=GsumireStartTask((SlgTask*)&GeneralManeger,&GsumireHinotori,actor->anime,target,"Gsumire::Hinotori")?7:8;
break;
case 7:   /* (the phoenix moves it on) */
g_gsumireSpecialStart=now;
break;
default:
if(frames>0x1e){
SlgFreeAnimes(g_gsumireAnime->parts,(int)g_gsumireAnime->partCount);
SlgFreeAttackFx(g_gsumireAnime);
SlgFadeFromBlack(0);
SlgSetPlaneAlpha(2,0x100);
SlgSetPlaneAlpha(0,0x100);
SlgSetPlaneAlpha(3,0x100);
SlgSetActorState(actor,7);}
break;
}}

/* The strips of plane 4's image 0 (those from 360 down drawn under everything), the poles' picture. */
void GsumireLoadPictures(SlgActor* actor){
int SlgLoadAttackBg(...),GetSurface(...),NewSpriteFromSurface(...),SlgPutSprite(...),SlgClearPlane(...),SlgLoadAttackBgRect(...),SetSpriteAlpha(...),func_0046BC00(...);
extern char D_0053C950;
RECT r;
g_gsumireStripPictures=(int*)::operator new(480);
g_gsumireStrips=(int*)::operator new(480);
memset(g_gsumireStripPictures,0,480);memset(g_gsumireStrips,0,480);
if(SlgLoadAttackBg(actor,0,4)){
int j=0;do{int i=j*4;
int next=i+4;
SetRect(&r,0,i,672,next);
g_gsumireStripPictures[j]=NewSpriteFromSurface(-16,i,GetSurface(4),&r,0);
int z=0; if(i<360) z=511; else z=-1536;
g_gsumireStrips[j]=SlgPutSprite(&D_0053C950,g_gsumireStripPictures[j],0,0,4,0,z,0);
++j;
}while(j<120);
SlgClearPlane(4);
}
g_gsumirePolePicture=0;
if(SlgLoadAttackBgRect(actor,1,12,&r)){
g_gsumirePolePicture=NewSpriteFromSurface(0,0,GetSurface(12),&r,0);
SetSpriteAlpha(g_gsumirePolePicture,128);
}
func_0046BC00();
}

/* The strips wave across (a sine, 8 pixels) until its step is moved on; then freed. */
void GsumireLineScroll(SlgTask* task) {
int GetGameTime(...); int SlgSin(...); int SetSprBufPos(...); int SetRedraw(...); int RemoveSprBufVar(...); int FreeSpriteVar(...); void SlgEndTask(SlgTask*);

int now=GetGameTime(); int start=task->startTime;
int elapsed=now>=start?now-start:now-start;
int frame=elapsed*60/1000;
switch(task->state){
case 0: task->startTime=now; ++task->state; break;
case 1: {int angle=(frame*4)&511; int j; for(j=0;j<120;j++){int v=SlgSin((short)angle)<<3; SetSprBufPos(g_gsumireStrips[j],-(v>>14),0); angle=(angle+16)&511;} SetRedraw(4,1); break;}
case 2: {int j; for(j=0;j<120;j++){RemoveSprBufVar(&g_gsumireStrips[j]);FreeSpriteVar(&g_gsumireStripPictures[j]);}::operator delete(g_gsumireStripPictures);::operator delete(g_gsumireStrips);SlgEndTask(task);break;}
}
}

/* Ends the strips. */
void GsumireEndLineScroll(void)
{
  g_gsumireLineScroll->state = g_gsumireLineScroll->state + 1;
}

/* Four poles scroll up (32 pixels a frame, from 360) until its step is moved on; then freed. */
void GsumirePoleScroll(SlgTask* task) {
int GetGameTime(...); int RemoveSprBufVar(...); int FreeSpriteVar(...); void SlgEndTask(SlgTask*); int SlgPutSprite(...); int SetRedraw(...);
 extern char D_0053C950;
int now=GetGameTime(); int start=task->startTime; int elapsed=now>=start?now-start:now-start; int ticks=elapsed*60/1000;
switch(task->state){
case 0: {task->startTime=now; task->field_10=360; int i; for(i=0;i<4;i++)g_gsumirePoles[i]=0; ++task->state;break;}
case 1:{int y=task->field_10-ticks*32;if(y<0)y=-((-y)%128);int* q=g_gsumirePoles;do{RemoveSprBufVar(q);*q=SlgPutSprite(&D_0053C950,g_gsumirePolePicture,224,y,4,1,-1535,0);++q;y+=128;}while((int)q<(int)&g_gsumirePoles[4]);SetRedraw(4,1);break;}
case 2:{int* q=g_gsumirePoles;do{RemoveSprBufVar(q);FreeSpriteVar(&g_gsumirePolePicture);++q;}while((int)q<(int)&g_gsumirePoles[4]);SlgEndTask(task);break;}
}}

/* Ends the poles. */
void GsumireEndPoleScroll(void)
{
  g_gsumirePoleScroll->state = g_gsumirePoleScroll->state + 1;
}

/* The feather (animations 7, 5, 6): grows across (10 frames) and up (20); turns; rises slowly 30 frames, then fast
   12; 60 frames on, it moves the attack on. */
void GsumireHane(SlgTask* task)
{
  int GetGameTime(...), SlgPlayAnime(int,int,SlgAnime*,int), SlgScaleAnime(int,SlgPoint*);
  int StopAnime(int*), IsAnimeFinished(int), SlgMoveAnime(int,int*);
  void SlgEndTask(SlgTask*);


  int now = GetGameTime();
  int start = task->startTime;
  int elapsed = (now >= start ? now - start : now - start) * 60 / 1000;
  SlgAnime* obj = task->sprite;
  switch (task->state) {
  case 0:
    obj->x = 0;
    obj->y = 0xffe00000;
    obj->flags = 1;
    g_gsumireHaneScale.x = 0x28f;
    g_gsumireHaneScale.y = 0x28f;
    SlgPlayAnime(g_gsumireAnime->images2, 7, obj, 4);
    task->startTime = now;
    ++task->state;
    break;
  case 1:
    g_gsumireHaneScale.x = elapsed * 0x1999 + 0x28f;
    SlgScaleAnime(obj->handle, &g_gsumireHaneScale);
    if (elapsed >= 10) {
      g_gsumireHaneScale.x = 0x10000;
      task->startTime = now;
      ++task->state;
    }
    break;
  case 2:
    g_gsumireHaneScale.y = elapsed * 0xccc + 0x28f;
    SlgScaleAnime(obj->handle, &g_gsumireHaneScale);
    if (elapsed >= 0x14) {
      StopAnime(&obj->handle);
      g_gsumireHaneScale.y = 0x10000;
      task->startTime = now;
      SlgPlayAnime(g_gsumireAnime->images2, 5, obj, 4);
      ++task->state;
    }
    break;
  case 3:
    if (IsAnimeFinished(obj->handle)) {
      StopAnime(&obj->handle);
      obj->flags = 0;
      SlgPlayAnime(g_gsumireAnime->images2, 6, obj, 4);
      g_gsumireHanePos.x = obj->x;
      g_gsumireHanePos.y = obj->y;
      task->startTime = now;
      ++task->state;
    }
    break;
  case 4: {
    obj->y = elapsed * 0x8888 + g_gsumireHanePos.y;
    int *pos = &obj->x;
    SlgMoveAnime(obj->handle, pos);
    if (elapsed >= 0x1e) {
      g_gsumireHanePos.x = pos[0];
      g_gsumireHanePos.y = pos[1];
      task->startTime = now;
      ++task->state;
    }
    break;
  }
  case 5:
    obj->y = g_gsumireHanePos.y - elapsed * 0x280000;
    SlgMoveAnime(obj->handle, &obj->x);
    if (elapsed >= 0xc) {
      task->startTime = now;
      ++task->state;
    }
    break;
  case 6:
    if (elapsed >= 0x3c)
      ++task->state;
    break;
  default:
    ++g_gsumireActor->step;
    StopAnime(&obj->handle);
    SlgEndTask(task);
    break;
  }
}
/* The phoenix (animation 3): flies across from the left, up along angle 42 (SlgCos/650: cosine, sine), to
   beyond the right; turns and swoops back down on the targets, slowing and growing; 20 frames on, the bombs; a fade
   to white; when the bombs are done (the anime's pattern back to 0), it moves the attack on. */
void GsumireHinotori(SlgTask* task){

int SlgSin(...),SlgCos(...),SlgPlayAnime(int,int,SlgAnime*,int),StopAnime(int*),SlgMoveAnime(int,int*),SlgFadeToWhite(...),SlgScaleAnime(int,SlgPoint*);void SlgEndTask(SlgTask*);
SlgAnime* q=task->sprite;
switch(task->state){
case 0:{q->x=0xfe400000;q->y=g_gsumireAnime->parts[0]->y;
int v=(SlgSin(42)*(abs(q->x-g_gsumireAnime->parts[0]->x)>>8))/SlgCos(42);
q->depth=-1090;q->flags=1;q->flip=16;q->y+=v<<8;
SlgPlayAnime(g_gsumireAnime->images2,3,q,4);g_gsumireHinotoriStart.x=q->x;g_gsumireHinotoriStart.y=q->y;task->startTime=task->now;++task->state;return;}
case 1:
q->x=g_gsumireHinotoriStart.x+(((SlgCos(42)*4608)>>6)&~255)*task->frames;
q->y=g_gsumireHinotoriStart.y-(((SlgSin(42)*4608)>>6)&~255)*task->frames;
if(q->x>=0x2400000){*(unsigned short*)&q->flip=*(unsigned short*)&q->flip&0xffef;   /* (unmirrored; unsigned, as the game's code) */StopAnime(&q->handle);SlgPlayAnime(g_gsumireAnime->images2,3,q,4);task->startTime=task->now;++task->state;}
SlgMoveAnime(q->handle,&q->x);return;
case 2:if(task->frames>=2){q->y=g_gsumireAnime->parts[0]->y+0x800000;
int v=(SlgSin(42)*(abs(q->x-g_gsumireAnime->parts[0]->x)>>8))/SlgCos(42);q->y+=v<<8;
g_gsumireHinotoriSpeed=3072;g_gsumireHinotoriScale.x=65536;g_gsumireHinotoriScale.y=65536;g_gsumireHinotoriStart.x=q->x;g_gsumireHinotoriStart.y=q->y;g_gsumireHinotoriStartSpeed=3072;task->startTime=task->now;g_gsumireBombStarted=0;++task->state;}return;
case 3:
if(task->frames>=20&&!g_gsumireBombStarted){g_gsumireAnime->pattern=0;GsumireStartTask(task,GsumireBomb,q,(SlgPoint*)&q->x,"Gsumie::Bomb");g_gsumireBombStarted=1;}
{q->x=g_gsumireHinotoriStart.x;q->y=g_gsumireHinotoriStart.y;g_gsumireHinotoriSpeed=g_gsumireHinotoriStartSpeed;
for(int i=0;i<task->frames;++i){q->x-=SlgCos(42)*g_gsumireHinotoriSpeed>>6;q->y-=SlgSin(42)*g_gsumireHinotoriSpeed>>6;g_gsumireHinotoriSpeed-=16;}
g_gsumireHinotoriScale.x=task->frames*1310+65536;g_gsumireHinotoriScale.y=task->frames*1310+65536;
if(g_gsumireHinotoriSpeed<=1024){SlgFadeToWhite(32);g_gsumireHinotoriStart.x=q->x;g_gsumireHinotoriStart.y=q->y;g_gsumireHinotoriStartSpeed=g_gsumireHinotoriSpeed;g_gsumireHinotoriStartScale.x=g_gsumireHinotoriScale.x;g_gsumireHinotoriStartScale.y=g_gsumireHinotoriScale.y;task->startTime=task->now;++task->state;}
SlgMoveAnime(q->handle,&q->x);SlgScaleAnime(q->handle,&g_gsumireHinotoriScale);return;}
case 4:{q->x=g_gsumireHinotoriStart.x;q->y=g_gsumireHinotoriStart.y;g_gsumireHinotoriSpeed=g_gsumireHinotoriStartSpeed;
for(int i=0;i<task->frames;++i){q->x-=SlgCos(42)*g_gsumireHinotoriSpeed>>6;q->y-=SlgSin(42)*g_gsumireHinotoriSpeed>>6;g_gsumireHinotoriSpeed-=16;}
if(g_gsumireHinotoriSpeed<0)g_gsumireHinotoriSpeed=0;
g_gsumireHinotoriScale.x=g_gsumireHinotoriStartScale.x+task->frames*1310;g_gsumireHinotoriScale.y=g_gsumireHinotoriStartScale.y+task->frames*1310;
SlgMoveAnime(q->handle,&q->x);SlgScaleAnime(q->handle,&g_gsumireHinotoriScale);
if(task->frames>=32){g_gsumireAnime->pattern=1;++task->state;}return;}
case 5:if(!g_gsumireAnime->pattern)++task->state;return;
default:++g_gsumireActor->step;StopAnime(&q->handle);SlgEndTask(task);
}}

/* The bombs on a target (the task's number among them; animation 4): a blast each frame until the phoenix sets the
   anime's pattern (the attack's own here: 1 the blasts stop); then, when the blasts (field_96: those running) are
   done, sets it back to 0. */
void GsumireBomb(SlgTask* task)
{
    void GsumireBlast(SlgTask*);
    void SlgMapPointToScreen(SlgPoint*,int*);
    int SlgPlayAnime(int,int,SlgAnime*,int);
    int StopAnime(int*);
    void SlgEndTask(SlgTask*);
    SlgPoint pos;
    char name[256];
    SlgAnime* edi=task->sprite;

    switch(task->state){
    case 0:
        SlgMapPointToScreen(&pos,&g_slgState.actors[g_slgDamageMembers[task->arg]].x);
        edi->x=pos.x;
        edi->y=pos.y;
        SlgPlayAnime(g_gsumireAnime->images2,4,edi,4);
        g_gsumireAnime->field_96=0;
        g_gsumireBlasts=0;
        task->state++;
        break;
    case 1:
        break;
    default:
        if(g_gsumireAnime->field_96!=0)return;
        g_gsumireAnime->pattern=0;
        StopAnime(&edi->handle);
        SlgEndTask(task);
        return;
    }
    wsprintfA(name,"Gsumire::bomb%d",g_gsumireBlasts);
    GsumireStartTask(task,GsumireBlast,edi,(SlgPoint*)&edi->x,name);
    g_gsumireBlasts++;
    g_gsumireAnime->field_96++;
    if(g_gsumireAnime->pattern==1)task->state++;
}

/* A blast (animation 4) on a random tile of the 11 x 11 around the actor, until its animation is over or the bombs
   stop. */
void GsumireBlast(SlgTask* task){

void SlgMapPointToScreen(SlgPoint*,SlgPoint*);int SlgRand(...),SlgPlayAnime(int,int,SlgAnime*,int),IsAnimeFinished(int),StopAnime(int*);void SlgEndTask(SlgTask*);
SlgAnime* s=task->sprite;
switch(task->state){
case 0:{SlgPoint in,out;
int r=(SlgRand()>>4)%121;
in=*(SlgPoint*)&g_gsumireActor->x;
int a=r%11,b=r/11;
in.x+=(b+a-10)*0x300000;
in.y+=(a-b)*0x180000;
SlgMapPointToScreen(&out,&in);
s->x=(((SlgRand()>>8)&0x3f)-0x20)*0x10000+out.x;
s->y=out.y-((SlgRand()>>8)&0x3f)*0x10000;
short h=((short)(s->y>>16)>>5)+g_gsumireActor->anime->depth;
s->flags=1;
s->depth=h;
SlgPlayAnime(g_gsumireAnime->images2,4,s,4);
++task->state;}
case 1:
if(IsAnimeFinished(s->handle)||g_gsumireAnime->pattern==1)++task->state;
return;
default:
StopAnime(&s->handle);
--g_gsumireAnime->field_96;
SlgEndTask(task);
}}
