/* 79 functions from 0x0040A5C0 to 0x0040C5B0: the sprites (CDdrawSpr: the sprites by id, the list of those in use,
   the sprite buffers that draw them on the planes; its global object's initialiser at 0x40A5C0 first). */
#include "common.h"
#include <ddraw.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "display.h"
#include "sprite.h"
#include "trace.h"

/* The sprites' data, in the order the game has it (.bss from 0x553B70; its .data is its strings): the free ids of
   the sprites (InitSpriteIds), the global object func_0040A5D0 builds, the free ids of the sprite buffers' entries,
   the sprites by id, and the entries (an in-use word, then the entry). */
struct SprBufSlot {
    int used;                   /* +0x00 */
    SprBuf buf;                 /* +0x04 (GetSprBuf) */
};

int g_freeSpriteIds[32768] = {0};       /* a stack, g_freeSpriteIdCount its count */
CDdrawSpr g_ddrawSpr = {0};
unsigned g_freeSpriteIdCount = 0;
int g_freeSprBufIds[1024] = {0};        /* a stack, g_freeSprBufIdCount its count */
DdrawSprite *g_spritesById[32768] = {0};
SprBufSlot g_sprBufSlots[1024] = {0};
unsigned g_freeSprBufIdCount = 0;
int D_005C5B84[2] = {0};   /* (nothing refers to it by its address) */

/* The runtime calls func_0040A5C0 at startup: the initialiser of the sprites' global object (func_0040A5D0 builds
   it, func_0040A610 registers its destructor with atexit). As for the debug menu's (text_0040D410), the compiler's
   four functions are written out as functions and their entry in the initialisers' list too. */
void func_0040A5C0();
#pragma data_seg(".CRT$XCU")
void (*D_0052900C)() = func_0040A5C0;
#pragma data_seg()
void FreeSprBuf(int id);

void func_0040A620(void);

void func_0040A5D0();
void func_0040A610();
void func_0040A5C0() { func_0040A5D0(); func_0040A610(); }

/* The global object's constructor: every DDBLTFX of the pool free. (The loop counts bytes from the object's start:
   the original was the inlined constructor with a constant `this`; spelt so, it is steering.) */
void func_0040A5D0() { char* p=g_ddrawSpr.bltFx[0]; int i=OFFSET_OF(CDdrawSpr,freeBltFx); do { *(char**)((char*)&g_ddrawSpr+i)=p; i+=4; p+=100; } while(i<(int)OFFSET_OF(CDdrawSpr,freeBltFxTop)); g_ddrawSpr.freeBltFxTop=(void**)&g_ddrawSpr.freeBltFxTop; g_ddrawSpr.sprites=0; g_ddrawSpr.buffers=0; }

void func_0040A610(void) { atexit((void (__cdecl*)(void))func_0040A620); }

int FreeAllSprites();
int FreeSprBuffers();
/* The global object's destructor. */
void func_0040A620() { FreeAllSprites(); FreeSprBuffers(); }

/* (The loops end at the next global's address, with the game's signed comparison of the addresses.) */
void InitSpriteIds() { int i=0; int *p=g_freeSpriteIds; do { *p=i; ++p; ++i; } while((int)p<(int)&g_ddrawSpr); g_freeSpriteIdCount=0x8000; }

/* A new sprite: its id (0: none free). */
int NewSprite(int x,int y,int width,int height,int alpha,RECT* bounds,int video) { int i=0; if(g_freeSpriteIdCount) { --g_freeSpriteIdCount; i=g_freeSpriteIds[g_freeSpriteIdCount]; g_spritesById[i]=new DdrawSprite(x,y,width,height,alpha,bounds,video); i++; } return i; }

void DeleteSprite(unsigned id) { --id; if(id<32768) {DdrawSprite* p=g_spritesById[id]; if(p) {p->~DdrawSprite(); ::operator delete((void*)p); g_spritesById[id]=0; g_freeSpriteIds[g_freeSpriteIdCount++]=id;} } }

DdrawSprite* GetTexture(unsigned id) {--id;if(id<32768)return g_spritesById[id];return 0;}

DdrawSprite::DdrawSprite(int x_,int y_,int width_,int height_,int alpha_,RECT* bounds_,int video) { x=x_;y=y_;alpha=alpha_;width=width_;height=height_; bounds=*bounds_; if(video)surface=NewVideoSurface(width_,height_); else surface=NewSystemSurface(width_,height_); uses=0;next=0;}

void InitSprBufIds(){int i=0;int*p=g_freeSprBufIds;do{*p=i;++p;++i;}while((int)p<(int)g_spritesById);g_freeSprBufIdCount=1024;}

