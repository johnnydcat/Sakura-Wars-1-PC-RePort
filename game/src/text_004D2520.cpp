/* 13 functions from 0x004D2520 to 0x004D30C0: the simulation's searches over the map, which is isometric (a step is
   to one of the four diagonal neighbours, 48, 24 pixels away). FillDistances fills D_00AF3D00 (the SLG core's
   distances, a short per cell, 255 none) from a cell outwards, a stack of cells in g_cellBuffer; FindPath walks them
   back from the target into an EventWalk; FindFreeCell looks for the nearest free cell, the same buffer a queue.
   StepPath, last, has no data of its own; it moves an actor along the path FindPath found (StepWalk calls it as
   StartWalk calls FindPath), so it is taken to be this object's. One original object: its data is its C's.
   (The searches pass a parameter's own slot as a point to SlgPixelToCell, as the game's code does.) */
#include "common.h"
#include "slg.h"
#include "event.h"


short* g_cellStackTop = 0;        /* the stack's top (in g_cellBuffer): cells, two shorts each */
int g_cellBuffer[1024] = {0};   /* the cells, two shorts each */
short* g_cellQueueHead = 0;        /* the queue's head and tail (in g_cellBuffer): cells, two shorts each */
short* g_cellQueueTail = 0;
int D_00B01EFC = 0;           /* (nothing refers to it by its address) */
short g_searchStop = 0;
int D_00B01F04[12] = {0};   /* (nothing refers to it by its address) */

/* The distances from the cell (x, y in pixels) out to limit (FillDistances). */
void FindDistances(void* cell, int limit) {
    int FillDistances(...);
    g_searchStop = 0;
    FillDistances(cell, limit, 0);
}

void FillDistances(short* p,short limit){
extern short D_00AF3D2C[];
int PushCell(...),PopCell(...),VisitCell(...);
extern short D_00AF3D00[];
void SlgSnapToCell(void*,int,int),SlgPixelToCell(void*,int,int);
short pos[4];
SlgCell& cell=*(SlgCell*)&p;   /* (the cell, two shorts, in the parameter's slot, as the game's) */
g_cellStackTop=(short*)g_cellBuffer;
for(short* col=D_00AF3D00;(int)col<(int)D_00AF3D2C;++col){short* q=col;int n=88;do{*q=255;q+=22;}while(--n);}
SlgSnapToCell(pos,p[0],p[1]);
SlgPixelToCell(&cell,pos[0],pos[1]);
D_00AF3D00[cell.x+cell.y*22]=0;
PushCell(pos);
int max=limit;
do{
PopCell(pos);SlgPixelToCell(&cell,pos[0],pos[1]);
int index=cell.x+cell.y*22;
int distance=D_00AF3D00[index];unsigned tile=(unsigned char)SLG_CELL(index)&31;
if(distance<max&&g_searchStop==0){
VisitCell(distance,*(int*)&pos[0]+48,*(int*)&pos[1]-24,tile);
VisitCell(distance,*(int*)&pos[0]+48,*(int*)&pos[1]+24,tile);
VisitCell(distance,*(int*)&pos[0]-48,*(int*)&pos[1]+24,tile);
VisitCell(distance,*(int*)&pos[0]-48,*(int*)&pos[1]-24,tile);
}
}while(g_cellStackTop!=(short*)g_cellBuffer);
}

void PushCell(unsigned short *p) {
g_cellStackTop[0]=p[0];
g_cellStackTop[1]=p[1];
g_cellStackTop+=2;
}

void PopCell(short* p)
{
 g_cellStackTop -= 2;
 p[0]=g_cellStackTop[0];
 p[1]=g_cellStackTop[1];
}

#pragma optimize("a",off)
void VisitCell(int a,short x,short y,short d){
extern short D_00AF3D00[];
void SlgSnapToCell(void*,int,int);void SlgPixelToCell(void*,int,int);
short oldy=y;short oldx=x;
short point[2],next[2];
SlgSnapToCell(point,oldx,oldy);
SlgPixelToCell(point,point[0],point[1]);
int idx=point[0]+point[1]*22;
short tile=SLG_CELL(idx)&31;
if(d==-1)tile=0;
if(!(SLG_CELL(idx)&0x400)&&tile-d<=1&&D_00AF3D00[idx]>a&&D_00AF3D00[idx]!=a+1){
D_00AF3D00[idx]=a+1;
next[0]=oldx;next[1]=oldy;
PushCell((unsigned short*)next);}
}
#pragma optimize("",on)
/* The path from the cell FillDistances started at to x, y (pixels), along falling distances, a step up of at
   most one height; 0 if x, y is blocked or out of reach. The actor turns to its first step. */
