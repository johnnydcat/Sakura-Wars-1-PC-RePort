/* Included ahead of every game source file (/FI): what the port changes for all of them at once.
   Keep it small: the game's files are the decompilation's, compiled as they are. (The Windows functions the port
   answers itself are named in port_win.h, which compat/windows.h brings in wherever <windows.h> is included.) */
#ifndef PORT_PRE_H
#define PORT_PRE_H

/* Visual C++ 6's swprintf took no buffer size; today's does unless this is set. */
#define _CRT_NON_CONFORMING_SWPRINTFS 1

/* whether the port was started with -debug (port/main.cpp) */
#ifdef __cplusplus
extern "C"
#endif
int Port_DebugEnabled(void);
/* whether it was started with -unlock */
#ifdef __cplusplus
extern "C"
#endif
int Port_UnlockEnabled(void);
/* -scene and -stage: where to start, once; -1 none */
#ifdef __cplusplus
extern "C" {
#endif
int Port_StartScene(void);
int Port_StartStage(void);
int Port_StartMinigame(void);   /* -minigame N,MODE: the minigame to start in (its place in g_minigames), its mode << 8 */
int Port_NextVar(int* var, int* value);   /* -var N=V: the next one (0: no more) */
#ifdef __cplusplus
}
#endif

/* English (-english, port/english.cpp): the English table that goes with a message table the game loaded from
   `name`; the English text of a message of that table (0: none); the font a message text is drawn with */
#ifdef __cplusplus
extern "C" {
#endif
int Port_English(void);
void Port_EnglishTable(const char* name, const void* table);
const char* Port_MinigameText(const char* text);   /* a minigame's text or a piece of one: its English, or itself */
void Port_MinigameMark(int english);               /* the text being drawn is English from here (1), or the game's (0) */
int Port_MinigameLine(int line);                   /* a line's height */
int Port_MinigameChar(int dc, int x, int y, int c);   /* draws an English character: 1 (12 pixels wide); 0: not English */
const char* Port_EnglishMessage(const void* table, int id);
int Port_MessageFont(int font, const char* text);
void Port_EnglishBuilt(const char* built, const char* format, const char* a, const char* b, const char* c);   /* a line built
                                                      by wsprintf of a format and its pieces (%s; 0: no more) */
void Port_EnglishFit(int width);                   /* the English texts drawn from now on are to fit in this width (0: any) */
const char* Port_EnglishChoice(const char* text);   /* a choice's text: without its sign; then the font for its lines */
int Port_ChoiceFont(int font);
#ifdef __cplusplus
}
#endif

/* the game's debug output, which the released program compiled to nothing (port/debug.cpp) */
#ifdef __cplusplus
extern "C" {
#endif
void Port_DebugOutput(const char* format, int a, int b, int c, int d);
void Port_DebugWindowOutput(const char* window, int x, int y, const char* format, int a, int b, int c, int d);
#ifdef __cplusplus
}
#endif

/* the port's settings in the game's option menu (port/menu.cpp; game/src/text_00437650.cpp calls them) */
#ifdef __cplusplus
extern "C" {
#endif
void Port_OptionMainArt(int surface);            /* the main menu's picture is on that surface: adds the settings' box */
void Port_OptionDrawMain(int window, unsigned flags, int selected, char* items, int itemsX, int itemsY);
int Port_OptionItemsRow(unsigned flags, unsigned char* column, unsigned char* choice, int* dirty);
int Port_OptionHit(int x, int y);                /* whether the mouse is on the settings' box */
void Port_OptionOpenPage(void* owner, int sprites);   /* starts the settings' page, a task of owner's */
int Port_OptionPageClosed(void);
#ifdef __cplusplus
}
#endif

#endif
