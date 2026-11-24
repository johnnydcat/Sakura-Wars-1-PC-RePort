/* The logos, the opening movie and the title (src/auto/text_00434C30.cpp; the game's own names for their tasks:
 * "CSakuraGeneral::SegaLogoMain", "CSakuraGeneral::OpeningMovieSeq", "CSakuraOpen::NewTitleMain"). GameMain
 * (text_0041FC10) starts each and waits for it: StartSegaLogo then IsLogoDone, StartOpeningMovie then
 * IsOpeningMovieDone, StartTitle then GetTitleResult. Region B (the adventure front-end) owns this header. */
#ifndef TITLE_H
#define TITLE_H
#include "layout.h"

struct CGameTask;

/* SegaLogoMain's task data (16 bytes). */
struct LogoState {
    unsigned char kind;          /* +0x00 1: the logos from the start (StartSegaLogo), 2: from the staff's
                                    (StartStaffLogo, GM_MSTAFF) */
    unsigned char step;          /* +0x01 */
    unsigned char pad_02[6];
    unsigned short wait;         /* +0x08 how long a picture stays, in frames (0 while the skip button is held) */
    unsigned char pad_0A[6];
};
LAYOUT_CHECK(LogoState, sizeof(LogoState) == 0x10 && OFFSET_IS(LogoState, wait, 8));

/* OpeningMovieSeq's (StartTaskWithBuffer's buffer). */
struct OpeningState {
    unsigned char pad_00;
    unsigned char step;          /* +0x01 */
    unsigned char pad_02[10];
    unsigned char disc;          /* +0x0C the disc in the drive (3: the third disc's movie, Movie100.mpg) */
};
LAYOUT_CHECK(OpeningState, OFFSET_IS(OpeningState, disc, 0x0C));

/* NewTitleMain's task data (16 bytes): its step and the menu's choice. */
struct TitleState {
    unsigned char pad_00;
    unsigned char step;          /* +0x01 */
    unsigned char pad_02[2];
    int field_04;                /* +0x04 (set to 0) */
    unsigned char pad_08[2];
    unsigned short timeout;      /* +0x0A frames before the title gives up waiting (1200; the menu's 7200) */
    unsigned char choice;        /* +0x0C TITLE_ ... the menu's line chosen, 6: none (timed out) */
    unsigned char pad_0D[3];
};
LAYOUT_CHECK(TitleState, sizeof(TitleState) == 0x10 && OFFSET_IS(TitleState, timeout, 0x0A) &&
             OFFSET_IS(TitleState, choice, 0x0C));

/* The title menu's lines (g_titleLines; TitleItem's line, and the choice it makes). */
enum {
    TITLE_START = 0,      /* "Hajime kara": a new game */
    TITLE_OPTION = 1,     /* "Option" */
    TITLE_LOAD = 2,       /* "Save no tsuzuki kara": the save menu */
    TITLE_RESUME = 3,     /* "Chudan no tsuzuki kara" */
    TITLE_LONG_DAY = 4,   /* "Teigeki no nagai ichinichi" (once the ending is seen) */
    TITLE_NONE = 6,       /* nothing chosen in time */
    TITLE_CESA_GAME = 7,  /* the CESA (show) version's lines: the game */
    TITLE_CESA_MINIGAME = 8   /* and a minigame */
};

/* One line of the title menu. */
struct TitleItem {
    unsigned char field_0;       /* +0 (cleared) */
    unsigned char shown;         /* +1 */
    unsigned char line;          /* +2 TITLE_ ...: its text, and the choice */
    unsigned char slot;          /* +3 (its place: 0..3) */
    short lit;                   /* +4 1: drawn highlighted */
};

/* NewTitleMain's second buffer (116 bytes): what each part of the title keeps. The logo's wave moves its
   position by a speed and the speed by an acceleration, in 16.16 fixed point. */
struct TitleWork {
    unsigned char step;          /* +0x00 the current part's step */
    unsigned char field_01;      /* +0x01 */
    unsigned char pad_02[2];
    int x;                       /* +0x04 16.16 */
    int y;                       /* +0x08 */
    int vx;                      /* +0x0C */
    int vy;                      /* +0x10 */
    int ax;                      /* +0x14 */
    int ay;                      /* +0x18 */
    int field_1C;                /* +0x1C (256, counted down by 32 as the press-start window closes) */
    int field_20;                /* +0x20 */
    int startX;                  /* +0x24 the wave's start: x, y, vx, vy */
    int startY;                  /* +0x28 */
    int startVx;                 /* +0x2C */
    int startVy;                 /* +0x30 */
    unsigned char pad_34[8];
    int sprites;                 /* +0x3C title.spr */
    int anime;                   /* +0x40 the animation shown (PlayAnime's, PlayAnimeEx's) */
    int unit;                    /* +0x44 the logo's unit drawn (AddUnit) */
    int startTick;               /* +0x48 the part's start (GetGameTime's milliseconds) */
    union {                      /* +0x4C the part's counter (read as each width), and the menu's lines */
        int counter;
        unsigned ucounter;
        short level;
        unsigned char frames;
        struct {
            unsigned short ulevel;
            unsigned char lastItem;   /* +0x4E the line highlighted last frame */
            unsigned char item;       /* +0x4F the line highlighted */
        };
    };
    short field_50;              /* +0x50 */
    short field_52;              /* +0x52 */
    TitleItem items[5];          /* +0x54 */
    unsigned char pad_72[2];
};
LAYOUT_CHECK(TitleWork, sizeof(TitleWork) == 0x74 && OFFSET_IS(TitleWork, sprites, 0x3C) &&
             OFFSET_IS(TitleWork, item, 0x4F) && OFFSET_IS(TitleWork, items, 0x54));

/* GetTitleResult: what GameMain does after the title. 0 while it runs. */
enum {
    TITLE_RESULT_NEW_GAME = 1,   /* a new game (scene 0) */
    TITLE_RESULT_2 = 2,          /* (GameMain: GM_SCRTEST_INIT) */
    TITLE_RESULT_LOGO = 4,       /* back to the logos */
    TITLE_RESULT_CESA = 5,       /* the CESA version's game (scene 0x108) */
    TITLE_RESULT_LONG_DAY = 6,   /* scene 0x109 */
    TITLE_RESULT_MINIGAME = 7    /* the CESA version's minigame (Kohran's) */
};

void StartSegaLogo(CGameTask* owner);
void StartStaffLogo(CGameTask* owner);
int IsLogoDone();
void StartOpeningMovie(CGameTask* owner);
int IsOpeningMovieDone();
void StartTitle(CGameTask* owner);
int GetTitleResult(void);

#endif
