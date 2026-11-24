/* The adventure's helpers (src/auto/text_0041B880.cpp, the game's "SakuraFunc": "SakuraFunc::LoadSpxSplitData"),
 * besides the message window's (msgwindow.h):
 *
 *  - the .spr files ("SEGA SPRED 02.0M": a header of 15 chunks, big-endian): a picture decoded on a surface
 *    (LoadSpx, LoadPicture: a .spr's, or else a bitmap's), the sets (sprite.h) made of their chunks, the hit areas;
 *    their chunks kept in a cache by name ("SpxCache", its budget from the memory's size);
 *  - the cross-fade and the screen's fade, each one at a time (anime.h's handle tasks);
 *  - the walls, the eye-catches and the "now loading" picture, the sound effects (TE00..TE16.WAV), the movies,
 *    the install directory and style (the registry's Software\SEGA\SAKURA).
 *
 * Region B (the adventure front-end) owns this header. */
#ifndef SAKURAFUNC_H
#define SAKURAFUNC_H
#include <windows.h>

/* Pictures. */
int LoadPicture(const char* name, int x, int y, int flags, int surface);
void GetLastPictureRect(RECT* out);
int LoadSpx(const char* name, int index, int surface, int flags);
int LoadSpxAt(const char* name, int index, int x, int y, int surface, int flags);
int LoadSpxOnSurface(const char* name, int index, int x, int y, int surface, int flags);
int LoadBg(const char* name, int surface, int flags);
int LoadSprFile(int name, int key, int surface, int flags);
int LoadSprFileOn(int name, int key, int surface, int flags);
int DecodeSprMemory(char* data, int key, int surface, int flags);
int DecodeSprMemoryOn(char* data, int key, int surface, int flags);
unsigned char* LoadHitAreas(const char* name);
unsigned char* LoadSpxHitAreas(const char* name, unsigned index);

/* The sets (sprite.h's), found or loaded; the Release...Var ones release the set a variable holds and clear it. */
int LoadUnitSet(const char* name);
int LoadUnitSetEx(const char* name, int key);
int ReleaseUnitSetVar(int* set);
int LoadSpriteSet(const char* name);
int LoadAnimeSet(const char* name, int key);
int LoadAnimeSetAlpha(const char* name, int alpha);
int LoadAnimeSetEx(const char* name, int key, int alpha);
int ReleaseSpriteSet(int* set);
int LoadSlgMapSet(const char* name);
int LoadSlgMapSetEx(const char* name, int key);
int ReleaseSlgMapSetVar(int* set);

/* The fades. */
void StartCrossFade(int plane, int speed);
void StartCrossFadeEx(int plane, int speed, int mode);
void StartCrossFadeRect(int plane, int speed, RECT r);
void StartCrossFadeRectEx(int plane, int speed, RECT r, int mode);
bool IsCrossFadeDone(void);
void StartScreenFadeMs(int from, int to, unsigned ms);
bool IsScreenFadeDone(void);

/* The screens' pictures, the sounds, the movies. */
int LoadWall(unsigned short scene, int n);
unsigned char GetHeroine(void);
void LoadEyecatch();
void ShowNowLoading();
void ClearToNowLoading(void);
void CrossFadeToBlank(void);
int LoadSoundEffects(void);
int PlaySoundEffect(unsigned n);
int PlayMovieInWindow(int movie);
RECT GetMovieWindowRect(void);
int PlayMovieFullScreen(int movie);
RECT GetMovieScreenRect(void);
bool StopMovie(void);

/* The install. */
int GetInstallDirectory(char* out);
int GetInstallStyle();
int InitInstallPaths(void);

#endif