int NewSprBufId() { int result=0; if(g_freeSprBufIdCount) {int i=g_freeSprBufIds[g_freeSprBufIdCount-1]; --g_freeSprBufIdCount; g_sprBufSlots[i].used=1; result=i+1;} return result;}

DdrawSprite::~DdrawSprite(){FreeSurface(surface);if(uses>0)DebugBreak();}

void FreeSprBufId(int id)
{
  unsigned i = id - 1;
  if (i < 0x400 && g_sprBufSlots[i].used != 0) {
    g_sprBufSlots[i].used = 0;
    g_freeSprBufIds[g_freeSprBufIdCount] = i;
    g_freeSprBufIdCount = g_freeSprBufIdCount + 1;
  }
}

/* The entry of an id; 0 if it isn't in use. */
SprBuf* GetSprBuf(unsigned id) { --id; if(id<1024) {if(g_sprBufSlots[id].used)return &g_sprBufSlots[id].buf;} return 0;}

SprBuffer::SprBuffer(int plane_,IDirectDrawSurface* surface_) {plane=plane_;surface=surface_;next=0;count=0; SprBufNode** p=ends; int n=2048; do {*p=new SprBufNode; SprBufNode* q=new SprBufNode; *(SprBufNode* volatile*)(p+2048)=q; SprBufNode* first=*p; ++p; --n; first->next=q; q->prev=first;}while(n);}

/* func_0040A960 is SprBuffer's deleting destructor, which the compiler makes. */

/* Adds the entry at the end of its priority's list. */
void SprBuffer::AddEntry(int id,int priority) {
 /* PORT: a buffer has 2,048 priorities, and the game sometimes asks for one past the last (a battle's sprite at
    depth 512 or more: Sumire's special puts its background at her depth + 10). The original then took whatever
    lay after the buffer in the heap for a list's end, and got away with it; here such a sprite goes in the last
    list (the first for one below 0). */
 if((unsigned)priority>2047){int DebugTrace2(...);DebugTrace2("SprBuffer::AddEntry: priority %d is out of range (entry %d)\n",priority,id);priority=priority<0?0:2047;}
 SprBufNode* n=new SprBufNode;
 n->id=id;
 SprBufNode* t=ends[2048+priority]->prev;
 n->prev=t;
 t->next=n;
 ends[2048+priority]->prev=n;
 n->next=ends[2048+priority];
 ++count;
}

int SprBuffer::RemoveEntry(int id) {
 int i=0;
 SprBufNode** p=ends;
 for(;i<0x800;i++,p++) {
  SprBufNode* n=(*p)->next;
  while(n) {
   if(n->id==id) {
    n->prev->next=n->next;
    n->next->prev=n->prev;
    ::operator delete((void*)n);
    return 1;
   }
   n=n->next;
  }
 }
 return 0;
}

/* Frees every entry (FreeSprBuf) and its node. */
void SprBuffer::FreeEntries() {
 int i;
 for(i=0;i<0x800;i++) {
  SprBufNode* n=ends[i]->next;
  if(n!=ends[2048+i]) {
   do {
    SprBufNode* next=n->next;
    FreeSprBuf(n->id);
    ::operator delete((void*)n);
    n=next;
   } while(n!=ends[2048+i]);
  }
 }
}

SprBuffer::~SprBuffer() { SprBufNode** p=ends+2048; int n=2048; do {::operator delete((void*)p[-2048]);::operator delete((void*)(*p));++p;--n;}while(n);}

int LinkSprite(DdrawSprite* sprite)
{
  sprite->next = g_ddrawSpr.sprites;
  g_ddrawSpr.sprites = sprite;
  sprite->uses = sprite->uses + 1;
  return 1;
}

int UnlinkSprite(DdrawSprite* sprite) { DdrawSprite** link=&g_ddrawSpr.sprites; DdrawSprite* e=*link; for(;;) { if(!e)return 0; if(e==sprite)break; link=&e->next; e=*link; } *link=sprite->next; sprite->next=0; --sprite->uses; return 1; }

/* Copies a sprite's position, size, alpha and bounds (its first 9 ints). (The parameters walk the sprites as ints:
   the game's code moves them; DdrawSprite* parameters copied to int* locals compile otherwise.) */
void CopySpriteGeometry(int* a,int* b) { *b=*a; b+=5; a+=5; b[-4]=a[-4];b[-3]=a[-3];b[-2]=a[-2];b[-1]=a[-1];b[0]=a[0];b[1]=a[1];b[2]=a[2];b[3]=a[3]; }

