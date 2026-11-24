/* The minigames (src/auto/text_0044A260.cpp: the table, the objects, the images, the menus, the text; the games'
 * procedures in the files after it: mg_koi text_0044E4A0, mg_shot text_0044FAA0 and text_00450F80, mg_slot
 * text_004522B0, mg_hana and the heroines' text_00453680, and from 0x459600 on mg_cook, mg_souji, mg_swim, mg_test).
 *
 * A minigame is an object file (sakura3\od\mg_*.od, loaded whole by MgLoadObjectFile: its images, its animations, its
 * object scripts and its strings) and a procedure, run up to six times a frame (60 a second) by RunMinigameFrame. The
 * procedure moves objects: 256 sprites (g_mgObjects), each drawn in one of 1,024 layers (z: 0 the front), with an
 * animation (a list of images and their times), a script (moves, waits, animations) and flags for how it's drawn. */
#ifndef MINIGAME_H
#define MINIGAME_H
#include "layout.h"

/* MgObject's flags. The game clears them with 0x7fffffff - flag (bit 31 is never used): MGO_ALL - flag. */
#define MGO_MOVING      0x00000001  /* moving to dest (MgMoveObject) */
#define MGO_SCRIPT      0x00000002  /* its script is running (MgRunObjectScript) */
#define MGO_FLIPPING    0x00000004  /* turning round its vertical axis to another animation (MgFlipObject) */
#define MGO_SCALED      0x00000008  /* drawn at 256/z of its size (depth) */
#define MGO_ROTATED     0x00000010  /* drawn turned by pitch, yaw or roll */
#define MGO_SPIN        0x00000020  /* rolls while it moves */
#define MGO_HIDDEN      0x00000040  /* not drawn */
#define MGO_NUMBER      0x00000080  /* draws value in digits places: images image+0..9, the minus sign image+12 */
#define MGO_Z_FROM_Y    0x00000100  /* (unclear: z from an object's y) */
#define MGO_EDGE        0x00000200  /* turns round its edge, not its centre */
#define MGO_NO_PAD      0x00000400  /* a number's blank leading places take no room */
#define MGO_SIGN_PLACE  0x00000800  /* a number's minus sign takes one of its places */
#define MGO_HOLD        0x00001000  /* its animation stops on its last image */
#define MGO_ANIME_END   0x00004000  /* its animation got to its end */
#define MGO_MIRROR_X    0x00008000
#define MGO_MIRROR_Y    0x00010000
#define MGO_TIME        0x00020000  /* draws value (1/60 s) as minutes'seconds"hundredths: images image+0..9, 13, 14 */
#define MGO_FREE_AT_END 0x00040000  /* freed when its animation ends */
#define MGO_PAUSED      0x00080000  /* its animation doesn't advance */
#define MGO_EASE_IN     0x00100000  /* its moves start slow */
#define MGO_EASE_OUT    0x00200000  /* its moves end slow */
#define MGO_HALF        0x00400000  /* drawn half transparent */
#define MGO_BOX         0x00800000  /* a hit box: w and h are its own (MgSetHitBox), not its image's */
#define MGO_ATTACHED    0x01000000  /* (MgAttachObject; drawn by MgBlitShadow: unclear) */
#define MGO_OWN_Z       0x02000000  /* keeps its z under a parent */
#define MGO_CLIPPED     0x04000000  /* drawn inside its clip rectangle (MgSetObjectClip) */
#define MGO_KIND_8      0x08000000  /* a bust-up (MgSetBustupObject: LoadBustup), drawn by MgDrawBustup */
#define MGO_KIND_10     0x10000000  /* a blinking face (MgSetFaceObject: LoadAdvFaceOn), drawn by MgDrawFace */
#define MGO_ONCE        0x20000000  /* its animation is cleared once it's drawn */
#define MGO_CURSOR      0x40000000  /* drawn at the mouse (MgSetCursorObject) */
#define MGO_ALL         0x7fffffff

/* One of the 256 objects (g_mgObjects, 0x656540; 0xB0 bytes). Positions are in pixels, relative to the parent's when
 * it has one. */
