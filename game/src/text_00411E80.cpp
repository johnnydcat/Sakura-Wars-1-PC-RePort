/* 65 functions from 0x00411E80 to 0x00414130: the sound (CDsoundFunc: DirectSound, the ACM streams, the wave files; its global object's initialiser at 0x411E80 first). */
#include "common.h"
#include <windows.h>
#include <dsound.h>
#include <mmreg.h>
#include <msacm.h>
#include <stdlib.h>
#include <string.h>
#include "layout.h"
#include "trace.h"
#include "sound.h"
#include "fileio.h"

/* A wave file of a channel (0x3C bytes): its name, the first 2048 bytes of the file, where its chunks are, and its
   format: the file's, and the one it is converted to (PCM: the same when the file is PCM). */
struct SoundFile {
    char* name;                  /* +0x00 (1024 bytes) */
    char* header;                /* +0x04 the file's first 2048 bytes */
    int fmtOffset;               /* +0x08 where the "fmt " chunk's data is in the header */
    int dataOffset;              /* +0x0C where the "data" chunk's data is (in the file) */
    int dataLength;              /* +0x10 */
    int fmtSize;                 /* +0x14 the "fmt " chunk's size */
    WAVEFORMATEX srcFormat;      /* +0x18 the file's format */
    WAVEFORMATEX dstFormat;      /* +0x2A what the ACM converts it to */
};
LAYOUT_CHECK(SoundFile, sizeof(SoundFile) == 0x3C && OFFSET_IS(SoundFile, dstFormat, 0x2A));

/* A channel's stream (0xD4 bytes): the file read in blocks, converted by the ACM and written into a looping
   DirectSound buffer, its play position and its volume fade. */
struct SoundStream {
    HMMIO file;                  /* +0x00 */
    int field_04;
    HACMSTREAM acmStream;        /* +0x08 */
    HACMDRIVER acmDriver;        /* +0x0C */
    ACMSTREAMHEADER acmHeader;   /* +0x10 */
    int state;                   /* +0x64 0 stopped, 1 starting, 2 playing, 3 the file's end read, 4 paused */
    unsigned lastTick;           /* +0x68 when the last block was converted */
    int loop;                    /* +0x6C the file has a "loop" chunk */
    unsigned loopStart;          /* +0x70 the "loop" chunk's value: where a loop goes back to (bytes) */
    int wholeFile;               /* +0x74 the buffer holds the whole file (no streaming) */
    char* srcBlock;              /* +0x78 a block as read from the file */
    unsigned srcBlockSize;       /* +0x7C (two seconds of it) */
    char* dstBlock;              /* +0x80 a block converted */
    unsigned dstBlockSize;       /* +0x84 */
    IDirectSoundBuffer* buffer;  /* +0x88 */
    unsigned bufferSize;         /* +0x8C */
    unsigned writePos;           /* +0x90 where the next block goes in the buffer */
    unsigned dstTotal;           /* +0x94 the whole file's size converted */
    unsigned bytesPerSec;        /* +0x98 */
    unsigned playedBytes;        /* +0x9C */
    unsigned playedMs;           /* +0xA0 */
    unsigned dataLength;         /* +0xA4 */
    int dataOffset;              /* +0xA8 */
    unsigned blockBytes;         /* +0xAC the bytes the block being written has */
    unsigned interval[2];        /* +0xB0 the frames (60ths of a second) between two blocks */
    unsigned looping;            /* +0xB8 the file went back to its start: skip to loopStart */
    unsigned skipped;            /* +0xBC the bytes skipped towards loopStart so far */
    unsigned volume;             /* +0xC0 0-100 */
    unsigned fadeStart;          /* +0xC4 the time the fade started */
    unsigned fadeTime;           /* +0xC8 the frames it takes (0: no fade) */
    unsigned fadeFrom;           /* +0xCC */
    unsigned fadeTo;             /* +0xD0 */
};
LAYOUT_CHECK(SoundStream, sizeof(SoundStream) == 0xD4 && OFFSET_IS(SoundStream, state, 0x64) && OFFSET_IS(SoundStream, fadeTo, 0xD0));

/* The sound's global object (.bss from 0x5C5DF8; its .data is its strings). The BGM, the voice and the sound
   effect each have a file and a stream; the functions of a channel copy them into "cur" and "curStream", work on
   those (the Stream functions) and copy them back. */
struct CDsoundFunc {
    IDirectSound* ds;            /* +0x000 */
    HACMDRIVERID acmDrivers[128];/* +0x004 the ACM's drivers, in the order of their priority */
    SoundFile staticFile;        /* +0x204 a static sound effect that needs converting */
    SoundFile cur;               /* +0x240 */
    SoundFile bgm;               /* +0x27C */
    SoundFile voice;             /* +0x2B8 */
    SoundFile se;                /* +0x2F4 */
    SoundStream curStream;       /* +0x330 */
    SoundStream bgmStream;       /* +0x404 */
    SoundStream voiceStream;     /* +0x4D8 */
    SoundStream seStream;        /* +0x5AC */
    IDirectSoundBuffer* staticSE[512]; /* +0x680 the static sound effects (SELoadStatic) */
};
LAYOUT_CHECK(CDsoundFunc, sizeof(CDsoundFunc) == 0xE80 && OFFSET_IS(CDsoundFunc, curStream, 0x330) && OFFSET_IS(CDsoundFunc, staticSE, 0x680));
CDsoundFunc g_sound = {0};
char D_005C6C78[4] = {0};