int FreeSprite(DdrawSprite* p) {
 if(UnlinkSprite(p)) {
  if(p) {
   p->~DdrawSprite();
   ::operator delete((void*)p);
  }
  return 1;
 }
 return 0;
}

/* The debug output of the sprites in use: their surfaces' memory, and 21 of them from the first'th. */
int DumpSprites(int first)
{
  DdrawSprite *p;
  int total = 0;
  unsigned systemBytes = 0;
  unsigned stats[3]; stats[2]=0; stats[0]=0; stats[1]=0;   /* system surfaces, video surfaces, video bytes */
  DebugTrace0("CDdrawSpr::Enum Sprite List\n");
  if (g_ddrawSpr.sprites) {
  for (p = g_ddrawSpr.sprites; p != 0; total++, p = p->next) {
    if (IsVideoSurface(p->surface) != 0) {
      stats[2] += GetSurfaceBytes(p->surface);
      stats[1]++;
    } else {
      systemBytes += GetSurfaceBytes(p->surface);
      stats[0]++;
    }
  }
  }
  p = g_ddrawSpr.sprites;
  if (first < total) {
    int i;
    for (i = 0; i < first; i++) p = p->next;
    int n = 0;
    do {
      if (!p) break;
      DebugTrace3("\tNo:%03d X:%03d Y:%03d ", i, p->x, p->y);
      DebugTrace3("W:%4d H:%4d A:%3d ", p->width, p->height, p->alpha);
      if (IsVideoSurface(p->surface) != 0)
        DebugTrace1("Surface:%08x=VRAM   \n", p->surface);
      else
        DebugTrace1("Surface:%08x=SYSTEM \n", p->surface);
      p = p->next;
      i++;
      n++;
    } while (n <= 0x14 && p);
  }
  DebugTrace4("CDdrawSpr::Use Surface Memory: (V:%d, %dKbytes) (S:%d, %dKbytes).\n", stats[1], stats[2] >> 10, stats[0], systemBytes >> 10);
  DebugTrace0("CDdrawSpr::Enum Sprite List End.\n");
  return 1;
}

/* A new sprite (in use) of the part src of surface, at x, y: its id. */
int NewSpriteFromSurface(int x,int y,IDirectDrawSurface* surface,RECT* src,int video) {
RECT bounds, dest;
int width=src->right-src->left;
int height=src->bottom-src->top;
bounds.left=x;bounds.top=y;bounds.right=width+x;bounds.bottom=height+y;
int result=NewSprite(x,y,width,height,256,&bounds,video);
if(result) {
DdrawSprite* p=GetTexture(result);
SetRect(&dest,0,0,width,height);
BltSurfaces(surface,*src,p->surface,dest,0);
LinkSprite(p);
}
return result;
}

/* Frees the sprite whose id *id holds, and clears it. */
int FreeSpriteVar(int *id)
{
  int sprite = *id;
  *id = 0;
  if (sprite != 0) {
    return FreeSprite(GetTexture(sprite));
  }
  return 0;
}

int FreeAllSprites() { while(g_ddrawSpr.sprites) FreeSprite(g_ddrawSpr.sprites); return 1; }

void DrawSpriteOn(int id,int x,int y,int surface,int colorKey) {DrawSprite(id,x,y,GetSurface(surface),colorKey);}

void DrawSprite(int id, int x, int y, IDirectDrawSurface* dst, int colorKey) {
    DrawSpriteScaled(id, x, y, dst, colorKey, 65536, 65536);
}

void DrawSpriteScaled(int id, int x, int y, IDirectDrawSurface* dst, int colorKey, int scaleX, int scaleY) {
    DrawSpriteEx(id, x, y, dst, colorKey, 0, 0, scaleX, scaleY, 0, 0, 0, 0, 256);
}

/* Draws a sprite (by its id) on surface dst at x, y: scaled (scaleX, scaleY, 16.16) about its origin, turned
 * (rotation) or keystoned (zoom4), mirrored (bltFlags, bltFx), blended by alpha (256: the sprite's own). */