struct MgObject {
    int next;             /* +0x00 the next object of its layer (MgUpdateObjects links them) */
    int image;            /* +0x04 the image shown (its animation's current one) */
    int x;                /* +0x08 */
    int y;                /* +0x0C */
    int w;                /* +0x10 its image's size, set when drawn (a hit box's own: MGO_BOX) */
    int h;                /* +0x14 */
    int z;                /* +0x18 its layer (0 the front, 0x3ff the back); a scaled object's depth */
    int pitch;            /* +0x1C turned round its horizontal axis (0..255) */
    int yaw;              /* +0x20 round its vertical axis; a flip's angle */
    int roll;             /* +0x24 in its plane */
    int anime;            /* +0x28 its animation (an image's number when the file has no animation of that number) */
    unsigned int flags;   /* +0x2C MGO_... */
    short* animePtr;      /* +0x30 the animation's next entry */
    int animeTimer;       /* +0x34 frames left on the image */
    int destX;            /* +0x38 a move's end */
    int destY;            /* +0x3C */
    int destZ;            /* +0x40 */
    int moveTime;         /* +0x44 the move's length, in frames */
    int moveLeft;         /* +0x48 frames left of it */
    int startX;           /* +0x4C a move's start */
    int startY;           /* +0x50 */
    int startZ;           /* +0x54 */
    int speed;            /* +0x58 MgMoveObject's */
    short* script;        /* +0x5C the script's next command */
    int scriptWait;       /* +0x60 frames before the next command */
    int flipAnime;        /* +0x64 the animation a flip turns to, half way */
    int link;             /* +0x68 another object drawn with it, at its position */
    int parent;           /* +0x6C the object its position is relative to */
    int value;            /* +0x70 a number's or a time's (MGO_NUMBER, MGO_TIME) */
    int digits;           /* +0x74 a number's places */
    int partCount;        /* +0x78 an image of several parts: their number less one (0: one image) */
    int offsetX;          /* +0x7C where the image is drawn, from x */
    int offsetY;          /* +0x80 */
    unsigned int mirror;  /* +0x84 the animation's entry's mirroring: 0x1000 x, 0x2000 y */
    short* parts;         /* +0x88 the parts: image, x, y each */
    int thenAnime;        /* +0x8C the animation that follows when this one ends */
    int attach;           /* +0x90 the object it's drawn on (MgAttachObject) */
    int attachX;          /* +0x94 */
    int attachY;          /* +0x98 */
    int clipLeft;         /* +0x9C MGO_CLIPPED's rectangle, from the parent's position */
    int clipRight;        /* +0xA0 */
    int clipTop;          /* +0xA4 */
    int clipBottom;       /* +0xA8 */
    int surface;          /* +0xAC drawn onto this surface instead (0: the screen) */
};
LAYOUT_CHECK(MgObject, sizeof(MgObject) == 0xB0 && OFFSET_IS(MgObject, flags, 0x2C) && OFFSET_IS(MgObject, script, 0x5C) &&
             OFFSET_IS(MgObject, parts, 0x88) && OFFSET_IS(MgObject, surface, 0xAC));

/* MgImage's flags. */
#define MGI_LOADED  1   /* (its surface is the image's) */
#define MGI_KEYED   2   /* drawn with its colour key */
#define MGI_HALF    4   /* drawn half transparent (its objects get MGO_HALF) */

/* One of the 512 images (g_mgImages, 0x672180): a surface of the same number. */
struct MgImage {
    int flags;   /* +0x00 MGI_...; the .od's bits above */
    int w;       /* +0x04 */
    int h;       /* +0x08 */
};

/* One of the menu's 256 items (g_mgMenu, MgAddMenuItem): an object the cursor can be on. */
struct MgMenuItem { int active, object; };

/* A minigame: its object file and its procedure (called with RunMinigameFrame's state: 2 the first frame). */
struct Minigame { char* file; int (*proc)(int); };

extern MgObject g_mgObjects[256];
extern MgImage g_mgImages[512];

/* The minigames' running (StartMinigame, EndMinigame, IsMinigameRunning and RunMinigameFrame are declared by their
 * callers, the game's front-end). A minigame's registers (GetMinigameRegister: 0 its number, 1 its caller's
 * result, 3 its mode ...) are kept while it runs; save\minigame.dat keeps g_minigameSave. */
int MgClearAll(void);
void MgCallMinigame(int id, int mode);   /* starts another one, which MgReturnFromMinigame comes back from */
int MgReturnFromMinigame(int result);
int GetMinigameRegister(int i);
int SetMinigameRegister(int i, int value);
int MgGetError(void);