/* The runtime calls func_00411E80 at startup: the initialiser of the sound's global object (func_00411E90 builds it,
   func_00411F30 registers its destructor with atexit). As for the debug menu's (text_0040D410), the compiler's four
   functions are written out as functions and their entry in the initialisers' list too. */
void func_00411E80();
#pragma data_seg(".CRT$XCU")
void (*D_00529020)() = func_00411E80;
#pragma data_seg()

int GetGameTime(...);   /* (the time, text_004150D0) */
extern char D_00529468;   /* "\n" */

int StreamIsDue(unsigned now);
int StreamStart();
void StreamStop();
int StreamPause();
void StreamUpdatePosition();
int StreamGetVolume();
int StreamSetVolume(unsigned volume, int frames);
void StreamFade(int now);
int StreamReadHeader();
int StreamOpenAcm();
int StreamOpenFile();
int StreamFill();
void StreamClose();
int StreamCreateBuffer();
int StreamClearBuffer();
int StreamWriteBlock();
int StreamCanWrite();
int __stdcall AcmDriverEnumCallback(HACMDRIVERID driver, DWORD instance, DWORD flags);
int SeLoadStaticBuffers(char** names, int count);
void SeReleaseStaticBuffers();
int SePlayStaticBuffer(int n);
void SeStopStaticBuffer(int n);
int SeLoadWave(IDirectSoundBuffer** out, char* name);
int SeLoadWaveConverted(IDirectSoundBuffer** out, const char* name);

#pragma optimize("a",off)
void func_00411E90();
void func_00411F30();
void func_00411E80() { func_00411E90(); func_00411F30(); }

#pragma optimize("",on)
/* the global object's constructor */
void func_00411E90() {
int i;
g_sound.bgmStream.state=0;g_sound.voiceStream.state=0;g_sound.seStream.state=0;
for(i=0;i<128;i++)g_sound.acmDrivers[i]=0;
g_sound.staticFile.name=(char*)::operator new(1024);g_sound.bgm.name=(char*)::operator new(1024);g_sound.voice.name=(char*)::operator new(1024);g_sound.se.name=(char*)::operator new(1024);
g_sound.staticFile.header=(char*)::operator new(2048);g_sound.bgm.header=(char*)::operator new(2048);g_sound.voice.header=(char*)::operator new(2048);g_sound.se.header=(char*)::operator new(2048);}

void func_00411F40(void);
void func_00411F30(void) { atexit((void (__cdecl*)(void))func_00411F40); }

/* the global object's destructor */
void func_00411F40() {
::operator delete(g_sound.staticFile.name);::operator delete(g_sound.bgm.name);::operator delete(g_sound.voice.name);::operator delete(g_sound.se.name);
::operator delete(g_sound.staticFile.header);::operator delete(g_sound.bgm.header);::operator delete(g_sound.voice.header);::operator delete(g_sound.se.header);
}

void SoundShutdown() {VoiceStop();BgmStop();SeReleaseStaticBuffers();if(g_sound.ds){g_sound.ds->Release();g_sound.ds=0;}}

int SoundInit(HWND window) {
if(DirectSoundCreate(0,&g_sound.ds,0))return 0;
if(g_sound.ds->SetCooperativeLevel(window,DSSCL_NORMAL))return 0;
SoundEnumAcmDrivers((int)window);
g_sound.bgmStream.fadeTime=0;g_sound.bgmStream.volume=100;g_sound.voiceStream.volume=100;g_sound.seStream.volume=100;g_sound.voiceStream.fadeTime=0;g_sound.seStream.fadeTime=0;
g_sound.bgmStream.fadeFrom=100;g_sound.voiceStream.fadeFrom=100;g_sound.seStream.fadeFrom=100;g_sound.bgmStream.fadeTo=100;g_sound.voiceStream.fadeTo=100;g_sound.seStream.fadeTo=100;
SeClearStatic();BgmSetVolume(100,0);VoiceSetVolume(100,0);SeSetVolume(100,0);return 1;}

/* each frame: the channels that play get their next block */
void SoundUpdate(unsigned now) {
if(g_sound.bgmStream.state && !BgmConvert(now)){DebugTrace0("BGM_Convert Failed\n");BgmStop();}
if(g_sound.voiceStream.state && !VoiceConvert(now)){DebugTrace0("Voice_Convert Failed\n");VoiceStop();}
if(g_sound.seStream.state && !SeConvert(now)){DebugTrace0("SE_Convert Failed\n");SeStop();}}

/* whether the current stream is due its next block */
int StreamIsDue(unsigned now) {unsigned elapsed = now>=g_sound.curStream.lastTick ? now-g_sound.curStream.lastTick : now-g_sound.curStream.lastTick; if(elapsed*60/1000>=g_sound.curStream.interval[0]){g_sound.curStream.lastTick=GetTickCount();return 1;}return g_sound.curStream.state==3;}

int BgmPlay(const char* name) {
g_sound.cur=g_sound.bgm;g_sound.curStream=g_sound.bgmStream;
g_sound.curStream.loop=0;g_sound.curStream.wholeFile=0;g_sound.curStream.looping=0;lstrcpy(g_sound.bgm.name,name);
if(!StreamStart())return 0;
g_sound.bgm=g_sound.cur;g_sound.bgmStream=g_sound.curStream;return 1;
}

int BgmIsStopped() { if(!g_sound.ds)return 0;return g_sound.bgmStream.state==0; }

void BgmStop() { g_sound.cur=g_sound.bgm; g_sound.curStream=g_sound.bgmStream; StreamStop(); g_sound.bgm=g_sound.cur; g_sound.bgmStream=g_sound.curStream; }