int DrawSpriteEx(int id,int x,int y,IDirectDrawSurface* dst,int colorKey,int bltFlags,_DDBLTFX* bltFx,int scaleX,int scaleY,int rotation,int* zoom4,int originX,int originY,int alpha){
RECT src,dest,work; int xl,xr,yl,yr,w,h,px,py,result; IDirectDrawSurface* tmp;
DdrawSprite* p=GetTexture(id);
if(!p)goto fail;
SetRect(&src,0,0,p->width,p->height);
px=p->bounds.left;py=p->bounds.top;
xl=(-65535-(int)scaleX*(int)originX)/65536;
xr=((p->bounds.right-px-(int)originX)*(int)scaleX+65535)/65536;
yl=(-65535-(int)scaleY*(int)originY)/65536;
yr=((p->bounds.bottom-py-(int)originY)*(int)scaleY+65535)/65536;
SetRect(&dest,xl+px+x,yl+py+y,xr+px+x,yr+py+y);
if(dest.left==dest.right||dest.top==dest.bottom)goto success;
if(alpha==256){
alpha=p->alpha;
if(alpha==256){
if(!rotation&&!zoom4)result=BltSurfacesEx(p->surface,src,dst,dest,colorKey,bltFlags,bltFx);
else result=BltRotated(p->surface,&src,dst,&dest,colorKey,bltFlags,bltFx,rotation,zoom4,xl,xr,yl,yr);
goto check;
}}
w=dest.right-dest.left;h=dest.bottom-dest.top;
if(!src.left&&!src.top&&src.right==w&&src.bottom==h&&!bltFlags){
result=BlendSurfaces(p->surface,src,dst,dest,colorKey,alpha);
goto check;
}
/* scaled or mirrored and blended: blitted to a work surface first */
SetRect(&work,0,0,w,h);
if(w<=640&&h<=480){
tmp=GetSurface(SURFACE_WORK);
if(!BltSurfacesEx(p->surface,src,tmp,work,0,bltFlags,bltFx))return 0;
if(BlendSurfaces(tmp,work,dst,dest,colorKey,alpha))goto success;
return 0;
}
tmp=NewSystemSurface(w,h);
result=BltSurfacesEx(p->surface,src,tmp,work,0,bltFlags,bltFx);
if(result)result=BlendSurfaces(tmp,work,dst,dest,colorKey,alpha);
FreeSurface(tmp);
if(result)goto success;
return 0;
check:
if(result)goto success;
fail:return 0;
success:return 1;
}

/* Clears (to the colour key, or black) the part of surface number `surface` the sprite would cover at x, y. */
int ClearSpriteArea(int id,int x,int y,int surface,int colorKey) { DdrawSprite* p=GetTexture(id); if(!p)return 0; RECT r; SetRect(&r,p->x+x,p->y+y,p->width+p->x+x,p->height+p->y+y); return ClearSurfaceRect(surface,r,colorKey)!=0; }

/* Blits the part srcRect of surface number src into the sprite's surface at dstRect. */
int BltToSprite(int id,RECT srcRect,RECT dstRect,int src,int colorKey) { DdrawSprite* p=GetTexture(id); if(!p)return 0; return BltFromSurfaceId(src,srcRect,p->surface,dstRect,colorKey)!=0; }

/* The sprite's bounds: its size at x, y. */
int MoveSpriteBounds(int id,int x,int y) { DdrawSprite* p=GetTexture(id); if(!p)return 0; p->bounds.left=x;p->bounds.top=y;p->bounds.right=p->width+x;p->bounds.bottom=p->height+y;return 1; }

/* The sprite's bounds: x and y percent of its size, centred (0: one pixel; the vertical one then at 1.5 times its
   height, not from its y: as the game has it). */
int ShrinkSpriteBounds(int id,int x,int y) { DdrawSprite* p=GetTexture(id); if(!p)return 0; unsigned n; if(x<0)x=0; if(x==0) { p->bounds.left=p->x+((unsigned)p->width>>1); p->bounds.right=p->bounds.left+1; } else { n=(unsigned)(p->width*x)/100; p->bounds.left=(int)(p->width-n)/2+p->x;p->bounds.right=p->bounds.left+n; } int v; if(y<0)y=0; if(y==0) { v=p->height; n=(unsigned)v>>1; v+=n;p->bounds.top=v;p->bounds.bottom=v+1; }else { n=(unsigned)(p->height*y)/100;v=(int)(p->height-n)/2+p->y;p->bounds.top=v;v+=n;p->bounds.bottom=v; }return 1; }

/* The sprite's bounds as it looks turned by angleX, angleY degrees (0..90) about its axes: cos of each, in percent. */
int TiltSpriteBounds(int id,unsigned angleX,unsigned angleY) { GetTexture(id); if((int)angleY<0)angleY=0;else if(angleY>90)angleY=90; int a=(int)(cos((double)angleY*0.017453292519943295)*100.0);if((int)angleX<0)angleX=0;else if(angleX>90)angleX=90;int b=(int)(cos((double)angleX*0.017453292519943295)*100.0);return ShrinkSpriteBounds(id,a,b); }

