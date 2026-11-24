/* 93 functions from 0x0043BA10 to 0x0043E090: the sprites (CSakuraSpr: units, animations, map sprites; its global object's initialiser at 0x43BA10 first). */
#include "common.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "sprite.h"
#include "trace.h"

/* The sprites' data, in the order the game has it (.bss from 0x60A200; its .data is its strings): the lists of
   units, animations and map sprites, 256 records of 1,204 bytes and the stack of the free ones
   (func_0043BA20 fills it, TakeUnitBuffer and GiveUnitBuffer take and give back), the last sprite's rectangle. */
CSakuraSpr g_sakuraSpr = {0};

/* The runtime calls func_0043BA10 at startup: the initialiser of the sprites' global object (func_0043BA20
   builds it, func_0043BA60 registers its destructor with atexit). As for the debug menu's (text_0040D410), the
   compiler's four functions are written out as functions and their entry in the initialisers' list too. */
void func_0043BA10();
#pragma data_seg(".CRT$XCU")
void (*D_00529070)() = func_0043BA10;
#pragma data_seg()

void func_0043BA20();
void func_0043BA60();
void func_0043BA10() { func_0043BA20(); func_0043BA60(); }

/* The sprites' global object's constructor: every unit buffer free. (The loop counts the object's bytes, as the
 * game's code does, which addresses the stack from the object's start: most likely CSakuraSpr's own constructor,
 * inlined. Steering.) */
void func_0043BA20() { UnitBuffer* p=g_sakuraSpr.buffers; int i=OFFSET_OF(CSakuraSpr,freeBuffers); do { *(UnitBuffer**)((char*)&g_sakuraSpr+i)=p; i+=4; ++p; } while(i<(int)OFFSET_OF(CSakuraSpr,freeTop)); g_sakuraSpr.freeTop=(UnitBuffer**)&g_sakuraSpr.freeTop; g_sakuraSpr.units=0;g_sakuraSpr.animes=0; }

void func_0043BA70(void);
void func_0043BA60(void) { atexit((void (__cdecl*)(void))func_0043BA70); }

int FreeAllUnitSets();
int FreeAllAnimeSets();
void func_0043BA70() { FreeAllUnitSets(); FreeAllAnimeSets(); }

/* A .spr's picture: its record (swapped into *pic) and the file's header: the pictures' count, sizeMode (1: the
 * pictures are shown at their size; otherwise at twice it) and kind (0: palette pictures, DecodeSpr; 1: DrawBmx's).
 * 0 if there's no such picture. */
int GetSprPicture(unsigned short* spr,unsigned index,SprPicture* pic,unsigned short* count,unsigned short* sizeMode,unsigned short* kind) {
unsigned short ByteSwap16(unsigned short); int ByteSwap32(int);   /* (ByteSwap32: a 32-bit byte swap) */
if(!spr)return 0;
*count=ByteSwap16(spr[0]);*sizeMode=ByteSwap16(spr[1]);*kind=ByteSwap16(spr[2]);
if(index>=*count)return 0;
SprPicture* p=(SprPicture*)(spr+(index+1)*8);
*pic=*p;
pic->width=ByteSwap16(pic->width);pic->height=ByteSwap16(pic->height);pic->format=ByteSwap16(pic->format);pic->palette=ByteSwap16(pic->palette);
pic->offset=ByteSwap32(pic->offset);pic->packedSize=ByteSwap32(pic->packedSize);return 1;
}

/* A .spr's picture drawn on a surface (by its number) at 0, 0. */
void DrawSprPictureOn(unsigned char* palette, unsigned short* spr, unsigned index, int transparent, int surfaceId) {
    DrawSprPictureOnAt(palette, spr, index, 0, 0, transparent, surfaceId);
}

void DrawSprPictureOnAt(unsigned char* palette,unsigned short* spr,unsigned index,int x,int y,int transparent,int surfaceId) { int GetSurface(...); int v=GetSurface(surfaceId); DrawSprPictureAt(palette,spr,index,x,y,256,transparent,v); }

void DrawSprPictureTo(unsigned char* palette, unsigned short* spr, unsigned index, int transparent, int surface) {
    DrawSprPictureAt(palette, spr, index, 0, 0, 256, transparent, surface);
}

/* A .spr's picture drawn on a surface at x, y; bright: 256 as it is, less darker; transparent: its transparent
 * pixels are left alone. palette: the .spr's palette chunk. */
int DrawSprPictureAt(unsigned char* palette, unsigned short* spr, unsigned index, int x, int y, unsigned bright, int transparent, int surface) {
 SprPicture pic;
 unsigned short sizeMode, count, kind;
 unsigned char* pixels;
 if (!GetSprPicture(spr, index, &pic, &count, &sizeMode, &kind)) return 0;
 pixels = (count + 1) * 16 + pic.offset + (unsigned char*)spr;
 return DrawSprPictureData(palette, pixels, &pic, sizeMode, kind, x, y, bright, transparent, surface);
}

/* A picture's pixels (unpacked first if packed) drawn on a surface: by DrawBmx (kind 1), or decoded through the
 * palette onto a pool surface and blitted (kind 0). Its rectangle on the surface: GetLastSpriteRect. */