void BgmPause() { g_sound.cur=g_sound.bgm; g_sound.curStream=g_sound.bgmStream; StreamPause(); g_sound.bgm=g_sound.cur; g_sound.bgmStream=g_sound.curStream; }

int BgmConvert(unsigned now) {
g_sound.cur=g_sound.bgm;int r=1;g_sound.curStream=g_sound.bgmStream;
StreamFade(now);
if(g_sound.curStream.state!=4){StreamUpdatePosition();if(StreamIsDue(now))r=StreamFill();}
g_sound.bgm=g_sound.cur;g_sound.bgmStream=g_sound.curStream;return r;}

#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void BgmGetVolume() { g_sound.cur=g_sound.bgm; g_sound.curStream=g_sound.bgmStream; StreamGetVolume(); g_sound.bgm=g_sound.cur; g_sound.bgmStream=g_sound.curStream; }
#pragma optimize("", on)

int BgmSetVolume(unsigned volume,int frames) {g_sound.cur=g_sound.bgm;g_sound.curStream=g_sound.bgmStream;StreamSetVolume(volume,frames);g_sound.bgm=g_sound.cur;g_sound.bgmStream=g_sound.curStream;return 1;}

bool BgmFadeDone() { return g_sound.bgmStream.fadeTime == 0; }

int VoicePlay(const char* name) { g_sound.cur=g_sound.voice;g_sound.curStream=g_sound.voiceStream; g_sound.curStream.loop=0;g_sound.curStream.wholeFile=0;lstrcpy(g_sound.voice.name,name); if(!StreamStart())return 0; g_sound.voice=g_sound.cur;g_sound.voiceStream=g_sound.curStream;return 1; }

int VoiceIsStopped() { if(!g_sound.ds)return 0;return g_sound.voiceStream.state==0; }

void VoiceStop() { g_sound.cur=g_sound.voice; g_sound.curStream=g_sound.voiceStream; StreamStop(); g_sound.voice=g_sound.cur; g_sound.voiceStream=g_sound.curStream; }

void VoicePause() { g_sound.cur=g_sound.voice; g_sound.curStream=g_sound.voiceStream; StreamPause(); g_sound.voice=g_sound.cur; g_sound.voiceStream=g_sound.curStream; }

int VoiceConvert(unsigned now) {
g_sound.cur=g_sound.voice;int r=1;g_sound.curStream=g_sound.voiceStream;
StreamFade(now);
if(g_sound.curStream.state!=4){StreamUpdatePosition();if(StreamIsDue(now))r=StreamFill();}
g_sound.voice=g_sound.cur;g_sound.voiceStream=g_sound.curStream;return r;}

void VoiceGetVolume() { g_sound.cur=g_sound.voice; g_sound.curStream=g_sound.voiceStream; StreamGetVolume(); g_sound.voice=g_sound.cur; g_sound.voiceStream=g_sound.curStream; }

int VoiceSetVolume(unsigned volume,int frames) {g_sound.cur=g_sound.voice;g_sound.curStream=g_sound.voiceStream;StreamSetVolume(volume,frames);g_sound.voice=g_sound.cur;g_sound.voiceStream=g_sound.curStream;return 1;}

bool VoiceFadeDone() { return g_sound.voiceStream.fadeTime == 0; }

int SePlay(const char* name) { g_sound.cur=g_sound.se;g_sound.curStream=g_sound.seStream; g_sound.curStream.loop=0;g_sound.curStream.wholeFile=0;lstrcpy(g_sound.se.name,name); if(!StreamStart())return 0; g_sound.se=g_sound.cur;g_sound.seStream=g_sound.curStream;return 1; }

int SeIsStopped() { if(!g_sound.ds)return 0;return g_sound.seStream.state==0; }

void SeStop() { g_sound.cur=g_sound.se; g_sound.curStream=g_sound.seStream; StreamStop(); g_sound.se=g_sound.cur; g_sound.seStream=g_sound.curStream; }

void SePause() { g_sound.cur=g_sound.se; g_sound.curStream=g_sound.seStream; StreamPause(); g_sound.se=g_sound.cur; g_sound.seStream=g_sound.curStream; }

int SeConvert(unsigned now) {
g_sound.cur=g_sound.se;int r=1;g_sound.curStream=g_sound.seStream;
StreamFade(now);
if(g_sound.curStream.state!=4){StreamUpdatePosition();if(StreamIsDue(now))r=StreamFill();}
g_sound.se=g_sound.cur;g_sound.seStream=g_sound.curStream;return r;}

#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void SeGetVolume() { g_sound.cur=g_sound.se; g_sound.curStream=g_sound.seStream; StreamGetVolume(); g_sound.se=g_sound.cur; g_sound.seStream=g_sound.curStream; }
#pragma optimize("", on)

int SeSetVolume(unsigned volume,int frames) {g_sound.cur=g_sound.se;g_sound.curStream=g_sound.seStream;StreamSetVolume(volume,frames);g_sound.se=g_sound.cur;g_sound.seStream=g_sound.curStream;return 1;}

bool SeFadeDone() { return g_sound.seStream.fadeTime == 0; }