int ResetSpriteBounds(int id) { DdrawSprite* p=GetTexture(id); if(!p)return 0; p->bounds.left=p->x;p->bounds.top=p->y;p->bounds.right=p->width+p->x;p->bounds.bottom=p->height+p->y;return 1; }

/* Copies sprite srcId into dstId if it has the same size, else into a new sprite: the copy's id. */
int CopySprite(int srcId, int dstId)
{
  RECT dest;
  DdrawSprite *p = GetTexture(srcId);
  DdrawSprite *q = GetTexture(dstId);
  if (!p) return 0;
  if (q && q->width == p->width && q->height == p->height) {
    CopySpriteGeometry(&p->x, &q->x);
    SetRect(&dest, 0, 0, p->width, p->height);
    BltSurfaces(p->surface, dest, q->surface, dest, 0);
  } else {
    dstId = NewSprite(p->x, p->y, p->width, p->height, p->alpha, &p->bounds, 0);
    q = GetTexture(dstId);
    if (dstId) {
      SetRect(&dest, 0, 0, p->width, p->height);
      BltSurfaces(p->surface, dest, q->surface, dest, 0);
      LinkSprite(q);
    }
  }
  return dstId;
}

int IsSpriteLinked(int id){DdrawSprite* p=GetTexture(id);DdrawSprite* q=g_ddrawSpr.sprites;while(q){if(q==p)return 1;q=q->next;}return 0;}

void SetSpriteAlpha(int id,int alpha){DdrawSprite* p=GetTexture(id);if(p)p->alpha=alpha;}

IDirectDrawSurface* GetSpriteSurface(int id)
{
  DdrawSprite* p = GetTexture(id);
  if (p == 0) {
    return 0;
  }
  return p->surface;
}

void GetSpriteSize(int id,int* width,int* height){DdrawSprite* p=GetTexture(id);int w=0,h=0;if(p){w=p->width;h=p->height;}if(width)*width=w;if(height)*height=h;}

/* The sprite buffer of a plane, or (plane 0) of a surface. */
SprBuffer* FindSprBuffer(int plane,IDirectDrawSurface* surface){SprBuffer* p=g_ddrawSpr.buffers;if(plane){while(p){if(p->plane==plane)return p;p=p->next;}}else{while(p){if(p->surface==surface)return p;p=p->next;}}return 0;}

int UnlinkSprBuffer(SprBuffer* buffer) { SprBuffer** link=&g_ddrawSpr.buffers; SprBuffer* p=*link; while(p) { if(p==buffer) { *link=buffer->next; buffer->next=0; return 1; } link=&p->next;p=*link; }return 0; }

/* Adds the entry to the plane's (or surface's) buffer, made if there is none. */
void AddToSprBuffer(int id,int plane,IDirectDrawSurface* surface,int priority) { SprBuffer* p=FindSprBuffer(plane,surface);if(!p){p=new SprBuffer(plane,surface);p->next=g_ddrawSpr.buffers;g_ddrawSpr.buffers=p;}p->AddEntry(id,priority);}

/* Takes the entry out of its buffer (1: it has one). */
int RemoveFromSprBuffer(int id) { SprBuf* p=GetSprBuf(id);if(p){SprBuffer* q=FindSprBuffer(p->plane,p->surface);if(q){q->RemoveEntry(id);return 1;}}return 0;}

_DDBLTFX* AllocBltFx() { if(g_ddrawSpr.freeBltFxTop==g_ddrawSpr.freeBltFx)return 0; return (_DDBLTFX*)*--g_ddrawSpr.freeBltFxTop; }

void FreeBltFx(_DDBLTFX* fx) { *g_ddrawSpr.freeBltFxTop=fx; ++g_ddrawSpr.freeBltFxTop; }

/* A sprite entry's fields. Flags 16 and 32 mirror it left to right and top to bottom. */
static inline void InitSprBufSprite(int id,const char* name,int sprite,int x,int y,int plane,IDirectDrawSurface* surface,int colorKey,int priority,int flags)
{
SprBuf* p=GetSprBuf(id);
p->name=name;p->plane=plane;p->surface=surface;p->priority=priority;p->type=0;p->spr.sprite=sprite;p->spr.x=x;p->spr.y=y;p->spr.colorKey=colorKey;p->spr.rotation=0;p->spr.scaleX=65536;p->spr.scaleY=65536;p->spr.originX=0;p->spr.originY=0;p->spr.zoom4=0;p->spr.alpha=256;
if(!flags){p->spr.bltFlags=0;p->spr.bltFx=0;return;}
DDBLTFX* fx=(DDBLTFX*)AllocBltFx();p->spr.bltFx=fx;fx->dwSize=100;p->spr.bltFx->dwDDFX=0;p->spr.bltFlags=0;
if(flags&16){p->spr.bltFlags=DDBLT_DDFX;p->spr.bltFx->dwDDFX|=DDBLTFX_MIRRORLEFTRIGHT;}
if(flags&32){p->spr.bltFlags|=DDBLT_DDFX;p->spr.bltFx->dwDDFX|=DDBLTFX_MIRRORUPDOWN;}
}

