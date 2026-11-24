/* 44 functions from 0x00414130 to 0x004150D0: the file access (its global object's initialiser at 0x414130 first). */
#include "common.h"
#include <windows.h>
#include <iostream.h>
#include <strstrea.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include "layout.h"
#include "trace.h"
#include "fileio.h"

void func_00414140();
void func_004141F0();

/* The file access's data (.bss from 0x5C6C80; its .data is its strings): its global object, the drives' table
   after its paths. */
struct DriveInfo {
    int type;              /* +0x00 GetDriveType's (5: a CD-ROM drive) */
    int mounted;           /* +0x04 ("bMount": a CD is in it) */
    char* path;            /* +0x08 ("lpszPath": "X:\\") */
    int cdNumber;          /* +0x0C ("CD_NO": which of the game's CDs is in it, by its DiskN.id file; -1 not known) */
};
LAYOUT_CHECK(DriveInfo, sizeof(DriveInfo) == 0x10);
struct FileIO {
    int len;               /* +0x00 the log's name and its length */
    char* name;            /* +0x04 */
    char* dir;             /* +0x08 the folder to look in first (FileSetDir: the install folder) */
    int installStyle;               /* +0x0C the registry's "Install Style" (GetInstallStyle) */
    int prev;              /* +0x10 the drive FileOpen found a file on last */
    int cd;                /* +0x14 the drive FileFind found a file on last */
    DriveInfo* drives[26]; /* +0x18 A: to Z: */
};
LAYOUT_CHECK(FileIO, sizeof(FileIO) == 0x80 && OFFSET_IS(FileIO, drives, 0x18));
FileIO g_fileIO = {0};

int FileOpenPath(const char* path, int mode);
int FileOpenDirect(const char* name, int mode);
int FileOpenInst(const char* name, int mode);
int FileOpenPrev(const char* name, int mode);
int FileOpenDrive(const char* name, int mode);
void FileOpenFailed(const char* name);
int FileExistsPath(const char* path);
int FileGetCdNumber(int drive);
void ErrorLogFlush(void);
int GetMainWindow();        /* (text_004150D0) */
void FlipToGdi(int);
void ShowSystemCursor();
int D_005C6D00[2] = {0};   /* (nothing refers to it by its address) */

/* The runtime calls func_00414130 at startup: the initialiser of the file access's global object (func_00414140
   builds it, func_004141F0 registers func_00414200, which frees it, with atexit). As for the debug menu's
   (text_0040D410), the compiler's four functions are written out as functions and their entry in the
   initialisers' list too. */
void func_00414130();
#pragma data_seg(".CRT$XCU")
void (*D_00529024)() = func_00414130;
#pragma data_seg()

void func_00414130(){func_00414140();func_004141F0();}

void func_00414140(){g_fileIO.len=lstrlen("FileIO Error LOG\n")+1;g_fileIO.name=(char*)::operator new(g_fileIO.len);memset(g_fileIO.name,0,g_fileIO.len);lstrcpy(g_fileIO.name,"FileIO Error LOG\n");g_fileIO.dir=0;g_fileIO.installStyle=0;g_fileIO.prev=-1;g_fileIO.cd=-1;
 /* each drive's entry, by its offset in the object, as the game's code counts (steering: an inlined member
    constructor with a constant this) */
 for(int i=offsetof(FileIO,drives);i<(int)sizeof(FileIO);i+=4){
  *(DriveInfo**)((char*)&g_fileIO+i)=new DriveInfo;
  (*(DriveInfo**)((char*)&g_fileIO+i))->type=0;(*(DriveInfo**)((char*)&g_fileIO+i))->mounted=0;
  (*(DriveInfo**)((char*)&g_fileIO+i))->path=0;(*(DriveInfo**)((char*)&g_fileIO+i))->cdNumber=0;
 }
}

void func_00414200(void);
void func_004141F0(void) { atexit((void (__cdecl*)(void))func_00414200); }

/* the global object's destructor */
void func_00414200(void)
{
  ErrorLogFlush();
  ::operator delete(g_fileIO.name);
  if (g_fileIO.dir != 0) {
    ::operator delete(g_fileIO.dir);
  }
  int i = offsetof(FileIO, drives);   /* (as the constructor counts) */
  do {
    if ((*(DriveInfo**)((char*)&g_fileIO + i))->path != 0) {
      ::operator delete((*(DriveInfo**)((char*)&g_fileIO + i))->path);
    }
    ::operator delete(*(DriveInfo**)((char*)&g_fileIO + i));
    i += 4;
  } while (i < (int)sizeof(FileIO));
}

void FileSetDir(const char* dir){if(dir){if(g_fileIO.dir)::operator delete(g_fileIO.dir);g_fileIO.dir=(char*)::operator new(lstrlen(dir)+1);lstrcpy(g_fileIO.dir,dir);}}