int FindPath(EventWalk* walk,SlgActor* actor,short x,short y){
extern short D_00AF3D00[],g_slgPathSteps;
void SlgSnapToCell(void*,int,int);void SlgPixelToCell(void*,int,int);
int SlgTurnActor(...);
short pos[4];
walk->length=0;
SlgSnapToCell(pos,x,y);
x=walk->targetX=pos[0];
y=walk->targetY=pos[1];
SlgPixelToCell(pos,x,y);
int idx=pos[0]+pos[1]*22;
if(SLG_CELL(idx)&0x400)return 0;
if(D_00AF3D00[idx]==0xff)return 0;
if(D_00AF3D00[idx]==0)return 0;
for(;;){
SlgPixelToCell(pos,x,y);
idx=pos[0]+pos[1]*22;
int tile=(unsigned char)SLG_CELL(idx)&0x1f;
short d=D_00AF3D00[idx];
SlgPixelToCell(pos,x+0x30,y-0x18);
idx=pos[0]+pos[1]*22;
if(d>D_00AF3D00[idx]&&(short)tile-((unsigned char)SLG_CELL(idx)&0x1f)<=1){
walk->path[walk->length]=0;
++walk->length;
x+=0x30;y-=0x18;
if(D_00AF3D00[pos[0]+pos[1]*22]==0)break;
continue;}
SlgPixelToCell(pos,x+0x30,y+0x18);
idx=pos[0]+pos[1]*22;
if(d>D_00AF3D00[idx]&&(short)tile-((unsigned char)SLG_CELL(idx)&0x1f)<=1){
walk->path[walk->length]=1;
++walk->length;
x+=0x30;y+=0x18;
if(D_00AF3D00[pos[0]+pos[1]*22]==0)break;
continue;}
SlgPixelToCell(pos,x-0x30,y+0x18);
idx=pos[0]+pos[1]*22;
if(d>D_00AF3D00[idx]&&(short)tile-((unsigned char)SLG_CELL(idx)&0x1f)<=1){
walk->path[walk->length]=2;
++walk->length;
x-=0x30;y+=0x18;
if(D_00AF3D00[pos[0]+pos[1]*22]==0)break;
continue;}
SlgPixelToCell(pos,x-0x30,y-0x18);
idx=pos[0]+pos[1]*22;
if(d>D_00AF3D00[idx]&&(short)tile-((unsigned char)SLG_CELL(idx)&0x1f)<=1){
walk->path[walk->length]=3;
++walk->length;
x-=0x30;y-=0x18;
if(D_00AF3D00[pos[0]+pos[1]*22]==0)break;}
}
walk->length=walk->length-1;
g_slgPathSteps=walk->length;
actor->facing=((unsigned char)walk->path[walk->length]-2)&3;
((int(*)(void*,int))SlgTurnActor)(actor,(int)(unsigned char)actor->facing);
return 1;}

void ClearCellQueue();
int IsCellFree(short,int);
void VisitFreeCell(int,short);
void SlgSnapToCell(void*,int,int);
void DequeueCell(void*);
int FindFreeCell(short* p,short x,short y){
extern short D_00AF3D00[];void EnqueueCell(void*);
int result=0;ClearCellQueue();
short* col=D_00AF3D00;int i=22;do{short* q=col;int j=88;do{*q=255;q+=22;}while(--j);++col;}while(--i);
SlgSnapToCell(p,x,y);EnqueueCell(p);
while(!result){DequeueCell(p);if(((int (*)(short,short))IsCellFree)(p[0],p[1])){result=1;break;}
((void (*)(short,short))VisitFreeCell)((short)(p[0]+48),(short)(p[1]-24));
((void (*)(short,short))VisitFreeCell)((short)(p[0]+48),(short)(p[1]+24));
((void (*)(short,short))VisitFreeCell)((short)(p[0]-48),(short)(p[1]+24));
((void (*)(short,short))VisitFreeCell)((short)(p[0]-48),(short)(p[1]-24));
if(g_cellQueueTail==g_cellQueueHead||(unsigned)g_cellQueueHead>=(unsigned)&g_cellQueueHead)break;
}
if(!result){p[1]=y;p[0]=x;}return result;
}

void ClearCellQueue(void) {
    g_cellQueueHead = (short*)&g_cellBuffer;
    g_cellQueueTail = (short*)&g_cellBuffer;
}

void EnqueueCell(short *p) {
if ((unsigned)g_cellQueueTail < (unsigned)&g_cellQueueHead) {
g_cellQueueTail[0]=p[0];
g_cellQueueTail[1]=p[1];
g_cellQueueTail+=2;
}
}

void DequeueCell(short *p) {
if ((unsigned)g_cellQueueHead < (unsigned)&g_cellQueueHead) {
*p=g_cellQueueHead[0];
p[1]=g_cellQueueHead[1];
g_cellQueueHead+=2;
}
}