int DrawSprPictureData(unsigned char* palette,unsigned char* pixels,SprPicture* pic,int sizeMode,int kind,int x,int y,unsigned bright,int transparent,int surface){
int CreatePoolSurface(...),GetPoolSurface(...),FillSurfaceRect(...),LzssDecode(...),DrawBmx(...),DecodeSpr(...),BltSurfaces(...),ReleasePoolSurface(...);

RECT a,b,c;
if(!pic->width||!pic->height)return 0;
int ok=1;int factor=sizeMode==ok?1:2;
int id=CreatePoolSurface(pic->width,pic->height);
sizeMode=GetPoolSurface(id);   /* (sizeMode, no longer needed, holds the pool surface: the game's code reuses its place) */
SetRect(&a,0,0,pic->width,pic->height);
FillSurfaceRect(sizeMode,a,ok);
int buffer=0;
unsigned format=pic->format;switch((format>>4)&15){case 1:{
unsigned bits;switch(format&15){case 0:case 1:bits=4;break;case 2:case 3:case 4:bits=8;break;case 5:bits=16;break;case 6:bits=24;break;default:bits=(unsigned)pixels;}   /* (the game's code: an unknown depth reads the pointer) */
unsigned len=(pic->height*pic->width*bits)>>3;
buffer=((int)::operator new(len));LzssDecode(pixels,pic->packedSize,buffer,len);   /* (LzssDecode: unpacks) */
}break;}
ok=1;
switch(kind){case 1:if(!DrawBmx(buffer?buffer:(int)pixels,x,y,pic->width,pic->height,surface,transparent,bright))ok=0;break;
case 0:if(!DecodeSpr(palette,buffer?buffer:(int)pixels,pic,sizeMode,transparent,bright))ok=0;break;
default:ok=0;
}
if(buffer)::operator delete((void*)buffer);
g_sakuraSpr.lastRect.left=x;g_sakuraSpr.lastRect.right=pic->width*factor+x;g_sakuraSpr.lastRect.top=y;g_sakuraSpr.lastRect.bottom=pic->height*factor+y;
if(ok&&kind==0){
SetRect(&c,0,0,pic->width,pic->height);
SetRect(&b,x,y,pic->width*factor+x,pic->height*factor+y);
BltSurfaces(sizeMode,c,surface,b,transparent);ReleasePoolSurface(id);return 1;
}ReleasePoolSurface(id);return ok;
}

/* The rectangle the last picture drawn (DrawSprPictureData) covers. */
void GetLastSpriteRect(RECT* r) {  r->left=g_sakuraSpr.lastRect.left;r->top=g_sakuraSpr.lastRect.top;r->right=g_sakuraSpr.lastRect.right;r->bottom=g_sakuraSpr.lastRect.bottom; }

#include <ddraw.h>
#include "math.h"





/* A .spr's palette chunk (chunk 1; big-endian): its colours follow the 16-byte header. */
struct SprPaletteHeader {
    unsigned short field_00;    /* +0x00 */
    unsigned short mode;        /* +0x02 the colours' format ("palMode %d"): 0..4 */
    unsigned char pad_04[12];
};

/* A palette picture's pixels (4 or 8 bits an index, or 8-bit grey) set one by one on a surface (through its DC);
 * the palette from the .spr's palette chunk (its mode at +2, its colours from +0x10, big-endian 15/16 bits), dimmed
 * when bright < 256. Not transparent: index 0 becomes the colour key. */
int DecodeSpr(unsigned char *palette, unsigned char *pixels, SprPicture *pic, IDirectDrawSurface *surface, int transparent, unsigned int bright) {
int ByteSwap16(unsigned short); int DimColor(unsigned int,unsigned char,int,unsigned char,int,unsigned char,int,int*,int*,int*);

int pal[0x800];

int hdc;
int i;
unsigned char *s;
unsigned short w;
int r, g, b;
int x, y;
int *p;
{
int o3;
int format;
int o1,o2;
format = ByteSwap16(((SprPaletteHeader*)palette)->mode) & 0xffff;
DebugTrace1("palMode %d\n", format);
s = palette + sizeof(SprPaletteHeader);
i = 0; p = pal;
for (; i < 0x800; i++, p++) {
  if (s - palette >= 0x1000) break;
  switch (format) {
  case 4:
    w = *s++; w = (w<<8)|*s++; w = (w<<8)|*s++; w = (w<<8)|*s++;
    r = 0; g = w>>11; b = (w>>3)&0x1f; break;
  case 3:
    w = *s++; w = (w<<8)|*s++;
    r = w>>11; g = (w>>6)&0x1f; b = w&0x1f; break;
  case 2:
    w = *s++; w = (w<<8)|*s++;
    r = (w>>10)&0x1f; g = (w>>5)&0x1f; b = w&0x1f; break;
  case 1:
    w = *s++; w = (w<<8)|*s++;
    r = (w>>7)&0x1e; g = (w>>3)&0x1e; b = (w>>2)&3; break;
  default:
    w = *s++; w = (w<<8)|*s++;
    b = (w>>10)&0x1f; g = (w>>5)&0x1f; r = w&0x1f; break;
  }
  if (bright < 0x100) {
    DimColor(bright, r, 0x1f, g, 0x1f, b, 0x1f, &o1, &o2, &o3);
    *p = (((((o3<<8)+o2)<<8)+o1)<<3);   /* (a COLORREF: blue, green, red, 5 bits each up to 8) */
  } else
    *p = (((((b<<8)+g)<<8)+r)<<3);
}
}
s = pixels;
if (surface->GetDC((HDC *)&hdc) == 0) {
for (y = 0; y < pic->height; y++) {
  for (x = 0; x < pic->width; x++) {
    switch (*(unsigned char*)&pic->format & 0xf) {
    case 0: case 1:
      if (*s>>4) ((int (__stdcall *)(int,int,int,int))SetPixel)(hdc, x, y, pal[(*s>>4)+pic->palette]);
      else if (!transparent) ((int (__stdcall *)(int,int,int,int))SetPixel)(hdc, x, y, 0xffff00);
      x++;
      if (*s&0xf) ((int (__stdcall *)(int,int,int,int))SetPixel)(hdc, x, y, pal[(*s&0xf)+pic->palette]);
      else if (!transparent) ((int (__stdcall *)(int,int,int,int))SetPixel)(hdc, x, y, 0xffff00);
      s++;
      break;
    case 2: case 3: case 4:
      if (*s) ((int (__stdcall *)(int,int,int,int))SetPixel)(hdc, x, y, pal[pic->palette+*s]);
      else if (!transparent) ((int (__stdcall *)(int,int,int,int))SetPixel)(hdc, x, y, 0xffff00);
      s++;
      break;
    default: {
      int q1,q2,q3;
      r = 0xff - *s; g = 0xff - *s; b = 0xff - *s; ++s;
      if (bright < 0x100) { DimColor(bright, r, 0xff, g, 0xff, b, 0xff, &q1, &q2, &q3); r = q1; g = q2; b = q3; }
      ((int (__stdcall *)(int,int,int,int))SetPixel)(hdc, x, y, (((unsigned char)b<<8|(unsigned char)g)<<8)|(unsigned char)r);
      break;
    }
    }
  }
}
surface->ReleaseDC((HDC)hdc);
return 1;
}
DebugTrace0("DecodeSpr Cannot GetDC\n");
return 0;
}