/* A new sprite entry: its id (0: none free). */
int NewSprBufSprite(const char* name,int sprite,int x,int y,int plane,IDirectDrawSurface* surface,int colorKey,int priority,int flags) {
int id;if(priority>=2048)goto high;
if(priority<0){DebugTrace1("SprBufferPriority (%d) is illegal (<0)!\n",priority);priority=2047;}
allocate:
id=NewSprBufId();if(!id)return 0;
/* (the error for a high priority after the allocation: the game's order of the blocks) */
if(0){high:DebugTrace2("SprBufferPriority (%d) is illegal (>=%d)!\n",priority,2048);priority=0;goto allocate;}
InitSprBufSprite(id,name,sprite,x,y,plane,surface,colorKey,priority,flags);
return id;
}

/* A new polygon entry: its id (0: none free). */
int NewSprBufPoly(const char* name,int plane,IDirectDrawSurface* surface,int priority) {
int id;if(priority>=2048)goto high;
if(priority<0){DebugTrace1("SprBufferPriority (%d) is illegal (<0)!\n",priority);priority=2047;}
allocate:
id=NewSprBufId();if(!id)return 0;if(0){high:DebugTrace2("SprBufferPriority (%d) is illegal (>=%d)!\n",priority,2048);priority=0;goto allocate;} SprBuf* p=GetSprBuf(id);p->name=name;p->plane=plane;p->surface=surface;p->priority=priority;p->type=1;
p->poly.x=0;p->poly.y=0;p->poly.points[0].x=0;p->poly.points[0].y=0;p->poly.points[1].x=0;p->poly.points[1].y=0;p->poly.points[2].x=0;p->poly.points[2].y=0;p->poly.points[3].x=0;p->poly.points[3].y=0;p->poly.color=0;p->poly.angles[0]=0;p->poly.angles[1]=0;p->poly.angles[2]=0;p->poly.scaleX=65536;p->poly.scaleY=65536;return id;}

/* Frees an entry (its zoom4 and its DDBLTFX too). */
void FreeSprBuf(int id) {
 SprBuf* p=GetSprBuf(id);
 if(p) {
  if(p->type==0) {
   if(p->spr.zoom4) { ::operator delete((void*)p->spr.zoom4); p->spr.zoom4=0; }
   if(p->spr.bltFx) { FreeBltFx(p->spr.bltFx); p->spr.bltFx=0; }
  }
  FreeSprBufId(id);
 }
}

/* Frees every buffer's entries, and the buffers of planes. */
int FreeSprBuffers() {
 SprBuffer* p=g_ddrawSpr.buffers;
 if(p) {
  do {
   int plane=p->plane;
   SprBuffer* next=p->next;
   p->FreeEntries();
   if(plane && UnlinkSprBuffer(p)) delete p;
   p=next;
  } while(p);
 }
 return 1;
}

int PutSpriteOnSurface(const char* name,int sprite,int x,int y,IDirectDrawSurface* surface,int colorKey,int priority,int flags) {
 return PutSpriteEx(name,sprite,x,y,GetSurfaceId(surface),surface,colorKey,priority,flags);
}

/* Shows a sprite on a plane: the entry's id. */
int PutSprite(const char* name, int sprite, int x, int y, int plane, int colorKey, int priority, int flags) {
    return PutSpriteEx(name, sprite, x, y, plane, 0, colorKey, priority, flags);
}

int PutSpriteEx(const char* name,int sprite,int x,int y,int plane,IDirectDrawSurface* surface,int colorKey,int priority,int flags) {
 int r=NewSprBufSprite(name,sprite,x,y,plane,surface,colorKey,priority,flags);
 if(r) AddToSprBuffer(r,plane,surface,priority);
 return r;
}

int PutPoly(const char* name, int plane, int priority)
{
  int id = NewSprBufPoly(name,plane,0,priority);
  if (id != 0) {
    AddToSprBuffer(id,plane,0,priority);
  }
  return id;
}

