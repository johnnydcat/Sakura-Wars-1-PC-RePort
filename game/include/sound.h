/* The sound (CDsoundFunc, src/auto/text_00411E80.cpp): DirectSound, three streamed channels (the BGM, the voice and
   a sound effect: wave files read in blocks, converted to PCM by the ACM where they aren't) and the static sound
   effects (up to 512 wave files loaded whole, SELoadStatic). Volumes are 0-100, fades count frames (60ths of a
   second), "now" is the time in milliseconds. */
#ifndef SOUND_H
#define SOUND_H

int SoundInit(HWND window);
void SoundShutdown();
void SoundUpdate(unsigned now);           /* each frame: the channels' next blocks and fades */
int SoundEnumAcmDrivers(int instance);
char* SoundGetName(int channel);          /* 0 BGM, 1 voice, 2 sound effect: the file it plays, or 0 */
int SoundGetLoop(int channel);

int BgmPlay(const char* name);
int BgmIsStopped();
void BgmStop();
void BgmPause();
int BgmConvert(unsigned now);
void BgmGetVolume();
int BgmSetVolume(unsigned volume, int frames);
bool BgmFadeDone();

int VoicePlay(const char* name);
int VoiceIsStopped();
void VoiceStop();
void VoicePause();
int VoiceConvert(unsigned now);
void VoiceGetVolume();
int VoiceSetVolume(unsigned volume, int frames);
bool VoiceFadeDone();
int VoiceGetPosition();                   /* milliseconds played, -1 when none plays */

int SePlay(const char* name);
int SeIsStopped();
void SeStop();
void SePause();
int SeConvert(unsigned now);
void SeGetVolume();
int SeSetVolume(unsigned volume, int frames);
bool SeFadeDone();

int SeLoadStatic(char** names, int count);
void SeRemoveStatic();
void SePlayStatic(int n);
void SeStopStatic(int n);                 /* -1: all of them */
void SeClearStatic();

#endif