void FileSetInstallStyle(int style) {
    g_fileIO.installStyle = style;
}

int FileGetInstallStyle(void) {
    return g_fileIO.installStyle;
}

/* opens a file by its path: mode 1 to write (created), else to read */
int FileOpenPath(const char* path,int mode){SECURITY_ATTRIBUTES sa;sa.nLength=sizeof(sa);sa.lpSecurityDescriptor=0;sa.bInheritHandle=1;switch(mode){case 1:return (int)CreateFile(path,GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE,&sa,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,0);default:return (int)CreateFile(path,GENERIC_READ,FILE_SHARE_READ,&sa,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,0);}}

int FileOpenDirect(const char* name, int mode) {
    return FileOpenPath(name, mode);
}

/* in the install folder */
int FileOpenInst(const char* name,int mode){int r=-1;if(g_fileIO.dir){char* s=(char*)::operator new(256);wsprintf(s,"%s%s",g_fileIO.dir,name);r=FileOpenPath(s,mode);if(r!=-1)DebugTrace1("FileIO::FileOpenInst Hit %s\n",s);::operator delete(s);}return r;}

/* on the drive the last file was found on */
int FileOpenPrev(const char* name,int mode){int r=-1;if(g_fileIO.prev!=-1){char*s=(char*)::operator new(256);if(g_fileIO.drives[g_fileIO.prev]->mounted){wsprintf(s,"%s%s",g_fileIO.drives[g_fileIO.prev]->path,name);r=FileOpenPath(s,mode);if(r==-1)g_fileIO.prev=-1;else DebugTrace1("FileIO::FileOpenPrev Hit %s\n",s);}::operator delete(s);}return r;}

/* on each drive with a CD in it */
/* PORT: r starts as -1. The original leaves it unset, so a file that is nowhere, with no CD in any drive, gave
   whatever was there for a handle (a sound a script names that the game doesn't have: MACRO 0107, 0604). */
int FileOpenDrive(const char* name,int mode){g_fileIO.prev=-1;FileScanDrives();char*s=(char*)::operator new(256);int r=-1;int i=0;DriveInfo** p;for(p=g_fileIO.drives;(int)p<(int)(g_fileIO.drives+26);++i,++p){if((*p)->mounted){wsprintf(s,"%s%s",(*p)->path,name);r=FileOpenPath(s,mode);if(r!=-1){g_fileIO.prev=i;DebugTrace1("FileIO::FileOpenDrive Hit %s\n",s);break;}}}::operator delete(s);return r;}

int FileFindPath(const char* name, char* out) {
    return FileFind(name, out, 7);
}

/* finds a file where flags say to look (as FileOpenFlags); its path into out */
int FileFind(const char* name,char* out,unsigned flags) {
if((flags&1) && FileExistsPath(name)) { lstrcpy(out,name);return 1; }
if((flags&2) && g_fileIO.dir) {
wsprintfA(out,"%s%s",g_fileIO.dir,name);
if(FileExistsPath(out)) return 1;
}
if((flags&4) && g_fileIO.cd!=-1) {
DriveInfo* d=g_fileIO.drives[g_fileIO.cd];
if(d->mounted) {
wsprintfA(out,"%s%s",d->path,name);
if(FileExistsPath(out)) return 1;
g_fileIO.cd=-1;
}
}
if(flags&4) {
g_fileIO.cd=-1; FileScanDrives();
for(int i=0;i<26;++i) {
DriveInfo* e=g_fileIO.drives[i];
if(e->mounted) {
wsprintfA(out,"%s%s",e->path,name);
if(FileExistsPath(out)) { g_fileIO.cd=i; return 1; }
}
}
}
return 0;
}

int FileOpenRead(const char* name) {
    return FileOpenReadEx(name, 0);
}

int FileOpenReadEx(const char* name, int warn) {
    return FileOpenFlags(name, 0, 7, warn);
}

int FileOpenWrite(const char* name) {
    return FileOpenMode(name, 1, 2);
}

int FileOpenMode(const char* name, int mode, unsigned flags) {
    return FileOpenFlags(name, mode, flags, 0);
}

/* opens a file where flags say to look (1 the path as it is, 2 the install folder, 4 the CD drives); warn 1: says
   so when it isn't found; -1 when it isn't */
int FileOpenFlags(const char* name,int mode,unsigned flags,int warn){int result=-1;if(flags&1)result=FileOpenDirect(name,mode);if((flags&2)&&result==-1)result=FileOpenInst(name,mode);if((flags&4)&&result==-1)result=FileOpenPrev(name,mode);if((flags&4)&&result==-1)result=FileOpenDrive(name,mode);if(result==-1&&warn==1)FileOpenFailed(name);return result;}