extern short D_00AF3D00[];
void SlgPixelToCell(void*,int,int);
short SlgGetCellActor(void*);
void EnqueueCell(void*);
int IsCellFree(short x,int y){int result=0;SlgCell& cell=*(SlgCell*)&y;   /* (y's slot) */
SlgPixelToCell(&cell,x,(short)y);unsigned int flags=SLG_CELL(cell.x+cell.y*22);if(!(flags&0x400)&&SlgGetCellActor(&cell)==-1&&!(flags&0x80001800))result=1;return result;}

void VisitFreeCell(volatile short x,short y){short pos[2];pos[0]=x;pos[1]=y;if(pos[0]>=0&&pos[0]<0x840&&y>=0&&y<0x1080){SlgCell& cell=*(SlgCell*)&x;   /* (x's slot) */
SlgPixelToCell(&cell,pos[0],y);if(D_00AF3D00[cell.x+cell.y*22]){EnqueueCell(pos);D_00AF3D00[cell.x+cell.y*22]=0;}}}

#pragma optimize("s", off)
/* Walks the actor along the walk's path, a cell at a time (fast: g_slgWalkFast, the anime sped up); 1 once at the
   target. Unit 4 of the Flower Division (Iris) doesn't walk: once its motion is 1 or 10 it is at the target. */
int StepPath(EventWalk* walk,SlgActor* actor,char fast){
int SlgTakeActorOffCell(...),SlgPixelToCell(...),func_00479440(...),GetGameTime(...),SetAnimeSpeed(...),GetAnimeCurrentFrame(...),SlgSetAnimeDepth(...),SlgWalkStep(...),SlgTurnActor(...),SlgGetCellAhead(...),SlgSetActorState(...),SlgPutActorOnCell(...);
extern int g_slgWalkFast,D_00AF34B4;extern short g_slgPathSteps;
short pos[2];
switch(actor->step){
case 0:
SlgTakeActorOffCell(actor);
if(actor->character==4){
if(actor->state!=1&&actor->state!=10)return 0;
actor->step=3;
return 0;
}
SlgPixelToCell(pos,(short)(*&actor->x>>16),(short)(actor->y>>16));
actor->cell=SLG_CELL(pos[0]+pos[1]*22);
func_00479440(actor);
g_slgWalkFast=fast;
if(g_slgWalkFast){
D_00AF34B4=GetGameTime();
SetAnimeSpeed(actor->anime->handle,0x400);
}
if(actor->state!=1&&actor->state!=10)return 0;
actor->moveFrame=GetAnimeCurrentFrame(actor->anime->handle);
actor->moveStart=GetGameTime();
actor->moveFrom[0]=*&actor->x;
actor->moveFrom[1]=actor->y;
actor->moveFrom[2]=actor->lift;
actor->step=actor->step+1;
return 0;
case 1:
SlgSetAnimeDepth(actor->anime,&actor->x);
if(SlgWalkStep(actor))actor->step=actor->step+1;
return 0;
case 2:
if(actor->state==10)return 0;
SlgSetAnimeDepth(actor->anime,&actor->x);
SlgPixelToCell(pos,(short)(*&actor->x>>16),(short)(actor->y>>16));
actor->cell=SLG_CELL(pos[0]+pos[1]*22);
if(!walk->length){actor->step=actor->step+1;return 0;}
{
unsigned short old=(unsigned char)actor->facing;
--walk->length;
g_slgPathSteps=walk->length;
unsigned char dir=((unsigned char)walk->path[walk->length]-2)&3;
actor->facing=dir;
if((unsigned short)(unsigned char)actor->facing!=old)SlgTurnActor(actor,(unsigned char)actor->facing);
}
{
unsigned other=SlgGetCellAhead(actor)&31;
unsigned here=actor->cell&31;
if(here!=other)SlgSetActorState(actor,10);
}
actor->step=1;
actor->moveFrame=GetAnimeCurrentFrame(actor->anime->handle);
actor->moveStart=GetGameTime();
*(__int64*)actor->moveFrom=*(__int64*)&actor->x;
actor->moveFrom[2]=actor->lift;
return 0;
case 3:
if(actor->state==10)return 0;
*&actor->x=walk->targetX<<16;
actor->y=walk->targetY<<16;
SlgPixelToCell(pos,(short)(*&actor->x>>16),(short)(actor->y>>16));
actor->cell=SLG_CELL(pos[0]+pos[1]*22);
actor->height=(actor->cell&0x1f)*0x300000;
SlgSetAnimeDepth(actor->anime,&actor->x);
SlgPutActorOnCell(actor);
return 1;
}
return 0;
}