/* opens the current file, its conversion and its buffer, fills the buffer and plays it */
int StreamStart(){
if(!g_sound.ds)return 0;
if(g_sound.curStream.state)StreamStop();
if(!StreamReadHeader())return 0;
if(!StreamOpenAcm())return 0;
if(!StreamCreateBuffer())return 0;
if(!StreamClearBuffer())return 0;
if(!StreamOpenFile()){StreamClose();return 0;}
g_sound.curStream.state=1;
for(int i=0;i<4;++i){StreamFill();if(g_sound.curStream.state==3)break;}
StreamSetVolume(g_sound.curStream.volume,0);
int r;
if(!g_sound.curStream.loop&&g_sound.curStream.wholeFile)r=g_sound.curStream.buffer->Play(0,0,0);
else r=g_sound.curStream.buffer->Play(0,0,DSBPLAY_LOOPING);
if(r){DebugTrace0("DS Play Falid\n");StreamStop();return 0;}
if(g_sound.curStream.state!=3)g_sound.curStream.state=2;
return 1;
}

void StreamStop() {if(g_sound.curStream.state){StreamClose();g_sound.curStream.buffer->Stop();if(g_sound.curStream.buffer){g_sound.curStream.buffer->Release();g_sound.curStream.buffer=0;}g_sound.curStream.state=0;}}

int StreamPause() { if(!g_sound.curStream.state)return 0; g_sound.curStream.buffer->Stop(); g_sound.curStream.state=4;return 1; }

/* adds what has played since the last call to the play position (bytes and milliseconds) */
void StreamUpdatePosition() {
unsigned play,write; g_sound.curStream.buffer->GetCurrentPosition((LPDWORD)&play,(LPDWORD)&write);
unsigned last=g_sound.curStream.playedBytes%g_sound.curStream.bufferSize; if(play<last)play+=g_sound.curStream.bufferSize-last;else play-=last; g_sound.curStream.playedBytes+=play; g_sound.curStream.playedMs+=play*1000/g_sound.curStream.bytesPerSec;
}

int StreamGetVolume() {  unsigned volume; if(g_sound.ds && g_sound.curStream.buffer) { if(!g_sound.curStream.buffer->GetVolume((LPLONG)&volume))return g_sound.curStream.volume=(volume+10000)/100; }return -1; }

/* the volume (0-100) at once, or fading to it over the given frames */
int StreamSetVolume(unsigned volume,int frames) {
if(!g_sound.ds)return 0;if(volume>100)volume=100; int db=(volume*5-500)*20;if(!volume)db=-10000;
if(!g_sound.curStream.buffer) goto direct;
if(!frames) goto direct;
goto fade;
direct:
g_sound.curStream.volume=volume;g_sound.curStream.fadeTime=0;g_sound.curStream.fadeFrom=volume;g_sound.curStream.fadeTo=volume; if(!g_sound.curStream.buffer)goto done; {if(g_sound.curStream.buffer->SetVolume((LONG)db))return 0;} goto done;
fade: g_sound.curStream.fadeStart=GetGameTime();g_sound.curStream.fadeTime=frames;g_sound.curStream.fadeFrom=StreamGetVolume();g_sound.curStream.fadeTo=volume;
done:return 1;
}

#pragma optimize("a", off)
void StreamFade(int now) {
 if(g_sound.ds && g_sound.curStream.buffer && g_sound.curStream.fadeTime) {
 int elapsed=(now>=(int)g_sound.curStream.fadeStart ? now-g_sound.curStream.fadeStart : now-g_sound.curStream.fadeStart); int duration=(1000*g_sound.curStream.fadeTime)/60;
 if(elapsed>(unsigned)duration) {StreamSetVolume(g_sound.curStream.fadeTo,0);return;}
 register int value=((int)(g_sound.curStream.fadeTo-g_sound.curStream.fadeFrom)*elapsed)/duration;
 value=(value-100+g_sound.curStream.fadeFrom)*100;
 if(g_sound.curStream.buffer->SetVolume((LONG)value)) {
 DebugTrace0("Volume Fade Fail\n");StreamSetVolume(g_sound.curStream.fadeTo,0);
 }
 StreamGetVolume();
 }
}
#pragma optimize("", on)

int SoundEnumAcmDrivers(int instance) {
 DebugTrace0("ACM\203h\203\211\203C\203o\201[\202\314\214\237\215\365\n");
 if(acmDriverEnum(AcmDriverEnumCallback,instance,ACM_DRIVERENUMF_DISABLED)) {DebugTrace0("acmDriverEnum Error\n");return 0;} return 1;
}

/* reads the current file's first 2048 bytes: its "fmt ", "data" and "loop" chunks */
int StreamReadHeader(){
int h=FileOpenRead(g_sound.cur.name);
if(h==-1){DebugTrace0("DS SoundFile Open Falid\n");return 0;}
FileRead(h,g_sound.cur.header,2048);FileClose(h);
char* base=g_sound.cur.header;int off=0;
while(memcmp(base+off,"WAVEfmt ",8))++off;
off+=8;int size=*(int*)(base+off);off+=4;
memcpy(&g_sound.cur.srcFormat,base+off,18);
int pos=off;
while(memcmp(base+pos,"data",4))++pos;
pos+=4;int len=*(int*)(base+pos);pos+=4;
unsigned loopStart;
if(!memcmp(base+pos,"loop",4)){pos+=4;loopStart=*(unsigned*)(base+pos);pos+=4;g_sound.curStream.loop=1;}
else{loopStart=0;g_sound.curStream.loop=0;}
g_sound.curStream.bytesPerSec=g_sound.cur.srcFormat.nAvgBytesPerSec;
g_sound.curStream.playedBytes=0;
g_sound.curStream.interval[0]=60;
g_sound.cur.fmtOffset=off;
g_sound.cur.dataOffset=pos;
g_sound.cur.fmtSize=size;
g_sound.cur.dataLength=len;
g_sound.curStream.playedMs=0;
g_sound.curStream.dataLength=len;
g_sound.curStream.dataOffset=pos;
g_sound.curStream.srcBlockSize=g_sound.cur.srcFormat.nAvgBytesPerSec*120/60;
g_sound.curStream.loopStart=loopStart;
return 1;
}