/* "the following file can't be found ... reinstall the game", then the program ends */
void FileOpenFailed(const char* name){char buffer[256];HWND window=(HWND)GetMainWindow();FlipToGdi(1);ShowSystemCursor();wsprintf(buffer,"\210\310\211\272\202\314\203t\203@\203C\203\213\202\252\214\251\202\302\202\251\202\350\202\334\202\271\202\361\n%s\n\203Q\201[\203\200\202\360\203C\203\223\203X\203g\201[\203\213\202\265\222\274\202\265\202\304\202\255\202\276\202\263\202\242\201B",name);MessageBox(window,buffer,"FILE OPEN ERROR",0);PostMessage(window,WM_CLOSE,0,0);}

int FileClose(int h){return CloseHandle((HANDLE)h);}

int FileGetSize(int h){return GetFileSize((HANDLE)h,0);}

int FileRead(int h,void* p,unsigned n){return ReadFile((HANDLE)h,p,n,(LPDWORD)&n,0);}

int FileWrite(int h,const void* p,unsigned n){return WriteFile((HANDLE)h,p,n,(LPDWORD)&n,0);}

int FileSeek(int h,int distance,unsigned method){return SetFilePointer((HANDLE)h,distance,0,method);}

int FileExists(const char* name) {
    return FileExistsEx(name, 7);
}

int FileExistsEx(const char* name, unsigned flags)
{
  char* path = (char*)::operator new(256);
  if (!FileFind(name, path, flags)) {
    ::operator delete(path);
    return 0;
  }
  int r = FileExistsPath(path);
  ::operator delete(path);
  return r;
}