SprUnitSet* NewUnitSet(char *name,int sprCount,int* sprIds,int unitCount,SprUnit** units)
{
  SprUnitSet* set;
  set = (SprUnitSet*)::operator new(sizeof(SprUnitSet));
  set->name = (char*)::operator new(lstrlen(name) + 1);
  lstrcpy(set->name,name);
  _strupr(set->name);
  set->unitCount = unitCount;
  set->sprCount = sprCount;
  set->refs = 1;
  set->sprIds = sprIds;
  set->units = units;
  set->rects = (RECT*)::operator new(unitCount * 16);
  return set;
}

void DeleteUnitSet(SprUnitSet* set) {
int FreeSpriteVar(...);
if(set){if(set->sprIds){unsigned int i=0;if(set->sprCount>0){do{FreeSpriteVar(set->sprIds+i);++i;}while(i<set->sprCount);}::operator delete(set->sprIds);}
if(set->units){unsigned int i=0;if(set->unitCount>0){do{SprUnit* v=set->units[i];if(v)::operator delete(v);++i;}while(i<set->unitCount);}::operator delete(set->units);}
if(set->rects)::operator delete(set->rects);if(set->name)::operator delete(set->name);::operator delete(set);}
}

void LinkUnitSet(SprUnitSet* set)
{
  SprUnitSet* next = g_sakuraSpr.units;
  g_sakuraSpr.units = set;
  set->next = next;
  return;
}

int UnlinkUnitSet(SprUnitSet* set) {
SprUnitSet** link=&g_sakuraSpr.units;
SprUnitSet* e=*link;
while(e) {
  if(e==set) { *link=e->next; return 1; }
  link=&e->next; e=*link;
}
return 0;
}

int FreeUnitSet(SprUnitSet* set)
{
  if (UnlinkUnitSet(set) != 0) {
    DeleteUnitSet(set);
    return 1;
  }
  return 0;
}

int DumpUnitSetsFrom(int);
int DumpUnitSets(void) { return DumpUnitSetsFrom(0); }

int DumpUnitSetsFrom(int start) {
int i=0; SprUnitSet* set=g_sakuraSpr.units;
while(i<start) { set=set->next; if(!set) break; ++i; }
i=0; DebugTrace0("CsakuraSpr::Enum Unit List\n");
do { if(!set) break; DebugTrace4("No%3d Ref:%2d UnitNum:%3d SprNum:%d ",i,set->refs,set->unitCount,set->sprCount); DebugTrace1("%s\n",set->name); set=set->next; ++i; } while(i-start<=20);
DebugTrace0("CsakuraSpr::Enum Unit List End.\n"); return 1;
}

unsigned short GetUnitPartCount(SprUnit* unit) { return unit->count; }

SprUnitPart* GetUnitPart(SprUnit* unit, int i)
{
  return &unit->parts[i];
}

unsigned short ByteSwap16(unsigned short);
/* A unit's parts from the file's big-endian, in place; scale: 1, or 2 for a set of half-size pictures. */
int SwapUnitParts(SprUnit* unit,unsigned short scale) {
if(!unit)return 0;
unsigned short n=GetUnitPartCount(unit);
unsigned int count=n;
for(unsigned int i=0;i<count;++i) {
unsigned short* a=(unsigned short*)GetUnitPart(unit,i);   /* (as shorts: the fields in their order) */
a[0]=ByteSwap16(a[0]);
a[2]=ByteSwap16(a[2]);
a[3]=ByteSwap16(a[3]);
a[4]=ByteSwap16(a[4]);
a[5]=ByteSwap16(a[5]);
a[6]=ByteSwap16(a[6]);
a[7]=ByteSwap16(a[7]);
a[8]=ByteSwap16(a[8]);
a[9]=ByteSwap16(a[9]);
a[10]=ByteSwap16(a[10]);
a[11]=ByteSwap16(a[11]);
a[12]=ByteSwap16(a[12]);
a[13]=ByteSwap16(a[13]);
a[15]=ByteSwap16(a[15]);
a[16]=ByteSwap16(a[16]);
a[17]=ByteSwap16(a[17]);
a[18]=ByteSwap16(a[18]);
a[19]=ByteSwap16(a[19]);
a[14]=scale;
}return 1;
}