/* the conversion to PCM: the first ACM driver that opens a stream for the file's format */
int StreamOpenAcm(){
unsigned size;
if(g_sound.cur.srcFormat.wFormatTag==WAVE_FORMAT_PCM){
g_sound.curStream.dstBlockSize=g_sound.curStream.srcBlockSize;g_sound.curStream.dstTotal=g_sound.curStream.dataLength;
if(g_sound.curStream.wholeFile)g_sound.curStream.bufferSize=g_sound.curStream.dataLength;else g_sound.curStream.bufferSize=g_sound.curStream.srcBlockSize<<3;
g_sound.cur.dstFormat=g_sound.cur.srcFormat;return 1;
}
int err=acmMetrics(0,ACM_METRIC_MAX_SIZE_FORMAT,&size);
if(err){DebugTrace1("acmMetrics failed mmr=%u!",err);return 0;}
if(size<=(unsigned)g_sound.cur.fmtSize)size=g_sound.cur.fmtSize;
WAVEFORMATEX* format=(WAVEFORMATEX*)::operator new(size*4);
memcpy(format,g_sound.cur.header+g_sound.cur.fmtOffset,size);
err=acmFormatSuggest(0,format,&g_sound.cur.dstFormat,size,0);
if(err){DebugTrace1("ACM Format Suggest Fail:%d\n",err);::operator delete(format);return 0;}
g_sound.curStream.bytesPerSec=g_sound.cur.dstFormat.nAvgBytesPerSec;g_sound.curStream.acmStream=0;
g_sound.curStream.loopStart*=g_sound.cur.dstFormat.nAvgBytesPerSec/22050/((unsigned)g_sound.cur.dstFormat.wBitsPerSample/8);
int i=0;HACMDRIVERID* driver=g_sound.acmDrivers;
for(; (int)driver<(int)&g_sound.acmDrivers[128]; ++driver,++i){
HACMDRIVERID id=*driver;if(!id)break;
err=acmDriverOpen(&g_sound.curStream.acmDriver,id,0);
if(!err){
DebugTrace1("Driver Open Success:%d\t",i);
err=acmStreamOpen(&g_sound.curStream.acmStream,g_sound.curStream.acmDriver,format,&g_sound.cur.dstFormat,0,0,0,ACM_STREAMOPENF_NONREALTIME);
if(!err){DebugTrace0("Stream Open Success\n");break;}
DebugTrace1("Stream Open Fail:%d\n",err);acmDriverClose(g_sound.curStream.acmDriver,0);
}
}
::operator delete(format);
if(!g_sound.curStream.acmStream){DebugTrace0("No Driver Exist\n");return 0;}
err=acmStreamSize(g_sound.curStream.acmStream,g_sound.curStream.srcBlockSize,(LPDWORD)&g_sound.curStream.dstBlockSize,0);
if(err){DebugTrace1("AcmStreamSize Failed:%d\n",err);acmStreamClose(g_sound.curStream.acmStream,0);acmDriverClose(g_sound.curStream.acmDriver,0);return 0;}
err=acmStreamSize(g_sound.curStream.acmStream,g_sound.curStream.dataLength,(LPDWORD)&g_sound.curStream.dstTotal,0);
if(err){DebugTrace1("AcmStreamSize Failed:%d\n",err);acmStreamClose(g_sound.curStream.acmStream,0);acmDriverClose(g_sound.curStream.acmDriver,0);return 0;}
if(g_sound.curStream.wholeFile)g_sound.curStream.bufferSize=g_sound.curStream.dstTotal;else g_sound.curStream.bufferSize=g_sound.curStream.dstBlockSize*8;
return 1;
}

/* opens the file at its data, the blocks and the ACM's header */
int StreamOpenFile(){
char* path=(char*)::operator new(256);
if(!FileFindPath(g_sound.cur.name,path)){::operator delete(path);return 0;}
g_sound.curStream.file=mmioOpen(path,0,MMIO_ALLOCBUF);
::operator delete(path);
if(!g_sound.curStream.file){DebugTrace0("DS SoundFile Open Falid\n");return 0;}
mmioSeek(g_sound.curStream.file,g_sound.curStream.dataOffset,SEEK_SET);
g_sound.curStream.srcBlock=(char*)::operator new(g_sound.curStream.srcBlockSize);
g_sound.curStream.dstBlock=(char*)::operator new(g_sound.curStream.dstBlockSize);
if(g_sound.cur.srcFormat.wFormatTag==WAVE_FORMAT_PCM){::operator delete(g_sound.curStream.dstBlock);g_sound.curStream.dstBlock=g_sound.curStream.srcBlock;}
else{
g_sound.curStream.acmHeader.cbStruct=sizeof(ACMSTREAMHEADER);g_sound.curStream.acmHeader.fdwStatus=0;g_sound.curStream.acmHeader.dwUser=0;
g_sound.curStream.acmHeader.pbSrc=(LPBYTE)g_sound.curStream.srcBlock;g_sound.curStream.acmHeader.cbSrcLength=g_sound.curStream.srcBlockSize;g_sound.curStream.acmHeader.cbSrcLengthUsed=0;g_sound.curStream.acmHeader.dwSrcUser=g_sound.curStream.srcBlockSize;
g_sound.curStream.acmHeader.pbDst=(LPBYTE)g_sound.curStream.dstBlock;g_sound.curStream.acmHeader.cbDstLength=g_sound.curStream.dstBlockSize;g_sound.curStream.acmHeader.cbDstLengthUsed=0;g_sound.curStream.acmHeader.dwDstUser=g_sound.curStream.dstBlockSize;
int r=acmStreamPrepareHeader(g_sound.curStream.acmStream,&g_sound.curStream.acmHeader,0);
if(r){DebugTrace1("AcmStreamPrepareHeader Failed:%d\n",r);mmioClose(g_sound.curStream.file,0);return 0;}
}return 1;
}

