/* 144 functions from 0x0041B880 to 0x0041FC10: the game's "SakuraFunc" (its two global objects' initialisers at
   0x41B880 and 0x41BB80): the .spr files' chunks and their cache (SpxCache), the pictures and sets made of them, the
   message window, its shades, the face and the bust-up (include/msgwindow.h), the fades, walls, eye-catches, sound
   effects, movies and the install directory (include/sakurafunc.h), the buttons (include/input.h). */
#include "common.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "string.h"
#include "layout.h"
#include "sprite.h"
#include "anime.h"
#include "msgwindow.h"
#include "sakurafunc.h"
#include "macro.h"

/* A .spr file's first 256 bytes: "SEGA SPRED", then where its chunks are (big-endian in the file: CheckSprHeader
   swaps them). The chunks by id: 1 the palette, 2 the sprites' pictures, 4 the units, 5 the animations, 6..9 a
   bust-up's (its list, poses, eyes, mouths), 10 the faces, 12 the hit areas, 13 an SLG map's data. */
struct SprChunk { int offset, size, id, pad; };
struct SprHeader { char magic[16]; SprChunk chunks[15]; };
LAYOUT_CHECK(SprHeader, sizeof(SprHeader) == 0x100);

/* What LoadSpxSplitData is asked to make of a .spr file's chunks, and its answers (DecodeSpxChunks): a picture on a
   surface, a face, a bust-up, a unit, animation or SLG map set. */
struct SpxRequest {
    int surface;        /* +0x00 a picture: the surface (GetSurface's) it is decoded on */
    int target;         /* +0x04 a face: the surface it is drawn on (0: the message window); a bust-up: its plane */
    int flags;          /* +0x08 */
    int x;              /* +0x0C a picture: where; a bust-up: its offset, in 2 pixels (65535: the data's own) */
    int y;              /* +0x10 */
    int index;          /* +0x14 the picture or face asked for; a face's or bust-up's answer */
    int pose;           /* +0x18 a bust-up: its pose (a record of chunk 7) */
    int unit;           /* +0x1C a bust-up: which (chunk 6's records' first short) */
    int key;            /* +0x20 the sprites' colour key (NewSpriteFromSurface) */
    int alpha;          /* +0x24 256 */
    int window;         /* +0x28 a face: the message window it is drawn in */
    int unitSet;        /* +0x2C the sets made (SprUnitSet* ...) */
    int animeSet;       /* +0x30 */
    int slgMapSet;      /* +0x34 */
    int sprIds;         /* +0x38 chunk 2's sprites (an int array) */
    int sprCount;       /* +0x3C */
    int name;           /* +0x40 the file's name: the sets go by it */
    int useCache;       /* +0x44 1: keep the chunks in the sprite cache */
    SpxRequest() { surface=0; target=0; flags=0; x=0; y=0; index=0; pose=0; unit=0; key=0; alpha=256; unitSet=0;
                   animeSet=0; slgMapSet=0; sprIds=0; sprCount=0; name=0; useCache=0; }
    ~SpxRequest() {}
};
LAYOUT_CHECK(SpxRequest, sizeof(SpxRequest) == 0x48 && OFFSET_IS(SpxRequest, window, 0x28));
#include "input.h"
#include "gamestate.h"
#include "trace.h"

/* The two face files' chunks (g_faceFiles: the adventure's, the battles'), read once, when a face is first asked
   for (LoadFaceEx). */
struct FaceSets { unsigned int loaded[2]; unsigned int chunks[2][14]; };
/* The bust-up's eye blink and talk animation data (anime.h's EyeBlinkData, TalkAnimeData) are made here, so their
   destructors are this file's (EyeBlinkData::~EyeBlinkData, TalkAnimeData::~TalkAnimeData, and the deleting ones). */

/* The data of the sprites' cache and the windows, in the order the game has it (.data from 0x5394B0: two file
   names, then its strings; .bss from 0x606E88: the cache's hash table, then its globals). */
/* The sprite cache's names: a hash table (SpxHash) of lists of (entry, name). */
struct SpxNameNode;
struct SpxNameTable { SpxNameNode* lists[251]; void Add(int,char*); void Remove(char*); int Find(char*); };
struct SpxCacheEntry;

char *g_faceFiles[2] = {"sakura1\\system\\kao.spr", "sakura2\\system\\kaoslg.spr"};
SpxNameTable g_spxNames = {0};   /* the cached files' names */
int D_00607274 = 0;
FaceSets g_faceSets = {0};
int g_bustupBody = 0;
int* g_bustupEyes = 0;        /* the eyes' sprites, g_bustupEyeCount of them */
int* g_bustupMouths = 0;      /* the mouth's */
unsigned g_bustupEyeCount = 0;
unsigned g_bustupMouthCount = 0;
int g_bustup = 0;
int g_bustupBlink = 0;
int g_bustupTalk = 0;
int g_faceParts[4] = {0};   /* the face's sprites: its lips' three frames, then the face (MakeFaceSprites) */
int g_faceBlink = 0;
int g_messageText = 0;
CDdrawWindow* g_messageWindow = 0;   /* the message window (msgwindow.h) */
int g_crossFade = 0;
int g_screenFade = 0;
unsigned g_fakeButtons = 0;      /* the fake buttons' INPUT_ bits */
int g_useFakeButtons = 0;       /* 1: IsButtonPressed answers from them */
int g_pictureFromSpr = 0;
int g_shadeBg = 0;
int g_shadeMes = 0;
int g_shadeBgTask = 0;
int g_shadeMesTask = 0;
int D_00607350[2] = {0}; /* (nothing refers to it by its address) */
unsigned g_spxCacheSize = 0;   /* the sprite cache's budget, in bytes (InitSpxCacheSize) */
unsigned g_spxCacheUsed = 0;
SpxCacheEntry* g_spxCacheList = 0;   /* the cached files, the least recently used first */
unsigned short ByteSwap16(unsigned short);
void func_0041B880();
void func_0041B890();
void func_0041B950(void);
void func_0041B960(void);
void func_0041BB80();
void func_0041BB90(void);
void func_0041BBB0(void);
void func_0041BBC0(void);
int InitSpxCacheSize();
void func_0041FAB0(void);

/* The runtime calls func_0041B880 and func_0041BB80 at startup: the initialisers of the two global objects (the
   sprite sets, built by func_0041B890 and freed by func_0041B960; the cache's hash table, built by func_0041BB90).
   As for the debug menu's (text_0040D410), the compiler's functions are written out as functions and their entries
   in the initialisers' list too. */


#pragma data_seg(".CRT$XCU")
void (*D_00529040)() = func_0041B880;
void (*D_00529044)() = func_0041BB80;
#pragma data_seg()






























void func_0041B880() { func_0041B890(); func_0041B950(); }

/* The global object's constructor: everything 0, in groups (the original's members: the face sets, the bust-up's
   five sprites' globals and its three handles, each loop over them as one array: steering, the compiler's own
   inlined member constructors addressed them so). */
void func_0041B890() {
 int i; unsigned *p=g_faceSets.loaded; unsigned (*q)[14]=g_faceSets.chunks;
 for(i=0;i<2;i++){ *p=0; memset(q,0,sizeof(*q)); p++; q++;}
 for(i=0;i<5;i++) ((int*)&g_bustupBody)[i]=0;
 for(i=0;i<3;i++) ((int*)&g_bustup)[i]=0;
 for(i=0;i<4;i++) g_faceParts[i]=0;
 g_faceBlink=0; g_messageText=0; g_crossFade=0; g_messageWindow=0; g_fakeButtons=0; g_useFakeButtons=0; g_pictureFromSpr=0; g_shadeBg=0; g_shadeMes=0; g_shadeBgTask=0; g_shadeMesTask=0; }
void func_0041B950(void) { atexit((void (__cdecl*)(void))func_0041B960); }

/* The face sets' chunks freed at exit. */
void func_0041B960(void)
{
  int *chunk = (int *)g_faceSets.chunks;
  int set = 2;
  do {
    int n = 14;
    do {
      if (*chunk != 0) {
        ::operator delete((void*)*chunk);
      }
      chunk++;
    } while (--n != 0);
  } while (--set != 0);
}

unsigned int __stdcall SpxHash(const char* s) { unsigned int sum=0; for(int i=0;i<lstrlen(s);++i) sum+=s[i]*13; return sum%251; }


struct C_0041BBE0 { void SpxCacheLink(); };
struct C_0041BC10 { void SpxCacheUnlink(); };






int DebugTrace3(...);
int DebugTrace0(...);
/* A file in the sprite cache ("SpxCache"): its chunks as ReadSprChunks read them. */
struct SpxCacheEntry {
  int id;               /* +0x00 the chunks asked for (LoadSpxSplitData's id) */
  int data[14];         /* +0x04 the chunks, by number */
  char* name;           /* +0x3C the file's, in upper case */
  unsigned size;        /* +0x40 its chunks' bytes */
  SpxCacheEntry* next;  /* +0x44 */
  void* operator new(unsigned int n) { return (void*)::operator new(n); }
  void operator delete(void* p) { ::operator delete((void*)p); }
  SpxCacheEntry(char* n,int i,int* d,unsigned s) {
    name=(char*)::operator new(lstrlen(n)+1);
    strcpy(name,n);
    _strupr(name);
    for (int k=0;k<14;k++) data[k]=d[k];
    size=s;
    id=i;
    next=0;
    g_spxCacheUsed += s;
  }
};

struct SpxNameNode {
  int value;
  char* name;
  SpxNameNode* next;
  void operator delete(void* p) { ::operator delete((void*)p); }
  SpxNameNode(int v, char* n) {
    value=v;
    name=(char*)::operator new(lstrlen(n)+1);
    lstrcpy(name,n);
    next=0;
  }
};




/* Defined ahead of Add: Visual C++ 6 numbers its labels in the order it compiles functions, and with one
   function before it, Add places its blocks as the game does. */