int FileExistsPath(const char* path)
{
  SECURITY_ATTRIBUTES sa;
  HANDLE h;
  sa.nLength = sizeof(sa);
  sa.lpSecurityDescriptor = 0;
  sa.bInheritHandle = 1;
  h = CreateFile(path, 0, FILE_SHARE_READ, &sa, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
  if (h == INVALID_HANDLE_VALUE)
    return 0;
  CloseHandle(h);
  return 1;
}

int FileScanDrives() {
 unsigned drives = GetLogicalDrives();
 char* buf = (char*)::operator new(256);
 int (__cdecl *print)(char*,const char*,...) = wsprintfA;
 int i=0;
 for (DriveInfo** p=g_fileIO.drives; (int)p < (int)(g_fileIO.drives+26); ++p,++i) {
 print(buf,"%c:\\",i+65);
 (*p)->type = GetDriveTypeA(buf);
 if ((*p)->path) { ::operator delete((void*)((*p)->path)); (*p)->path=0; }
 (*p)->cdNumber=-1;
 if ((*p)->type==5) {
 if ((drives & (1<<i))==0) (*p)->mounted=0; else (*p)->mounted=1;
 (*p)->path=(char*)::operator new(256);
 print((*p)->path,"%s",buf);
 if ((*p)->mounted==1) FileGetCdNumber(i);
 }
 if ((*p)->mounted==1) {
 DebugTrace1("DrivePath = %s ",buf);
 DebugTrace1("DriveType = %d ",(*p)->type);
 DebugTrace1("bMount=%d ",(*p)->mounted);
 DebugTrace1("CD_NO=%d ",(*p)->cdNumber);
 DebugTrace1("lpszPath=%s ",(*p)->path);
 DebugTrace0("\n");
 }
 }
 ::operator delete((void*)buf); return 1;
}

int FileGetCdNumber(int drive) {
    if (g_fileIO.drives[drive]->type != 5) {
        return -1;
    }
    if (g_fileIO.drives[drive]->mounted == 0) {
        return -1;
    }
    char* buf = (char*)::operator new(0x100);
    int (__cdecl *pwsprintfA)(char*, const char*, ...) = wsprintfA;
    for (unsigned int i = 1; i <= 3; i++) {
        pwsprintfA(buf, "%sDisk%.01d.id", g_fileIO.drives[drive]->path, i);
        if (FileExistsPath(buf)) {
            ::operator delete((void*)buf);
            g_fileIO.drives[drive]->cdNumber = i;
            return i;
        }
    }
    ::operator delete((void*)buf);
    g_fileIO.drives[drive]->cdNumber = 0;
    return 0;
}

int FileFindCd(int number) {
    int i = 0;
    for (DriveInfo** p = g_fileIO.drives; (int)p < (int)(g_fileIO.drives+26); p++, i++) {
        if ((*p)->type == 5 && (*p)->cdNumber != 0) {
            if (number == 0) {
                return g_fileIO.drives[i]->cdNumber;
            }
            if ((*p)->cdNumber == number) {
                return g_fileIO.drives[i]->cdNumber;
            }
        }
    }
    return -1;
}

/* The file's time as text. The program's code here is not this function's compiled code byte for byte: after the
   original link, two bytes of it (the `test eax, eax` of GetFileTime's result, 85 C0) were overwritten with two
   `int 3` (CC CC), most likely by the copy protection or by the tool that removed it. This is the C it was compiled
   from; scripts/link.py applies the same 2-byte patch after linking (config/advcore/postlink.json; docs/postlink.md
   records the decision). */
int FileGetTimeText(int handle,char* out)
{
    FILETIME written, local;
    SYSTEMTIME t;
    if (!GetFileTime((HANDLE)handle, 0, 0, &written)) return 0;
    if (!FileTimeToLocalFileTime(&written, &local)) return 0;
    if (!FileTimeToSystemTime(&local, &t)) return 0;
    wsprintfA(out, "%.04d/%.02d/%.02d %.02d:%.02d", t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute);
    return 1;
}

void HideSystemCursor();

/* func_00414B59 was part of FileGetTimeText (the analysis cut it off) */

/* copies a file of the install folder to another name there */
int FileCopy(const char* from,const char* to,int overwrite){char* src=(char*)::operator new(256);char* dst=(char*)::operator new(256);int (__cdecl *format)(char*,const char*,...)=wsprintfA;format(src,"%s%s",g_fileIO.dir,from);format(dst,"%s%s",g_fileIO.dir,to);int result;if(overwrite)result=CopyFile(src,dst,0);else result=CopyFile(src,dst,1);DebugTrace2("CopyFile = %s->%s\n",src,dst);::operator delete(src);::operator delete(dst);return result;}

int FileDelete(const char* name){char* path=(char*)::operator new(256);wsprintf(path,"%s%s",g_fileIO.dir,name);int result=DeleteFile(path);DebugTrace1("DeleteFile = %s\n",name);::operator delete(path);return result;}

/* The error log ("FileIO Error LOG"): a line written (the movie player's traces), then flushed; both empty in
   this build. */
void ErrorLogWrite(void) {
}

void ErrorLogFlush(void) {
}

int IsSystemCursorShown();
/* "the following file can't be found ... the program ends" with Yes and No: MessageBox's answer */
int FileAskQuit(HWND window,const char* name) { char buf[512]; FlipToGdi(1); int state=IsSystemCursorShown(); ShowSystemCursor(); wsprintf(buf,"\210\310\211\272\202\314\203t\203@\203C\203\213\202\252\214\251\202\302\202\251\202\350\202\334\202\271\202\361\n%s\n\203v\203\215\203O\203\211\203\200\202\360\217I\227\271\202\265\202\334\202\267\201B",name); int answer=MessageBox(window,buf,"FILE OPEN ERROR",MB_YESNO); int r=answer; if(state) {ShowSystemCursor();return r;} HideSystemCursor(); return r; }

unsigned func_00414D60(unsigned value)
{
  return value & 0xfff;
}

void __chkstk(void);
int LzssDecode(unsigned char *src, unsigned size, unsigned char *dst, unsigned count) {
unsigned char *start; int bits; int k; unsigned flags; unsigned char ring[4096];
unsigned pos=0; unsigned r; unsigned char c; int done=0;
memset(ring,0,4096); bits=1; start=src; r=0xfee;
while(!done){
if(pos>=count){if(src<start+size) return 0; done=1; continue;}
if(--bits==0){bits=8; flags=*src++;}
if(flags&1){c=*src; flags>>=1; dst[pos++]=c; ring[r]=c; src++; r=(r+1)&0xfff; if(pos>=count) return src>=start+size;}
else {unsigned hi=src[1]; unsigned j=src[0]; int len=(hi&15)+3; j=(hi&0xf0)<<4|j; src+=2; flags>>=1;
for(k=0;k<len;++k){c=ring[j]; ring[r]=c; dst[pos++]=c; j=(j+1)&0xfff; r=(r+1)&0xfff; if(pos>=count) return src>=start+size;}
}
}
return 1;
}

int TextFile::Open(int name) { int FileOpenReadEx(...),FileGetSize(...),FileRead(...); handle=FileOpenReadEx(name,1); if(handle!=-1) { size=FileGetSize(handle); buffer=((int)::operator new(size));FileRead(handle,buffer,size);stream=new istrstream((char*)buffer,size);return 1; } return 0; }

int func_00414FC0(void) {
    return 1;
}

int TextFile::OpenBuffer(int data,int size) { if(!stream) { stream=new istrstream((char*)data,size); return 1; } return 0; }

int TextFile::AtEnd() { istream *q=stream; if(!q)return 1; return (void*)*q==0; }

char *TextFile::ReadLine(char *s,int n) { *s=0; stream->getline(s,n); return s; }