/* the next block: read, converted and written into the buffer (once the file's end is read, silence) */
int StreamFill(){
if(g_sound.curStream.state==3){
if(g_sound.curStream.playedBytes>=g_sound.curStream.dstTotal){StreamStop();return 1;}
g_sound.curStream.blockBytes=g_sound.curStream.dstBlockSize;
if(StreamCanWrite()){
memset(g_sound.curStream.dstBlock,0,g_sound.curStream.dstBlockSize);
if(!StreamWriteBlock())return 0;
g_sound.curStream.writePos+=g_sound.curStream.bufferSize-g_sound.curStream.blockBytes;
if(g_sound.curStream.writePos>=g_sound.curStream.bufferSize){g_sound.curStream.writePos-=g_sound.curStream.bufferSize;return 1;}
}
}else{
if(StreamCanWrite()){
unsigned size=g_sound.curStream.srcBlockSize;
unsigned got=mmioRead(g_sound.curStream.file,g_sound.curStream.srcBlock,size);
if(got==-1){DebugTrace0("mmioRead Error\n");return 0;}

if(g_sound.cur.srcFormat.wFormatTag!=WAVE_FORMAT_PCM){
g_sound.curStream.acmHeader.cbSrcLength=got;g_sound.curStream.acmHeader.cbDstLengthUsed=0;
unsigned flags=ACM_STREAMCONVERTF_BLOCKALIGN;if(got<size)flags=ACM_STREAMCONVERTF_BLOCKALIGN|ACM_STREAMCONVERTF_END;if(got==0){g_sound.curStream.acmHeader.cbSrcLength=0;flags=ACM_STREAMCONVERTF_END;}
int err=acmStreamConvert(g_sound.curStream.acmStream,&g_sound.curStream.acmHeader,flags);
if(err){DebugTrace1("AcmStreamConvert Failed:%d\n",err);return 0;}
if((unsigned)g_sound.curStream.acmHeader.cbSrcLengthUsed<size)mmioSeek(g_sound.curStream.file,g_sound.curStream.acmHeader.cbSrcLengthUsed-size,SEEK_CUR);
g_sound.curStream.blockBytes=g_sound.curStream.acmHeader.cbDstLengthUsed;
}else g_sound.curStream.blockBytes=got;
if(!StreamWriteBlock())return 0;
if(got<size){
if(!g_sound.curStream.loop){g_sound.curStream.state=3;return 1;}
mmioSeek(g_sound.curStream.file,g_sound.curStream.dataOffset,SEEK_SET);g_sound.curStream.skipped=0;g_sound.curStream.looping=1;
}
}
}
return 1;
}

void StreamClose() {
 if(g_sound.cur.srcFormat.wFormatTag==WAVE_FORMAT_PCM) {::operator delete(g_sound.curStream.srcBlock);return;}
 g_sound.curStream.acmHeader.cbSrcLength=g_sound.curStream.srcBlockSize;g_sound.curStream.acmHeader.cbDstLength=g_sound.curStream.dstBlockSize;
 int r=acmStreamUnprepareHeader(g_sound.curStream.acmStream,&g_sound.curStream.acmHeader,0);
 if(r && r!=ACMERR_UNPREPARED)DebugTrace1("AcmStreamPrepareHeader Failed:%d\n",r);
 mmioClose(g_sound.curStream.file,0);
 ::operator delete(g_sound.curStream.dstBlock);::operator delete(g_sound.curStream.srcBlock);
 acmStreamClose(g_sound.curStream.acmStream,0); acmDriverClose(g_sound.curStream.acmDriver,0);
}

int StreamCreateBuffer(){DSBUFFERDESC desc;memset(&desc,0,sizeof(desc));desc.dwBufferBytes=g_sound.curStream.bufferSize;desc.dwSize=sizeof(desc);desc.dwFlags=DSBCAPS_CTRLVOLUME|DSBCAPS_CTRLPAN|DSBCAPS_CTRLFREQUENCY;desc.lpwfxFormat=&g_sound.cur.dstFormat;if(g_sound.ds->CreateSoundBuffer(&desc,&g_sound.curStream.buffer,0)){g_sound.curStream.buffer->Release();g_sound.curStream.buffer=0;DebugTrace0("DS CreateBuffer Fail\n");return 0;}g_sound.curStream.writePos=0;return 1;}

int StreamClearBuffer(){void *p1,*p2;unsigned n1,n2;
if(g_sound.curStream.buffer->Lock(0,g_sound.curStream.bufferSize,&p1,(LPDWORD)&n1,&p2,(LPDWORD)&n2,0)){DebugTrace0("DS Lock Falid\n");goto fail;}
memset(p1,0,n1);if(p2)memset(p2,0,n2);
if(g_sound.curStream.buffer->Unlock(p1,n1,p2,n2)){DebugTrace0("DS Unlock Falid\n");fail:g_sound.curStream.buffer->Release();g_sound.curStream.buffer=0;return 0;}return 1;}