/* A unit's bounds, from its parts. */
void GetUnitBounds(SprUnitSet* set,int index) {
RECT* rect=&set->rects[index];
SprUnit* unit=set->units[index];
SetRect(rect,0,0,0,0);
unsigned int count=GetUnitPartCount(unit);
unsigned int i;
short bottom=0,right=0,top=0,left=0;
for(i=0;i<count;++i){
SprUnitPart* part=GetUnitPart(unit,i);
unsigned short ox=part->x,oy=part->y;
unsigned short x=part->left,y=part->top,r=part->right,b=part->bottom;
unsigned int scale=part->scale;
x+=ox;y+=oy;r+=ox;b+=oy;
x*=scale;y*=scale;r=(r+1)*scale;b=(b+1)*scale;
if((short)x<left)left=x;if((short)y<top)top=y;if((short)r>right)right=r;if((short)b>bottom)bottom=b;
}
SetRect(rect,left,top,right,bottom);
}

/* A unit set from a .spr's data (swapped in place); its units' bounds. */
SprUnitSet* AddUnitSet(char* name,int sprCount,int* sprIds,unsigned int count,int mode,int* p) {
if(!p) return 0;
int* cursor=p;
SprUnitSet* set=NewUnitSet(name,sprCount,sprIds,count,(SprUnit**)p);
p=(int*)((mode!=1)+1);   /* (p, no longer needed, holds the scale: the game's code reuses its place) */
if(set) LinkUnitSet(set);
for(unsigned int i=0;i<count;++i,++cursor) { SwapUnitParts((SprUnit*)*cursor,(unsigned short)(int)p); GetUnitBounds(set,i); }
return set;
}

/* The set loaded from that file (one more reference); 0 if none. */
SprUnitSet* FindUnitSet(const char* name) {
char* t=(char*)::operator new(lstrlen(name)+1);
lstrcpy(t,name); _strupr(t);
SprUnitSet* set=g_sakuraSpr.units;
if(set) { int (__stdcall *compare)(const char*,const char*)=lstrcmp;
while(set) { if(compare(set->name,t)==0) { ++set->refs; goto done; } set=set->next; }
} done: ::operator delete(t); return set;
}

int ReleaseUnitSet(SprUnitSet* set) { if(!set) return 0; int n=--set->refs; if(n<=0) return FreeUnitSet(set); return 1; }

int FreeAllUnitSets(void)
{
  while (g_sakuraSpr.units != 0) {
    FreeUnitSet(g_sakuraSpr.units);
  }
  return 1;
}

int GetUnitSetSprId(SprUnitSet* set,unsigned int i) {
if(set) { int* a=set->sprIds; if(a) { if(set->sprCount<=i) DebugTrace3("CSakuraSpr::GetUnitSprID: %s sprNo(%d>=%d) is too large\n",set->name,i,set->sprCount); else return a[i]; } }
return 0;
}

/* A unit's bounds at x, y. */
RECT GetUnitRect(SprUnitSet* set,int i,short x,short y) {
RECT r; int (__stdcall *set_)(RECT*,int,int,int,int)=SetRect; set_(&r,0,0,0,0);
if(set && set->rects) { RECT* a=set->rects+i; set_(&r,a->left+x,a->top+y,a->right+x,a->bottom+y); return r; }
return r;
}

#include "anime.h"
/* Every part's sprite of a unit at that alpha (0..256). */
void SetUnitAlpha(SprUnitSet* set,int i,int alpha) {
int SetSpriteAlpha(...);
if(set) { SprUnit* unit=set->units[i]; unsigned short n; n=GetUnitPartCount(unit);
unsigned int count=n; unsigned int j=0;
if(count>0) do { SprUnitPart* part=GetUnitPart(unit,j); SetSpriteAlpha(set->sprIds[part->sprite],alpha); ++j; } while(j<count);
}
}



UnitBuffer* TakeUnitBuffer() { if(g_sakuraSpr.freeTop==g_sakuraSpr.freeBuffers)return 0; return *--g_sakuraSpr.freeTop; }

void GiveUnitBuffer(UnitBuffer* buffer) { *g_sakuraSpr.freeTop=buffer; ++g_sakuraSpr.freeTop; }

/* Puts a unit's parts on a surface as draw entries (text_0040A5C0's), as desc says (AnimeDesc: x, y, flags (0x10 mirrored left to right,
 * 0x20 top to bottom), plane (the surface), colorKey, priority, scaleX/Y (0x10000 = 1), rotation (1/256 radian),
 * zoom4 (a clip rectangle), alpha). name: the entries' name; 0: drawn at once, not kept (the buffer comes back empty). */
