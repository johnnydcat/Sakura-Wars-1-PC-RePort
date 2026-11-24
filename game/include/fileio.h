/* The file access (FileIO, src/auto/text_00414130.cpp; its error log "FileIO Error LOG"): files by name, looked for
 * where the flags say (1 the name as a path, 2 the install folder: FileSetDir, 4 the CD drives, by their DiskN.id
 * files), opened as Win32 handles (-1 when not found). Region A (the engine) owns this header. */
#ifndef FILEIO_H
#define FILEIO_H
#include <windows.h>

void FileSetDir(const char* dir);
int FileOpenRead(const char* name);                   /* flags 7 */
int FileOpenReadEx(const char* name, int warn);       /* warn 1: a message box when not found, then the end */
int FileOpenWrite(const char* name);                  /* in the install folder */
int FileOpenMode(const char* name, int mode, unsigned flags);
int FileOpenFlags(const char* name, int mode, unsigned flags, int warn);
int FileClose(int h);
int FileGetSize(int h);
int FileRead(int h, void* p, unsigned n);
int FileWrite(int h, const void* p, unsigned n);
int FileSeek(int h, int distance, unsigned method);
int FileExists(const char* name);
int FileExistsEx(const char* name, unsigned flags);
int FileFind(const char* name, char* out, unsigned flags);
int FileFindPath(const char* name, char* out);        /* flags 7 */
int FileScanDrives();
int FileFindCd(int number);                           /* the drive with the game's CD number (0: any) */
int FileGetTimeText(int handle, char* out);           /* "yyyy/mm/dd hh:mm" */
int FileCopy(const char* from, const char* to, int overwrite);
int FileDelete(const char* name);
int FileAskQuit(HWND window, const char* name);
int LzssDecode(unsigned char* src, unsigned size, unsigned char* dst, unsigned count);

class istream;

/* A text file read line by line (the stage tables, MapNN.TAB, the SLG's lists): the file read whole into a buffer,
 * read through an istrstream over it (OpenBuffer: over the caller's bytes). */
struct TextFile {
    int handle;                 /* +0x00 the file (-1: none) */
    int size;                   /* +0x04 its size */
    int buffer;                 /* +0x08 its bytes */
    istream* stream;            /* +0x0C the istrstream over them */
    TextFile() { handle=-1; buffer=0; stream=0; }
    ~TextFile() { if(handle!=-1) FileClose(handle); if(buffer==0) ::operator delete(0); }   /* (as the game's) */
    int Open(int name);                     /* 1 if it was found */
    int OpenBuffer(int data, int size);     /* 1 unless already open */
    int AtEnd();                            /* 1 at the end (or with no stream) */
    char* ReadLine(char* line, int size);
};

#endif