/* The objects. */
int MgClearObjects();
int MgSetObject(int i, int x, int y, int anime, int flags);
int MgSetObjectWithZ(int i, int x, int y, int z, int anime, int flags);
int MgSetObjectFlag(int i, unsigned int flags, int on);
int MgSetHitBox(int i, int x, int y, int z, int w, int h);
int MgSetCursorObject(int i, int anime);
int MgSetObjectClip(int i, int left, int top, int right, int bottom);
int MgSetObjectPos(int i, int x, int y);
int MgSetObjectPosZ(int i, int x, int y, int z);
int MgSetObjectX(int i, int x);
int MgSetObjectY(int i, int y);
int MgSetObjectZ(int i, int z);
int MgSetObjectPitch(int i, int angle);
int MgSetObjectYaw(int i, int angle);
int MgSetObjectRoll(int i, int angle);
int MgObjectContains(int i, int x, int y);
int MgSetObjectAnime(int i, int anime);
int MgChangeObjectAnime(int i, int anime);   /* (unless it already has it) */
int MgGetObjectAnime(int i);
int MgHasAnime(int anime);
int MgSetObjectLink(int i, int link);
int MgSetObjectParent(int i, int parent);
int MgAttachObject(int i, int to, int x, int y, int z);
int MgSetObjectSurface(int i, int surface);
int MgMoveObject(int i, int x, int y, int speed);   /* speed: 16ths of a pixel a frame */
int MgMoveObjectIn(int i, int x, int y, int frames);
int MgMoveObjectZ(int i, int x, int y, int z, int speed);   /* (speed along z) */
int MgIsObjectMoving(int i);
int MgAreObjectsStill();   /* none of 1..255 moving or flipping */
int MgRunObjectScript(int i, int script);
int MgRunObjectScriptZ(int i, int script, int z);
int MgIsObjectScriptRunning(int i);
int MgAreScriptsDone();
int MgFlipObject(int i, int anime);
int MgIsObjectFlipping(int i);
int MgSetObjectThenAnime(int i, int anime);
int MgIsObjectAnimating(int i);   /* its animation hasn't got to its end */
int MgGetObjectX(int i);
int MgGetObjectY(int i);
int MgGetObjectZ(int i);
int MgGetObjectW(int i);
int MgGetObjectH(int i);
int MgSetBackground(int anime);   /* object 255, at the back */
int MgSetObjectNumber(int i, int value, int digits);
int MgSetObjectValue(int i, int value);
int MgObjectHitsPixel(int i, int x, int y);   /* the pixel of its image at x, y isn't the colour key */
/* (MgTestObjectFlag returns a bool and its callers read an int: they declare it themselves) */

/* The menu: up to 256 items (objects) a cursor object moves between, with the mouse or the arrow keys. */
int MgOpenMenu(int cursor, int cursorAnime);   /* cursorAnime -1: the cursor looks like the item, bigger */
int MgCloseMenu();
int MgAddMenuItem(int item, int object);
int MgGetMenuSelection(void);
int MgSetMenuCursorOffset(int x, int y);
int MgSetMenuLocked(int locked);
int MgSaveMenu();
int MgRestoreMenu();

/* The input: keys this frame (MgTakeKey takes one: 1 OK, 2 cancel, 0x20 up, 0x40 down, 0x80 left, 0x100 right) and the
 * mouse. */
int MgTakeKey(unsigned int key);
int MgGetMouseX(void);
int MgGetMouseY(void);
void MgSetMouse(int x, int y);

/* The tile map: a map of 16-bit tiles (the image's number from firstImage in the low byte; 0x8000 drawn in front,
 * 0x4000 solid), drawn behind the layer g_mgTileBackLayer and in front at g_mgTileFrontLayer. */
int MgSetTileMap(int map, int firstImage, int tileW, int tileH, int stride, int f, int cols, int rows);
int MgClearTileMap(void);
int MgScrollTileMap(int x, int y);
int MgSetTileMapLayers(int back, int front);
int MgSetTileMapImage(int firstImage);
int MgTileMapHits(int x, int y, int w, int h);

/* The screen: the fade (256 none), the snapshots' blend, the shake, the clip rectangle, the bars. */
int MgSetFade(int alpha, int b);
int MgGetFade(void);
int MgSnapshot(int slot);
int MgFreeSnapshots();
int MgSetSnapshotBlend(int alpha);
int MgGetSnapshotBlend(void);
int MgShake(int frames);
/* A frozen background: the layers behind `layer` are drawn once (blended by alpha, 0 none) and that picture is drawn
 * instead of them from then on (their objects aren't updated either). Two of them, the second one movable. */
int MgFreezeBehind(int alpha, int layer);
int MgUnfreeze(void);
int MgGetFreezeAlpha(void);
int MgFreezeBehind2(int alpha, int layer);
int MgMoveFrozen2(int x, int y);
int MgUnfreeze2(void);
int MgGetFreeze2Alpha(void);
int MgSin(unsigned int angle);   /* 16.16, 256 to a turn */
int MgCos(unsigned int angle);
int MgSetClearScreen(int on);
int MgSetLetterbox(int on);
int MgSetWhiteout(int frames);
void MgSetClipRect(int left, int top, int right, int bottom);

/* The text box: an image the text is written on, a character every g_mgTextSpeed frames. */
int MgOpenTextBox(int x, int y, int z, int image, int left, int top);
int MgCloseTextBox(void);
int MgPrintf(const char* format, ...);
int MgSetTextWaitKey(int on);
int MgSetTextPrompt(int object);
int MgClearText(...);
char* MgGetString(int n);   /* the object file's strings */
/* (MgIsTextRunning returns a bool and its callers read an int: they declare it themselves) */

/* The sounds. */
int MgPlayBgm(const char* file);
int MgPlaySound(const char* file);

#endif