UnitBuffer* PutUnit(SprUnitSet* set,int unitIndex,AnimeDesc* desc,const char* name){
 int PutSpriteEx(...),SetSprBufOrigin(...),SetSprBufScale(...),SetSprBufRotation(...),SetSprBufZoom4(...),SetSprBufAlpha(...);
 int x,y;
 SprUnit* unit=set->units[unitIndex];
 int px=desc->x,py=desc->y;
 int field_10=desc->colorKey;
 unsigned flags=desc->flags;
 unsigned fl=flags;
 int priority=desc->priority,sx=desc->scaleX,sy=desc->scaleY;
 int angle=desc->rotation;
 int* clip=desc->zoom4;
 int surface=desc->plane,extra=desc->alpha;
 double ang;
 if(angle) ang=(double)angle*0.00390625;
 UnitBuffer* list=TakeUnitBuffer();
 if(list==0){ DebugTrace1("Unit Buffer is too small!(%d)\n",0x100); return 0; }
 unsigned n=GetUnitPartCount(unit)&0xffff;
 list->count=n;
 if(n>=0x12c){ DebugTrace1("Unit Spr Num is too small!(%d)\n",0x12c); return 0; }
 unsigned i=0;
 if(n>0){
 do{
  SprUnitPart* part=GetUnitPart(unit,i);
  int sc=part->scale;
  x=part->x;
  y=part->y;
  int mode=part->flags^fl;
  int tex=GetUnitSetSprId(set,part->sprite);
  x=x*sc*sx/65536;
  y=y*sc*sy/65536;
  if(clip){
   x=(clip[2]+clip[0])*x/2/65536;
   y=(clip[3]+clip[1])*y/2/65536;
  }
  if(angle){
   int nx=(int)(x*cos(ang)-y*sin(ang));
   int ny=(int)(x*sin(ang)+y*cos(ang));
   x=nx;y=ny;
  }
  int cx,cy;
  if(flags&0x10){ x=-x; cx=part->mirrorX*sc; }
  else cx=-(part->left*sc);
  if(flags&0x20){ y=-y; cy=part->bottom*sc; }
  else cy=-(part->top*sc);
  int rot=0;
  if(part->angle) rot=part->angle*0x324/0x8000;   /* (0x8000 a half turn -> 1/256 radian: 0x324 = 256 pi) */
  int h=PutSpriteEx(name,tex,x+px,y+py,surface,0,field_10,priority,mode);
  SetSprBufOrigin(h,cx,cy);
  SetSprBufScale(h,sx,sy);
  SetSprBufRotation(h,rot+angle);
  SetSprBufZoom4(h,clip);
  SetSprBufAlpha(h,extra);
  list->spr[i]=h; i++;
 }while(i<list->count);
 }
 if(name==0) list->count=0;
 return list;
}

/* Removes a unit's draw entries and gives its buffer back. */
void RemoveUnit(UnitBuffer* buffer) {
int RemoveSprBufVar(...);
if(buffer) { unsigned int i=0; if(buffer->count>0) { unsigned int* q=buffer->spr; do { RemoveSprBufVar(q); ++i; ++q; } while(i<buffer->count); } GiveUnitBuffer(buffer); }
}

/* Whether a unit at desc's place and scale is near enough the screen to be drawn. */
int IsUnitOnScreen(SprUnitSet* set,int i,AnimeDesc* desc) {
if(set) { int x=desc->x, y=desc->y, sx=desc->scaleX, sy=desc->scaleY; RECT* r=set->rects+i;
if(r->right*sx/65536+(short)x >= -128 && *(volatile LONG*)&r->left*sx/65536+(short)x <=768 && r->bottom*sy/65536+(short)y >= -48 && r->top*sy/65536+(short)y <=592) return 1;
} return 0;
}

void DrawUnit(SprUnitSet* set, int unit, int x, int y, int surface, int field_10) {
    DrawUnitFlags(set, unit, x, y, surface, field_10, 0);
}


#pragma function(memcpy)



void DrawUnitFlags(SprUnitSet* set, int unit, int x, int y, int surface, int field_10, int flags) {
    DrawUnitPriority(set, unit, x, y, surface, field_10, flags, 0);
}

void DrawUnitPriority(SprUnitSet* set, int unit, int x, int y, int surface, int field_10, int flags, int priority) {
    DrawUnitScaled(set, unit, x, y, surface, field_10, flags, priority, 65536, 65536);
}

/* Draws a unit onto a surface at once (its entries aren't kept). */
void DrawUnitScaled(SprUnitSet* set,int unit,int x,int y,int surface,int field_10,int flags,int priority,int scaleX,int scaleY) {
AnimeDesc obj;
if(!set)return;
obj.x=x;obj.y=y;obj.plane=surface;obj.colorKey=field_10;obj.priority=priority;obj.flags=flags;obj.scaleX=scaleX;obj.scaleY=scaleY;
RemoveUnit(PutUnit(set,unit,&obj,0));
}

/* Puts a unit on a surface as kept draw entries ("Buffered"), if it is near the screen: RemoveUnitVar takes it off. */
UnitBuffer* AddUnit(SprUnitSet* set,int unit,int x,int y,int surface,int field_10) {
 AnimeDesc obj;
 if(!set)return 0;
 obj.x=x;
 obj.y=y;
 obj.plane=surface;
 obj.colorKey=field_10;
 UnitBuffer* r=AddUnitDesc(set,unit,&obj);
 return r;
}

UnitBuffer* AddUnitDesc(SprUnitSet* set,int unit,AnimeDesc* desc)
{
  if (IsUnitOnScreen(set,unit,desc) != 0) {
    return PutUnit(set,unit,desc,"Buffered");
  }
  return 0;
}

/* (RemoveUnitVar's twin) */
void func_0043D2D0(UnitBuffer** var) {
    RemoveUnitVar(var);
}

/* Removes the unit a variable holds, and clears it. */
void RemoveUnitVar(UnitBuffer** var)
{
  UnitBuffer* buffer;
  if (var != 0) {
    buffer = *var;
    *var = 0;
    if (buffer != 0) {
      RemoveUnit(buffer);
    }
  }
}

/* (MoveUnit's twin) */
void func_0043D300(UnitBuffer* buffer, int dx, int dy) {
    MoveUnit(buffer, dx, dy);
}

/* Moves a unit's draw entries by dx, dy. */
void MoveUnit(UnitBuffer* buffer,int dx,int dy) {
int GetSprBufPos(...),SetSprBufPos(...);
if(buffer){unsigned int i=0;if(buffer->count>0){unsigned int*q=buffer->spr;do{int x,y;GetSprBufPos(*q,&x,&y);SetSprBufPos(*q,x+dx,y+dy);++i;++q;}while(i<buffer->count);}}
}

/* (SetUnitPriority's twin) */
void func_0043D380(UnitBuffer* buffer, int priority) {
    SetUnitPriority(buffer, priority);
}