void func_0041BB80() { func_0041BB90(); func_0041BBB0(); }
#pragma optimize("w", on)
void SpxNameTable::Add(int value, char* name)
{
  int __stdcall SpxHash(char*);
  int i = SpxHash(name);
  SpxNameNode* old = lists[i];
  SpxNameNode* n = new SpxNameNode(value, name);
  lists[i] = n;
  n->next = old;
}
#pragma optimize("", on)
void SpxNameTable::Remove(char* name)
{
  int __stdcall SpxHash(char*);
  int i = SpxHash(name);
  SpxNameNode** pp = &lists[i];
  SpxNameNode* n = *pp;
  while (n) {
    if (strcmp(n->name, name) == 0) {
      SpxNameNode* next = n->next;
      if (n) {
        if (n->name) ::operator delete((void*)n->name);
        ::operator delete((void*)n);
      }
      *pp = next;
      return;
    }
    pp = &n->next;
    n = n->next;
  }
}

int SpxNameTable::Find(char* name)
{
  int __stdcall SpxHash(char*);
  int i = SpxHash(name);
  int r = 0;
  SpxNameNode* n = lists[i];
  while (n) {
    if (strcmp(n->name, name) == 0) { r = n->value; break; }
    n = n->next;
  }
  return r;
}


/* The cache's name table's constructor: its 251 lists empty. */
void func_0041BB90(void)
{
  SpxNameNode** list = g_spxNames.lists;
  for (int n = 251; n != 0; n--) {
    *list++ = 0;
  }
}

void func_0041BBB0(void) { atexit((void (__cdecl*)(void))func_0041BBC0); }

/* The name table's destructor: the compiler's guard of it, set once (D_00607274's bit 0); it frees nothing. */
void func_0041BBC0(void)
{
  if ((*(unsigned char*)&D_00607274 & 1) == 0) {
    *(unsigned char*)&D_00607274 |= 1;
  }
}

/* A cache entry (this) put last in the list, its name in the table. */
void C_0041BBE0::SpxCacheLink(){SpxCacheEntry** p=&g_spxCacheList;SpxCacheEntry* n=*p;while(n){p=&n->next;n=*p;}*p=(SpxCacheEntry*)this;g_spxNames.Add((int)this,((SpxCacheEntry*)this)->name);}

/* A cache entry (this) taken out of the list and the table. */
void C_0041BC10::SpxCacheUnlink(){SpxCacheEntry** p=&g_spxCacheList;SpxCacheEntry* n;while((n=*p)!=0){if(n==(SpxCacheEntry*)this){g_spxNames.Remove(n->name);*p=n->next;((SpxCacheEntry*)this)->next=0;return;}p=&(*p)->next;}}

/* The cache's budget: 4 MB, and an eighth of the memory over 64 MB (GetMemoryStatus: the memory's size). */
int InitSpxCacheSize(){int GetMemoryStatus(...),DebugTrace1(...);unsigned int n=GetMemoryStatus(0);if(n<=0x4000000)g_spxCacheSize=0x400000u;else g_spxCacheSize=0x400000u+((n-0x4000000)>>3);DebugTrace1("SpxCacheBufferSize: %dKbytes\n",g_spxCacheSize>>10);return 1;}

int SpxCacheFind(char* s){char buf[256];strcpy(buf,s);_strupr(buf);return g_spxNames.Find(buf);}

/* A file's chunks from the cache, if they are there for the same request (id: the chunks' mask): then the file is
   the most recently used. */
int SpxCacheGet(char* name,int id,int* out){int DebugTrace1(...);if(!g_spxCacheSize)InitSpxCacheSize();SpxCacheEntry* p=(SpxCacheEntry*)SpxCacheFind(name);if(p&&p->id==id){DebugTrace1("SpxCache:: Cache hit : File=%s \n",p->name);((C_0041BC10*)p)->SpxCacheUnlink();((C_0041BBE0*)p)->SpxCacheLink();int* src=p->data;int n=14;do{*out++=*src++;}while(--n);return 1;}return 0;}

/* A file's chunks into the cache, the least recently used dropped while they don't fit. */
void SpxCacheAdd(char* name,int id,int* data,unsigned size)
{
  while (g_spxCacheUsed + size > g_spxCacheSize) {
    SpxCacheEntry* t=g_spxCacheList;
    if(!t){DebugTrace0("SpxCache:: Cache Buf Illegal!!\n");break;}
    ((C_0041BC10*)t)->SpxCacheUnlink();
    g_spxCacheUsed -= t->size;
    int* q=t->data; int n=14;
    do { if(*q) ::operator delete((void*)*q); ++q; } while(--n);
    if(t->name) ::operator delete((void*)t->name);
    ::operator delete((void*)t);
  }
  SpxCacheEntry* p=new SpxCacheEntry(name,id,data,size);
  ((C_0041BBE0*)p)->SpxCacheLink();
  DebugTrace3("SpxCache::Total%5dK, Cache %4dK,%s \n",g_spxCacheUsed>>10,p->size>>10,p->name);
}

int CheckSprHeader(int* data){int DebugTrace0(...),ByteSwap32(int);unsigned int len=lstrlen("SEGA SPRED");char* buf=(char*)::operator new(len+1);memset(buf,0,len+1);memcpy(buf,data,len);if(lstrcmp(buf,"SEGA SPRED")){DebugTrace0("Not SprFile\n");::operator delete((void*)buf);return 0;}::operator delete((void*)buf);/* each chunk's offset, size and id swapped, through a pointer to its size (steering: the game's code addresses them
   from there, and re-reads the first two) */
int* p=&((SprHeader*)data)->chunks[0].size;int n=15;do{*(volatile int*)(p-1)=ByteSwap32(p[-1]);p[0]=ByteSwap32(*(volatile int*)p);p[1]=ByteSwap32(p[1]);p+=4;}while(--n);return 1;}

/* The 256 bytes a .spr file begins with, read into header and checked. */
int ReadSprHeader(int file, int* header)
{
  int FileSeek(...);
  int FileRead(...);
  int CheckSprHeader(...);
  FileSeek(file,0,0);
  FileRead(file,header,0x100);
  return CheckSprHeader(header);
}

#pragma optimize("a", off)
/* The chunks of a .spr file that mask asks for (a bit per id; 0: all) read into out[id]; returns their bytes. */
int ReadSprChunks(int name,unsigned mask,void** out){
int FileOpenReadEx(...),FileClose(...),FileSeek(...),FileRead(...);
SprHeader header;int total=0;
int f=FileOpenReadEx(name,1);if(f==-1)return 0;
if(!ReadSprHeader(f,(int*)&header)){FileClose(f);return 0;}
SprChunk* e=header.chunks;
for(int n=0;n<15;n++){if(e[n].id&&((mask&(1<<e[n].id))||!mask)){
if(out[e[n].id])::operator delete((void*)out[e[n].id]);
out[e[n].id]=::operator new(e[n].size);FileSeek(f,e[n].offset,0);FileRead(f,out[e[n].id],e[n].size);total+=e[n].size;}}
FileClose(f);return total;}
#pragma optimize("", on)
int LoadSpxSplitData(char* name,SpxRequest* req,int id) {
int ReadSprChunks(...),DecodeSpxChunks(...),SpxCacheAdd(...),DebugTrace1(...);
int data[14];memset(data,0,sizeof(data));int cached=0;int loaded;
if(req->useCache)cached=SpxCacheGet(name,id,data);
if(!cached){loaded=ReadSprChunks(name,id,data);if(!loaded){DebugTrace1("SakuraFunc::LoadSpxSplitData %s Failed !\n",name);return 0;}}
int savedId=id;id=DecodeSpxChunks(data,req,savedId);
if(req->useCache){if(!cached){SpxCacheAdd(name,savedId,data,loaded);return id;}}
else {int* p=data;int n=14;do{if(*p)::operator delete((void*)*p);++p;}while(--n);}
return id;
}



int DebugTrace1(...),FindUnitSet(...),MakeSpxSprites(...),MakeSpxUnits(...),MakeSpxAnimes(...);
int DrawSprPictureAt(...),MakeBustup(...),MakeFaceSprites(...),FindSlgMapSet(...),MakeSpxSlgMap(...);
int DecodeSpxChunks(int *data,SpxRequest *req,unsigned int id) {
  unsigned int n; register int r=0;
  int i;
  if(id==0) {
    id=0;
    for(n=0;n<14;n++) { if(data[n]) id|=1<<n; }
  }
  switch(id) {
  case 0x36:
    if(!data[2]||!data[4]||!data[5]) { DebugTrace1("%s: ALL Anm Param is not Exist\n",req->name); goto done; }
    req->unitSet=FindUnitSet(req->name);
    if(req->unitSet==0) {
      if(!MakeSpxSprites(req,data[1],data[2])) goto done;
      if(!MakeSpxUnits(req,data[4])) goto done;
    }
    i=MakeSpxAnimes(req,data[5]);
    break;
  case 0x16:
    if(!data[2]||!data[4]) { DebugTrace1("%s: ALL Anm Param is not Exist\n",req->name); goto done; }
    if(!MakeSpxSprites(req,data[1],data[2])) goto done;
    i=MakeSpxUnits(req,data[4]);
    break;
  case 6:
    g_pictureFromSpr=1;
    i=DrawSprPictureAt(data[1],data[2],req->index,req->x,req->y,req->alpha,req->flags,req->surface);
    break;
  case 0x3c6:
    if(!data[2]||!data[6]||!data[7]||!data[8]||!data[9]) {
      DebugTrace0("ALL NC Param is not Exist\n");
      req->index=-1;
      goto done;
    }
    i=MakeBustup(req,data[1],data[2],data[6],data[7],data[8],data[9]);
    goto setresult;
  case 0x406:
    if(!data[2]||!data[10]) { req->index=-1; goto done; }
    i=MakeFaceSprites(req,data[1],data[2],data[10]);
setresult:
    req->index=i;
    if(i==-1) goto done;
    r=1; goto done;
  case 0x2006:
    if(!data[2]||!data[0xd]) { DebugTrace0("ALL SlgMap Param is not Exist\n"); goto done; }
    req->slgMapSet=FindSlgMapSet(req->name);
    if(req->slgMapSet==0) {
      if(!MakeSpxSprites(req,data[1],data[2])) goto done;
      i=MakeSpxSlgMap(req,data[0xd]);
    } else i=1;
    break;
  default: goto done;
  }
  if(i==0) goto done;
success:
  r=1;
done:
  return r;
}

unsigned short ByteSwap16(unsigned short);
/* Chunk 10: the faces, each a picture of 80x96 with its lips' frames under it (lipsY: their first's row, 32 high;
   two more at rows 96 and 128). */