/* writes the converted block at writePos (after a loop, from loopStart on) */
int StreamWriteBlock(){
void*p1,*p2;unsigned n1,n2;unsigned bytes=g_sound.curStream.blockBytes;
if(g_sound.curStream.looping==1){if(g_sound.curStream.skipped+g_sound.curStream.blockBytes<g_sound.curStream.loopStart){g_sound.curStream.skipped+=g_sound.curStream.blockBytes;return 1;}bytes=g_sound.curStream.skipped-g_sound.curStream.loopStart+g_sound.curStream.blockBytes;}
if(g_sound.curStream.buffer->Lock(g_sound.curStream.writePos,bytes,&p1,(LPDWORD)&n1,&p2,(LPDWORD)&n2,0)){DebugTrace0("DS Lock Falid\n");g_sound.curStream.buffer->Release();g_sound.curStream.buffer=0;return 0;}
if(g_sound.curStream.looping==1){memcpy(p1,g_sound.curStream.dstBlock+(g_sound.curStream.loopStart-g_sound.curStream.skipped),n1);if(p2)memcpy(p2,g_sound.curStream.dstBlock+(g_sound.curStream.loopStart-g_sound.curStream.skipped)+n1,n2);g_sound.curStream.skipped=0;g_sound.curStream.looping=0;}
else{memcpy(p1,g_sound.curStream.dstBlock,n1);if(p2)memcpy(p2,g_sound.curStream.dstBlock+n1,n2);}
g_sound.curStream.writePos+=bytes;if(g_sound.curStream.writePos>=g_sound.curStream.bufferSize)g_sound.curStream.writePos-=g_sound.curStream.bufferSize;
if(g_sound.curStream.buffer->Unlock(p1,n1,p2,n2)){DebugTrace0("DS Unlock Falid\n");g_sound.curStream.buffer->Release();g_sound.curStream.buffer=0;return 0;}
return 1;
}

/* whether the play position is out of the place the next block goes */
int StreamCanWrite(){
  unsigned int play,write;
  g_sound.curStream.buffer->GetCurrentPosition((LPDWORD)&play,(LPDWORD)&write);
  unsigned int end = play + g_sound.curStream.bufferSize;
  unsigned int start = g_sound.curStream.writePos;
  unsigned int limit = g_sound.curStream.dstBlockSize + start;
  if (g_sound.curStream.wholeFile && g_sound.curStream.state == 3) return play != 0;
  if ((limit > play && play > start) || (limit > end && end > start)) return 0;
  return 1;
}

/* the voice's play position in milliseconds (-1: none plays); for the lips */
int VoiceGetPosition(){SoundStream stream=g_sound.voiceStream;if(!stream.state)return -1;return stream.playedMs;}

void func_00413900(void) {
}

/* the file a channel plays (0 BGM, 1 voice, 2 sound effect) */
char* SoundGetName(int channel){if(g_sound.ds){switch(channel){case 0:if(g_sound.bgmStream.state)return g_sound.bgm.name;break;case 1:if(g_sound.voiceStream.state)return g_sound.voice.name;break;case 2:if(g_sound.seStream.state)return g_sound.se.name;break;}}return 0;}

int SoundGetLoop(int channel){if(!g_sound.ds)return 0;switch(channel){case 0:return g_sound.bgmStream.loop;case 1:return g_sound.voiceStream.loop;case 2:return g_sound.seStream.loop;default:return 0;}}

int SeLoadStatic(char** names, int count)
{
  if (!g_sound.ds) {
    return 0;
  }
  if (!SeLoadStaticBuffers(names, count)) {
    return 0;
  }
  DebugTrace0("CDsoundFunc::SELoadStatic->Static SE is Load\n");
  return 1;
}

void SeRemoveStatic(void)
{
  if (g_sound.ds) {
    SeReleaseStaticBuffers();
    DebugTrace0("CDsoundFunc::SELoadStatic->Static SE is Remove\n");
  }
}

void SePlayStatic(int n)
{
  if (g_sound.ds) {
    SePlayStaticBuffer(n);
  }
}

void SeStopStatic(int n){if(g_sound.ds){if(n==-1){for(int i=0;i<512;i++)SeStopStaticBuffer(i);return;}SeStopStaticBuffer(n);}}

/* acmDriverEnum's callback: lists each driver (to the debug trace) and keeps it by its priority */
int __stdcall AcmDriverEnumCallback(HACMDRIVERID driver,DWORD instance,DWORD flags) {
ACMDRIVERDETAILS details; unsigned int priority;
details.cbStruct=sizeof(details);
if(acmDriverDetails(driver,&details,0)){lstrcpy(details.szShortName,"?\?\?\?");lstrcpy(details.szLongName,"?\?\?\?");}
priority=-1;acmMetrics((HACMOBJ)driver,ACM_METRIC_DRIVER_PRIORITY,&priority);
DebugTrace1("%.04Xh  ",driver);DebugTrace1("%.03lu  ",priority);DebugTrace1("%.08lXh  ",flags);DebugTrace1("%s",details.szShortName);DebugTrace0(&D_00529468);
if(priority<128)g_sound.acmDrivers[priority-1]=driver;return 1;}

/* a static sound effect that isn't PCM: converted through the stream into a buffer of its own */
int SeLoadWaveConverted(IDirectSoundBuffer** out,const char* name){
DSBUFFERDESC desc;
if(!g_sound.ds)return 0;
lstrcpy(g_sound.staticFile.name,name);
g_sound.cur=g_sound.staticFile;
if(!StreamReadHeader())return 0;
if(!StreamOpenAcm())return 0;
memset(&desc,0,sizeof(desc));desc.dwSize=sizeof(desc);desc.dwFlags=DSBCAPS_CTRLVOLUME|DSBCAPS_CTRLPAN|DSBCAPS_CTRLFREQUENCY;desc.dwBufferBytes=g_sound.curStream.bufferSize;desc.lpwfxFormat=&g_sound.cur.dstFormat;
if(g_sound.ds->CreateSoundBuffer(&desc,out,0)){
(*out)->Release();*out=0;return 0;
}
g_sound.curStream.buffer=*out;
if(!StreamOpenFile()){StreamClose();return 0;}
g_sound.curStream.state=1;do{StreamFill();}while(g_sound.curStream.state!=3);
*out=g_sound.curStream.buffer;return 1;
}