/* Gives a unit's draw entries another priority. */
void SetUnitPriority(UnitBuffer* buffer,int priority){
int SetSprBufPriority(...);
if(buffer){unsigned int i=0;if(buffer->count>0){unsigned int*q=buffer->spr;do {SetSprBufPriority(*q,priority);++i;++q;}while(i<buffer->count);}}
}

SprAnimeSet* NewAnimeSet(const char* name,SprUnitSet* unitSet,int count,SprAnime** animes){
SprAnimeSet* set=(SprAnimeSet*)::operator new(sizeof(SprAnimeSet));
set->name=(char*)::operator new(lstrlen(name)+1);lstrcpy(set->name,name);_strupr(set->name);
set->refs=1;set->unitSet=unitSet;set->count=count;set->animes=animes;return set;
}

void DeleteAnimeSet(SprAnimeSet* set) {
if(set){if(set->animes){unsigned int i=0;if(set->count>0){do {SprAnime* v=set->animes[i];if(v)::operator delete(v);++i;}while(i<set->count);}if(set->animes)::operator delete(set->animes);}if(set->name)::operator delete(set->name);::operator delete(set);}
}

void LinkAnimeSet(SprAnimeSet* set)
{
  SprAnimeSet* next = g_sakuraSpr.animes;
  g_sakuraSpr.animes = set;
  set->next = next;
  return;
}

int UnlinkAnimeSet(SprAnimeSet* set) {
SprAnimeSet** link=&g_sakuraSpr.animes;
SprAnimeSet* e=*link;
while(e) {
  if(e==set) { *link=e->next; return 1; }
  link=&e->next; e=*link;
}
return 0;
}

int FreeAnimeSet(SprAnimeSet* set)
{
  if (UnlinkAnimeSet(set) != 0) {
    DeleteAnimeSet(set);
    return 1;
  }
  return 0;
}

/* An animation's frames from the file's big-endian, in place. */
int SwapAnimeFrames(SprAnime *anime) {unsigned short ByteSwap16(unsigned short);if(!anime)return 0;unsigned int count=anime->count;if(count>0){SprAnimeFrame *f=anime->frames;unsigned int n=count;do{f->unit=ByteSwap16(f->unit);f->duration=ByteSwap16(f->duration);++f;}while(--n);}return 1;}

/* An animation set from a .spr\'s data (swapped in place). */
SprAnimeSet* AddAnimeSet(const char* name,SprUnitSet* unitSet,unsigned int n,SprAnime** animes){if(!animes)return 0;if(n>0){SprAnime** q=animes;unsigned int j=n;do{SwapAnimeFrames(*q);++q;}while(--j);}SprAnimeSet* set=NewAnimeSet(name,unitSet,n,animes);if(set)LinkAnimeSet(set);return set;}

SprAnimeSet* FindAnimeSet(const char* name) {
char* t=(char*)::operator new(lstrlen(name)+1);
lstrcpy(t,name); _strupr(t);
SprAnimeSet* set=g_sakuraSpr.animes;
if(set) { int (__stdcall *compare)(const char*,const char*)=lstrcmp;
while(set) { if(compare(set->name,t)==0) { ++set->refs; goto done; } set=set->next; }
} done: ::operator delete(t); return set;
}

int ReleaseAnimeSet(SprAnimeSet* set){if(!set)return 0;int n=--set->refs;if(n<=0){ReleaseUnitSet(set->unitSet);return FreeAnimeSet(set);}return 1;}

int FreeAllAnimeSets(){while(g_sakuraSpr.animes)FreeAnimeSet(g_sakuraSpr.animes);return 1;}

int DumpAnimeSetsFrom(int start);
int DumpAnimeSets(void) { return DumpAnimeSetsFrom(0); }

int DumpAnimeSetsFrom(int start){DebugTrace0("CsakuraSpr::Enum Anime List\n");int i=0;SprAnimeSet* set=g_sakuraSpr.animes;while(i<start){set=set->next;if(!set)goto done;++i;}do{if(!set)break;DebugTrace4("No%3d Ref:%2d AnmDataNum:%3d %s\n",i,set->refs,set->count,set->name);set=set->next;++i;}while(i-start<=20);done:DebugTrace0("CsakuraSpr::Enum Anime List End.\n");return 1;}

int GetAnimeCount(SprAnimeSet* set)
{
  if (set == 0) {
    return 0;
  }
  return set->count;
}

SprUnitSet* GetAnimeUnitSet(SprAnimeSet* set)
{
  if (set == 0) {
    return 0;
  }
  return set->unitSet;
}

/* An animation's frame: its unit, its duration. */
SprAnimeFrame* GetAnimeFrame(SprAnimeSet* set, int anime, unsigned frame)
{
  SprAnime* a;
  if ((set != 0) && (set->animes != 0)) {
    a = set->animes[anime];
    if (frame < a->count) {
      return &a->frames[frame];
    }
  }
  return 0;
}

unsigned int GetAnimeFrameCount(SprAnimeSet* set,int anime){if(set && set->animes) return set->animes[anime]->count;return 0;}

/* (GetAnimeFrameDuration's twin) */
#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void func_0043D7A0(SprAnimeSet* set, int anime, unsigned frame) {
    GetAnimeFrameDuration(set, anime, frame);
}
#pragma optimize("", on)

unsigned int GetAnimeFrameDuration(SprAnimeSet* set,int anime,unsigned frame){if(!set)return 0;SprAnimeFrame* f=GetAnimeFrame(set,anime,frame);return f->duration;}

unsigned int GetAnimeFrameUnit(SprAnimeSet* set,int anime,unsigned frame){SprAnimeFrame* f=GetAnimeFrame(set,anime,frame);if(f)return f->unit;return 0;}