struct FaceEntry { unsigned short face, lips, field_04, lipsY; unsigned short pad[4]; };

/* A face (req->index, from 1): its picture drawn on req->target at the window's corner (32,354) or in the window
   itself (16,16 in it), its lips' three frames made sprites and the face's own (g_faceParts).
   Returns its lips' number (FaceEntry's lips), -1 if it isn't there. */
int MakeFaceSprites(SpxRequest* req,int palette,int image,unsigned short* table){
int DrawSprPictureOn(...),BltSurface(...),GetSurface(...),NewSpriteFromSurface(...),WindowBltToSprite(...);

RECT r,d;
int height=0;int result;
unsigned short count=ByteSwap16(*table);table+=8;
unsigned short i=0;FaceEntry* entry;
if(count>0){for(;i<count;++i){entry=(FaceEntry*)table+i;if(ByteSwap16(entry->face)==req->index-1)goto found;}
return -1;
found:
height=((int(__cdecl*)(unsigned short))ByteSwap16)(entry->lipsY);result=ByteSwap16(entry->lips);}
if(!(unsigned short)height)return -1;
DrawSprPictureOn(palette,image,req->index-1,0,12);
int x,y,yy;
if(req->target){
x=32;y=354;
((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&r,0,0,80,96);
((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&d,x,y,112,450);
BltSurface(12,r,req->target,d,req->flags);
g_faceParts[3]=NewSpriteFromSurface(x,y,GetSurface(12),&r,0);
}else if(req->window){
x=16;y=x;
((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&r,0,0,80,96);
((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&d,x,x,96,112);
g_faceParts[3]=NewSpriteFromSurface(x,x,GetSurface(12),&r,0);
WindowBltToSprite(req->window,0,r,d,12,1);
}else{volatile int* hp=&height;x=*hp;y=*hp;}
((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&r,0,(unsigned short)height,80,(unsigned short)height+32);
yy=y+(unsigned short)height;
g_faceParts[0]=NewSpriteFromSurface(x,yy,GetSurface(12),&r,0);
((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&r,0,96,80,128);
g_faceParts[1]=NewSpriteFromSurface(x,yy,GetSurface(12),&r,0);
((int(__stdcall*)(RECT*,int,int,int,int))SetRect)(&r,0,128,80,160);
g_faceParts[2]=NewSpriteFromSurface(x,yy,GetSurface(12),&r,0);
return result;
}


/* A bust-up's chunks (LoadBustup), records of 16 bytes, big-endian, each chunk's first record its header: its
   count (and chunk 2's: the mode, 1 for pictures at their size, else doubled; chunk 7's: the default offset).
   Chunk 2's records are .spr pictures' (sprite.h's SprPicture). */
struct SprRecordHeader { unsigned short count, mode, x, y; unsigned short pad[4]; };
struct BustupEntry {        /* chunk 6: the bust-ups */
    unsigned short unit;        /* +0x00 its number (SpxRequest's unit) */
    unsigned short result;      /* +0x02 what LoadBustup answers */
    unsigned short eye;         /* +0x04 (the largest is counted for the eyes' sprites) */
    unsigned short mouth;       /* +0x06 (and for the mouth's) */
    unsigned short eyeFrames;   /* +0x08 its eyes' frames (chunk 8), from firstEye */
    unsigned short firstEye;    /* +0x0A */
    unsigned short mouthFrames; /* +0x0C its mouth's (chunk 9), from firstMouth */
    unsigned short firstMouth;  /* +0x0E */
};
struct BustupPose { unsigned short body, field_02; short x, y; unsigned short pad[4]; };   /* chunk 7: the body */
struct BustupFrame { unsigned short sprite, field_02; short x, y; unsigned field_08, duration; };   /* chunks 8, 9 */

void MakeBustupPart(int*,unsigned,int,int,int,short,short,int,int,int);

/* The chunks' records swapped into the copies made of them (d1..d5, without their headers); the eyes' and the
   mouth's sprites counted (g_bustupEyeCount, g_bustupMouthCount: the largest number used, plus one). */
void SwapBustupRecords(SprPicture*d1,SprPicture*s1,unsigned n1,BustupEntry*d2,BustupEntry*s2,unsigned n2,BustupPose*d3,BustupPose*s3,unsigned n3,BustupFrame*d4,BustupFrame*s4,unsigned n4,BustupFrame*d5,BustupFrame*s5,unsigned n5) {  unsigned ByteSwap32(unsigned); unsigned m=0,k=0;
++s1;for(;n1>0;--n1,++d1,++s1) { *d1=*s1;
d1->width=((int (*)(unsigned short))ByteSwap16)(d1->width);
d1->height=((int (*)(unsigned short))ByteSwap16)(d1->height);
d1->format=((int (*)(unsigned short))ByteSwap16)(d1->format);
d1->offset=ByteSwap32(d1->offset);
d1->packedSize=ByteSwap32(d1->packedSize);
}
++s2;for(;n2>0;--n2,++d2,++s2) { *d2=*s2;
d2->unit=((int (*)(unsigned short))ByteSwap16)(d2->unit);
d2->result=((int (*)(unsigned short))ByteSwap16)(d2->result);
d2->eye=((int (*)(unsigned short))ByteSwap16)(d2->eye);
d2->mouth=((int (*)(unsigned short))ByteSwap16)(d2->mouth);
d2->eyeFrames=((int (*)(unsigned short))ByteSwap16)(d2->eyeFrames);
d2->firstEye=((int (*)(unsigned short))ByteSwap16)(d2->firstEye);
d2->mouthFrames=((int (*)(unsigned short))ByteSwap16)(d2->mouthFrames);
d2->firstMouth=((int (*)(unsigned short))ByteSwap16)(d2->firstMouth);
if(d2->eye>m) m=d2->eye;if(d2->mouth>k) k=d2->mouth;
}
++s3;for(;n3>0;--n3,++d3,++s3) { *d3=*s3;
d3->body=((int (*)(unsigned short))ByteSwap16)(d3->body);
d3->x=((int (*)(unsigned short))ByteSwap16)(d3->x);
d3->y=((int (*)(unsigned short))ByteSwap16)(d3->y);
}
++s4;for(;n4>0;--n4,++d4,++s4) { *d4=*s4;
d4->sprite=((int (*)(unsigned short))ByteSwap16)(d4->sprite);
if(d4->sprite>m) m=d4->sprite;
d4->x=((int (*)(unsigned short))ByteSwap16)(d4->x);
d4->y=((int (*)(unsigned short))ByteSwap16)(d4->y);
d4->duration=ByteSwap32(d4->duration);
}
++s5;for(;n5>0;--n5,++d5,++s5) { *d5=*s5;
d5->sprite=((int (*)(unsigned short))ByteSwap16)(d5->sprite);
if(d5->sprite>k) k=d5->sprite;
d5->x=((int (*)(unsigned short))ByteSwap16)(d5->x);
d5->y=((int (*)(unsigned short))ByteSwap16)(d5->y);
}
g_bustupEyeCount=m+1;g_bustupMouthCount=k+1;}

/* One sprite of the bust-up (into *p, unless it is made): picture id of chunk 2 decoded on the work surface, put at
   (x, y) scaled, plus the offset. */
void MakeBustupPart(int* p,int id,int palette,int image,unsigned short scale,short x,short y,unsigned short ox,unsigned short oy,SprPicture* pictures){
int DrawSprPictureOn(...);int GetSurface(...);int NewSpriteFromSurface(...);
int r[4];
if(*p)return;
SprPicture* e=&pictures[id];
((int(__stdcall*)(void*,int,int,int,int))SetRect)(r,0,0,e->width*scale,e->height*scale);
DrawSprPictureOn(palette,image,id,0,12);
*p=NewSpriteFromSurface(x*scale+ox*2,y*scale+oy*2,GetSurface(12),r,0);
}

/* The body's, the eyes' and the mouth's sprites. */
void MakeBustupParts(BustupEntry* entry,BustupPose* pose,BustupFrame* eye,BustupFrame* mouth,int palette,int image,int scale,int ox,int oy,int pictures) {
 MakeBustupPart(&g_bustupBody,pose->body,palette,image,scale,pose->x,pose->y,ox,oy,pictures);
 for(unsigned i=0;i<entry->eyeFrames;eye++,++i) MakeBustupPart(g_bustupEyes+eye->sprite,eye->sprite,palette,image,scale,eye->x,eye->y,ox,oy,pictures);
 for(i=0;i<entry->mouthFrames;mouth++,++i) MakeBustupPart(g_bustupMouths+mouth->sprite,mouth->sprite,palette,image,scale,mouth->x,mouth->y,ox,oy,pictures);
}

/* The bust-up's three handle tasks: the eyes blinking through their frames (sprite, duration), the mouth talking,
   and the bust-up itself at the pose's place on plane. */
void StartBustupAnimes(int unit,BustupEntry* entry,BustupPose* pose,BustupFrame* eye,BustupFrame* mouth,unsigned scale,int plane,unsigned ox,unsigned oy){
int StartEyeBlink(...),StartTalkAnime(...),StartBustup(...);
EyeBlinkData*o=new EyeBlinkData;
BlinkStep*q=(BlinkStep*)::operator new((unsigned)entry->eyeFrames*sizeof(BlinkStep));o->lastStep=entry->eyeFrames-1;
unsigned i=0;if(i<entry->eyeFrames){BlinkStep*r=q;do{r->cell=eye->sprite;r->wait=eye->duration;r++;eye++;++i;}while(i<entry->eyeFrames);}
g_bustupBlink=StartEyeBlink(plane,o,q,0,0,q->cell,g_bustupEyes);
TalkAnimeData*t=new TalkAnimeData;
g_bustupTalk=StartTalkAnime(plane,t,0,0,mouth->sprite,g_bustupMouths);
int w=pose->x*(scale&65535);int height=pose->y*(scale&65535);w+=(ox&65535)*2;height+=(oy&65535)*2;
g_bustup=StartBustup(plane,unit,w,height,g_bustupBody,g_bustupBlink,g_bustupTalk);
}

EyeBlinkData::~EyeBlinkData() {}

TalkAnimeData::~TalkAnimeData() {}

/* A bust-up (LoadBustup): its chunks 2 and 6..9 swapped into copies, its sprites made and its tasks started. Returns
   the entry's result, -1 if the unit or the pose isn't there. */
unsigned MakeBustup(SpxRequest* req,int palette,SprRecordHeader*s1,SprRecordHeader*s2,SprRecordHeader*s3,SprRecordHeader*s4,SprRecordHeader*s5){

unsigned short a=((int (*)(unsigned short))ByteSwap16)(s2->count),b=((int (*)(unsigned short))ByteSwap16)(s3->count);
if((unsigned short)req->unit>=a||(unsigned short)req->pose>=b)return -1;
unsigned short w=(unsigned short)req->x,h=(unsigned short)req->y;
if(w==65535)w=((int (*)(unsigned short))ByteSwap16)(s3->x);if(h==65535)h=((int (*)(unsigned short))ByteSwap16)(s3->y);
unsigned short n1=((int (*)(unsigned short))ByteSwap16)(s1->count),mode=((int (*)(unsigned short))ByteSwap16)(s1->mode),n2=((int (*)(unsigned short))ByteSwap16)(s2->count),n3=((int (*)(unsigned short))ByteSwap16)(s3->count),n4=((int (*)(unsigned short))ByteSwap16)(s4->count),n5=((int (*)(unsigned short))ByteSwap16)(s5->count);
int scale=mode!=1?2:1;
SprPicture*d1=(SprPicture*)::operator new(n1*16);BustupEntry*d2=(BustupEntry*)::operator new(n2*16);BustupPose*d3=(BustupPose*)::operator new(n3*16);BustupFrame*d4=(BustupFrame*)::operator new(n4*16),*d5=(BustupFrame*)::operator new(n5*16);
SwapBustupRecords(d1,(SprPicture*)s1,n1,d2,(BustupEntry*)s2,n2,d3,(BustupPose*)s3,n3,d4,(BustupFrame*)s4,n4,d5,(BustupFrame*)s5,n5);
unsigned i=0;BustupEntry*r=d2;for(;i<n2;++i,++r)if(r->unit==(unsigned)req->unit)break;if(i==n2)r=d2;
BustupPose*t=d3+(unsigned)req->pose;BustupFrame*u=d4+r->firstEye,*v=d5+r->firstMouth;
g_bustupEyes=(int*)::operator new(g_bustupEyeCount*4);g_bustupMouths=(int*)::operator new(g_bustupMouthCount*4);g_bustupBody=0;
for(i=0;i<g_bustupEyeCount;++i)g_bustupEyes[i]=0;for(i=0;i<g_bustupMouthCount;++i)g_bustupMouths[i]=0;
/* (called with the offset as unsigned shorts: as the game's code passes it) */
((void(*)(BustupEntry*,BustupPose*,BustupFrame*,BustupFrame*,int,int,int,unsigned short,unsigned short,int))MakeBustupParts)(r,t,u,v,palette,(int)s1,scale,w,h,(int)d1);
((void(*)(int,BustupEntry*,BustupPose*,BustupFrame*,BustupFrame*,unsigned,int,unsigned short,unsigned short))StartBustupAnimes)(req->unit,r,t,u,v,scale,req->target,w,h);
unsigned result=r->result;::operator delete((void*)d1);::operator delete((void*)d2);::operator delete((void*)d3);::operator delete((void*)d4);::operator delete((void*)d5);return result;
}

/* Chunk 2's pictures, each made a sprite of its own (on a pool surface while it is decoded): req's sprIds. */
int MakeSpxSprites(SpxRequest* req,int palette,unsigned short*data){
int ByteSwap32(int);
int CreatePoolSurface(...),GetPoolSurface(...),ReleasePoolSurface(...),DrawSprPictureAt(...),NewSpriteFromSurface(...);
req->sprIds=0;req->sprCount=0;
unsigned short n=((int (*)(unsigned short))ByteSwap16)(data[0]);unsigned short mode=((int (*)(unsigned short))ByteSwap16)(data[1]);((int (*)(unsigned short))ByteSwap16)(data[2]);
unsigned short scale=mode==1?1:2;SprPicture*recs=(SprPicture*)::operator new(n*16);int*out=(int*)::operator new(n*4);
memcpy(recs,data+8,n*16);
SprPicture*r=recs;for(unsigned i=0;i<n;i++,r++){
r->width=((int (*)(unsigned short))ByteSwap16)(r->width);r->height=((int (*)(unsigned short))ByteSwap16)(r->height);r->format=((int (*)(unsigned short))ByteSwap16)(r->format);r->palette=((int (*)(unsigned short))ByteSwap16)(r->palette);
r->offset=ByteSwap32(r->offset);r->packedSize=ByteSwap32(r->packedSize);
if(r->width&&r->height){
int bitmap=CreatePoolSurface(r->width*scale,r->height*scale);
int surface=GetPoolSurface(bitmap);RECT rect;
SetRect(&rect,0,0,r->width*scale,r->height*scale);
DrawSprPictureAt(palette,data,i,0,0,req->alpha,0,surface);
out[i]=NewSpriteFromSurface(0,0,surface,&rect,req->key);ReleasePoolSurface(bitmap);
}else out[i]=0;}
req->sprIds=(int)out;req->sprCount=n;::operator delete((void*)recs);return 1;
}

/* Chunks 4 and 5: their header, then a record per unit or animation (where its data is, and its count), then the
   data: a unit's parts (40 bytes each), an animation's frames (4 bytes each). */
struct SprListEntry { int offset; unsigned short count; unsigned short pad[5]; };

/* Chunk 4's units made a unit set (sprite.h), named as the file, over chunk 2's sprites. */
int MakeSpxUnits(SpxRequest* req,unsigned short*data){
int ByteSwap32(int);int AddUnitSet(...);
req->unitSet=0;unsigned short num=((int (*)(unsigned short))ByteSwap16)(*data);int mode=((int (*)(unsigned short))ByteSwap16)(data[1]);unsigned n=num;
char*buf=(char*)::operator new(n*16);memcpy(buf,data+8,n*16);
char*src=(char*)data+(n+1)*16;unsigned short**out=(unsigned short**)::operator new(n*4);
/* (through a pointer to each record's count, its offset 4 bytes before: steering, the game's code addresses them so) */
if(n>0){unsigned short*count=&((SprListEntry*)buf)->count;unsigned short**dst=out;unsigned left=n;do{
*(int*)(count-2)=ByteSwap32(*(int*)(count-2));unsigned short size=((int (*)(unsigned short))ByteSwap16)(*count);*count=size;
*dst=(unsigned short*)::operator new((unsigned)size*40+2);**dst=*count;memcpy(*dst+1,src,(unsigned)*count*40);src+=(unsigned)*count*40;count+=8;++dst;}while(--left);}
req->unitSet=AddUnitSet(req->name,req->sprCount,req->sprIds,num,mode&65535,out);::operator delete((void*)buf);return 1;
}

/* Chunk 5's animations made an animation set over the unit set (MakeSpxUnits'). */
int MakeSpxAnimes(SpxRequest* req,unsigned short*data){
int ByteSwap32(int);int AddAnimeSet(...);
req->animeSet=0;unsigned n=((int (*)(unsigned short))ByteSwap16)(*data)&65535;char*buf=(char*)::operator new(n*16);memcpy(buf,data+8,n*16);
SprListEntry*r=(SprListEntry*)buf;unsigned i;for(i=n;i>0;--i){r->offset=ByteSwap32(r->offset);r->count=((int (*)(unsigned short))ByteSwap16)(r->count);r++;}
char*src=(char*)data+(n+1)*16;unsigned short**out=(unsigned short**)::operator new(n*4);
if(n>0){unsigned short*count=&((SprListEntry*)buf)->count;unsigned short**dst=out;unsigned left=n;do{*dst=(unsigned short*)::operator new(((unsigned)*count<<2)+2);**dst=*count;memcpy(*dst+1,src,((unsigned)*count<<2));src+=(unsigned)*count*4;count+=8;++dst;}while(--left);}
req->animeSet=AddAnimeSet(req->name,req->unitSet,n,out);::operator delete((void*)buf);return 1;
}

int MakeSpxSlgMap(SpxRequest* req, short* data)
{
    int AddSlgMapSet(int, int, int, int, int, void*);

    req->slgMapSet = 0;
    unsigned short count = ((int (*)(unsigned short))ByteSwap16)(data[0]);
    unsigned short mode = ((int (*)(unsigned short))ByteSwap16)(data[1]);
    req->slgMapSet = AddSlgMapSet(req->name, req->sprCount, req->sprIds, count, mode, data + 8);
    return 1;
}

void DrawSprPictureOn(int,int,int,int,int);
int GetSurface(int,void*,int);
int NewSpriteFromSurface(int,int,int);

#pragma function(memcpy)


int GetSurface(...);

/* A .spr file's picture (its chunks 1 and 2) decoded on a surface by number (LoadSprFileOn) or on a surface, at
   0,0, not cached (GetSprPicture: the picture's size and format). */
int LoadSprFileOn(int name,int key,int surface,int flags){return LoadSprFile(name,key,GetSurface(surface),flags);}

int LoadSprFile(int data,int key,int a3,int a4){

int FileOpenRead(...),ReadSprHeader(...),FileClose(...),FileSeek(...),FileRead(...),GetSprPicture(...),DrawSprPictureData(...);
unsigned int w,h;int ret;int n;int pal;unsigned int fmt;char* img;int off;int info[4];char name[32];
SprHeader hdr;
int* e;
int file;int size;char* tmp;
pal=0;
img=0;
ret=0;
file=FileOpenRead(data);
if(file==-1)return 0;
if(!ReadSprHeader(file,(int*)&hdr)){FileClose(file);return 0;}
e=(int*)hdr.chunks-1;   /* (each chunk seen from 4 bytes before it: e[1] its offset, e[2] size, e[3] id; steering:
                           the game's code addresses them so) */
n=15;
do{
if(e[3])switch(e[3]){
case 1:
pal=(int)::operator new(e[2]);
FileSeek(file,e[1],0);
FileRead(file,pal,e[2]);
break;
case 2:
FileSeek(file,e[1],0);
FileRead(file,name,0x20);
if(GetSprPicture(name,key,info,&w,&h,&fmt)){
size=((w&0xffff)+1)*16;
tmp=(char*)::operator new(size);
FileSeek(file,e[1],0);
FileRead(file,tmp,size);
if(GetSprPicture(tmp,key,info,&w,&h,&fmt)){
off=info[2];
img=(char*)::operator new(info[3]);
FileSeek(file,off,1);
FileRead(file,img,info[3]);
}
::operator delete((void*)tmp);
}
break;
}
e+=4;
}while(--n);
FileClose(file);
if(pal){
if(img){
ret=DrawSprPictureData(pal,img,info,h&0xffff,fmt&0xffff,0,0,0x100,a4,a3);
g_pictureFromSpr=1;
}
::operator delete((void*)pal);
}
if(img)::operator delete((void*)img);
return ret;
}

/* A .spr in memory (its header, then its chunks): its picture decoded (as LoadSprFile does from a file). */
int DecodeSprMemoryOn(char* data,int key,int surface,int flags){return DecodeSprMemory(data,key,GetSurface(surface),flags);}

int DecodeSprMemory(char* data,int key,int a3,int a4){

int CheckSprHeader(...),GetSprPicture(...),DrawSprPictureData(...);
unsigned int w,h;int ret;int n;int pal;unsigned int fmt;char* img;int off;int info[4];char name[32];
SprHeader hdr;
SprChunk* e;
int size;char* tmp;
pal=0;
img=0;
ret=0;
memcpy(&hdr,data,0x100);
if(!CheckSprHeader(&hdr))return 0;
e=hdr.chunks;
n=15;
do{
if(e->id)switch(e->id){
case 1:
pal=(int)::operator new(e->size);
memcpy((void*)pal,(const void*)(data+e->offset),e->size);
break;
case 2:
memcpy(name,data+e->offset,0x20);
if(GetSprPicture(name,key,info,&w,&h,&fmt)){
size=((w&0xffff)+1)*16;
tmp=(char*)::operator new(size);
memcpy(tmp,data+e->offset,size);
if(GetSprPicture(tmp,key,info,&w,&h,&fmt)){
off=info[2];
img=(char*)::operator new(info[3]);
memcpy(img,data+e->offset+off+size,info[3]);
}
::operator delete((void*)tmp);
}
break;
}
e++;
}while(--n);
if(pal){
if(img){
ret=DrawSprPictureData(pal,img,info,h&0xffff,fmt&0xffff,0,0,0x100,a4,a3);
g_pictureFromSpr=1;
}
::operator delete((void*)pal);
}
if(img)::operator delete((void*)img);
return ret;
}

/* A picture file (a .spr's first picture, or else a bitmap) at (x, y) on a surface by number; flags: the .spr's
   decoding flags, the bitmap's colour. */
int LoadPicture(const char* name,int x,int y,int flags,int surface){int LoadSpxAt(...);int LoadBitmapFile(...);int r=LoadSpxAt(name,0,x,y,surface,flags);if(r==1)return r;r=LoadBitmapFile(name,x,y,flags,surface);g_pictureFromSpr=0;return r;}

/* The last picture's bounds (LoadPicture's: a bitmap's or a .spr's). */
void GetLastPictureRect(RECT* out){int GetBitmapRect(...);int GetLastSpriteRect(...);switch(g_pictureFromSpr){case 0:GetBitmapRect(out);break;case 1:GetLastSpriteRect(out);break;}}

/* Picture index of a .spr (its chunks 1 and 2) decoded at (x, y) on a surface by number (LoadSpxAt) or on a surface
   (LoadSpxOnSurface); the chunks go in the sprite cache. Returns 1 if done. */
int LoadSpx(const char* name, int index, int surface, int flags) {
    int LoadSpxAt(...);
    return LoadSpxAt(name, index, 0, 0, surface, flags);
}

int LoadSpxAt(const char* name,int index,int x,int y,int surface,int flags){int GetSurface(...);int LoadSpxOnSurface(...);return LoadSpxOnSurface(name,index,x,y,GetSurface(surface),flags);}

int LoadSpxOnSurface(const char* name,int index,int x,int y,int surface,int flags){int LoadSpxSplitData(...);SpxRequest s;s.surface=surface;s.flags=flags;s.x=x;s.y=y;s.index=index;s.name=(int)name;s.useCache=1;return LoadSpxSplitData(name,&s,6);}

int LoadBg(const char* name, int surface, int flags) {
    int LoadSpx(...);
    return LoadSpx(name, 0, surface, flags);
}

unsigned char* LoadHitAreas(const char* name) {
    int LoadSpxHitAreas(...);
    return (unsigned char*)LoadSpxHitAreas(name, 0);
}

/* A .spr's chunk 12 (big-endian): a 16-byte header (its first word the count of lists), each list's entry, then the
   lists' records. */
struct SpxAreaList {
    int offset;                 /* +0x00 its records, from the end of the entries */
    unsigned short count;       /* +0x04 */
    unsigned char pad_06[10];
};
struct SpxAreaRecord {
    unsigned short spot;        /* +0x00 (only its low byte is kept) */
    unsigned short corners[4];  /* +0x02 */
    unsigned char pad_0A[6];
};
LAYOUT_CHECK(SpxAreaList, sizeof(SpxAreaList) == 16 && sizeof(SpxAreaRecord) == 16);

#pragma optimize("l", off)
/* The index-th list of hit areas of a .spr's chunk 12, made into a MapAreas (map.h): its count, then each area's
   spot and corners (still big-endian), 9 bytes each. */
unsigned char *LoadSpxHitAreas(const char* name,unsigned index){
int FileOpenRead(...),ReadSprHeader(...),FileClose(...),FileSeek(...),FileRead(...),ByteSwap32(...),DebugTrace0(...);
SprHeader header; unsigned char *data=0;
int file=FileOpenRead(name);
if(file==-1)return 0;
if(!ReadSprHeader(file,&header)){FileClose(file);return 0;}
int *entry=(int*)header.chunks-1;int n=15;   /* (seen from 4 bytes before each, as in LoadSprFile) */
do{if(entry[3] && entry[3]==12){
if(data)::operator delete((void*)data);
data=(unsigned char*)::operator new(entry[2]);
FileSeek(file,entry[1],0);FileRead(file,data,entry[2]);
}entry+=4;}while(--n);
FileClose(file);
unsigned count=((int (*)(unsigned short))ByteSwap16)(*(unsigned short*)data)&65535;
if(count<=index){DebugTrace0("RequestNo is too Large\n");return 0;}
SpxAreaList *list=(SpxAreaList*)(data+(index+1)*16);
unsigned num=((int (*)(unsigned short))ByteSwap16)(list->count);
int off=ByteSwap32(list->offset);
SpxAreaRecord *p=(SpxAreaRecord*)(data+(count+1)*16+off);
unsigned length=num&65535;
unsigned char *out=(unsigned char*)::operator new(length*9+1);
unsigned char *result=out;
*out++=(unsigned char)num;
if(length>0){do{
*out++=(unsigned char)((int (*)(unsigned short))ByteSwap16)(p->spot);
*(unsigned short*)out=p->corners[0];out+=2;
*(unsigned short*)out=p->corners[1];out+=2;
*(unsigned short*)out=p->corners[2];out+=2;
*(unsigned short*)out=p->corners[3];out+=2;
p++;
}while(--length);
}
return result;
}
#pragma optimize("", on)
/* A face (its number in kao.spr) in the message window. */
int LoadFace(int face) {
    int LoadFaceEx(...);
    return LoadFaceEx(face, 0, g_messageWindow, 1, 0);
}

/* A face of the adventure's drawn on a surface (at 32,354, the window's corner). */
int LoadAdvFaceOn(int face, int surface, int flags) {
    int LoadFaceOn(...);
    return LoadFaceOn(face, surface, flags, 0);
}

int LoadFaceOn(int face, int surface, int flags, int set) {
    int LoadFaceEx(...);
    return LoadFaceEx(face, surface, 0, flags, set);
}

/* set: 0 the adventure's faces (kao.spr), 1 the battles' (kaoslg.spr). Returns the face's lips' unit, or -1. */
int LoadFaceEx(int face, int surface, int window, int flags, int set)
{
  int ReadSprChunks(...);
  int MakeFace(...);
  if (g_faceSets.loaded[set] == 0) {
    if (ReadSprChunks(g_faceFiles[set], 0x406, g_faceSets.chunks[set]) == 0) {
      return -1;
    }
    g_faceSets.loaded[set] = 1;
  }
  return MakeFace(g_faceSets.chunks[set], face, surface, window, flags);
}

int MakeFace(int chunks,int face,int surface,int window,int flags){
  int DecodeSpxChunks(...);
SpxRequest s;
if(!surface&&!window)return -1;
s.target=surface;s.flags=flags;s.window=window;
s.index=face;
memset(g_faceParts,0,16);g_faceBlink=s.surface;   /* (s.surface: 0) */
if(!DecodeSpxChunks(chunks,&s,0x406))return -1;return s.index;
}

int GetFaceSprites(void) {
    return (int)g_faceParts;
}

int FreeFace(){int EndHandleVar(...);int FreeSpriteVar(...);EndHandleVar(&g_faceBlink);int*p=g_faceParts;do{FreeSpriteVar(p);++p;}while((int)p<(int)&g_faceBlink);return 1;}

void StartFaceBlink(int a,int b,int c,int d,int e){int StartRandomBlink(...);g_faceBlink=StartRandomBlink(a,b,c,d,e,g_faceParts);}

void StartWindowFaceBlink(int a,int b,int c,int d){int StartRandomBlinkEx(...);g_faceBlink=StartRandomBlinkEx(0,g_messageWindow,a,b,c,d,g_faceParts);}

void PauseFaceBlink(){int HideRandomBlink(...);int PauseHandle(...);HideRandomBlink(g_faceBlink);PauseHandle(g_faceBlink,1);}

void ResumeFaceBlink(void) {
    int PauseHandle(...);
    PauseHandle(g_faceBlink, 0);
}

int ClearFaceArea(int a,int b){int ClearSurfaceRect(int,RECT,int);RECT r;((int (__stdcall*)(RECT*,int,int,int,int))SetRect)(&r,32,354,112,450);ClearSurfaceRect(a,r,b);return 1;}

/* Fills the face's area of the message window's picture (its first sprite's surface). */
int FillFaceArea(int a){int FillSurfaceRect(IDirectDrawSurface*,RECT,int);RECT r;if(!g_messageWindow)return 0;((int (__stdcall*)(RECT*,int,int,int,int))SetRect)(&r,16,16,96,112);FillSurfaceRect(GetTexture(g_messageWindow->sprites[0])->surface,r,a);return 1;}

/* A bust-up (unit, in a pose) of a .spr on a plane, at its own offset (LoadBustup) or at one (in 2 pixels). */
int LoadBustup(const char* name, int pose, int unit, int plane) {
    int LoadBustupAt(...);
    return LoadBustupAt(name, pose, unit, 65535, 65535, plane);
}

int LoadBustupAt(const char* name,int pose,int unit,unsigned x,unsigned y,int plane){

int LoadSpxSplitData(...);
SpxRequest s;
s.target=plane;
s.x=x&65535;
s.flags=1;
s.y=y&65535;
s.pose=pose;
s.unit=unit;
s.useCache=1;
memset(&g_bustupBody,0,20);
memset(&g_bustup,0,12);
if(!LoadSpxSplitData(name,&s,0x3c6))return -1;return s.index;
}

void PauseBustup(void)
{
  int PauseHandle(...);
  PauseHandle(g_bustupBlink,1);
  PauseHandle(g_bustupTalk,1);
  return;
}

void ResumeBustup(){int PauseHandle(...);PauseHandle(g_bustupBlink,0);PauseHandle(g_bustupTalk,0);}

/* The bust-up's width (BustupData, anime.h), -1 without one. */
int GetBustupWidth(void)
{
  int GetBustupData(...);
  BustupData* data = (BustupData*)GetBustupData(g_bustup);
  if (data == 0) {
    return -1;
  }
  return data->width;
}

unsigned int GetBustupHeight(){int GetBustupData(...);BustupData* p=(BustupData*)GetBustupData(g_bustup);if(!p)return 0xffffffff;return p->height;}

int FreeBustup(){


int FreeSpriteVar(...),EndHandleVar(...);
if(!FreeSpriteVar(&g_bustupBody))return 0;
if(!EndHandleVar(&g_bustupBlink))return 0;
if(g_bustupEyes){for(unsigned i=0;i<g_bustupEyeCount;++i)if(g_bustupEyes[i])FreeSpriteVar(g_bustupEyes+i);::operator delete((void*)g_bustupEyes);g_bustupEyes=0;}
if(!EndHandleVar(&g_bustupTalk))return 0;
if(g_bustupMouths){for(unsigned i=0;i<g_bustupMouthCount;++i)if(g_bustupMouths[i])FreeSpriteVar(g_bustupMouths+i);::operator delete((void*)g_bustupMouths);g_bustupMouths=0;}
return EndHandleVar(&g_bustup)!=0;
}

/* A .spr's units (chunks 1, 2, 4) as a unit set, found or loaded (sprite.h); key: the sprites' colour key. */
int LoadUnitSet(const char* name) {
    int LoadUnitSetEx(...);
    return LoadUnitSetEx(name, 0);
}

int LoadUnitSetEx(const char* name,int key){int FindUnitSet(...);int LoadSpxSplitData(...);SpxRequest s;s.name=(int)name;s.key=key;s.unitSet=FindUnitSet(name);if(!s.unitSet)LoadSpxSplitData(name,&s,22);return s.unitSet;}

/* Releases the set a variable holds, and clears the variable. */
int ReleaseUnitSetVar(int *set)
{
  int ReleaseUnitSet(...);
  int held = *set;
  *set = 0;
  if (held != 0) {
    return ReleaseUnitSet(held);
  }
  return 0;
}

/* A .spr's animations (chunks 1, 2, 4, 5) as an animation set over its units, found or loaded (sprite.h). */
int LoadSpriteSet(const char* name) {
    int LoadAnimeSet(...);
    return LoadAnimeSet(name, 0);
}

int LoadAnimeSetAlpha(const char* name, int alpha) {
    int LoadAnimeSetEx(...);
    return LoadAnimeSetEx(name, 0, alpha);
}

int LoadAnimeSet(const char* name, int key) {
    int LoadAnimeSetEx(...);
    return LoadAnimeSetEx(name, key, 256);
}

int LoadAnimeSetEx(const char* name,int key,int alpha){int FindAnimeSet(...);int LoadSpxSplitData(...);SpxRequest s;s.name=(int)name;s.key=key;s.alpha=alpha;s.animeSet=FindAnimeSet(name);s.useCache=1;if(!s.animeSet)LoadSpxSplitData(name,&s,54);return s.animeSet;}

/* Releases the set a variable holds, and clears the variable. */
int ReleaseSpriteSet(int *set)
{
  int ReleaseAnimeSet(...);
  int held = *set;
  *set = 0;
  if (held != 0) {
    return ReleaseAnimeSet(held);
  }
  return 0;
}

/* A .spr's SLG map (chunks 1, 2, 13) as an SLG map set (sprite.h). */
int LoadSlgMapSet(const char* name) {
    int LoadSlgMapSetEx(...);
    return LoadSlgMapSetEx(name, 0);
}


#pragma intrinsic(memcpy)










int LoadSpxSplitData(...), FreeSpriteVar(...);



int LoadSlgMapSetEx(const char* name,int key) { SpxRequest s; s.name=(int)name; s.key=key; LoadSpxSplitData(name,&s,0x2006); return s.slgMapSet; }

/* Releases the set a variable holds, and clears the variable. */
int ReleaseSlgMapSetVar(int *set)
{
  int ReleaseSlgMapSet(...);
  int held = *set;
  *set = 0;
  if (held != 0) {
    return ReleaseSlgMapSet(held);
  }
  return 0;
}

/* The adventure's message window, in style 3. */
int ShowMessageWindow(void)
{
  int DebugTrace0(...);
  DebugTrace0("ADVShowWindow\n");
  if (CreateMessageWindow(3) != 0) {
    RedrawMessageWindow();
    return 1;
  }
  return 0;
}

int CreateMessageWindow(int style){

int DebugTrace0(...),WindowOpen(...),ClearSurface(...),LoadPicture(...),WindowBltToSprite(...),WindowClearText(...),WindowDrawPlane(...),ShowShadeMesEx(...);
RECT a,b,c,d;char text[256];
if(g_messageWindow){DebugTrace0("MessageWindow already Exsist!\n");return 0;}
int (__stdcall *setRect)(RECT*,int,int,int,int)=(int (__stdcall*)(RECT*,int,int,int,int))SetRect;
setRect(&a,16,338,624,466);setRect(&b,32,354,608,450);setRect(&c,124,366,596,438);
g_messageWindow=(CDdrawWindow*)WindowOpen(8,a,b,c,0xffffff,style);ClearSurface(12,1);
wsprintfA(text,"%swindow_b%s","sakura1\\system\\window\\",".spr");LoadPicture(text,0,0,0,12);
setRect(&d,0,0,608,128);WindowBltToSprite(g_messageWindow,0,d,d,12,1);
WindowClearText(g_messageWindow);WindowDrawPlane(8);ShowShadeMesEx(style);return 1;
}

int DestroyMessageWindow(void)
{
  int WindowClearText(...);
  int WindowClose(...);
  WindowClearText(g_messageWindow);
  HideShadeMes();
  WindowClose(&g_messageWindow);
  return 1;
}

void RedrawMessageWindow(void)
{
  int ClearSurface(...);
  int PaintRectEx(int,int,RECT,unsigned int,int);
  int GetSurface(int);
  int NewSpriteFromSurface(...);

  CDdrawWindow* w = g_messageWindow;
  if (g_messageWindow != 0) {
    /* the frame's sprite again, its base colour drawn on the work surface first */
    ClearSurface(12,1);
    unsigned style = w->style;
    if (style < 6 || 9 < style) {
      PaintRectEx(12,w->baseColor,w->inner,style,4);
    }
    FreeSpriteVar(&w->sprites[1]);
    int y = w->frame.top, x = w->frame.left;    /* (read before the call, as the window's constructor does) */
    w->sprites[1] = NewSpriteFromSurface(x,y,GetSurface(12),&w->frame,0);
    RedrawShadeMes();
  }
}

/* Text of double-byte characters drawn on a window (WindowDrawSpriteText), one character every 24 pixels, in MS Gothic
   24 high ("\202l\202r \203S\203V\203b\203N": its name in Shift-JIS), dark grey with a light grey shadow. */
int DrawGothicText(int window,char* text,int x,int y){
int WindowDrawSpriteText(...);
LOGFONTA f;
f.lfHeight=24;f.lfWidth=12;f.lfEscapement=0;f.lfOrientation=0;f.lfWeight=500;f.lfItalic=0;f.lfUnderline=0;f.lfStrikeOut=0;f.lfCharSet=SHIFTJIS_CHARSET;f.lfOutPrecision=0;f.lfClipPrecision=0;f.lfQuality=0;f.lfPitchAndFamily=FIXED_PITCH|FF_MODERN;
lstrcpy(f.lfFaceName,"\202l\202r \203S\203V\203b\203N");HFONT font=CreateFontIndirectA(&f);
char* p=text;int n=lstrlen(p)/2;
for(int i=0;i<n;i++){char buf[3];memset(buf,0,3);*(short*)buf=*(short*)p;WindowDrawSpriteText(window,0,buf,x+i*24,y,(HFONT)Port_ChoiceFont((int)font),0xf0f0f,0xc0c0c0);p+=2;}   /* PORT: -english, an English choice has a font of its own */
if(font)DeleteObject(font);return 1;
}

void PrintMessage(int a0, int a1) {
    int PrintMessageEx(...);
    PrintMessageEx(a0, a1, 100);
}

void PrintMessageText(int a0, int a1) {
    int PrintMessageEx(...);
    PrintMessageEx(a0, 0, a1);
}

int PrintMessageEx(const char* a,const char* b,int c) { int StartText(...); int SetHandleAutoClear(...);  int n=lstrlen(a),m=lstrlen(b); int len=n+m+3; char* p=(char*)::operator new(len); memset(p,0,len); memcpy(p,a,n); memcpy(p+n+2,b,m); g_messageText=StartText(g_messageWindow,0,0,p,c); SetHandleAutoClear(&g_messageText); return 1;}

void EndMessageText() {  int EndText(...); EndText(g_messageText); g_messageText=0; }

bool IsMessageTextDone(void)
{
  return g_messageText == 0;
}

void ClearMessageWindow(void) {
    int WindowClearSpriteText(...);
    WindowClearSpriteText(g_messageWindow, 0);
}

/* A choice (SELECT, LIPS): StartLips with the message's text and its time limit (0: none). */
int StartLipsChoice(int text, unsigned short timeLimit)
{
  int StartLips(...);
  StartLips(text,timeLimit);
  return 1;
}

void ShowShadeBg(void) {
    int ShowShadeBgEx(...);
    ShowShadeBgEx(3);
}

void ShowShadeBgEx(int mode) {



int ClearSurface(...),LoadSpx(...),BltScreen(...),SetSpriteAlpha(...),DrawSpriteOn(...),NewSpriteFromSurface(...),GetSurface(...),ClearSurfaceRect(...),PutSprite(...);
if(g_shadeBgTask) HideShadeBg();
if(g_shadeBg) FreeSpriteVar(&g_shadeBg);
ClearSurface(12,1);
if(!LoadSpx("sakura1\\system\\window\\shade_wa.spr",0,12,0)) return;
int (__stdcall *const sr)(RECT*,int,int,int,int)=(int (__stdcall*)(RECT*,int,int,int,int))SetRect;
RECT r;
sr(&r,0,0,576,320);
int obj=NewSpriteFromSurface(0,0,GetSurface(12),&r,0);
switch(mode){
case 2: case 3: case 4: case 5:
ClearSurface(12,1);BltScreen(4,12,0);SetSpriteAlpha(obj,127);DrawSpriteOn(obj,40,24,12,1);
sr(&r,32,16,608,336);ClearSurfaceRect(12,r,1);
sr(&r,40,24,616,344);
g_shadeBg=NewSpriteFromSurface(0,0,GetSurface(12),&r,0);FreeSpriteVar(&obj);break;
case 6: case 7: case 8: case 9:
g_shadeBg=obj;SetSpriteAlpha(obj,127);break;
default:g_shadeBg=obj;SetSpriteAlpha(obj,256);break;
}
g_shadeBgTask=PutSprite("ShowShadeBG",g_shadeBg,8,8,5,1,0,0);
}

void func_0041ED00(void) {
}

void HideShadeBg(void)
{
  int RemoveSprBufVarChecked(...);
  int FreeSpriteVar(...);
  if (g_shadeBgTask != 0) {
    RemoveSprBufVarChecked(&g_shadeBgTask);
  }
  if (g_shadeBg != 0) {
    FreeSpriteVar(&g_shadeBg);
  }
}

void ShowShadeMes(void) {
    int ShowShadeMesEx(...);
    ShowShadeMesEx(3);
}

void ShowShadeMesEx(int a) {int MakeShadeMes(...); int PutSprite(...);  if(g_messageWindow) {if(g_shadeMesTask)HideShadeMes(); MakeShadeMes(a); g_shadeMesTask=PutSprite("ShowShadeMes",g_shadeMes,24,346,8,1,2047,0);} }

void MakeShadeMes(int style)
{
 int ClearSurface(...),LoadSpx(...),BltScreen(...),SetSpriteAlpha(...),DrawSpriteOn(...),FreeSpriteVar(...),NewSpriteFromSurface(...),GetSurface(...);
 if(g_shadeMes) FreeSpriteVar(&g_shadeMes);
 ClearSurface(0xc,1);
 if(!LoadSpx("sakura1\\system\\window\\shade_wb.spr",0,0xc,0)) return;
 int (__stdcall *sr)(RECT*,int,int,int,int)=(int (__stdcall*)(RECT*,int,int,int,int))SetRect;
 RECT r;
 sr(&r,0,0,0x260,0x80);
 int obj=NewSpriteFromSurface(0,0,GetSurface(0xc),&r,0);
 switch(style) {
 case 2: case 3: case 4: case 5:
  ClearSurface(0xc,1);
  BltScreen(4,0xc,0);
  SetSpriteAlpha(obj,0x7f);
  DrawSpriteOn(obj,0x18,0x15a,0xc,0);
  sr(&r,0x18,0x15a,0x278,0x1da);
  g_shadeMes=NewSpriteFromSurface(0,0,GetSurface(0xc),&r,0);
  FreeSpriteVar(&obj);
  return;
 case 6: case 7: case 8: case 9:
  g_shadeMes=obj;
  SetSpriteAlpha(obj,0x7f);
  return;
 default:
  g_shadeMes=obj;
  SetSpriteAlpha(obj,0x100);
  return;
 }
}

void HideShadeMes(void)
{
  int RemoveSprBufVarChecked(...);
  int FreeSpriteVar(...);
  if (g_shadeMesTask != 0) {
    RemoveSprBufVarChecked(&g_shadeMesTask);
  }
  if (g_shadeMes != 0) {
    FreeSpriteVar(&g_shadeMes);
  }
}

/* The window's shade again, pushed in (Push), popped out (Pop) or as it was (Redraw): the same but for the task's
   name and its mode (4, 8). */
void PushShadeMes(void) {
  int PutSprite(...);
  CDdrawWindow* w = g_messageWindow;
  if (w) {
    if (g_shadeMesTask) HideShadeMes();
    MakeShadeMes(w->style);
    g_shadeMesTask = PutSprite("PushShadeMes",g_shadeMes,24,346,4,1,2047,0);
  }
}

void PopShadeMes(void) {
  int PutSprite(...);
  CDdrawWindow* w = g_messageWindow;
  if (w) {
    if (g_shadeMesTask) HideShadeMes();
    MakeShadeMes(w->style);
    g_shadeMesTask = PutSprite("PopShadeMes",g_shadeMes,24,346,8,1,2047,0);
  }
}


void RedrawShadeMes(void) {
  int PutSprite(...);
  CDdrawWindow* w = g_messageWindow;
  if (w) {
    if (g_shadeMesTask) HideShadeMes();
    MakeShadeMes(w->style);
    g_shadeMesTask = PutSprite("RedrawShadeMes",g_shadeMes,24,346,8,1,2047,0);
  }
}

/* The cross-fade (anime.h's HANDLE_CROSS_FADE) from the snapshot to the plane, over a part of the screen (the whole
   by default), at a speed; one at a time: IsCrossFadeDone once its task is over (its handle cleared). */
void StartCrossFade(int plane, int speed) {
    int StartCrossFadeEx(...);
    StartCrossFadeEx(plane, speed, 1);
}

void StartCrossFadeEx(int plane,int speed,int mode) {RECT r; ((int (__stdcall*)(RECT*,int,int,int,int))SetRect)(&r,0,0,640,480); StartCrossFadeRectEx(plane,speed,r,mode);}

void StartCrossFadeRect(int plane,int speed,RECT r) {StartCrossFadeRectEx(plane,speed,r,1);}

void StartCrossFadeRectEx(int plane,int speed,RECT r,int mode) {int StartCrossFadeTask(...); int SetHandleAutoClear(...);  g_crossFade=StartCrossFadeTask(plane,speed,r,mode); SetHandleAutoClear(&g_crossFade);}

bool IsCrossFadeDone(void)
{
  return g_crossFade == 0;
}

/* The screen's fade (FadeScreen's level, display.h) from one level to another (0..256: 0 none) in a time, in ms
   (the task counts frames, 60 a second). */
void StartScreenFadeMs(int from,int to,unsigned ms) {int StartScreenFade(...); int SetHandleAutoClear(...);  g_screenFade=StartScreenFade(from,to,ms*60/1000,0); SetHandleAutoClear(&g_screenFade);}

bool IsScreenFadeDone(void)
{
  return g_screenFade == 0;
}


/* The fake buttons: between BeginFakeButtons and EndFakeButtons IsButtonPressed answers from the buttons
 * PressFakeButton pressed (the scenes' demos press them for the player), not the input's. */
void BeginFakeButtons(void) {
    g_useFakeButtons = 1;
}

void EndFakeButtons(void) {
    g_useFakeButtons = 0;
}

void PressFakeButton(int button) { unsigned int mask=ButtonMask(button); g_fakeButtons|=mask; }

/* A button's INPUT_ bits. */
int ButtonMask(unsigned button) {switch(button) {case BUTTON_OK:return INPUT_OK;case BUTTON_CANCEL:return INPUT_CANCEL;case BUTTON_FAST:return INPUT_FAST;case BUTTON_OK_OR_MENU:return INPUT_OK|INPUT_MENU;case BUTTON_MENU:return INPUT_MENU;case BUTTON_UP:return INPUT_UP;case BUTTON_DOWN:return INPUT_DOWN;case BUTTON_LEFT:return INPUT_LEFT;case BUTTON_RIGHT:return INPUT_RIGHT;case 9:return INPUT_MOVE;case 10:return INPUT_ATTACK;case 11:return INPUT_DEFEND;case 12:return INPUT_CHARGE;case 13:return INPUT_WHOLE_MAP;case 14:return INPUT_CONSULT;default:return 0;}}

void ClearFakeButtons(void) {
    g_fakeButtons = 0;
}

/* Pressed this frame (not the one before). */
unsigned IsButtonPressed(int button) {unsigned mask=ButtonMask(button); unsigned v=GetInputPressed(); if(g_useFakeButtons==1)v=g_fakeButtons; return v&mask;}

unsigned IsButtonHeld(int button) {
  unsigned mask = ButtonMask(button);
  unsigned held = GetInputHeld();
  return held & mask;
}

void MoveCursor(unsigned short x,unsigned short y) { POINT point; point.x=x; point.y=y; SetCursorPos(point.x,point.y); }

int MouseMoved(void) {
    return GetMouseMoved();
}

int IsVoicePlaying(void)
{
  int VoiceGetPosition(...);
  return VoiceGetPosition() != -1;
}

/* (unclear) the bust-up's talk animation given the message's text b and set to mode 2 with c (1: a voice plays),
   or to mode 1 without a text; its modes aren't understood. */
/* The bust-up's mouth moves: by the text (mode 2) or at random (mode 1, no text), with the voice (clock 1) or the
   game's time (0); the messages call it as a line starts when the speaker is the one shown. (The first argument is
   unused; the callers pass 1.) */
int StartBustupTalk(int unused,int text,int clock) {int GetBustupTalkAnime(int); int SetTextString(int,int); int SetTalkAnimeMode(int,int,int);  if(text) {SetTextString(GetBustupTalkAnime(g_bustup),text); SetTalkAnimeMode(GetBustupTalkAnime(g_bustup),2,clock);} else SetTalkAnimeMode(GetBustupTalkAnime(g_bustup),1,clock); return 1;}

/* The bust-up's mouth stops (its talk animation's mode 0: back to its first cell): the messages call it when the
   text and the voice are done. */
void StopBustupTalk() { int GetBustupTalkAnime(...); int SetTalkAnimeMode(...);  SetTalkAnimeMode(GetBustupTalkAnime(g_bustup),0,1); }

/* The wall (sakura1\WALL\KabeNNNN.spr: the chapter's hundred plus n) on plane 4; scene 0x109's is MacroLoadWall's. */
int LoadWall(unsigned short scene,int n) {
int DebugTrace1(...);
char buf[256];
if(scene==0x109) { MacroLoadWall(); return 1; }
wsprintfA(buf,"%s%s%.04d%s","sakura1\\WALL\\","Kabe",(unsigned short)(n+100*(scene>>8)),".spr");
DebugTrace1("WallFile = %s\n",buf);
return LoadPicture(buf,0,0,0,4);
}

/* The macro interpreter's variable 83 (MacroGetVarP): the heroine of the ending, 1..6 (which number is whom:
   unclear; GameMain's ending, the last chapter's eye-catch and the cleared flags go by it). */

unsigned char GetHeroine(void) { return MacroGetVarP(83); }

/* The eye-catch of the chapter (sakura1\icatch\icNNNN.spr, the chapter's hundred plus 0) on plane 4: chapter 5's
   has two (2 at scene 0x503 or saved before the battle), chapter 10's one per heroine. */
void LoadEyecatch() {
char buf[256];
unsigned int chapter=((unsigned char*)&GetGameState()->scene)[1];   /* (the scene's high byte, read as a byte) */
unsigned short n=chapter*100;
if((unsigned short)chapter==5) {
  if(GetGameState()->scene==0x503) n+=2;
  else if(GetSystemData()->savedBeforeSlg!=0) n+=2;
  else n+=1;
} else if((unsigned short)chapter==10) n+=(unsigned short)GetHeroine();
wsprintfA(buf,"%s%s%.04d%s","sakura1\\icatch\\","ic",n,".spr");
LoadPicture(buf,0,0,0,4);
}

int IsInRect(int x,int y,int left,int top,int right,int bottom) {if(x<left)return 0; if(y<top)return 0; if(x>right)return 0; return y<=bottom;}

void PutBustupTalkCell(int a0) {
    int PutTalkAnimeCell(...);
    PutTalkAnimeCell(g_bustupTalk, a0);
}







#define SetRect ((int (__stdcall *)(RECT*,int,int,int,int))SetRect)



/* The key mouse: the arrows move the cursor, as fast as the options' speed says. */
void SetKeyMouse(int on) {int v;switch(GetSystemData()->speed){case 0:v=1;break;case 1:v=2;break;case 3:v=6;break;case 4:v=7;break;default:v=4;}if(on){SetKeyMouseSpeed(v);DebugTrace0("KeyMouse ON\n");}else{SetKeyMouseSpeed(0);DebugTrace0("KeyMouse OFF\n");}}

/* The rect goes by value: as IsInRect's last four values. */
int IsFaceClicked(void) {RECT r;if(g_messageWindow){SetRect(&r,32,354,112,450);int x=GetCursorX();int y=GetCursorY();if(((int (*)(int,int,RECT))IsInRect)(x,y,r)&&((int (*)(int))IsButtonPressed)(BUTTON_OK))return 1;}return 0;}

/* A movie (FileFindPath: its file's path) played in the window's part of the screen (32,32-608,320), or on the
   whole screen. */
int PlayMovieInWindow(int arg) {
int IsDisplayReady(); int FileFindPath(...); int MovieSetScreenRect(RECT); int MovieSetCropRect(RECT); int GetMainWindow(); int MovieStart(int,int);
RECT a,b;
if(!IsDisplayReady()) return 0;
int p=((int)::operator new(256));
if(!FileFindPath(arg,p)) {::operator delete((void*)p);return 0;}
SetRect(&a,32,32,608,320);SetRect(&b,0,0,0,0);
MovieSetScreenRect(a);MovieSetCropRect(b);
int result=MovieStart(GetMainWindow(),p);::operator delete((void*)p);return result;
}

RECT GetMovieWindowRect(void) {RECT r;SetRect(&r,32,32,608,320);return r;}

int PlayMovieFullScreen(int arg) {
int IsDisplayReady(); int FileFindPath(...); int MovieSetScreenRect(RECT); int MovieSetCropRect(RECT); int GetMainWindow(); int MovieStart(int,int);
RECT a,b;
if(!IsDisplayReady()) return 0;
int p=((int)::operator new(256));
if(!FileFindPath(arg,p)) {::operator delete((void*)p);return 0;}
SetRect(&a,0,0,640,480);SetRect(&b,0,0,0,0);
MovieSetScreenRect(a);MovieSetCropRect(b);
int result=MovieStart(GetMainWindow(),p);::operator delete((void*)p);return result;
}

RECT GetMovieScreenRect(void) {RECT r;SetRect(&r,0,0,640,480);return r;}

bool StopMovie(void)
{
  int MovieEnd(...);
  int MovieGetState(...);
  MovieEnd();
  return MovieGetState() == 0;
}

/* The sound effects sakura1\system\se\TE00..TE16.WAV loaded (TE06 is a dummy). */
int LoadSoundEffects(void) {int SeRemoveStatic(...);int SeLoadStatic(...);char *names[17]={"sakura1\\system\\se\\TE00.WAV","sakura1\\system\\se\\TE01.WAV","sakura1\\system\\se\\TE02.WAV","sakura1\\system\\se\\TE03.WAV","sakura1\\system\\se\\TE04.WAV","sakura1\\system\\se\\TE05.WAV","sakura1\\system\\se\\Dummy.WAV","sakura1\\system\\se\\TE07.WAV","sakura1\\system\\se\\TE08.WAV","sakura1\\system\\se\\TE09.WAV","sakura1\\system\\se\\TE10.WAV","sakura1\\system\\se\\TE11.WAV","sakura1\\system\\se\\TE12.WAV","sakura1\\system\\se\\TE13.WAV","sakura1\\system\\se\\TE14.WAV","sakura1\\system\\se\\TE15.WAV","sakura1\\system\\se\\TE16.WAV"};SeRemoveStatic();SeLoadStatic(names,17);return 1;}

/* Sound effect n (1..: TE(n-1)); 7 and those over 17 are played from their file each time ("Play TEFFECT"),
   the others are LoadSoundEffects'; 0 stops it (SeStop). */
int PlaySoundEffect(unsigned n) {int SeStop(...);int SePlayStatic(...);int DebugTrace1(...);int SePlay(...);if(!n){SeStop();}else if(n==7||n>17){char *p=(char*)::operator new(256);wsprintfA(p,"%s%s%.02d%s","sakura1\\system\\SE\\","TE",n-1,".wav");DebugTrace1("Play TEFFECT File = %s\n",p);SePlay(p);::operator delete((void*)p);return 1;}SePlayStatic(n-1);return 1;}

void ShowNowLoading(){int SetPlaneEnabled(...);int ComposePlanes(...);int LoadPicture(...);int StartCrossFade(...);SetPlaneEnabled(5,0);SetPlaneEnabled(6,0);SetPlaneEnabled(7,0);SetPlaneEnabled(8,0);ComposePlanes(4,9);LoadPicture("sakura1\\system\\nowload.spr",0,0,0,4);StartCrossFade(4,31);}

void ClearToNowLoading(void)
{
  int ClearSurface(...);
  int LoadPicture(...);
  ClearSurface(5,1);
  ClearSurface(7,1);
  ClearSurface(6,1);
  ClearSurface(8,1);
  LoadPicture("sakura1\\system\\nowload.spr",0,0,0,4);
  return;
}

#pragma optimize("y", on)

void func_0041FA80(){((int (*)(...))IsCrossFadeDone)();return;}

void CrossFadeToBlank(void){
 int ComposePlanes(...),ClearSurface(...),StartCrossFade(...);
 ComposePlanes(4,9);
 ClearSurface(4,0);
 StartCrossFade(4,0x1f);
}


void func_0041FAB0(void) {
    ((int (*)(...))IsCrossFadeDone)();
}

#pragma optimize("", on)
/* The registry's HKEY_LOCAL_MACHINE\Software\SEGA\SAKURA: "Install Directory" (with a backslash), "Install Style". */
int GetInstallDirectory(char* out){unsigned size=256,key,type;if(!((int (__stdcall*)(unsigned,const char*,unsigned,unsigned,unsigned*))RegOpenKeyExA)(0x80000002,"Software\\SEGA\\SAKURA",0,0x20019,&key)){char* p=(char*)::operator new(256);((int (__stdcall*)(unsigned,const char*,unsigned,unsigned*,void*,unsigned*))RegQueryValueExA)(key,"Install Directory",0,&type,p,&size);wsprintfA(out,"%s\\",p);::operator delete((void*)p);return 1;}return 0;}

int GetInstallStyle(){unsigned value=0,size=256,key,type;if(!((int (__stdcall*)(unsigned,const char*,unsigned,unsigned,unsigned*))RegOpenKeyExA)(0x80000002,"Software\\SEGA\\SAKURA",0,0x20019,&key)){((int (__stdcall*)(unsigned,const char*,unsigned,unsigned*,void*,unsigned*))RegQueryValueExA)(key,"Install Style",0,&type,&value,&size);return value;}return 0;}

int InitInstallPaths(void)
{
  int GetInstallDirectory(...);
  int FileSetDir(...);
  int FileSetInstallStyle(...);
  char* dir = (char*)::operator new(256);
  int found = GetInstallDirectory(dir);
  if (found != 0) {
    FileSetDir(dir);
  }
  if (dir != 0) {
    ::operator delete((void*)dir);
  }
  FileSetInstallStyle(GetInstallStyle());
  return found;
}

#undef SetRect