/* Removes the entry whose id *id holds and frees it, and clears *id. */
int RemoveSprBufVar(int *id)
{
  int entry = *id;
  *id = 0;
  if (entry != 0) {
    if (RemoveFromSprBuffer(entry) != 0) {
      FreeSprBuf(entry);
      return 1;
    }
  }
  return 0;
}

/* The same, freeing it only if it was in its buffer's lists. */
int RemoveSprBufVarChecked(int* id) {int entry=*id;*id=0;if(entry){SprBuf* p=GetSprBuf(entry);if(p){SprBuffer* q=FindSprBuffer(p->plane,p->surface);if(q && q->RemoveEntry(entry)){FreeSprBuf(entry);return 1;}}}return 0;}

/* Moves the entry to the end of its priority's list (drawn after the others there). */
int RaiseSprBuf(int id) {if(RemoveFromSprBuffer(id)){SprBuf* p=GetSprBuf(id);if(p){AddToSprBuffer(id,p->plane,p->surface,p->priority);return 1;}}return 0;}

void SetSprBufPos(int id,int x,int y) {SprBuf* p=GetSprBuf(id);if(p)switch(p->type){case 0:p->spr.x=x;p->spr.y=y;break;case 1:p->poly.x=x;p->poly.y=y;break;}}

void SetSprBufOrigin(int id, int x, int y)
{
  SprBuf* p = GetSprBuf(id);
  if (p != 0 && p->type == 0) {
    p->spr.originX = x;
    p->spr.originY = y;
  }
}

void SetSprBufPriority(int id,int priority){SprBuf* p=GetSprBuf(id);if(p){p->priority=priority;RaiseSprBuf(id);}}

/* 16.16; negative is 0. */
void SetSprBufScale(int id,int x,int y){SprBuf* p=GetSprBuf(id);if(p){if(x<0)x=0;if(y<0)y=0;switch(p->type){case 0:p->spr.scaleX=x;p->spr.scaleY=y;break;case 1:p->poly.scaleX=x;p->poly.scaleY=y;break;}}}

void SetSprBufRotation(int id, int rotation)
{
  SprBuf* p = GetSprBuf(id);
  if (p != 0 && p->type == 0) {
    p->spr.rotation = rotation;
  }
}

/* Copies the 4 scales (16 bytes, passed as a RECT) into the entry's own. */
void SetSprBufZoom4(int id,RECT* zoom4){SprBuf* p=GetSprBuf(id);if(p && zoom4 && !p->type){if(!p->spr.zoom4)p->spr.zoom4=(int*)::operator new(16);*(RECT*)p->spr.zoom4=*zoom4;}}

void SetSprBufAlpha(int id,int alpha){SprBuf* p=GetSprBuf(id);if(p && !p->type)p->spr.alpha=alpha;}

void GetSprBufPos(int id,int* x,int* y){SprBuf* p=GetSprBuf(id);if(p && !p->type){*x=p->spr.x;*y=p->spr.y;}}

void SetSprBufPosPt(int id,POINT* xy){SprBuf* p=GetSprBuf(id);if(p)switch(p->type){case 0:p->spr.x=xy->x;p->spr.y=xy->y;break;case 1:p->poly.x=xy->x;p->poly.y=xy->y;break;}}

void SetPolyPoint(int id,int index,POINT* xy){SprBuf* p=GetSprBuf(id);if(p)switch(p->type){case 1:p->poly.points[index].x=xy->x;p->poly.points[index].y=xy->y;break;}}

void SetPolyAngle(int id,int index,int value){SprBuf* p=GetSprBuf(id);if(p){switch(p->type){case 1:p->poly.angles[index]=value;break;}}}

void SetPolyDepth(int id,int value){SprBuf* p=GetSprBuf(id);if(p){switch(p->type){case 1:p->poly.depth=value;break;}}}

void SetPolyColor(int id,int color){SprBuf* p=GetSprBuf(id);if(p){switch(p->type){case 1:p->poly.color=ColorToPixel(SURFACE_BACK,color);break;}}}