int GetUnitSprId(SprAnimeSet* set, unsigned int i) { if(!set) return 0; return GetUnitSetSprId(set->unitSet,i); }

/* The sprites of a frame's unit's parts, in a new array (*out, the caller's to delete); their count. */
unsigned int GetAnimeFrameSprites(SprAnimeSet* set,int anime,unsigned frame,int** out){if(!set)return 0;unsigned int idx=GetAnimeFrame(set,anime,frame)->unit;SprUnit* unit=set->unitSet->units[idx];unsigned short n=GetUnitPartCount(unit);unsigned int count=n;*out=(int*)::operator new(count*4);if(n>0){int i=0;unsigned int k=count;do{SprUnitPart* part=GetUnitPart(unit,i);int r=GetUnitSetSprId(set->unitSet,part->sprite);++i;(*out)[i-1]=r;}while(--k);}return count;}


/* (PlayAnime with loop 1) */
int PlayAnimeLooped(SprAnimeSet* set, unsigned anime, int x, int y, int surface, int field_10) {
    return PlayAnimeEx(set, anime, x, y, 0, 1, surface, field_10, 0);
}

int PlayAnime(SprAnimeSet* set, unsigned anime, int x, int y, int loop, int surface, int field_10) {
    return PlayAnimeEx(set, anime, x, y, 0, loop, surface, field_10, 0);
}

/* (PlayAnimeFlags with loop 1) */
int PlayAnimeFlagsLooped(SprAnimeSet* set, unsigned anime, int x, int y, int surface, int field_10, int flags) {
    return PlayAnimeEx(set, anime, x, y, 0, 1, surface, field_10, flags);
}
int PlayAnimeFlags(SprAnimeSet* set,unsigned anime,int x,int y,int loop,int surface,int field_10,int flags){return PlayAnimeEx(set,anime,x,y,0,loop,surface,field_10,flags);}

/* Starts an animation of the set as a HANDLE_ANIME task (anime.h); its handle. flags as PutUnit's. */
int PlayAnimeEx(SprAnimeSet* set,unsigned int anime,int x,int y,int priority,int loop,int surface,int field_10,int flags){int StartAnime(...);if(!set||!set->animes)return 0;if(anime>=set->count){DebugTrace2(" PlayAnm %s: AnmNo(%d) is too large\n",set->name,anime);return 0;}int v=GetAnimeFrameCount(set,anime);return StartAnime(set,anime,v,x,y,flags,loop,surface,field_10,priority);}

#pragma optimize("t", on)
#pragma optimize("", on)
/* Ends the animation a variable holds, and clears it. */
int StopAnime(int*p){int EndAnimeVar(...);int v=*p;*p=0;return EndAnimeVar(&v);}
/* Ends every animation of a set. */
void StopSetAnimes(SprAnimeSet* set) {
    int EndAnimesOfSet(...);
    EndAnimesOfSet(set);
}

/* Puts an animation's current frame's unit on its surface (as kept entries: AddUnitDesc). desc: the anime task's
 * data (its frame and animation in its set). */
UnitBuffer* AddAnimeFrameUnit(AnimeDesc* desc){if((int)desc->frame<0)return 0;SprUnitSet* v=((SprAnimeSet*)desc->set)->unitSet;SprAnimeFrame* q=GetAnimeFrame((SprAnimeSet*)desc->set,desc->anime,(int)desc->frame);unsigned int n=q->unit;return AddUnitDesc(v,n,desc);}

/* The frame an animation's handle shows (its next one less one). */
int GetAnimeHandleFrame(int handle) { int GetAnimeCurrentFrame(...); int r=GetAnimeCurrentFrame(handle); if(r>=1) --r; return r; }

/* Every unit of an animation's frames at that alpha. */
void SetAnimeAlpha(SprAnimeSet* set,int anime,int alpha) {
 if(set){SprUnitSet* v=set->unitSet;unsigned n=GetAnimeFrameCount(set,anime);
 for(unsigned i=0;i<n;++i){
 unsigned val=GetAnimeFrame(set,anime,i)->unit;
 SetUnitAlpha(v,val,alpha);
 }}
}

/* Draws every sprite of an animation's frames onto itself at that alpha (through a copy on a pool surface): the
 * alpha is in the pictures from then on. */
void BakeAnimeAlpha(SprAnimeSet* set,int anime,int alpha) {
 int GetSpriteSize(...);int CreatePoolSurface(...);int GetPoolSurface(...);
 int FillSurfaceRect(...);int DrawSprite(...);int NewSpriteFromSurface(...);
 int SetSpriteAlpha(...);int GetSpriteSurface(...);int FreeSpriteVar(...);
 int ReleasePoolSurface(...);
 if(!set)return;
 unsigned n=GetAnimeFrameCount(set,anime);
 unsigned i=0;
 if(n>0){
  do{
   int* sprites;
   unsigned short c=GetAnimeFrameSprites(set,anime,i,&sprites);
   int j,k;
   if(c>0){
    j=0;
    k=c;
    do{
     int w,h;
     GetSpriteSize(*(int*)((char*)sprites+j),&w,&h);
     RECT r;
     SetRect(&r,0,0,w,h);
     int idx=CreatePoolSurface(w,h);
     int surf=GetPoolSurface(idx);
     FillSurfaceRect((int*)surf,r,1);
     DrawSprite(*(int*)((char*)sprites+j),0,0,surf,1);
     int s=NewSpriteFromSurface(0,0,surf,&r,0);
     SetSpriteAlpha(s,alpha+0x20000);   /* (0x20000: unclear) */
     DrawSprite(s,0,0,GetSpriteSurface(*(int*)((char*)sprites+j)),1);
     FreeSpriteVar(&s);
     ReleasePoolSurface(idx);
     j+=4;   /* (j counts bytes, as the game's code does) */
    }while(--k);
   }
   ::operator delete((void*)sprites);
   ++i;
  }while(i<n);
 }
}