void SeClearStatic(void)
{
  memset(g_sound.staticSE, 0, sizeof(g_sound.staticSE));
}

int SeLoadStaticBuffers(char** names,int count){if(count>512)count=512;int i=0;if(count>0){IDirectSoundBuffer** p=g_sound.staticSE;int off=(int)names-(int)p;do{IDirectSoundBuffer* q=*p;if(q){q->Release();*p=0;}if(!SeLoadWave(p,*(char**)((char*)p+off)))DebugTrace2("%d:Bufferload %s is Failed\n",i,*(char**)((char*)p+off));++i;++p;}while(i<count);}return 1;}

void SeReleaseStaticBuffers(){IDirectSoundBuffer** p=g_sound.staticSE;do{IDirectSoundBuffer* q=*p;if(q){q->Release();*p=0;}++p;}while((int)p<(int)D_005C6C78);}

int SePlayStaticBuffer(int n){if(n>=0&&n<512){IDirectSoundBuffer* p=g_sound.staticSE[n];if(p){p->Stop();p=g_sound.staticSE[n];p->SetCurrentPosition(0);p=g_sound.staticSE[n];if(!p->Play(0,0,0))return 1;}}return 0;}

void SeStopStaticBuffer(int n){if(n>=0&&n<512){IDirectSoundBuffer* p=g_sound.staticSE[n];if(p)p->Stop();}}

/* a static sound effect: the whole wave file into a buffer */
int SeLoadWave(IDirectSoundBuffer** out,char* name){
 unsigned n1,n2;void *p1,*p2;
 PCMWAVEFORMAT fmt;
 WAVEFORMATEX input;
 MMCKINFO chunk,riff;
 DSBUFFERDESC desc;
 char* path=(char*)::operator new(256);
 if(!FileFindPath(name,path)){::operator delete(path);return 0;}
 HMMIO file=mmioOpen(path,0,MMIO_ALLOCBUF);
 ::operator delete(path);if(!file)return 0;
 riff.ckid=0;riff.cksize=0;riff.fccType=0;riff.dwDataOffset=0;riff.dwFlags=0;chunk=riff;
 riff.fccType=mmioFOURCC('W','A','V','E');
 if(mmioDescend(file,&riff,0,MMIO_FINDRIFF)){mmioClose(file,0);MessageBox(0,"Could not Descend into Wave File",0,0);return 0;}
 chunk.ckid=mmioFOURCC('f','m','t',' ');
 if(mmioDescend(file,&chunk,&riff,0)){mmioClose(file,0);return 0;}
 if(mmioRead(file,(HPSTR)&input,18)!=18){mmioClose(file,0);return 0;}
 if(input.wFormatTag!=WAVE_FORMAT_PCM){mmioClose(file,0);DebugTrace0("ADPCM");return SeLoadWaveConverted(out,name);}
 if(mmioAscend(file,&chunk,0)){mmioClose(file,0);MessageBox(0,"Unable to Ascend",0,0);return 0;}
 chunk.ckid=mmioFOURCC('d','a','t','a');
 if(mmioDescend(file,&chunk,&riff,MMIO_FINDCHUNK)){mmioClose(file,0);MessageBox(0,"Wave file has no data",0,0);return 0;}
 char* data=(char*)::operator new(chunk.cksize);
 if(mmioRead(file,data,chunk.cksize)!=chunk.cksize){mmioClose(file,0);MessageBox(0,"Could not read Wave Data",0,0);return 0;}
 mmioClose(file,0);
 memset(&fmt,0,sizeof(fmt));fmt.wf.wFormatTag=WAVE_FORMAT_PCM;fmt.wf.nChannels=input.nChannels;fmt.wf.nSamplesPerSec=input.nSamplesPerSec;fmt.wf.nBlockAlign=input.nBlockAlign;fmt.wf.nAvgBytesPerSec=input.nAvgBytesPerSec;fmt.wBitsPerSample=input.wBitsPerSample;
 memset(&desc,0,sizeof(desc));desc.dwSize=sizeof(desc);desc.dwFlags=DSBCAPS_CTRLVOLUME|DSBCAPS_CTRLPAN|DSBCAPS_CTRLFREQUENCY;desc.dwBufferBytes=chunk.cksize;desc.lpwfxFormat=(WAVEFORMATEX*)&fmt;
 if(g_sound.ds->CreateSoundBuffer(&desc,out,0)){MessageBox(0,"Could not Create Sound Buffer.",0,0);::operator delete(data);}
 if((*out)->Lock(0,chunk.cksize,&p1,(LPDWORD)&n1,&p2,(LPDWORD)&n2,0)==DSERR_BUFFERLOST){
 (*out)->Restore();
 (*out)->Lock(0,chunk.cksize,&p1,(LPDWORD)&n1,&p2,(LPDWORD)&n2,0);
 }
 memcpy(p1,data,n1);if(p2)memcpy(p2,data+n1,n2);
 (*out)->Unlock(p1,n1,p2,n2);
 ::operator delete(data);return 1;
}