/* The debug output of the sprite buffers: 21 entries from the first'th. */
int DumpSprBuffers(int first){
int total=0,printed=0;
DebugTrace0("CDdrawSpr::Enum Sprite Buffer\n");
for(SprBuffer* buffer=g_ddrawSpr.buffers;buffer;buffer=buffer->next){
if(!buffer->plane)DebugTrace1("  lpDDS:%.08x\n",buffer->surface);else DebugTrace1("  Surface:%.02x\n",buffer->plane);
int i=0; SprBufNode** head=buffer->ends;
for(;i<2048;++i,++head){
SprBufNode* node=(*head)->next;
while(node->next){
SprBuf* obj=GetSprBuf(node->id);
if(total>=first && printed<=20){
DebugTrace2("    No:%3d Pr:%2d",total,i);
switch(obj->type){
case 1:
DebugTrace0(" Poly:");
DebugTrace2(" XY(%4d,%4d)",obj->poly.x,obj->poly.y);
DebugTrace1(" Color:%04x\n",obj->poly.color);
DebugTrace4("\tA(%4d,%4d) B(%4d,%4d)",obj->poly.points[0].x,obj->poly.points[0].y,obj->poly.points[1].x,obj->poly.points[1].y);
DebugTrace4(" C(%4d,%4d) D(%4d,%4d)",obj->poly.points[2].x,obj->poly.points[2].y,obj->poly.points[3].x,obj->poly.points[3].y);
break;
case 0:{
DdrawSprite* sprite=GetTexture(obj->spr.sprite);
DebugTrace2(" Spr:(W:%4d,H:%4d)",sprite->width,sprite->height);
DebugTrace2(" XY(%4d,%4d)",obj->spr.x,obj->spr.y);
if(obj->spr.alpha!=256)DebugTrace1(" A:%05xh",obj->spr.alpha);
if(obj->spr.scaleX!=65536||obj->spr.scaleY!=65536)DebugTrace4(" Zoom(%d.%1d,%d.%1d)",obj->spr.scaleX/65536,obj->spr.scaleX%65536/6553,obj->spr.scaleY/65536,obj->spr.scaleY%65536/6553);
if(obj->spr.zoom4)DebugTrace0(" Now Zoom4");
if(obj->spr.rotation)DebugTrace1(" RotZ%4d\201\213",(int)(obj->spr.rotation*180*0.0012433979929054324));
if(obj->spr.bltFlags)DebugTrace1(" Rev%02x",obj->spr.bltFlags);
break;
}}
DebugTrace0("\n");++printed;
}
node=node->next;++total;
}
}
}
DebugTrace0("CDdrawSpr::Enum Sprite Buffer End.\n");return 1;
}

void DrawSprBufferOnBack(SprBuffer* buffer,int x,int y){DrawSprBuffer(buffer,x,y,GetSurface(SURFACE_BACK));}

/* Draws a buffer's entries on dst, offset by x, y: the highest priority first; an entry without a name is freed
   after. */
void DrawSprBuffer(SprBuffer* buffer,int x,int y,IDirectDrawSurface* dst) {
int count=buffer->count;SprBufNode** head;int index=2047;head=&buffer->ends[2047];
do {SprBufNode* node=(*head)->next;while(node->next) {int id=node->id;SprBufNode* next=node->next;SprBuf* obj=GetSprBuf(id);
if(!obj)buffer->RemoveEntry(id);
else {switch(obj->type) {case 0: if(!GetTexture(obj->spr.sprite))buffer->RemoveEntry(id);else DrawSpriteEx(obj->spr.sprite,obj->spr.x+x,obj->spr.y+y,dst,obj->spr.colorKey,obj->spr.bltFlags,obj->spr.bltFx,obj->spr.scaleX,obj->spr.scaleY,obj->spr.rotation,obj->spr.zoom4,obj->spr.originX,obj->spr.originY,obj->spr.alpha);break;
case 1:DrawPoly(dst,&obj->poly);break;}
if(!obj->name&&RemoveFromSprBuffer(id))FreeSprBuf(id);}
--count;node=next;}if(!count)break;--index;--head;}while(index>=0);
}

#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void DrawPlaneSpritesOnBack(int plane)
{
  DrawPlaneSprites(plane,GetSurface(SURFACE_BACK));
}
#pragma optimize("", on)

/* Draws the plane's buffer on dst, where the plane is. */
int DrawPlaneSprites(int plane,IDirectDrawSurface* dst){IDirectDrawSurface* p=GetSurface(plane);if(!p)return 0;SprBuffer* buffer=FindSprBuffer(plane,p);if(buffer){Plane* q=GetPlane(plane);if(q){DrawSprBuffer(buffer,q->x,q->y,dst);return 1;}DrawSprBuffer(buffer,0,0,dst);}return 1;}

/* Draws the buffer of the sprite's surface on the back buffer, at the sprite's bounds. */
int DrawSpriteSprBuffer(int id)
{
  DdrawSprite* p = GetTexture(id);
  if (p->surface == 0) {
    return 0;
  }
  SprBuffer* buffer = FindSprBuffer(0,p->surface);
  if (buffer != 0) {
    DrawSprBufferOnBack(buffer,p->bounds.left,p->bounds.top);
  }
  return 1;
}