SlgMapSet* NewSlgMapSet(char *name,int sprCount,int* sprIds,int dataCount,void* data)
{
  SlgMapSet* set;
  set = (SlgMapSet*)::operator new(sizeof(SlgMapSet));
  set->name = (char*)::operator new(lstrlen(name) + 1);
  lstrcpy(set->name,name);
  _strupr(set->name);
  set->dataCount = dataCount;
  set->refs = 1;
  set->sprCount = sprCount;
  set->sprIds = sprIds;
  set->data = (SlgMapRecord*)::operator new(dataCount * 16);
  memcpy(set->data,data,dataCount * 16);
  return set;
}

void DeleteSlgMapSet(SlgMapSet* set)
{
  int FreeSpriteVar(...);
  unsigned int i;
  if (set == 0) {
    return;
  }
  if (set->sprIds != 0) {
    i = 0;
    if (set->sprCount > 0) {
      do {
        FreeSpriteVar(set->sprIds + i);
        ++i;
      } while (i < set->sprCount);
    }
    ::operator delete(set->sprIds);
  }
  if (set->data != 0) {
    ::operator delete(set->data);
  }
  if (set->name != 0) {
    ::operator delete(set->name);
  }
  ::operator delete(set);
}

void LinkSlgMapSet(SlgMapSet* set)
{
  SlgMapSet* next = g_sakuraSpr.slgMaps;
  g_sakuraSpr.slgMaps = set;
  set->next = next;
  return;
}

int UnlinkSlgMapSet(SlgMapSet* set) {
SlgMapSet** link=&g_sakuraSpr.slgMaps;
SlgMapSet* e=*link;
while(e) {
  if(e==set) { *link=e->next; return 1; }
  link=&e->next; e=*link;
}
return 0;
}

int FreeSlgMapSet(SlgMapSet* set)
{
  if (UnlinkSlgMapSet(set) != 0) {
    DeleteSlgMapSet(set);
    return 1;
  }
  return 0;
}

/* An SLG map set's records from the file's big-endian, in place; their positions times scale. */
int SwapSlgMapData(SlgMapRecord *data,unsigned int count,int scale)
{
  short ByteSwap16(short);
  unsigned int i;
  if (data == 0) {
    return 0;
  }
  for (i = 0; i < count; i++) {
    data[i].sprite = ByteSwap16(data[i].sprite);
    data[i].x = ByteSwap16(data[i].x);
    data[i].y = ByteSwap16(data[i].y);
    data[i].x *= (short)scale;
    data[i].y *= (short)scale;
  }
  return 1;
}

/* An SLG map set from a .spr's data; its positions scaled by 2 unless mode is 1. */
SlgMapSet* AddSlgMapSet(char* name, int sprCount, int* sprIds, int dataCount, int mode, void* data)
{
  SlgMapSet* set;
  if (data == 0) {
    return 0;
  }
  set = NewSlgMapSet(name,sprCount,sprIds,dataCount,data);
  if (set != 0) {
    LinkSlgMapSet(set);
    SwapSlgMapData(set->data,dataCount,(mode != 1) + 1);
  }
  return set;
}

SlgMapSet* FindSlgMapSet(const char* name) {
char* t=(char*)::operator new(lstrlen(name)+1);
lstrcpy(t,name); _strupr(t);
SlgMapSet* set=g_sakuraSpr.slgMaps;
if(set) { int (__stdcall *compare)(const char*,const char*)=lstrcmp;
while(set) { if(compare(set->name,t)==0) { ++set->refs; goto done; } set=set->next; }
} done: ::operator delete(t); return set;
}

int ReleaseSlgMapSet(SlgMapSet* set) { if(!set) return 0; int n=--set->refs; if(n<=0) return FreeSlgMapSet(set); return 1; }
int FreeAllSlgMapSets(void)
{
  while (g_sakuraSpr.slgMaps != 0) {
    FreeSlgMapSet(g_sakuraSpr.slgMaps);
  }
  return 1;
}

int GetSlgMapSprId(SlgMapSet* set,unsigned int i) {
if(set) { int* a=set->sprIds; if(a) { if(set->sprCount<=i) DebugTrace2("CSakuraSpr::GetSlgMapSprID: sprNo(%d>=%d) is too large\n",i,set->sprCount); else return a[i]; } }
return 0;
}

unsigned GetSlgMapDataCount(SlgMapSet* set)
{
  if ((set != 0) && (set->data != 0)) {
    return set->dataCount;
  }
  return 0;
}

/* A record's sprite. */
unsigned int GetSlgMapData(SlgMapSet* set,unsigned int i) {
if(set) { SlgMapRecord* a=set->data; if(a) { if(set->dataCount<=i) DebugTrace2("CSakuraSpr::GetSlgMapData: dataNo(%d>=%d) is too large\n",i,set->dataCount); else return a[i].sprite; } }
return 0;
}

/* A record's position. */
void GetSlgMapDataPos(SlgMapSet* set, unsigned i, unsigned* x, unsigned* y)
{
  if ((set != 0) && (set->data != 0)) {
    if (set->dataCount <= i) {
      DebugTrace2("CSakuraSpr::GetSlgMapData: dataNo(%d>=%d) is too large\n",i,set->dataCount);
      return;
    }
    *x = set->data[i].x;
    *y = set->data[i].y;
  }
  return;
}

