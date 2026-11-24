/* 9 functions from 0x00453680 to 0x00459600: the card game (hanafuda), one original object (its .data from 0x53FC90,
   its .bss from 0x676490). */
#include "common.h"
#include "minigame.h"
#include "layout.h"
#include <string.h>
#include <stdlib.h>
/* A scoring set (yaku) of the hanafuda (g_hanaYaku, ended by a 0 mask): the cards' bits it counts, how many it takes,
   its points (plus one a card more). */
struct HanaYaku {
    unsigned int mask;      /* +0x00 the cards' bit (Card.yaku) */
    int threshold;          /* +0x04 the cards it takes */
    int total;              /* +0x08 the deck's cards of it */
    unsigned int base;      /* +0x0C its points */
    unsigned int excludes;  /* +0x10 the sets that, made, keep it from counting */
    int unk14;              /* +0x14 */
};
LAYOUT_CHECK(HanaYaku, sizeof(HanaYaku) == 0x18 && OFFSET_IS(HanaYaku, excludes, 0x10));
/* A player: g_hanaPlayers[0] and g_hanaPlayers[1] (0x1EC bytes each). */
struct Player {
    int flags;          /* +0x000 */
    int count;          /* +0x004 */
    unsigned int yaku;  /* +0x008 the sets (yaku) of the cards taken: their bits (0x1000: unclear) */
    int hand[49];       /* +0x00C the cards in hand (by number, 0: none) */
    int taken[49];      /* +0x0D0 the cards taken */
    int f194;           /* +0x194 */
    int f198[4];        /* +0x198 */
    unsigned int yakuScore[16]; /* +0x1A8 each set's points, as last counted (HanaCountYaku) */
    unsigned int yakuNew; /* +0x1E8 the sets whose points changed */
};
LAYOUT_CHECK(Player, sizeof(Player) == 0x1EC && OFFSET_IS(Player, taken, 0xD0) && OFFSET_IS(Player, yakuScore, 0x1A8));
/* A card's description: g_hanaCards[card] (16 bytes). */
struct Card {
    int yaku;           /* +0x00 the sets (yaku) it counts for: bits, as HanaYaku's mask */
    unsigned month;     /* +0x04 */
    int f8;             /* +0x08 */
    int fC;             /* +0x0C */
};
LAYOUT_CHECK(Card, sizeof(Card) == 16);

int RunMinigameFrontScreen(int);
void EndMinigame();
void MgSetSoundList(char **);
void MgSetBustupFromString(int);
void MgEndSe();
void HanaMarkPlayable();
int MgCheckKey(int);
void HanaClearMarks();
void HanaMarkMonthOf(int);
int HanaChooseCard(int);
void HanaMarkMonth(int);
void MgPlayVoiceFile(char *);
int MgIsVoiceOn();
void MgEndVoice();
int HanaScore(int);
void MinigameRecordScore(int);
void MgEndBgm();
void MgEndTalk();
void MgStartTalk(char *);
int MgIsTextRunning();

/* The card game's data, in the order the game has it (.data from 0x53FC90, .bss from 0x676490). */
/* The texts the game shows (the guide's, the results'). */
char* g_hanaLines[70] = {
    "\r\202\331\202\361\202\266\202\341\227V\202\321\225\373\202\360\n\220\340\226\276\202\265\202\334\202\267\202\305\201B",
    "\r\203E\203`\202\314\225\224\211\256\202\305\n\221\345\220_\202\315\202\361\202\306\211\324\216D\202\360\n\202\267\202\351\202\310\202\361\202\304\201c\201c\n\211\275\202\251\217\306\202\352\202\351\202\310\202\240\201B",
    "\r\202\334\201A\217\237\202\277\225\211\202\257\202\360\n\202\240\202\361\202\334\202\350\213C\202\311\202\271\202\270\n\203p\201[\203b\202\306\212y\202\265\202\255\n\202\242\202\253\202\334\202\265\202\345\202\251\201I",
    "\r\201u\202\261\202\242\202\261\202\242\221\345\220\355\201v\n\202\360\227V\202\361\202\305\202\255\202\352\202\304\n\203z\203\223\203}\202\250\202\250\202\253\202\311\201I",
    "\r\217\211\220S\216\322\202\314\202\240\202\310\202\275\202\326\n\202\355\202\275\202\255\202\265\227\233\215g\227\226\202\252\n\202\261\202\242\202\261\202\242\202\306\202\315\n\202\307\202\361\202\310\227V\202\321\202\251\201c\201c",
    "\r\220\340\226\276\202\263\202\271\202\304\n\202\242\202\275\202\276\202\253\202\334\202\267\201B\n\202\346\202\353\202\265\202\343\202\244\n\202\250\212\350\202\242\202\265\202\334\202\267\202\310\201B",
    "\r\202\246\201`\202\301\202\306\201c\201c\n\202\331\202\361\202\310\202\347\201A\n\211\346\226\312\215\\\220\254\202\251\202\347\n\220\340\226\276\202\267\202\351\202\305\201B",
    "\r\202\334\202\270\201A\221\345\220_\202\315\202\361\202\306\n\203E\203`\202\311\202W\226\207\202\270\202\302\n\216D\202\252\224z\202\347\202\352\202\334\202\267\201B\n\202\261\202\352\202\252\216\350\216D\202\342\202\313\201B",
    "\r\220^\202\361\222\206\202\311\201A\n\225\\\202\360\214\374\202\242\202\275\216D\202\252\n\202W\226\207\225\300\202\361\202\305\n\202\242\202\334\202\267\202\342\202\353\201B",
    "\r\202\261\202\352\202\315\217\352\216D\n\202\242\202\242\202\334\202\267\202\313\202\361\201B\n\221\345\220_\202\315\202\361\202\306\203E\203`\202\252\n\216\346\202\350\215\207\202\244\216D\202\305\202\267\201B",
    "\r\202\266\202\341\201A\216\300\215\333\202\311\n\227V\202\321\202\310\202\252\202\347\n\211\257\202\246\202\351\202\261\202\306\202\311\n\202\265\202\334\202\265\202\345\202\251\201I",
    "\r\216\350\216D\202\360\214\251\202\351\202\306\201A\n\202\323\202\277\202\252\227\316\220F\202\311\n\214\365\202\301\202\304\202\351\216D\202\252\n\202\240\202\350\202\334\202\267\202\342\202\353\201B",
    "\r\217\352\202\311\202\340\201A\202\261\202\314\216D\202\306\n\223\257\202\266\226\315\227l\202\314\216D\202\252\n\217o\202\304\202\334\202\267\202\342\202\353\201B",
    "\r\202\346\202\255\214\251\202\351\202\306\224\367\226\255\202\311\n\212G\202\252\210\341\202\244\202\257\202\307\201A\n\211\324\202\314\212G\202\252\223\257\202\266\202\310\202\347\n\221\345\217\344\225v\201I",
    "\r\216\350\216D\202\306\217\352\216D\202\314\n\223\257\202\266\226\315\227l\202\314\216D\202\360\n\203y\203A\202\311\202\267\202\351\202\306\n\216\346\202\352\202\351\202\361\202\305\202\267\202\355\201B",
    "\r\202\266\202\341\201A\216\300\215\333\202\311\n\217\352\216D\202\360\216\346\202\301\202\304\202\335\202\304\n\202\255\202\352\202\334\202\267\202\251\201H",
    "\r\225\373\214\374\203{\203^\203\223\202\334\202\275\202\315\n\203}\203E\203X\203J\201[\203\\\203\213\202\305\n\216\346\202\350\202\275\202\242\216D\202\360\n\221I\202\361\202\305\211\272\202\263\202\242\201B",
    "\r\221I\202\316\202\352\202\275\216D\202\315\n\212g\221\345\202\263\202\352\202\351\202\263\202\251\202\242\n\203{\203^\203\223\202\360\211\237\202\265\202\304\n\214\210\222\350\202\305\202\267\202\313\202\361\201B",
    "\r\202\346\202\301\202\265\202\341\201I\n\223\257\202\266\226\315\227l\202\314\216D\202\252\n\216\346\202\352\202\334\202\265\202\275\202\342\202\353\201B",
    "\r\216\237\202\311\201A\202\261\202\314\n\216R\216D\202\277\202\343\202\244\216D\202\252\n\216\251\223\256\223I\202\311\202P\226\207\202\276\202\257\n\202\337\202\255\202\347\202\352\202\334\202\267\201B",
    "\r\202\261\202\361\202\306\202\253\201A\217\352\216D\202\306\n\203y\203A\202\252\202\240\202\351\202\306\201c\201c",
    "\r\202\340\202\244\202\257\202\340\202\244\202\257\201I\n\202\334\202\275\202\334\202\275\216\346\202\351\216\226\202\252\n\202\305\202\253\202\334\202\267\202\313\202\361\201B\n\202\275\202\334\202\350\202\334\202\326\202\361\202\310\201I",
    "\r\216\346\202\301\202\275\216D\202\315\201A\n\211\346\226\312\202\314\211E\211\272\202\311\n\225\300\202\327\202\347\202\352\202\351\202\263\202\251\202\242\n\202\346\202\244\214\251\202\306\202\242\202\304\202\310\201B",
    "\r\202\310\202\361\202\342\201I\n\223\257\202\266\226\315\227l\202\314\216D\202\252\n\202\240\202\351\202\314\202\311\201A\202\310\202\361\202\305\n\216\346\202\347\202\326\202\361\202\314\202\342\201H",
    "\r\215\241\202\335\202\275\202\242\202\311\201A\n\203y\203A\202\311\202\310\202\347\202\361\216D\202\360\n\221I\221\360\202\267\202\351\202\306\201A\217\352\202\311\n\216\314\202\304\202\351\202\263\202\251\202\242\202\310\201B",
    "\r\202\261\202\352\202\305\n\221\345\220_\202\315\202\361\202\314\224\324\202\315\n\202\242\202\301\202\275\202\361\217I\202\355\202\350\201B\n\203E\203`\202\314\224\324\202\342\201B",
    "\r\203E\203`\202\340\223\257\202\266\202\346\202\244\202\311\n\216\350\216D\202\360\210\352\226\207\217o\202\265\202\304\n\217\352\216D\202\306\203y\203A\202\311\202\265\202\304",
    "\r\223\257\202\266\202\346\202\244\202\311\n\216R\216D\202\360\210\352\226\207\202\337\202\255\202\350\n\203y\203A\202\252\202\240\202\351\217\352\215\207\202\315\n\202\273\202\352\202\360\216\346\202\351\201B",
    "\r\202\240\202\306\202\315\202\261\202\352\202\360\n\214\360\214\335\202\311\214J\202\350\225\324\202\267\n\202\276\202\257\202\305\202\267\202\313\202\361\201B\n\212\310\222P\202\305\202\267\202\342\202\353\201H",
    "\r\201c\201c\202\240\202\352\202\352\201H\n\221\345\220_\202\315\202\361\201A\215\241\223x\202\315\n\216\346\202\351\216D\202\252\210\352\226\207\202\340\n\202\240\202\350\202\334\202\326\202\361\202\310\202\240\201I",
    "\r\202\261\202\361\202\310\202\306\202\253\202\315\201A\n\202\242\202\347\202\361\216D\202\360\210\352\226\207\n\216\314\202\304\202\351\202\306\202\246\202\246\202\305\201B",
    "\r\202\307\202\352\202\305\202\340\202\246\202\246\202\251\202\347\n\202\242\202\347\202\361\202\306\216v\202\244\216D\202\360\n\221I\202\361\202\305\211\272\202\263\202\242\201B",
    "\r\216D\202\360\221I\202\361\202\305\201A\n\203{\203^\203\223\202\360\211\237\202\265\202\304\n\214\210\222\350\202\265\202\304\202\310\201B",
    "\r\216D\202\360\216\314\202\304\202\275\216\236\202\305\202\340\n\216R\216D\202\251\202\347\n\202P\226\207\202\337\202\255\202\351\216\226\202\315\n\202\305\202\253\202\334\202\267\202\305\201B",
    "\r\202\266\202\341\201A\202\265\202\316\202\347\202\255\n\215\241\202\314\202\346\202\244\202\310\212\264\202\266\202\305\n\202\342\202\301\202\304\202\335\202\346\202\251\201B",
    "\r\202\250\201H\n\226\360\201i\202\342\202\255\201j\202\252\n\202\305\202\253\202\334\202\265\202\275\202\310\201I",
    "\r\221\345\220_\202\315\202\361\201A\n\220\302\202\242\203^\203\223\203U\203N\202\252\n\225`\202\251\202\352\202\275\216D\202\360\202R\226\207\n\217W\202\337\202\275\202\263\202\251\202\242\201c\201c",
    "\r\201u\220\302\222Z\201v\202\277\202\343\202\244\n\226\360\202\252\202\305\202\253\202\275\202\361\202\342\201B\n\223_\220\224\202\315\202U\225\266\201B\n\202\262\202\301\202\302\202\242\226\360\202\342\202\305\201I",
    "\r\221\212\216\350\202\346\202\350\220\346\202\311\n\226\360\202\360\215\354\202\352\202\316\201A\n\217\237\202\277\202\311\202\310\202\351\202\361\202\342\201B\n\212\310\222P\202\305\202\267\202\342\202\353\201H",
    "\r\202\261\202\352\202\305\221\345\220_\202\315\202\361\202\252\n\202\242\202\277\202\250\202\244\217\237\202\277\202\342\201B\n\226\360\202\314\225\252\202\314\223_\220\224\202\252\n\211\301\216Z\202\263\202\352\202\334\202\267\201B",
    "\r\202\277\202\310\202\335\202\311\201A\223_\220\224\202\315\n\225\266\201i\202\340\202\361\201j\202\277\202\343\202\244\n\220\314\202\314\202\250\213\340\202\314\222P\210\312\202\305\n\220\224\202\246\202\334\202\267\202\313\202\361\201B",
    "\r\226\360\202\314\217\320\211\356\202\306\211\360\220\340\202\315\n\203\201\203j\203\205\201[\202\314\222\206\202\311\n\202\240\202\351\202\263\202\251\202\242\201A\214\343\202\305\n\214\251\202\275\202\301\202\304\202\342\201I",
    "\r\226\360\202\314\220\224\202\315\221S\225\224\202\305\n\202\275\202\301\202\275\202P\202Q\214\302\201I\n\221\345\220_\202\315\202\361\202\310\202\347\212y\202\311\n\211\257\202\246\202\347\202\352\202\334\202\267\202\355\201B",
    "\r\202\263\202\304\201A\221\345\220_\202\315\202\361\202\252\n\220\302\222Z\202\360\215\354\202\301\202\304\n\217\237\225\211\202\315\202\242\202\277\202\250\202\244\n\202\302\202\253\202\334\202\265\202\275\201B",
    "\r\202\257\202\307\201A\221\345\220_\202\315\202\361\202\252\n\227~\202\316\202\351\202\310\202\347\202\316\n\202\334\202\276\217\237\225\211\202\360\n\221\261\202\257\202\347\202\352\202\351\202\305\201B",
    "\r\215\241\201A\202\261\202\261\202\311\n\216\255\201i\202\265\202\251\201j\202\306\n\222\261\201i\202\277\202\345\202\244\201j\202\314\n\216D\202\252\202\240\202\351\202\342\202\353\201B",
    "\r\202\240\202\306\210\352\226\207\201A\n\222\226\201i\202\242\202\314\202\265\202\265\201j\202\360\n\216\346\202\301\202\304\202R\226\207\203Z\203b\203g\n\202\311\202\267\202\351\202\306\202\342\202\310\201c\201c",
    "\r\202\242\202\314\202\265\202\251\202\277\202\345\202\244\201A\n\201u\222\226\216\255\222\261\201v\202\277\202\343\202\244\n\226\360\202\252\202\305\202\253\202\351\202\361\202\342\201I\n\223_\220\224\202\315\202U\225\266\202\342\201B",
    "\r\202U\225\266\201{\202U\225\266\202\305\n\215\207\214v\202P\202Q\225\266\202\311\202\310\202\351\n\221\345\203`\203\203\203\223\203X\202\342\201I\n\202\263\201A\202\307\202\310\202\242\202\267\202\351\201H",
    "\r\201u\227~\202\316\202\347\202\361\202\306\n\212m\216\300\202\311\217\237\202\306\202\244\201v\n\202\277\202\343\202\244\202\310\202\347\202\316\n\201u\202\342\201`\202\337\202\275\201v\202\360\201c",
    "\r\201u\227~\202\316\202\351\202\272\201I\201v\n\202\277\202\343\202\244\202\310\202\347\202\316\n\201u\202\261\202\242\202\261\202\242\201v\202\360\n\221I\202\361\202\305\202\342\201B",
    "\r\201u\202\342\201`\202\337\202\275\201v\202\360\n\221I\202\321\202\315\202\301\202\275\202\263\202\251\202\242\n\202\261\202\352\202\305\217\237\225\211\202\315\n\217I\202\355\202\350\202\305\202\267\201B",
    "\r\221\345\220_\202\315\202\361\202\314\217\237\202\277\201I\n\220\302\222Z\202\314\223_\220\224\202U\225\266\202\360\n\203E\203`\202\251\202\347\n\216\346\202\352\202\334\202\267\202\313\202\361\201B",
    "\r\202\257\202\307\201c\201c\n\202\242\202\302\202\340\202\261\202\361\202\310\202\311\n\202\244\202\334\202\255\202\242\202\255\202\306\202\315\n\214\300\202\350\202\334\202\326\202\361\202\305\201B",
    "\r\203E\203`\202\252\220\346\202\311\n\226\360\202\360\215\354\202\301\202\275\202\350\201A\n\202\261\202\242\202\261\202\242\202\265\202\275\225\373\202\252\n\202\346\202\251\202\301\202\275\202\350\201c\201c",
    "\r\216\236\202\311\202\315\221\345\222_\202\311\n\215U\202\337\202\351\202\261\202\306\202\340\n\221\345\216\226\202\342\202\305\201I",
    "\r\202\240\202\306\202\315\201A\216\300\220\355\202\305\n\217\237\225\211\202\342\201I\215\241\223x\202\315\n\216\350\211\301\214\270\202\310\202\265\202\342\202\305\201I",
    "\r\201u\202\261\202\242\202\261\202\242\201v\202\360\n\221I\202\321\202\315\202\301\202\275\202\251\201B\n\217\237\225\211\216t\202\305\202\267\202\310\202\240\201B\n\217\237\225\211\202\315\221\261\215s\202\342\201I",
    "\r\220\302\222Z\202\314\223_\220\224\202\314\n\202U\225\266\202\315\202\306\202\350\202\240\202\246\202\270\n\226Y\202\352\202\304\211\272\202\263\202\242\201B",
    "\r\202\266\202\341\201A\221\261\202\257\202\351\202\305\201B\n\202\261\202\352\202\251\202\347\202\315\n\221\345\220_\202\315\202\361\202\340\216\251\225\252\202\305\n\215l\202\246\202\304\202\335\202\310\202\315\202\352\201B",
    "\r\202\250\201I\222\226\216\255\222\261\202\252\n\202\305\202\253\202\315\202\301\202\275\202\310\201I\n\202\263\202\240\201c\201c\215\241\223x\202\315\n\202\307\202\310\202\242\202\265\202\334\202\267\201H",
    "\r\201u\202\342\201`\202\337\202\275\201v\202\360\n\221I\202\321\202\315\202\301\202\275\202\263\202\251\202\242\n\202\261\202\352\202\305\217\237\225\211\202\315\n\217I\202\355\202\350\202\305\202\267\201B",
    "\r\220\302\203^\203\223\202U\225\266\203v\203\211\203X\n\222\226\216\255\222\261\202U\225\266\201A\202\305\n\215\207\214v\202P\202Q\225\266\202\342\201I\n\202\337\202\277\202\341\202\267\202\262\202\242\202\305\201I",
    "\r\221\345\220_\202\315\202\361\201A\n\202\246\202\347\202\255\213\255\213C\202\342\202\355\201I\n\202\246\202\246\202\305\201A\217\237\225\211\202\315\n\221\261\215s\202\342\201I",
    "\r\202\346\202\301\202\265\202\341\201I\n\203E\203`\202\314\202\331\202\244\202\311\n\226\360\202\252\202\305\202\253\202\275\202\355\201B",
    "\r\203E\203`\202\315\n\202\261\202\242\202\261\202\242\202\271\202\361\202\305\n\202\261\202\261\202\305\202\342\202\337\202\351\202\355\201B\n\217\237\225\211\202\240\202\350\201A\202\342\202\310\201B",
    "\r\221\345\220_\202\315\202\361\202\252\n\215\241\202\334\202\305\215\354\202\301\202\275\226\360\202\315\n\216c\224O\202\342\202\257\202\307\n\221S\225\224\203p\201[\202\342\201B",
    "\r\202\257\202\307\201A\202\261\202\242\202\261\202\242\202\305\n\210\352\224\255\203f\203J\202\242\202\314\202\360\n\221_\202\244\202\314\202\340\201A\216\236\202\311\202\315\n\221\345\216\226\202\305\202\267\202\313\202\361\201B",
    "\r\217\237\225\211\202\315\216\236\202\314\211^\201B\n\215\241\223x\202\315\221\345\220_\202\315\202\361\202\252\n\217\237\202\302\202\251\202\340\n\202\355\202\251\202\350\202\334\202\326\202\361\202\305\201I",
    "\r\202\266\202\341\201A\202\242\202\346\202\242\202\346\n\216\300\220\355\202\305\217\237\225\211\202\342\201I\n\215\241\223x\202\315\n\216\350\211\301\214\270\202\310\202\265\202\342\202\305\201I",
};
/* The field's 16 places (g_hanaFieldY: their y). */
int g_hanaFieldX[16] = {64, 112, 160, 208, 64, 112, 160, 208, 16, 16, 256, 256, 304, 304, 352, 352};
int g_hanaFieldY[16] = {160, 160, 160, 160, 240, 240, 240, 240, 160, 240, 160, 240, 160, 240, 160, 240};
/* By player (0 the player, 1 the opponent): where the hand starts, where the cards taken are laid out (a row of
   each kind, g_hanaTakenDX apart, g_hanaTakenDY between the rows). */
int g_hanaHandX[2] = {16, 16};
int g_hanaHandY[2] = {368, 32};
int g_hanaTakenX[2] = {556, 556};
int g_hanaTakenY[2] = {260, 140};
int g_hanaTakenDX[2] = {-27, -27};
int g_hanaTakenDY[2] = {45, -45};
int D_0053FE58[2] = {352, 64};
/* By player: the turn marker's x (object 158) and the row of its counts (objects 57..60). */
int g_hanaTurnMarkX[2] = {328, 328};
int g_hanaPanelY[2] = {320, 128};
int D_0053FE70[2] = {592, 592};
int D_0053FE78[2] = {425, 18};
HanaYaku g_hanaYaku[14] = {
    {1, 5, 5, 15, 0, 8},
    {2, 4, 4, 10, 1, 10},
    {4, 4, 4, 8, 3, 11},
    {8, 3, 4, 6, 7, 9},
    {16, 3, 3, 6, 0, 6},
    {32, 3, 3, 6, 0, 7},
    {64, 3, 3, 6, 0, 5},
    {128, 2, 2, 3, 0, 3},
    {256, 2, 2, 3, 0, 4},
    {512, 5, 9, 1, 0, 2},
    {1024, 5, 10, 1, 0, 1},
    {2048, 10, 24, 1, 0, 0},
    {4096, 99, 0, 1, 0, 14},
    {0, 0, 0, 0, 0, 0},
};
/* The deck as it is before shuffling (g_hanaDeck[1..48] start from it). */
int g_hanaDeckOrder[50] = {0, 1, 21, 13, 15, 6, 36, 11, 37, 3, 4, 9, 27, 28, 29, 46, 47, 2, 10, 18, 19, 26, 44, 23, 24, 22,
    12, 38, 14, 34, 25, 43, 7, 5, 8, 16, 17, 20, 30, 31, 32, 33, 35, 39, 40, 41, 42, 45, 48, 0};
Card g_hanaCards[50] = {
    {0, 0, 0, 49},
    {15, 1, 20, 1},
    {0x410, 1, 5, 2},
    {0x800, 1, 1, 3},
    {0x800, 1, 1, 4},
    {0x200, 2, 10, 5},
    {0x410, 2, 5, 6},
    {0x800, 2, 1, 7},
    {0x800, 2, 1, 8},
    {0x10f, 3, 20, 9},
    {0x410, 3, 5, 10},
    {0x800, 3, 1, 11},
    {0x800, 3, 1, 12},
    {0x200, 4, 10, 13},
    {0x400, 4, 5, 14},
    {0x800, 4, 1, 15},
    {0x800, 4, 1, 16},
    {0x200, 5, 10, 17},
    {0x400, 5, 5, 18},
    {0x800, 5, 1, 19},
    {0x800, 5, 1, 20},
    {0x240, 6, 10, 21},
    {0x420, 6, 5, 22},
    {0x800, 6, 1, 23},
    {0x800, 6, 1, 24},
    {0x240, 7, 10, 25},
    {0x400, 7, 5, 26},
    {0x800, 7, 1, 27},
    {0x800, 7, 1, 28},
    {143, 8, 20, 29},
    {0x200, 8, 10, 30},
    {0x800, 8, 1, 31},
    {0x800, 8, 1, 32},
    {0x380, 9, 10, 33},
    {0x420, 9, 5, 34},
    {0x800, 9, 1, 35},
    {0x800, 9, 1, 36},
    {0x240, 10, 10, 37},
    {0x420, 10, 5, 38},
    {0x800, 10, 1, 39},
    {0x800, 10, 1, 40},
    {5, 11, 20, 41},
    {0x200, 11, 10, 42},
    {0x400, 11, 5, 43},
    {0x800, 11, 1, 44},
    {15, 12, 20, 45},
    {0x800, 12, 1, 46},
    {0x800, 12, 1, 47},
    {0x800, 12, 1, 48},
    {0, 0, 0, 50},
};
/* The sound effects (MgSetSoundList). */
char* g_hanaSounds[10] = {
    "sakura3\\se\\system00.wav",
    "sakura3\\se\\system01.wav",
    "sakura3\\se\\system02.wav",
    "sakura3\\se\\system03.wav",
    "sakura3\\se\\hana10.wav",
    "sakura3\\se\\hana13.wav",
    "sakura3\\se\\hana14.wav",
    "sakura3\\se\\hana11.wav",
    "sakura3\\se\\hana08.wav",
    0,
};

int D_00676490 = 0;   /* (cleared at the start, never read: unclear) */
int D_00676494 = 0;
int g_hanaRound = 0;   /* the rounds played (object 150) */
int g_hanaLine = 0;   /* and its line: its voice (MgGetString) and its text (+50) */
int g_hanaEndTime = 0;   /* the frames since the end (to register 8) */
int g_hanaBounceY[4] = {0};   /* the result's four letters falling and bouncing: their y */
int g_hanaBounceSpeed[4] = {0};   /* and their speeds */
int g_hanaFace = 0;   /* the opponent's face for it (MgSetBustupFromString) */
int g_hanaDealer = 0;   /* who played first this round */
int g_hanaTurn = 0;
int D_006764D0 = 0;
int D_006764D4 = 0;
int D_006764D8 = 0;
int g_hanaDeckTop = 0;   /* the deck's next card */
int D_006764E0 = 0;        /* (nothing refers to it by its address) */
int g_hanaEvent = 0;   /* what just happened (the opponent's reaction: 1 the start, 12, 13 a new round ...) */
int g_hanaTakeCard = 0;   /* the field's card it takes (-1: none) */
int g_hanaI = 0;   /* the game's loop counter (and a timer, a player, a card: scratch) */
Player g_hanaPlayers[2] = {0};
int g_hanaTimer = 0;   /* a step's wait, in frames */
int g_hanaField[49] = {0};
int D_00676990 = 0;
int g_hanaStep = 0;
int D_00676998 = 0;
int g_hanaJ = 0;   /* a second one (a card's place, a count, a shake: scratch) */
int g_hanaPlayCard = 0;   /* the card played from the hand */
int D_006769A4 = 0;
int g_hanaEndFade = 0;   /* the end's fade */
int g_hanaYield = 0;
int g_hanaGuideNext = 0;   /* the step after the guide's explanation */
int g_hanaGuide = 0;   /* the guide's explanations (-1: none; the next one) */
int g_hanaDeck[49] = {0};   /* the shuffled deck (cards 1..48) */
int g_hanaMonthCount[13] = {0};   /* the field's cards of each month (1..12) */
int D_00676AB0 = 0;
int g_hanaFaceShown = 0;   /* the opponent's face is shown */

/* The computer's move: the card of its hand (from start on) and the field's card it takes (g_hanaPlayCard, g_hanaTakeCard; -1
   none), scored by how near each pair brings its sets and the player's. 0: it has won or lost already (unclear). */
int HanaChooseCard(int start){
 int selected=-1,other=-1;
 int own[49],opponent[49];
 int win=0,lose=0;
 memset(own,0,sizeof(own));memset(opponent,0,sizeof(opponent));
 int min=256;
 int i=0,j,k;
 int* row=g_hanaPlayers[g_hanaTurn].taken;
 do{
 int id=*row;
 if(id)for(j=0;g_hanaYaku[j].mask;++j)if(g_hanaYaku[j].mask&g_hanaCards[id].yaku)++own[j];
 id=g_hanaPlayers[(g_hanaTurn+1)%2].taken[i];
 if(id)for(j=0;g_hanaYaku[j].mask;++j)if(g_hanaYaku[j].mask&g_hanaCards[id].yaku)++opponent[j];
 ++i;++row;}while(i<49);
 int best=-100000;
 i=0;
 int* hand=g_hanaPlayers[g_hanaTurn].hand;
 for(;i<49;++i){int id=hand[i];if(i<start||!id)continue;
 for(k=0;k<49;++k){
 int otherId=g_hanaField[k];if(!otherId&&k<48)continue;
 int total=0;HanaYaku* t;
 if(g_hanaYaku[0].mask) for(j=0,t=g_hanaYaku;t->mask;++j,++t){int remaining=t->total-own[j]-opponent[j];if(remaining>0){
 int n=t->threshold-own[j];
 if(remaining-n>=0){
 if(g_hanaCards[id].yaku&t->mask)--n;
 if(g_hanaCards[otherId].yaku&t->mask)--n;
 int value=n<0?2000:(10-n)*100;
 if(g_hanaCards[otherId].month!=g_hanaCards[id].month)value=-value;
 if(value==2000)win=1;else if(value==-2000)lose=1;
 total+=value;
 }
 n=t->threshold-opponent[j];
 if(remaining-n>=0){
 if(n<min)min=n;
 if((g_hanaCards[id].yaku&t->mask)||(g_hanaCards[otherId].yaku&t->mask))--n;
 int value=n<0?2000:(10-n)*100;
 if(g_hanaCards[otherId].month!=g_hanaCards[id].month)value=-value;
 total+=value;
 }
 }}
 if(total>best){best=total;other=id;selected=otherId;}
 }}
 g_hanaPlayCard=other;g_hanaTakeCard=selected;
 if(g_hanaCards[other].month!=g_hanaCards[selected].month)g_hanaTakeCard=-1;
 if(win==1&&min>1)return 0;
 int count=0;for(i=0;i<49;++i)if(hand[i])++count;
 if(lose==1&&count>1&&min>1)return 0;
 return 1;
}

/* The sets (yaku) player id's taken cards make: their bits. */
int HanaFindYaku(int id)
{
  unsigned mask = 0;
  HanaYaku *e;
  if (g_hanaYaku[0].mask != 0) {
    e = g_hanaYaku;
    do {
      if ((e->excludes & mask) == 0) {
        unsigned n = 0;
        int *p = g_hanaPlayers[id].taken;
        int i;
        for (i = 0x31; i != 0; i--) {
          if (g_hanaCards[*p].yaku & e->mask) n++;
          p++;
        }
        if (n >= (unsigned)e->threshold) mask |= e->mask;
      }
      e++;
    } while (e->mask != 0);
  }
  return mask;
}

/* Each set's points for player id (its cards beyond the set's number add one each); yakuNew the sets whose points
   changed. */
unsigned int HanaCountYaku(int id) {
int HanaFindYaku(int);
g_hanaPlayers[id].yakuNew=0;
unsigned int bits=HanaFindYaku(id); g_hanaPlayers[id].yaku=bits;
for(int i=0;g_hanaYaku[i].mask;++i) {if(bits&g_hanaYaku[i].mask) {
unsigned int mask=g_hanaYaku[i].mask&bits; int* p=g_hanaPlayers[id].taken; int n=-(int)g_hanaYaku[i].threshold; int k=49;
do {if(g_hanaCards[*p].yaku&mask)++n; ++p;}while(--k);
unsigned int value=g_hanaYaku[i].base; if(n>0)value+=n;
if(value!=g_hanaPlayers[id].yakuScore[i]){g_hanaPlayers[id].yakuScore[i]=value; g_hanaPlayers[id].yakuNew|=g_hanaYaku[i].mask;}
}}
return g_hanaPlayers[id].yakuNew;
}

void HanaMarkMonthOf(int param) {
int *q;
for(char *p=(char*)g_hanaField;(int)p<(int)(char*)&D_00676990;p+=4) {
q=(int*)&g_hanaCards[param].month;
int id=*(int*)p;
if(g_hanaCards[id].month==*q)MgSetObjectLink(id,0x38);
}
}

void HanaMarkPlayable(void)
{
  int i;
  for (i = 0; i < 0x31; i++) {
    int id = g_hanaPlayers[g_hanaTurn].hand[i];
    if (id != 0) {
      int v = g_hanaCards[id].month;
      for (char *p = (char*)g_hanaField; (int)p < (int)(char*)&D_00676990; p += 4) {
        if (g_hanaCards[*(int *)p].month == v) {
          MgSetObjectLink(id, 0x38);
          break;
        }
      }
    }
  }
}

void HanaMarkMonth(int param) {
char *p;
for(p=(char*)g_hanaField;(int)p<(int)(char*)&D_00676990;p+=4){
int id=*(int*)p;
if(g_hanaCards[id].month==param)MgSetObjectLink(id,0x38);
}
}

void HanaClearMarks(void)
{
  int i;
  
  i = 0;
  do {
    MgSetObjectLink(i,0);
    i = i + 1;
  } while (i < 0x31);
  return;
}

/* Player id's points: its sets' (1 for 0x1000, unclear). */
int HanaScore(int id) {
int HanaFindYaku(int);
if(g_hanaPlayers[id].yaku==0x1000) return 1;
int total=0;
unsigned int bits=HanaFindYaku(id);
unsigned int flag=g_hanaYaku[0].mask;
if(flag) { register HanaYaku* t=g_hanaYaku;
do { if(bits&flag) {
unsigned int mask=t->mask&bits; int* p=g_hanaPlayers[id].taken; int n=-(int)t->threshold; int k=49;
do {if(g_hanaCards[*p].yaku&mask)++n; ++p;}while(--k);
mask=t->base; if(n>0)mask+=n;
total+=mask;
} ++t; flag=t->mask;}while(flag);}
return total;
}
#define YIELD goto yield;

static __forceinline int run_loop()
{
    g_hanaYield = 0;
    for (;;) {
        switch (g_hanaStep) {
        case 10176:
            continue;
        case -1:
            D_00676490 = 0;
            MgClearAll();
            MgSetCursorObject(161, 495);
            MgSetSoundList(g_hanaSounds);
            g_hanaStep = 0;
        case 0:
            g_hanaGuide = -1;
            if (GetMinigameRegister(3) == 3)
                g_hanaGuide = 0;
            if (GetMinigameRegister(3) == 0 && GetMinigameRegister(11) == 1) {
                SetMinigameRegister(3, 5);
                g_hanaGuide = 0;
            }
            g_hanaTurn = 0;
            g_hanaPlayers[0].count = 10;
            g_hanaPlayers[1].count = 10;
            g_hanaPlayers[0].flags = 1;
            g_hanaPlayers[1].flags = 6;
            if (GetMinigameRegister(3) == 4)
                g_hanaPlayers[0].flags = 2;
            if (GetMinigameRegister(3) == 1)
                g_hanaPlayers[1].count = 999;
            else if (GetMinigameRegister(3) >= 2) {
                int v = GetMinigameRegister(10);
                g_hanaPlayers[1].count = GetMinigameRegister(4) - v;
                if (g_hanaPlayers[1].count < 1)
                    g_hanaPlayers[1].count = 1;
                if (GetMinigameRegister(4) == 1)
                    g_hanaPlayers[0].count = 1;
            }
            g_hanaYaku[7].mask = 128;
            g_hanaYaku[8].mask = 256;
            g_hanaCards[33].yaku &= 0x7ffff7ff;
            g_hanaCards[41].yaku &= 0x7ffff7ff;
            if (GetMinigameRegister(3) >= 2) {
                if (!(GetMinigameRegister(5) & 1))
                    g_hanaYaku[8].mask = g_hanaYaku[7].mask = 0x10000000;
                if (GetMinigameRegister(5) & 2)
                    g_hanaCards[33].yaku |= 0x800;
                if (GetMinigameRegister(5) & 4)
                    g_hanaCards[41].yaku |= 0x800;
            }
            if (GetMinigameRegister(3) != 4)
                MgPlayBgm(MgGetString(30));
            if (GetMinigameRegister(3) == 2 && GetMinigameRegister(4) != 1) {
                MgSetClearScreen(1);
                MgSetBustupFromString(7);
                MgSetObjectPosZ(55, -80, 0, 768);
                MgSetObjectWithZ(3, 416, 48, 767, GetMinigameRegister(7) + 80, 0);
                MgFreezeBehind2(255, 768);
                MgMoveFrozen2(-80, 0);
                MgSetFade(0, 0);
                g_hanaStep = 10001;
                g_hanaYield = 1;
                return 1;
            }
            g_hanaStep = 10000;
            break;
        case 10000:
            g_hanaRound = 0;
            g_hanaFaceShown = 0;
            MgSetObjectWithZ(64, 0, 0, 800, 55, 0);
            MgSetBustupFromString(7);
            MgSetObjectWithZ(56, 0, 0, 0, 200, 64);
            MgSetObjectWithZ(50, 352, 200, 768, 50, 0);
            MgSetObjectWithZ(158, g_hanaTurnMarkX[g_hanaTurn], g_hanaPanelY[g_hanaTurn], 768, 158, 0);
            MgSetObjectWithZ(57, 360, g_hanaPanelY[0], 768, 400, 128);
            MgSetObjectWithZ(59, 424, g_hanaPanelY[0], 768, 177, 0);
            MgSetObjectNumber(57, g_hanaPlayers[0].count, 2);
            if (GetMinigameRegister(3) != 1) {
                MgSetObjectWithZ(58, 360, g_hanaPanelY[1], 768, 400, 128);
                MgSetObjectWithZ(60, 424, g_hanaPanelY[1], 768, 177, 0);
                MgSetObjectNumber(58, g_hanaPlayers[1].count, 2);
            }
            if (GetMinigameRegister(3) < 2) {
                MgSetObjectWithZ(150, 448, 224, 768, 150, 128);
                MgSetObjectWithZ(156, 480, 224, 768, 156, 0);
                MgSetObjectNumber(150, g_hanaRound, 1);
            }
            MgFreezeBehind(192, 256);
            if (GetMinigameRegister(3) != 2 || GetMinigameRegister(4) != 1) {
                MgSetFade(0, 0);
                g_hanaStep = 10012;
                g_hanaYield = 1;
                return 1;
            }
            g_hanaStep = 10011;
            break;
        case 10001:
            if (MgGetFade() < 256) {
                MgSetFade(MgGetFade() + 8, 0);
                g_hanaYield = 1;
                return 1;
            }
            g_hanaTimer = 60;
            g_hanaStep = 10002;
        case 10002:
            if (g_hanaTimer--)
                YIELD
            g_hanaStep = 10003;
            g_hanaI = 64;
            goto open;
        case 10003:
            if (g_hanaI >= 256) {
                g_hanaStep = 10004;
                continue;
            }
        open:
            MgSetObjectWithZ(1, 232 - 20480 / g_hanaI, 160, g_hanaI, 75, 8);
            MgSetObjectWithZ(2, 20480 / g_hanaI + 248, 160, g_hanaI, 76, 8);
            g_hanaTimer = 1;
            g_hanaStep = 10005;
        case 10005:
            if (g_hanaTimer--)
                YIELD
            g_hanaI += 24;
            g_hanaStep = 10003;
            break;
        case 10004:
            MgSetObjectFlag(1, 8, 0);
            MgSetObjectFlag(2, 8, 0);
            MgPlaySound("sakura3\\se\\hana10.wav");
            g_hanaI = 8;
            g_hanaStep = 10006;
        case 10006:
            if (g_hanaI < 0) {
                g_hanaStep = 10007;
                continue;
            }
            g_hanaJ = g_hanaI;
            if (g_hanaI & 1)
                g_hanaJ = -g_hanaJ;
            MgMoveFrozen2(-80, g_hanaJ);
            MgSetObjectPos(3, 416, g_hanaJ + 48);
            MgSetObjectPos(1, 152, g_hanaJ + 160);
            MgSetObjectPos(2, 328, g_hanaJ + 160);
            g_hanaTimer = 1;
            g_hanaStep = 10008;
        case 10008:
            if (g_hanaTimer--)
                YIELD
            --g_hanaI;
            g_hanaStep = 10006;
            break;
        case 10007:
            g_hanaTimer = 20;
            g_hanaStep = 10009;
        case 10009:
            if (g_hanaTimer--)
                YIELD
            MgSetFade(256, 0);
            g_hanaStep = 10010;
            g_hanaYield = 1;
            return 1;
        case 10010:
            if (MgGetFade() > 0) {
                MgSetFade(MgGetFade() - 8, 0);
                g_hanaYield = 1;
                return 1;
            }
            MgUnfreeze2();
            MgClearAll();
            MgSetCursorObject(161, 495);
            g_hanaStep = 10000;
            break;
        case 10011:
            SetMinigameRegister(6, 0);
            g_hanaTurn = 1;
            MgSetObjectWithZ(158, g_hanaTurnMarkX[1], g_hanaPanelY[1], 768, 158, 0);
            MgSetWhiteout(1);
            MgSnapshot(0);
            MgSnapshot(1);
            MgSetSnapshotBlend(0);
            g_hanaStep = 10014;
            g_hanaYield = 1;
            return 1;
        case 10012:
            if (MgGetFade() < 256) {
                MgSetFade(MgGetFade() + 8, 0);
                g_hanaYield = 1;
                return 1;
            }
            if (GetMinigameRegister(3) == 4)
                MgSetObjectWithZ(160, 136, 224, 32, 250, 0);
            g_hanaStep = 10013;
            break;
        case 10014:
            if (MgGetSnapshotBlend() < 256) {
                MgSetSnapshotBlend(MgGetSnapshotBlend() + 8);
                YIELD
            }
        case 10013:
            g_hanaEvent = 1;
            g_hanaStep = 10015;
            break;
        case 10016:
            MgSetObjectNumber(150, g_hanaRound, 1);
            if (g_hanaRound > 2) {
                MgSetObjectWithZ(156, 448, 224, 768, 157, 0);
                MgSetObjectWithZ(150, 0, 0, 0, 0, 0);
            }
            g_hanaStep = 10015;
            g_hanaEvent = (g_hanaTurn != 0) + 12;
        case 10015:
            for (g_hanaI = 1; g_hanaI < 49; ++g_hanaI) {
                g_hanaDeck[g_hanaI] = g_hanaI;
                MgSetObjectWithZ(g_hanaI, 0, 0, 448, 0, 0);
            }
            for (g_hanaI = 0; g_hanaI < 2; ++g_hanaI)
                MgSetObjectWithZ(g_hanaI + 61, 0, 0, 0, 0, 0);
            g_hanaStep = 10017;
        case 10017:
            if (!MgAreObjectsStill())
                YIELD
            g_hanaStep = 10019;
            g_hanaGuideNext = 10018;
            break;
        case 10018:
            if (g_hanaGuide >= 0) {
                g_hanaStep = 10020;
                continue;
            }
            g_hanaGuideNext = 10021;
            g_hanaStep = 10022;
            continue;
        case 10020:
            g_hanaGuideNext = 10023;
            g_hanaStep = 10024;
            continue;
        case 10021:
            g_hanaGuideNext = 10023;
            g_hanaStep = 10024;
            continue;
        case 10024:
            MgSnapshot(0);
            MgSetObjectZ(55, 800);
            MgFreezeBehind(192, 800);
            MgSnapshot(1);
            MgSetSnapshotBlend(0);
            g_hanaStep = 10181;
            g_hanaYield = 1;
            return 1;
        case 10023:
            g_hanaStep = 10025;
            g_hanaDealer = g_hanaTurn;
        case 10025:
            for (g_hanaI = 1; g_hanaI < 49; ++g_hanaI) {
                g_hanaDeck[g_hanaI] = g_hanaI;
                MgSetObjectWithZ(g_hanaI, 0, 0, 448, 0, 0);
            }
            MgSetObjectWithZ(158, g_hanaTurnMarkX[g_hanaTurn], g_hanaPanelY[g_hanaTurn], 768, 158, 0);
            g_hanaDealer = g_hanaTurn;
            for (g_hanaI = 1; g_hanaI < 49; ++g_hanaI) {
                g_hanaJ = rand() % 48 + 1;
                D_006769A4 = g_hanaDeck[g_hanaI];
                g_hanaDeck[g_hanaI] = g_hanaDeck[g_hanaJ];
                g_hanaDeck[g_hanaJ] = D_006769A4;
            }
            g_hanaDeckTop = 1;
            if (g_hanaGuide >= 0) {
                g_hanaI = 49;
                memcpy(&g_hanaDeck[1], &g_hanaDeckOrder[1], 48 * 4);
            }
            MgPlaySound("sakura3\\se\\hana07.wav");
            memset(g_hanaField, 0, 49 * 4);
            memcpy(g_hanaField, &g_hanaDeck[g_hanaDeckTop], 8 * 4);
            g_hanaDeckTop += 8;
            {
                int i;
                for (i = 0; i < 2; ++i) {
                    memset(g_hanaPlayers[i].hand, 0, sizeof g_hanaPlayers[i].hand);
                    memcpy(g_hanaPlayers[i].hand, &g_hanaDeck[g_hanaDeckTop], 8 * 4);
                    g_hanaDeckTop += 8;
                    memset(g_hanaPlayers[i].taken, 0, sizeof g_hanaPlayers[i].taken);
                    g_hanaPlayers[i].f194 = 0;
                    memset(g_hanaPlayers[i].f198, 0, sizeof g_hanaPlayers[i].f198);
                    g_hanaPlayers[i].yaku = 0;
                    g_hanaPlayers[i].yakuNew = 0;
                    memset(g_hanaPlayers[i].yakuScore, 0, sizeof g_hanaPlayers[i].yakuScore);
                }
            }
            D_006769A4 = 0;
        case 10026:
            if (D_006769A4 >= 8) {
                g_hanaStep = 10027;
                continue;
            }
            D_00676990 = 0;
        case 10028:
            if (D_00676990 >= 2) {
                g_hanaStep = 10029;
                continue;
            }
            g_hanaI = (D_00676990 + g_hanaTurn + 1) % 2;
            g_hanaJ = D_006769A4;
        case 10030:
            if (g_hanaJ >= 8)
                goto x10031;
            if (g_hanaJ >= D_006769A4 + 4) {
            x10031:
                g_hanaStep = 10031;
                break;
            }
            g_hanaTimer = 6;
            g_hanaStep = 10032;
        case 10032:
            if (g_hanaTimer--)
                YIELD
            MgSetObject(g_hanaPlayers[g_hanaI].hand[g_hanaJ], 352, 200, 49, 0);
            MgMoveObject(g_hanaPlayers[g_hanaI].hand[g_hanaJ], g_hanaHandX[g_hanaI] + g_hanaJ * 48, g_hanaHandY[g_hanaI], 384);
            if (!(g_hanaPlayers[g_hanaI].flags & 4))
                MgFlipObject(g_hanaPlayers[g_hanaI].hand[g_hanaJ], g_hanaPlayers[g_hanaI].hand[g_hanaJ]);
            ++g_hanaJ;
            g_hanaStep = 10030;
            break;
        case 10031:
            ++D_00676990;
            g_hanaStep = 10028;
            continue;
        case 10029:
            g_hanaI = D_006769A4;
        case 10033:
            if (g_hanaI >= 8)
                goto x10034;
            if (g_hanaI >= D_006769A4 + 4) {
            x10034:
                g_hanaStep = 10034;
                continue;
            }
            g_hanaTimer = 6;
            g_hanaStep = 10035;
            goto deal_field;
        case 10035:
        deal_field:
            if (g_hanaTimer--)
                YIELD
            MgSetObject(g_hanaField[g_hanaI], 352, 200, 49, 0);
            MgMoveObject(g_hanaField[g_hanaI], g_hanaFieldX[g_hanaI], g_hanaFieldY[g_hanaI], 384);
            MgFlipObject(g_hanaField[g_hanaI], g_hanaField[g_hanaI]);
            ++g_hanaI;
            g_hanaStep = 10033;
            break;
        no_four:
            for (g_hanaI = 1; g_hanaI < 13; ++g_hanaI)
                if (g_hanaMonthCount[g_hanaI] == 3)
                    break;
            if (g_hanaI != 13) {
                g_hanaStep = 10038;
                break;
            }
            goto c10039;
        case 10027:
            MgEndSe();
            g_hanaStep = 10036;
        case 10036:
            if (!MgAreObjectsStill())
                YIELD
            memset(g_hanaMonthCount, 0, 13 * 4);
            {
                int i;
                for (i = 0; i < 8; ++i)
                    ++g_hanaMonthCount[g_hanaCards[g_hanaField[i]].month];
            }
            for (g_hanaI = 1; g_hanaI < 13; ++g_hanaI)
                if (g_hanaMonthCount[g_hanaI] == 4)
                    break;
            if (g_hanaI != 13) {
                g_hanaStep = 10037;
                break;
            }
            goto no_four;
        case 10022:
            switch (g_hanaEvent) {
            case 1:
                g_hanaFace = 7;
                g_hanaLine = 14;
                break;
            case 2:
                g_hanaFace = 3;
                if ((char)rand() & 1)
                    g_hanaLine = 7;
                else
                    g_hanaLine = 6;
                break;
            case 3:
                g_hanaFace = 8;
                if ((char)rand() & 1)
                    g_hanaLine = 17;
                else
                    g_hanaLine = 16;
                break;
            case 4:
                g_hanaFace = 9;
                if ((char)rand() & 1)
                    g_hanaLine = 19;
                else
                    g_hanaLine = 18;
                break;
            case 5:
                g_hanaFace = 2;
                if ((char)rand() & 1)
                    g_hanaLine = 3;
                else
                    g_hanaLine = 2;
                break;
            case 6:
                g_hanaFace = 5;
                if ((char)rand() & 1)
                    g_hanaLine = 11;
                else
                    g_hanaLine = 10;
                break;
            case 7:
                g_hanaFace = ((char)rand() & 1) ? 10 : 4;
                g_hanaLine = ((char)rand() & 1) ? 20 : 9;
                break;
            case 8:
                if ((char)rand() & 1)
                    g_hanaFace = 3;
                else
                    g_hanaFace = 2;
                g_hanaLine = ((char)rand() & 1) ? 8 : 4;
                break;
            case 9:
                g_hanaFace = 6;
                if ((char)rand() & 1)
                    g_hanaLine = 13;
                else
                    g_hanaLine = 12;
                break;
            case 10:
                g_hanaFace = 1;
                g_hanaLine = 1;
                break;
            case 11:
                g_hanaFace = 0;
                g_hanaLine = 0;
                break;
            case 12:
                if (g_hanaDealer == 0) {
                    g_hanaFace = 5;
                    g_hanaLine = 21;
                } else {
                    g_hanaFace = 7;
                    g_hanaLine = 15;
                }
                break;
            case 13:
                g_hanaFace = 2;
                g_hanaLine = g_hanaDealer == 1 ? 22 : 5;
                break;
            }
            if (g_hanaFaceShown) {
                MgSnapshot(0);
                MgSetBustupFromString(g_hanaFace);
                MgFreezeBehind(192, 256);
                MgSnapshot(1);
                MgSetSnapshotBlend(0);
                g_hanaStep = 10183;
                g_hanaYield = 1;
                return 1;
            }
            g_hanaStep = 10182;
            break;
        case 10148:
            if (g_hanaJ <= 0) {
                g_hanaStep = 10149;
                continue;
            }
            goto l_456a74;
        case 10019:
            if (g_hanaGuide < 0) {
                g_hanaStep = g_hanaGuideNext;
                continue;
            }
            g_hanaStep = 10187;
            goto c10187;
        case 10291:
            g_hanaStep = g_hanaGuideNext;
            continue;
        case 10034:
            D_006769A4 += 4;
            g_hanaStep = 10026;
            continue;
        case 10039:
        c10039:
            g_hanaJ = 0;
            for (g_hanaI = 0; g_hanaI < 49; ++g_hanaI)
                if (g_hanaPlayers[g_hanaTurn].hand[g_hanaI])
                    ++g_hanaJ;
            if (g_hanaJ == 0) {
                g_hanaStep = 10040;
                break;
            }
            if (g_hanaPlayers[g_hanaTurn].flags & 2) {
                g_hanaStep = 10041;
                break;
            }
            g_hanaStep = 10042;
        case 10042:
            MgOpenMenu(51, -1);
            HanaMarkPlayable();
            g_hanaJ = 0;
            for (g_hanaI = 0; g_hanaI < 49; ++g_hanaI) {
                if (g_hanaPlayers[g_hanaTurn].hand[g_hanaI]) {
                    MgAddMenuItem(g_hanaI, g_hanaPlayers[g_hanaTurn].hand[g_hanaI]);
                    ++g_hanaJ;
                }
            }
            if (g_hanaJ == 1) {
                g_hanaStep = 10043;
                break;
            }
            if (g_hanaGuide >= 0 && D_00676AB0 == 0) {
                D_006764D0 = 0;
                for (g_hanaI = 0; g_hanaI < 49; ++g_hanaI) {
                    if (g_hanaPlayers[g_hanaTurn].hand[g_hanaI]) {
                        D_006769A4 = g_hanaPlayers[g_hanaTurn].hand[g_hanaI];
                        for (g_hanaJ = 0; g_hanaJ < 49; ++g_hanaJ) {
                            D_00676990 = g_hanaField[g_hanaJ];
                            if (g_hanaCards[D_00676990].month == g_hanaCards[D_006769A4].month)
                                ++D_006764D0;
                        }
                    }
                }
                if (D_006764D0 == 0) {
                    g_hanaGuide = 100;
                    D_00676AB0 = 1;
                }
            }
            g_hanaStep = 10019;
            g_hanaGuideNext = 10044;
            break;
        case 10045:
            if (!MgCheckKey(1))
                YIELD
            g_hanaStep = 10043;
        case 10043:
            g_hanaPlayCard = g_hanaPlayers[g_hanaTurn].hand[MgGetMenuSelection()];
            MgCloseMenu();
            HanaClearMarks();
            HanaMarkMonthOf(g_hanaPlayCard);
            g_hanaStep = 10047;
            g_hanaGuideNext = 10046;
            break;
        case 10044:
            g_hanaStep = 10045;
            g_hanaYield = 1;
            return 1;
        case 10046:
            HanaClearMarks();
            g_hanaStep = g_hanaTakeCard == -2 ? 10042 : 10048;
            break;
        case 10041:
            HanaChooseCard(0);
            if (!(g_hanaPlayers[g_hanaTurn].flags & 4)) {
                g_hanaStep = 10049;
                break;
            }
            MgFlipObject(g_hanaPlayCard, g_hanaPlayCard);
            g_hanaStep = 10050;
        case 10050:
            if (MgIsObjectFlipping(g_hanaPlayCard))
                YIELD
        case 10049:
            g_hanaTimer = 15;
            g_hanaStep = 10051;
        case 10051:
            if (g_hanaTimer--)
                YIELD
        case 10048:
            g_hanaStep = 10053;
            g_hanaGuideNext = 10052;
            break;
        case 10052:
            g_hanaStep = 10019;
            g_hanaGuideNext = 10054;
            continue;
        case 10054:
            g_hanaPlayCard = g_hanaDeck[g_hanaDeckTop++];
            MgSetObject(g_hanaPlayCard, 352, 200, 49, 0);
            MgFlipObject(g_hanaPlayCard, g_hanaPlayCard);
            g_hanaStep = 10055;
        case 10055:
            if (MgIsObjectFlipping(g_hanaPlayCard))
                YIELD
            g_hanaTimer = 15;
            g_hanaStep = 10056;
        case 10056:
            if (g_hanaTimer--)
                YIELD
            g_hanaStep = 10019;
            g_hanaGuideNext = 10057;
            break;
        case 10057:
            if (g_hanaPlayers[g_hanaTurn].flags & 2) {
                g_hanaStep = 10058;
                continue;
            }
            HanaMarkMonthOf(g_hanaPlayCard);
        case 10059:
            g_hanaStep = 10047;
            g_hanaGuideNext = 10060;
            break;
        case 10060:
            if (g_hanaTakeCard == -2) {
                g_hanaStep = 10059;
                continue;
            }
            HanaClearMarks();
            g_hanaStep = 10061;
            break;
        case 10058:
            g_hanaPlayers[g_hanaTurn].hand[48] = g_hanaPlayCard;
            HanaChooseCard(48);
            g_hanaPlayers[g_hanaTurn].hand[48] = 0;
        case 10061:
            g_hanaStep = 10053;
            g_hanaGuideNext = 10062;
            break;
        case 10062:
            g_hanaStep = 10019;
            g_hanaGuideNext = 10063;
            continue;
        case 10063:
            for (g_hanaI = g_hanaPlayers[g_hanaTurn].f194; g_hanaPlayers[g_hanaTurn].taken[g_hanaI]; ++g_hanaI) {
                int kind = g_hanaCards[g_hanaPlayers[g_hanaTurn].taken[g_hanaI]].f8;
                if (kind == 20)
                    g_hanaJ = 0;
                else if (kind == 10)
                    g_hanaJ = 1;
                else
                    g_hanaJ = (kind != 5) + 2;
                MgSetObjectZ(g_hanaPlayers[g_hanaTurn].taken[g_hanaI], 256);
                MgSetObjectFlag(g_hanaPlayers[g_hanaTurn].taken[g_hanaI], 8, 1);
                MgSetObjectFlag(g_hanaPlayers[g_hanaTurn].taken[g_hanaI], 32, 1);
                MgMoveObjectZ(g_hanaPlayers[g_hanaTurn].taken[g_hanaI],
                              g_hanaTakenX[g_hanaTurn] + g_hanaTakenDX[g_hanaTurn] * g_hanaPlayers[g_hanaTurn].f198[g_hanaJ]++,
                              g_hanaTakenY[g_hanaTurn] + g_hanaTakenDY[g_hanaTurn] * g_hanaJ, 448, 128);
            }
            g_hanaPlayers[g_hanaTurn].f194 = g_hanaI;
            {
                int i;
                for (i = 0; i < 49; ++i)
                    if (g_hanaField[i] == 49) {
                        g_hanaField[i] = 0;
                        break;
                    }
            }
            g_hanaJ = 0;
            for (g_hanaI = 0; g_hanaI < 49; ++g_hanaI) {
                if (g_hanaPlayers[g_hanaTurn].hand[g_hanaI]) {
                    MgMoveObject(g_hanaPlayers[g_hanaTurn].hand[g_hanaI], g_hanaHandX[g_hanaTurn] + g_hanaJ * 48, g_hanaHandY[g_hanaTurn], 192);
                    ++g_hanaJ;
                }
            }
            g_hanaStep = 10064;
        case 10064:
            if (!MgAreObjectsStill())
                YIELD
            g_hanaJ = 0;
            for (g_hanaI = 0; g_hanaI < 49; ++g_hanaI)
                if (g_hanaCards[g_hanaPlayers[g_hanaTurn].taken[g_hanaI]].yaku & 0x800)
                    ++g_hanaJ;
            if (g_hanaJ) {
                MgSetObjectWithZ(g_hanaTurn + 61, D_0053FE70[g_hanaTurn], D_0053FE78[g_hanaTurn], 768, 130, 1152);
                MgSetObjectNumber(g_hanaTurn + 61, g_hanaJ, 2);
            }
            g_hanaTimer = 15;
            g_hanaStep = 10065;
        case 10065:
            if (g_hanaTimer--)
                YIELD
            if (g_hanaGuide >= 0 && g_hanaDeckTop == 28)
                g_hanaGuide = 200;
            g_hanaStep = 10019;
            g_hanaGuideNext = 10066;
            break;
        case 10066:
            if (!HanaCountYaku(g_hanaTurn)) {
                g_hanaStep = 10067;
                break;
            }
            g_hanaStep = 10068;
            g_hanaJ = D_0053FE58[g_hanaTurn];
            g_hanaI = 0;
        case 10068:
            if (!g_hanaYaku[g_hanaI].mask) {
                g_hanaStep = 10069;
                break;
            }
            if (!(g_hanaYaku[g_hanaI].mask & g_hanaPlayers[g_hanaTurn].yakuNew)) {
                g_hanaStep = 10070;
                break;
            }
            MgSetObjectWithZ(183, 640, g_hanaJ, 64, 176, 0);
            MgSetObjectWithZ(182, 14, 16, 0, g_hanaYaku[g_hanaI].unk14 + 160, 0);
            MgSetObjectParent(182, 183);
            MgSetObjectWithZ(181, 228, 16, 0, 400, 128);
            MgSetObjectParent(181, 183);
            MgSetObjectWithZ(180, 292, 16, 0, 177, 0);
            MgSetObjectParent(180, 183);
            MgSetObjectNumber(181, g_hanaPlayers[g_hanaTurn].yakuScore[g_hanaI], 2);
            MgPlaySound("sakura3\\se\\hana13.wav");
            MgMoveObject(183, 152, g_hanaJ, 224);
            MgSetObjectFlag(183, 0x100000, 1);
            g_hanaStep = 10071;
        case 10071:
            if (MgIsObjectMoving(183))
                YIELD
            g_hanaTimer = 60;
            g_hanaStep = 10072;
            g_hanaYield = 1;
            return 1;
        case 10069:
            g_hanaJ = 0;
            for (g_hanaI = 0; g_hanaI < 49; ++g_hanaI)
                if (g_hanaPlayers[g_hanaTurn].hand[g_hanaI])
                    ++g_hanaJ;
            if (g_hanaJ == 0) {
                g_hanaStep = 10040;
                continue;
            }
            if (g_hanaGuide >= 0)
                g_hanaGuide = g_hanaTurn ? 500 : 300;
            g_hanaStep = 10019;
            g_hanaGuideNext = 10074;
            continue;
        case 10067:
            g_hanaTurn = (g_hanaTurn + 1) % 2;
            g_hanaStep = 10039;
            continue;
        case 10040:
            g_hanaI = 0;
            goto l_455d1d;
        case 10047:
            g_hanaTakeCard = -1;
            D_006769A4 = 0;
            for (g_hanaJ = 0; g_hanaJ < 49; ++g_hanaJ) {
                if (g_hanaCards[g_hanaField[g_hanaJ]].month == g_hanaCards[g_hanaPlayCard].month) {
                    g_hanaTakeCard = g_hanaField[g_hanaJ];
                    ++D_006769A4;
                }
            }
            if (D_006769A4 >= 2) {
                MgOpenMenu(51, -1);
                for (g_hanaJ = 0; g_hanaJ < 49; ++g_hanaJ)
                    if (g_hanaField[g_hanaJ] && g_hanaCards[g_hanaField[g_hanaJ]].month == g_hanaCards[g_hanaPlayCard].month)
                        MgAddMenuItem(g_hanaField[g_hanaJ], g_hanaField[g_hanaJ]);
                g_hanaStep = 10175;
                g_hanaYield = 1;
                return 1;
            }
            g_hanaStep = g_hanaGuideNext;
            continue;
        case 10037:
            for (g_hanaI = 1; g_hanaI < 13; ++g_hanaI)
                if (g_hanaMonthCount[g_hanaI] == 4)
                    HanaMarkMonth(g_hanaI);
            MgPlayVoiceFile(MgGetString(23));
            g_hanaStep = 10185;
        case 10185:
            if (MgIsVoiceOn()) {
                if (!MgCheckKey(1))
                    YIELD
            }
            MgEndVoice();
            HanaClearMarks();
            g_hanaStep = 10025;
            break;
        case 10038:
            for (g_hanaI = 1; g_hanaI < 13; ++g_hanaI) {
                if (g_hanaMonthCount[g_hanaI] == 3) {
                    HanaMarkMonth(g_hanaI);
                    D_006769A4 = 0;
                    for (g_hanaJ = 0; g_hanaJ < 8; ++g_hanaJ) {
                        if (g_hanaCards[g_hanaField[g_hanaJ]].month == g_hanaI) {
                            D_006764D0 = g_hanaField[g_hanaJ];
                            if (D_006769A4 == 0)
                                D_00676990 = D_006764D0;
                            else
                                g_hanaField[g_hanaJ] = 0;
                            MgSetObjectPosZ(D_006764D0, MgGetObjectX(D_00676990), MgGetObjectY(D_00676990) - D_006769A4 * 16, 448 - D_006769A4);
                            ++D_006769A4;
                        }
                    }
                }
            }
            MgPlayVoiceFile(MgGetString(24));
            g_hanaStep = 10186;
        case 10186:
            if (MgIsVoiceOn()) {
                if (!MgCheckKey(1))
                    YIELD
            }
            MgEndVoice();
            HanaClearMarks();
            g_hanaStep = 10039;
            break;
        case 10072:
            if (g_hanaTimer-- && !MgCheckKey(1))
                YIELD
            MgMoveObject(183, -336, g_hanaJ, 224);
            MgSetObjectFlag(183, 0x200000, 1);
            g_hanaStep = 10073;
        case 10073:
            if (MgIsObjectMoving(183))
                YIELD
        case 10070:
            ++g_hanaI;
            g_hanaStep = 10068;
            break;
        case 10074:
            g_hanaJ = D_0053FE58[g_hanaTurn];
            if (g_hanaPlayers[g_hanaTurn].flags & 2) {
                g_hanaStep = 10075;
                continue;
            }
            if (GetMinigameRegister(3) != 2 || GetMinigameRegister(4) != 1) {
                MgSetObjectWithZ(183, 640, g_hanaJ, 64, 176, 0);
                MgSetObjectWithZ(182, 14, 16, 0, 172, 0);
                MgSetObjectParent(182, 183);
                MgSetObjectWithZ(181, 196, 16, 0, 173, 0);
                MgSetObjectParent(181, 183);
                MgSetObjectAnime(180, 0);
                MgMoveObject(183, 152, g_hanaJ, 224);
                MgSetObjectFlag(183, 0x100000, 1);
                g_hanaStep = 10077;
                goto c10077;
            }
            g_hanaStep = 10076;
            break;
        case 10077:
        c10077:
            if (MgIsObjectMoving(183))
                YIELD
            MgOpenMenu(52, 52);
            MgAddMenuItem(1, 182);
            MgAddMenuItem(0, 181);
            g_hanaStep = 10078;
            g_hanaYield = 1;
            return 1;
        case 10078:
            if (MgCheckKey(1) == 1)
                YIELD
            g_hanaStep = 10079;
            g_hanaYield = 1;
            return 1;
        case 10079:
            if (!MgCheckKey(1))
                YIELD
            MgPlaySound("sakura3\\se\\system01.wav");
            g_hanaI = MgGetMenuSelection();
            MgSetObjectWithZ(63, 120, 344, 64, g_hanaI + 201, 0);
            MgCloseMenu();
            g_hanaTimer = 30;
            g_hanaStep = 10080;
        case 10080:
            if (g_hanaTimer--)
                YIELD
            MgMoveObject(183, -336, g_hanaJ, 224);
            MgSetObjectFlag(183, 0x200000, 1);
            g_hanaStep = 10081;
        case 10081:
            if (MgIsObjectMoving(183))
                YIELD
            MgSetObjectAnime(63, 0);
            if (g_hanaGuide >= 0 && g_hanaI != 0)
                g_hanaGuide = 400;
            g_hanaStep = 10019;
            g_hanaGuideNext = 10082;
            break;
        case 10082:
            if (g_hanaGuide < 0)
                goto c10083;
        case 10085:
            g_hanaStep = 10067;
            continue;
        case 10083:
        c10083:
            if (g_hanaI) {
                g_hanaStep = 10076;
                continue;
            }
            g_hanaEvent = 2;
            g_hanaStep = 10022;
            g_hanaGuideNext = 10084;
            continue;
        case 10084:
            g_hanaStep = 10024;
            g_hanaGuideNext = 10085;
            continue;
        case 10076:
            g_hanaEvent = 3;
            g_hanaStep = 10022;
            g_hanaGuideNext = 10086;
            continue;
        case 10086:
            g_hanaStep = 10024;
            g_hanaGuideNext = 10087;
            continue;
        case 10087:
        case 10097:
            g_hanaStep = 10040;
            continue;
        case 10075:
            g_hanaI = HanaChooseCard(0);
            if (HanaScore(g_hanaTurn) >= g_hanaPlayers[(g_hanaTurn + 1) % 2].count)
                g_hanaI = 1;
            if (g_hanaTurn != 0) {
                g_hanaStep = 10088;
                break;
            }
            MgSetObjectWithZ(63, 120, 344, 64, g_hanaI + 201, 0);
            g_hanaTimer = 60;
            g_hanaStep = 10089;
        case 10089:
            if (g_hanaTimer--)
                YIELD
            MgSetObjectAnime(63, 0);
            g_hanaStep = 10083;
            break;
        case 10088:
            if (g_hanaI) {
                g_hanaStep = 10090;
                continue;
            }
            g_hanaEvent = 4;
            g_hanaStep = 10092;
            g_hanaGuideNext = 10091;
            continue;
        case 10091:
            MgSetObjectWithZ(63, 120, 344, 64, g_hanaI + 201, 0);
            g_hanaStep = 10022;
            g_hanaGuideNext = 10093;
            break;
        case 10093:
            MgSetObjectAnime(63, 0);
            g_hanaStep = 10024;
            g_hanaGuideNext = 10094;
            break;
        case 10094:
            g_hanaStep = 10067;
            continue;
        case 10090:
            g_hanaEvent = 5;
            g_hanaStep = 10092;
            g_hanaGuideNext = 10095;
            continue;
        case 10095:
            MgSetObjectWithZ(63, 120, 344, 64, g_hanaI + 201, 0);
            g_hanaStep = 10022;
            g_hanaGuideNext = 10096;
            break;
        case 10096:
            MgSetObjectAnime(63, 0);
            g_hanaStep = 10024;
            g_hanaGuideNext = 10097;
            break;
        case 10098:
            if (g_hanaI >= 2) {
                g_hanaStep = 10099;
                continue;
            }
        l_455d1d:
            g_hanaJ = 0;
            g_hanaStep = 10100;
        case 10100:
            if (g_hanaJ >= 8) {
                g_hanaStep = 10101;
                continue;
            }
            if (!(g_hanaPlayers[g_hanaI].flags & 4)) {
                g_hanaStep = 10102;
                continue;
            }
            if (!g_hanaPlayers[g_hanaI].hand[g_hanaJ]) {
                g_hanaStep = 10102;
                continue;
            }
            MgFlipObject(g_hanaPlayers[g_hanaI].hand[g_hanaJ], g_hanaPlayers[g_hanaI].hand[g_hanaJ]);
            g_hanaTimer = 3;
            g_hanaStep = 10103;
        case 10103:
            if (g_hanaTimer--)
                YIELD
        case 10102:
            ++g_hanaJ;
            g_hanaStep = 10100;
            break;
        case 10101:
            ++g_hanaI;
            g_hanaStep = 10098;
            continue;
        case 10099:
            if (!g_hanaPlayers[g_hanaTurn].yakuNew)
                g_hanaPlayers[g_hanaTurn].yaku = 0x1000;
            g_hanaJ = 1;
            {
                int i;
                for (i = 0; g_hanaYaku[i].mask; ++i) {
                    if (g_hanaYaku[i].mask == 0x1000)
                        g_hanaPlayers[g_hanaTurn].yakuScore[i] = 1;
                    if (g_hanaPlayers[g_hanaTurn].yaku & g_hanaYaku[i].mask)
                        ++g_hanaJ;
                }
            }
            g_hanaStep = 10104;
            D_006769A4 = 240 - g_hanaJ * 32;
            D_006764D0 = D_006764D8 = D_00676990 = 180;
            g_hanaI = 0;
        case 10104:
            if (!g_hanaYaku[g_hanaI].mask) {
                g_hanaStep = 10105;
                continue;
            }
            if (!(g_hanaPlayers[g_hanaTurn].yaku & g_hanaYaku[g_hanaI].mask)) {
                g_hanaStep = 10106;
                continue;
            }
            MgSetObjectWithZ(D_00676990 + 3, 152, D_006769A4 + 480, 64, 176, 0);
            MgSetObjectWithZ(D_00676990 + 2, 14, 16, 0, g_hanaYaku[g_hanaI].unk14 + 160, 0);
            MgSetObjectParent(D_00676990 + 2, D_00676990 + 3);
            MgSetObjectWithZ(D_00676990 + 1, 228, 16, 0, 400, 128);
            MgSetObjectParent(D_00676990 + 1, D_00676990 + 3);
            MgSetObjectWithZ(D_00676990, 292, 16, 0, 177, 0);
            MgSetObjectParent(D_00676990, D_00676990 + 3);
            MgSetObjectNumber(D_00676990 + 1, g_hanaPlayers[g_hanaTurn].yakuScore[g_hanaI], 2);
            MgMoveObject(D_00676990 + 3, 152, D_006769A4, 224);
            MgSetObjectFlag(D_00676990 + 3, 0x100000, 1);
            D_00676998 = 15;
            g_hanaStep = 751;
        case 751:
            if (D_006764D0 < D_006764D8 && !MgIsObjectMoving(D_006764D0 + 3)) {
                MgPlaySound("sakura3\\se\\hana14.wav");
                D_006764D0 += 4;
            }
            g_hanaTimer = 1;
            g_hanaStep = 10107;
        case 10107:
            if (g_hanaTimer--)
                YIELD
            if (--D_00676998) {
                g_hanaStep = 751;
                break;
            }
            D_00676990 += 4;
            D_006769A4 += 64;
            D_006764D8 = D_00676990;
        case 10106:
            ++g_hanaI;
            g_hanaStep = 10104;
            break;
        case 10105:
            MgSetObjectWithZ(D_00676990 + 3, 152, D_006769A4 + 480, 64, 176, 0);
            MgSetObjectWithZ(D_00676990 + 2, 14, 16, 0, 175, 0);
            MgSetObjectParent(D_00676990 + 2, D_00676990 + 3);
            MgSetObjectWithZ(D_00676990 + 1, 228, 16, 0, 400, 128);
            MgSetObjectParent(D_00676990 + 1, D_00676990 + 3);
            MgSetObjectWithZ(D_00676990, 292, 16, 0, 177, 0);
            MgSetObjectParent(D_00676990, D_00676990 + 3);
            MgSetObjectNumber(D_00676990 + 1, HanaScore(g_hanaTurn), 2);
            MgMoveObject(D_00676990 + 3, 152, D_006769A4, 224);
            MgSetObjectFlag(D_00676990 + 3, 0x100000, 1);
            g_hanaStep = 10108;
        case 10108:
            if (D_006764D0 < D_006764D8 && !MgIsObjectMoving(D_006764D0 + 3)) {
                MgPlaySound("sakura3\\se\\hana14.wav");
                D_006764D0 += 4;
            }
            g_hanaTimer = 1;
            g_hanaStep = 10109;
        case 10109:
            if (g_hanaTimer--)
                YIELD
            if (MgAreObjectsStill()) {
                MgPlaySound("sakura3\\se\\hana14.wav");
                g_hanaTimer = 120;
                g_hanaStep = 10110;
                g_hanaYield = 1;
                return 1;
            }
            g_hanaStep = 10108;
            break;
        case 10110:
            if (g_hanaTimer-- && !MgCheckKey(1))
                YIELD
            D_00676990 = 180;
            D_006769A4 = -g_hanaJ * 64;
            g_hanaI = 0;
            g_hanaStep = 10111;
        case 10111:
            if (g_hanaI >= g_hanaJ) {
                g_hanaStep = 10112;
                break;
            }
            MgMoveObject(D_00676990 + 3, 152, D_006769A4, 224);
            MgSetObjectFlag(D_00676990 + 3, 0x200000, 1);
            g_hanaTimer = 15;
            g_hanaStep = 10113;
        case 10113:
            if (g_hanaTimer--)
                YIELD
            D_00676990 += 4;
            D_006769A4 += 64;
            ++g_hanaI;
            g_hanaStep = 10111;
            break;
        case 10112:
            g_hanaStep = 10114;
        case 10114:
            if (!MgAreObjectsStill())
                YIELD
            D_006769A4 = HanaScore(g_hanaTurn);
            g_hanaI = 0;
            g_hanaStep = 10115;
        case 10115:
            if (g_hanaI >= D_006769A4) {
                g_hanaStep = 10116;
                break;
            }
            if (GetMinigameRegister(3) == 1) {
                if (g_hanaTurn == 0)
                    ++g_hanaPlayers[0].count;
                else {
                    if (g_hanaPlayers[0].count <= 0) {
                        g_hanaStep = 10116;
                        break;
                    }
                    --g_hanaPlayers[0].count;
                }
            } else {
                if (g_hanaPlayers[(g_hanaTurn + 1) % 2].count <= 0) {
                    g_hanaStep = 10116;
                    break;
                }
                --g_hanaPlayers[(g_hanaTurn + 1) % 2].count;
            }
            MgPlaySound("sakura3\\se\\system00.wav");
            MgSetObjectNumber(57, g_hanaPlayers[0].count, 2);
            MgSetObjectNumber(58, g_hanaPlayers[1].count, 2);
            g_hanaTimer = 6;
            g_hanaStep = 10117;
        case 10117:
            if (g_hanaTimer--)
                YIELD
            ++g_hanaI;
            g_hanaStep = 10115;
            break;
        case 10116:
            g_hanaTimer = 15;
            g_hanaStep = 10118;
        case 10118:
            if (g_hanaTimer--)
                YIELD
            if (GetMinigameRegister(3) < 2)
                ++g_hanaRound;
            if (g_hanaPlayers[0].count <= 0)
                g_hanaEvent = 10;
            else if (g_hanaPlayers[1].count <= 0)
                g_hanaEvent = 11;
            else if (g_hanaRound > 2 && g_hanaPlayers[0].count != g_hanaPlayers[1].count) {
                if ((GetMinigameRegister(3) == 1 && g_hanaPlayers[0].count < 20) || (GetMinigameRegister(3) != 1 && g_hanaPlayers[0].count < g_hanaPlayers[1].count))
                    g_hanaEvent = 10;
                else
                    g_hanaEvent = 11;
            } else if (g_hanaTurn == 0)
                g_hanaEvent = (HanaScore(g_hanaTurn) >= 6) + 6;
            else
                g_hanaEvent = (HanaScore(g_hanaTurn) >= 6) + 8;
            g_hanaStep = 10022;
            g_hanaGuideNext = 10119;
            break;
        case 10119:
            if (g_hanaEvent != 10 && g_hanaEvent != 11) {
                g_hanaStep = 10016;
                continue;
            }
            if (GetMinigameRegister(3) == 2) {
                g_hanaStep = 10120;
                break;
            }
            if (GetMinigameRegister(3) != 4) {
                if (g_hanaPlayers[1].count <= 0)
                    SetMinigameRegister(2, 2);
                else if (g_hanaPlayers[0].count < g_hanaPlayers[1].count)
                    SetMinigameRegister(2, 0);
                else
                    SetMinigameRegister(2, 1);
                if (g_hanaEvent == 11)
                    SetMinigameRegister(9, 1);
                MinigameRecordScore(g_hanaPlayers[0].count);
                MgSetFade(256, 0);
                g_hanaStep = 10122;
                g_hanaYield = 1;
                return 1;
            }
            g_hanaStep = 10121;
            break;
        case 10122:
            if (MgGetFade() > 0)
                goto c_fade;
            if (GetMinigameRegister(3) != 4)
                MgEndBgm();
            EndMinigame();
            YIELD
        case 10120:
            if (GetMinigameRegister(6) < 0) {
                g_hanaStep = 10123;
                break;
            }
            if (g_hanaEvent == 11) {
                g_hanaStep = 10124;
                break;
            }
            if (GetMinigameRegister(6) == 0) {
                g_hanaStep = 10123;
                break;
            }
            MgFreezeBehind(192, 64);
            MgSetObjectWithZ(66, 240, 64, 32, 70, 0);
            MgSetObjectWithZ(67, 512, 416, 32, 415, 0);
            MgSetObjectWithZ(68, 576, 416, 32, GetMinigameRegister(6) + 400, 0);
            g_hanaI = 9;
            g_hanaStep = 10125;
        l_4566a2:
            MgSetObjectWithZ(65, 304, 272, 32, g_hanaI + 400, 8);
            MgPlaySound("sakura3\\se\\system00.wav");
            g_hanaJ = 0;
            g_hanaStep = 10127;
            goto l_456710;
        case 10125:
            if (g_hanaI <= 0) {
                g_hanaStep = 10126;
                continue;
            }
            goto l_4566a2;
        case 10126:
            MgPlaySound("sakura3\\se\\system00.wav");
            MgSetObjectWithZ(65, 304, 272, 32, g_hanaI + 400, 8);
            g_hanaTimer = 30;
            g_hanaStep = 10132;
        case 10132:
            if (g_hanaTimer--)
                YIELD
            g_hanaStep = 10123;
        case 10123:
            MgSetFade(256, 0);
            g_hanaStep = 10133;
            YIELD
        case 10127:
            if (g_hanaJ >= 60) {
                g_hanaStep = 10128;
                continue;
            }
        l_456710:
            if (MgTakeKey(1)) {
                MgPlaySound("sakura3\\se\\system01.wav");
                SetMinigameRegister(6, GetMinigameRegister(6) - 1);
                SetMinigameRegister(10, GetMinigameRegister(10) + 2);
                MgSetObjectAnime(68, GetMinigameRegister(6) + 400);
                g_hanaTimer = 30;
                g_hanaStep = 10129;
                goto l_456784;
            }
            g_hanaTimer = 1;
            g_hanaStep = 10131;
            goto l_4567a3;
        case 10129:
        l_456784:
            if (g_hanaTimer--)
                YIELD
            g_hanaStep = 10130;
            break;
        case 10131:
        l_4567a3:
            if (g_hanaTimer--)
                YIELD
            ++g_hanaJ;
            g_hanaStep = 10127;
            break;
        case 10128:
            --g_hanaI;
            g_hanaStep = 10125;
            continue;
        case 10133:
            if (MgGetFade() > 0) {
                MgSetFade(MgGetFade() - 8, 0);
                g_hanaYield = 1;
                return 1;
            }
            MgClearAll();
            MgSetFade(256, 64);
            MgSetClearScreen(1);
            {
                int i;
                for (i = 0; i < 4; ++i)
                    g_hanaBounceY[i] = -32 - i * 8;
            }
            g_hanaJ = 0;
            g_hanaStep = 10134;
        l_456830:
            for (g_hanaI = 0; g_hanaI < 4; ++g_hanaI) {
                if (g_hanaJ & 1)
                    ++g_hanaBounceSpeed[g_hanaI];
                if (g_hanaBounceY[g_hanaI] < -32)
                    g_hanaBounceSpeed[g_hanaI] = 1;
                g_hanaBounceY[g_hanaI] += g_hanaBounceSpeed[g_hanaI];
                if (g_hanaBounceY[g_hanaI] >= 228) {
                    g_hanaBounceY[g_hanaI] = 228;
                    g_hanaBounceSpeed[g_hanaI] = g_hanaBounceSpeed[g_hanaI] * -5 / 8;
                    if (abs(g_hanaBounceSpeed[g_hanaI]) < 2)
                        g_hanaBounceSpeed[g_hanaI] = 0;
                }
                MgSetObjectWithZ(g_hanaI + 65, g_hanaI * 64 + 212, g_hanaBounceY[g_hanaI], 64, g_hanaI + 71, 0);
            }
            g_hanaTimer = 1;
            g_hanaStep = 10136;
        case 10136:
            if (g_hanaTimer--)
                YIELD
            ++g_hanaJ;
            g_hanaStep = 10134;
            break;
        case 10134:
            if (g_hanaJ >= 150) {
                g_hanaStep = 10135;
                continue;
            }
            goto l_456830;
        case 10135:
            MgSetFade(256, 0);
            g_hanaStep = 10137;
            YIELD
        case 10137:
            if (MgGetFade() > 0) {
                MgSetFade(MgGetFade() - 8, 0);
                YIELD
            }
            MgSetClearScreen(0);
            MgReturnFromMinigame(2);
            YIELD
        case 10130:
            MgSetFade(256, 0);
            g_hanaStep = 10138;
            YIELD
        case 10138:
            if (MgGetFade() > 0) {
                MgSetFade(MgGetFade() - 8, 0);
                g_hanaYield = 1;
                return 1;
            }
            g_hanaStep = -1;
            break;
        case 10124:
            if (GetMinigameRegister(4) == 20) {
                g_hanaStep = 10139;
                break;
            }
            if (GetMinigameRegister(4) != 1) {
                MgSetFade(256, 0);
                g_hanaStep = 10141;
                YIELD
            }
            g_hanaStep = 10140;
            break;
        case 10139:
            MgEndBgm();
            MgSnapshot(0);
            MgUnfreeze();
            MgSetClearScreen(1);
            MgClearObjects();
            MgSetBustupFromString(0);
            MgSnapshot(1);
            MgSetSnapshotBlend(0);
            g_hanaStep = 10142;
            YIELD
        case 10092:
            MgSnapshot(0);
            MgSetObjectZ(55, 128);
            MgFreezeBehind(192, 256);
            MgSnapshot(1);
            MgSetSnapshotBlend(0);
            g_hanaStep = 10180;
            YIELD
        case 10142:
            if (MgGetSnapshotBlend() < 256) {
                MgSetSnapshotBlend(MgGetSnapshotBlend() + 8);
                YIELD
            }
            MgSnapshot(0);
            MgSetBustupFromString(11);
            MgSnapshot(1);
            D_006769A4 = 1;
            g_hanaI = 0;
        l_4569cd:
            g_hanaJ = 0;
            g_hanaStep = 10145;
            goto l_456a12;
        case 10143:
            if (g_hanaI >= 3) {
                g_hanaStep = 10144;
                continue;
            }
            goto l_4569cd;
        case 10145:
            if (g_hanaJ >= 256) {
                g_hanaStep = 10146;
                continue;
            }
        l_456a12:
            MgSetSnapshotBlend(g_hanaJ);
            if (--D_006769A4 <= 0) {
                MgSetWhiteout(1);
                D_006769A4 = rand() % 30 + 5;
            }
            g_hanaTimer = 1;
            g_hanaStep = 10147;
            goto l_456b5f;
        case 10146:
            g_hanaJ = 256;
            g_hanaStep = 10148;
        l_456a74:
            MgSetSnapshotBlend(g_hanaJ);
            if (--D_006769A4 <= 0) {
                MgSetWhiteout(1);
                D_006769A4 = rand() % 30 + 5;
            }
            g_hanaTimer = 1;
            g_hanaStep = 10150;
            goto l_456bbf;
        case 10144:
            g_hanaJ = 0;
            g_hanaStep = 10151;
        l_456ad1:
            MgSetSnapshotBlend(g_hanaJ);
            g_hanaTimer = 1;
            g_hanaStep = 10153;
            goto l_456c24;
        case 10140:
            MgSnapshot(0);
            MgSetWhiteout(1);
            MgClearObjects();
            MgSnapshot(1);
            g_hanaJ = 0;
            g_hanaStep = 10157;
        l_456b1a:
            MgSetSnapshotBlend(g_hanaJ);
            g_hanaTimer = 1;
            g_hanaStep = 10159;
            goto l_456cfd;
        case 10121:
            g_hanaEndTime = GetMinigameRegister(8);
        case 10163:
            g_hanaTimer = 1;
            g_hanaStep = 10165;
            goto l_456d29;
        case 10147:
        l_456b5f:
            if (g_hanaTimer--)
                YIELD
            g_hanaJ += 16;
            g_hanaStep = 10145;
            break;
        case 10150:
        l_456bbf:
            if (g_hanaTimer--)
                YIELD
            g_hanaJ -= 16;
            g_hanaStep = 10148;
            break;
        case 10149:
            ++g_hanaI;
            g_hanaStep = 10143;
            continue;
        case 10151:
            if (g_hanaJ > 256) {
                g_hanaStep = 10152;
                continue;
            }
            goto l_456ad1;
        case 10153:
        l_456c24:
            if (g_hanaTimer--)
                YIELD
            g_hanaJ += 16;
            g_hanaStep = 10151;
            break;
        case 10152:
            MgSnapshot(0);
            MgSetWhiteout(1);
            MgSnapshot(1);
            MgClearObjects();
            g_hanaJ = 0;
            g_hanaStep = 10154;
        l_456c75:
            MgSetSnapshotBlend(g_hanaJ);
            g_hanaTimer = 1;
            g_hanaStep = 10156;
            goto l_456cb2;
        case 10154:
            if (g_hanaJ >= 256) {
                g_hanaStep = 10155;
                continue;
            }
            goto l_456c75;
        case 10155:
            MgSetWhiteout(3600);
            MgReturnFromMinigame(1);
            YIELD
        case 10156:
        l_456cb2:
            if (g_hanaTimer--)
                YIELD
            g_hanaJ += 8;
            g_hanaStep = 10154;
            break;
        case 10157:
            if (g_hanaJ >= 256) {
                g_hanaStep = 10158;
                continue;
            }
            goto l_456b1a;
        case 10158:
            MgSetWhiteout(1);
            MgSnapshot(0);
            MgSetObjectWithZ(55, 0, 0, 128, 300, 0);
            MgSnapshot(1);
            MgSetSnapshotBlend(0);
            g_hanaStep = 10160;
            YIELD
        case 10159:
        l_456cfd:
            if (g_hanaTimer--)
                YIELD
            g_hanaJ += 8;
            g_hanaStep = 10157;
            break;
        case 10160:
            if (MgGetSnapshotBlend() < 256) {
                MgSetSnapshotBlend(MgGetSnapshotBlend() + 8);
                YIELD
            }
            MgPlayVoiceFile("sakura3\\voice\\2504.wav");
            g_hanaStep = 10161;
        case 10161:
            if (MgIsVoiceOn()) {
                if (!MgCheckKey(1)) {
                    g_hanaYield = 1;
                    return 1;
                }
            }
            MgEndVoice();
            MgSetFade(256, 0);
            g_hanaStep = 10162;
            YIELD
        case 10162:
        case 10141:
            if (MgGetFade() > 0) {
            c_fade:
                MgSetFade(MgGetFade() - 8, 0);
            } else
                MgReturnFromMinigame(1);
            YIELD
        case 10187:
        c10187:
            if (g_hanaGuide == 0) {
                D_00676494 = 0;
                D_00676AB0 = 0;
                MgSetTextWaitKey(1);
                MgOpenTextBox(336, 304, 32, 88, 16, 16);
                MgPrintf(g_hanaLines[0]);
                g_hanaStep = 10189;
                g_hanaYield = 1;
                return 1;
            }
            g_hanaStep = 10188;
            continue;
        case 10165:
        l_456d29:
            if (g_hanaTimer--)
                YIELD
            g_hanaStep = 10163;
            break;
        case 10164:
            g_hanaStep = 10053;
        case 10053:
            D_006764D4 = 0;
            for (g_hanaI = 0; g_hanaI < 49; ++g_hanaI)
                if (g_hanaPlayers[g_hanaTurn].hand[g_hanaI] == g_hanaPlayCard) {
                    g_hanaPlayers[g_hanaTurn].hand[g_hanaI] = 0;
                    break;
                }
            if (g_hanaTakeCard != -1) {
                g_hanaStep = 10166;
                continue;
            }
            for (g_hanaI = 0; g_hanaI < 49; ++g_hanaI)
                if (!g_hanaField[g_hanaI])
                    break;
            g_hanaField[g_hanaI] = g_hanaPlayCard;
            MgSetObjectZ(g_hanaPlayCard, 256);
            MgSetObjectFlag(g_hanaPlayCard, 8, 1);
            MgMoveObjectZ(g_hanaPlayCard, g_hanaFieldX[g_hanaI], g_hanaFieldY[g_hanaI], 128, 128);
            g_hanaStep = 10167;
        case 10167:
            if (MgIsObjectMoving(g_hanaPlayCard))
                YIELD
            g_hanaJ = 0;
            g_hanaStep = 10168;
        case 10168:
            if (g_hanaJ >= 64) {
                g_hanaStep = 10169;
                continue;
            }
            MgSetObjectPosZ(g_hanaPlayCard, g_hanaFieldX[g_hanaI] + MgSin(-g_hanaJ * 4) / 2048, g_hanaFieldY[g_hanaI], g_hanaJ * 2 + 128);
            g_hanaTimer = 1;
            g_hanaStep = 10170;
        case 10170:
            if (g_hanaTimer--)
                YIELD
            ++g_hanaJ;
            g_hanaStep = 10168;
            break;
        case 10169:
            MgSetObjectPosZ(g_hanaPlayCard, g_hanaFieldX[g_hanaI], g_hanaFieldY[g_hanaI], 768);
            MgSetObjectFlag(g_hanaPlayCard, 8, 0);
            MgSetObjectZ(g_hanaPlayCard, 448);
            g_hanaTimer = 15;
            g_hanaStep = 10171;
        case 10171:
            if (g_hanaTimer--)
                YIELD
            g_hanaStep = g_hanaGuideNext;
            break;
        case 10166:
            D_006764D4 = 1;
            D_006769A4 = HanaScore(g_hanaTurn);
            {
                int i;
                for (i = 0; i < 49; ++i)
                    if (g_hanaField[i] == g_hanaTakeCard) {
                        g_hanaField[i] = 49;
                        break;
                    }
            }
            for (g_hanaI = 0; g_hanaI < 49; ++g_hanaI)
                if (!g_hanaPlayers[g_hanaTurn].taken[g_hanaI]) {
                    g_hanaPlayers[g_hanaTurn].taken[g_hanaI] = g_hanaPlayCard;
                    break;
                }
            if (g_hanaMonthCount[g_hanaCards[g_hanaPlayCard].month] == 3) {
                for (g_hanaJ = 0; g_hanaJ < 4; ++g_hanaJ) {
                    if (g_hanaCards[g_hanaPlayCard].month * 4 + g_hanaJ - 3 != g_hanaPlayCard) {
                        for (g_hanaI = 0; g_hanaI < 49; ++g_hanaI)
                            if (!g_hanaPlayers[g_hanaTurn].taken[g_hanaI]) {
                                g_hanaPlayers[g_hanaTurn].taken[g_hanaI] = g_hanaCards[g_hanaPlayCard].month * 4 + g_hanaJ - 3;
                                break;
                            }
                    }
                }
            } else {
                for (g_hanaI = 0; g_hanaI < 49; ++g_hanaI)
                    if (!g_hanaPlayers[g_hanaTurn].taken[g_hanaI]) {
                        g_hanaPlayers[g_hanaTurn].taken[g_hanaI] = g_hanaTakeCard;
                        break;
                    }
            }
            MgSetObjectZ(g_hanaPlayCard, 256);
            MgSetObjectFlag(g_hanaPlayCard, 8, 1);
            MgMoveObjectZ(g_hanaPlayCard, MgGetObjectX(g_hanaTakeCard) + 192, 120, 128, 128);
            g_hanaStep = 10172;
        case 10172:
            if (MgIsObjectMoving(g_hanaPlayCard))
                YIELD
            MgSetObjectFlag(g_hanaPlayCard, 16, 1);
            MgSetObjectRoll(g_hanaPlayCard, 24);
            MgMoveObjectZ(g_hanaPlayCard, MgGetObjectX(g_hanaTakeCard) + 4, MgGetObjectY(g_hanaTakeCard) + 4, 256, 384);
            g_hanaStep = 10173;
        case 10173:
            if (MgIsObjectMoving(g_hanaPlayCard))
                YIELD
            MgSetObjectZ(g_hanaPlayCard, 256);
            MgSetObjectFlag(g_hanaPlayCard, 8, 0);
            g_hanaI = HanaScore(g_hanaTurn) - D_006769A4;
            if (g_hanaI >= 6) {
                MgShake(16);
                MgSetWhiteout(2);
            } else if (g_hanaI >= 3)
                MgShake(8);
            else if (g_hanaI >= 1)
                MgShake(4);
            if (g_hanaI == 0)
                MgPlaySound("sakura3\\se\\hana08.wav");
            else
                MgPlaySound("sakura3\\se\\hana11.wav");
            g_hanaTimer = 15;
            g_hanaStep = 10174;
        case 10174:
            if (g_hanaTimer--)
                YIELD
            g_hanaStep = g_hanaGuideNext;
            break;
        case 10175:
            if (MgCheckKey(1) == 1)
                YIELD
        case 10177:
            g_hanaTimer = 1;
            g_hanaStep = 10179;
        case 10179:
            if (g_hanaTimer--)
                YIELD
            if (MgTakeKey(2)) {
                g_hanaTakeCard = -2;
                g_hanaStep = 10178;
                break;
            }
            if (MgTakeKey(1)) {
                g_hanaTakeCard = MgGetMenuSelection();
                g_hanaStep = 10178;
                break;
            }
            g_hanaStep = 10177;
            break;
        case 10178:
            MgCloseMenu();
            g_hanaStep = g_hanaGuideNext;
            break;
        case 10180:
            if (MgGetSnapshotBlend() < 256) {
                MgSetSnapshotBlend(MgGetSnapshotBlend() + 8);
                YIELD
            }
            g_hanaFaceShown = 0;
            g_hanaStep = g_hanaGuideNext;
            break;
        case 10181:
            if (MgGetSnapshotBlend() < 256) {
                MgSetSnapshotBlend(MgGetSnapshotBlend() + 8);
                YIELD
            }
            g_hanaFaceShown = 1;
            g_hanaStep = g_hanaGuideNext;
            break;
        case 10183:
            if (MgGetSnapshotBlend() < 256) {
                MgSetSnapshotBlend(MgGetSnapshotBlend() + 8);
                YIELD
            }
            g_hanaFaceShown = 0;
            g_hanaStep = 10182;
        case 10182:
            MgSetBustupFromString(g_hanaFace);
            if (MgGetString(g_hanaLine + 50))
                MgStartTalk(MgGetString(g_hanaLine + 50));
            MgPlayVoiceFile(MgGetString(g_hanaLine));
            g_hanaStep = 10184;
        case 10184:
            if (MgIsVoiceOn()) {
                if (!MgCheckKey(1))
                    YIELD
            }
            MgEndVoice();
            MgEndTalk();
            g_hanaStep = g_hanaGuideNext;
            break;
        case 10189:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[1]);
            g_hanaStep = 10190;
            YIELD
        case 10190:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[2]);
            g_hanaStep = 10191;
            YIELD
        case 10191: case 10211: case 10212: case 10219: case 10226: case 10231: case 10243: case 10264: case 10269:
            if (MgIsTextRunning())
                YIELD
            goto l_45767b;
        case 10188:
            g_hanaStep = 10192;
        case 10192:
            if (g_hanaGuide == 1) {
                MgSetMenuLocked(1);
                MgOpenTextBox(336, 160, 32, 88, 16, 16);
                MgPrintf(g_hanaLines[6]);
                g_hanaStep = 10194;
                YIELD
            }
            g_hanaStep = 10193;
            continue;
        case 10194:
            if (MgIsTextRunning())
                YIELD
            MgSetObjectWithZ(70, (g_hanaHandX[0] + 400), (g_hanaHandY[0] + 16), 32, 78, 32768);
            MgSetObjectWithZ(71, (g_hanaHandX[1] + 400), (g_hanaHandY[1] + 16), 32, 78, 32768);
            MgPrintf(g_hanaLines[7]);
            g_hanaStep = 10195;
            YIELD
        case 10195:
            if (MgIsTextRunning())
                YIELD
            MgSetObjectWithZ(70, (g_hanaFieldX[7] + 64), (g_hanaFieldY[7] + -24), 32, 78, 32768);
            MgSetObjectAnime(71, 0);
            MgPrintf(g_hanaLines[8]);
            g_hanaStep = 10196;
            YIELD
        case 10196:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[9]);
            g_hanaStep = 10197;
            YIELD
        case 10197:
            if (MgIsTextRunning())
                YIELD
            MgSetObjectAnime(70, 0);
            MgPrintf(g_hanaLines[10]);
            g_hanaStep = 10198;
            YIELD
        case 10198:
            if (MgIsTextRunning())
                YIELD
            MgSetObjectWithZ(70, g_hanaHandX[0], (g_hanaHandY[0] + -64), 32, 79, 0);
            MgSetObjectWithZ(71, (g_hanaHandX[0] + 48), (g_hanaHandY[0] + -64), 32, 79, 0);
            MgSetObjectWithZ(72, (g_hanaHandX[0] + 96), (g_hanaHandY[0] + -64), 32, 79, 0);
            MgPrintf(g_hanaLines[11]);
            g_hanaStep = 10199;
            YIELD
        case 10199:
            if (MgIsTextRunning())
                YIELD
            MgSetObjectWithZ(70, g_hanaFieldX[0], (g_hanaFieldY[0] + -64), 32, 79, 0);
            MgSetObjectWithZ(71, g_hanaFieldX[6], (g_hanaFieldY[6] + 96), 32, 79, 65536);
            MgSetObjectAnime(72, 0);
            MgPrintf(g_hanaLines[12]);
            g_hanaStep = 10200;
            YIELD
        case 10200:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[13]);
            g_hanaStep = 10201;
            YIELD
        case 10201:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[14]);
            g_hanaStep = 10202;
            YIELD
        case 10202:
            if (MgIsTextRunning())
                YIELD
            MgSetObjectAnime(70, 0);
            MgSetObjectAnime(71, 0);
            MgPrintf(g_hanaLines[15]);
            g_hanaStep = 10203;
            YIELD
        case 10203:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[16]);
            g_hanaStep = 10204;
            YIELD
        case 10204:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[17]);
            g_hanaStep = 10205;
            YIELD
        case 10205:
            if (MgIsTextRunning())
                YIELD
            MgCloseTextBox();
            MgSetMenuLocked(0);
            ++g_hanaGuide;
            g_hanaStep = g_hanaGuideNext;
            break;
        case 10240:
            if (MgIsTextRunning())
                YIELD
            MgCloseTextBox();
            MgSetMenuLocked(0);
            ++g_hanaGuide;
            g_hanaStep = g_hanaGuideNext;
            break;
        case 10193:
            if (g_hanaGuide != 2) {
                g_hanaStep = 10207;
                continue;
            }
            goto to_10208;
        case 10206:
            if (g_hanaGuide != 2) {
                g_hanaStep = 10207;
                continue;
            }
            goto to_10208;
        to_10208:
            g_hanaStep = 10208;
        case 10208:
            if (D_006764D4 == 0) {
                D_00676AB0 = 1;
                MgOpenTextBox(336, 160, 32, 88, 16, 16);
                MgPrintf(g_hanaLines[23]);
                g_hanaStep = 10210;
                YIELD
            }
            g_hanaStep = 10209;
            continue;
        case 10210:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[24]);
            g_hanaStep = 10211;
            YIELD
        case 10209:
            MgOpenTextBox(336, 160, 32, 88, 16, 16);
            MgPrintf(g_hanaLines[18]);
            g_hanaStep = 10212;
            YIELD
        case 10207:
            g_hanaStep = 10213;
        case 10213:
            if (g_hanaGuide == 3) {
                MgOpenTextBox(336, 304, 32, 88, 16, 16);
                MgSetObjectWithZ(70, 288, 216, 32, 78, 0);
                MgPrintf(g_hanaLines[19]);
                g_hanaStep = 10215;
                YIELD
            }
            g_hanaStep = 10214;
            continue;
        case 10215:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[20]);
            g_hanaStep = 10216;
            YIELD
        case 10216:
            if (MgIsTextRunning())
                YIELD
            MgSetObjectAnime(70, 0);
            MgCloseTextBox();
            ++g_hanaGuide;
            g_hanaStep = g_hanaGuideNext;
            break;
        case 10223:
            if (MgIsTextRunning())
                YIELD
            MgSetObjectAnime(70, 0);
            MgCloseTextBox();
            ++g_hanaGuide;
            g_hanaStep = g_hanaGuideNext;
            break;
        case 10248:
            if (MgIsTextRunning())
                YIELD
            MgSetObjectAnime(70, 0);
            MgCloseTextBox();
            ++g_hanaGuide;
            g_hanaStep = g_hanaGuideNext;
            break;
        case 10214:
            g_hanaStep = 10217;
        case 10217:
            if (g_hanaGuide == 4) {
                MgOpenTextBox(336, 160, 32, 88, 16, 16);
                MgPrintf(g_hanaLines[21]);
                g_hanaStep = 10219;
                YIELD
            }
            g_hanaStep = 10218;
            continue;
        case 10218:
            g_hanaStep = 10220;
        case 10220:
            if (g_hanaGuide == 5) {
                MgOpenTextBox(16, 160, 32, 88, 16, 16);
                MgSetObjectWithZ(70, (g_hanaTakenX[0] + -64), (g_hanaTakenY[0]+g_hanaTakenDY[0]*2+-7), 32, 78, 0);
                MgPrintf(g_hanaLines[22]);
                g_hanaStep = 10222;
                YIELD
            }
            g_hanaStep = 10221;
            continue;
        case 10222:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[25]);
            g_hanaStep = 10223;
            YIELD
        case 10221:
            g_hanaStep = 10224;
        case 10224:
            if (g_hanaGuide == 6) {
                MgOpenTextBox(336, 160, 32, 88, 16, 16);
                MgPrintf(g_hanaLines[26]);
                g_hanaStep = 10226;
                YIELD
            }
            g_hanaStep = 10225;
            continue;
        case 10225:
            if (g_hanaGuide != 7) {
                g_hanaStep = 10228;
                continue;
            }
            g_hanaStep = g_hanaGuideNext;
            g_hanaGuide = 8;
            continue;
        case 10227:
            if (g_hanaGuide != 7) {
                g_hanaStep = 10228;
                continue;
            }
            g_hanaStep = g_hanaGuideNext;
            g_hanaGuide = 8;
            continue;
        case 10228:
            g_hanaStep = 10229;
        case 10229:
            if (g_hanaGuide == 8) {
                MgOpenTextBox(336, 160, 32, 88, 16, 16);
                MgPrintf(g_hanaLines[27]);
                g_hanaStep = 10231;
                YIELD
            }
            g_hanaStep = 10230;
            continue;
        case 10230:
            g_hanaStep = 10232;
        case 10232:
            if (g_hanaGuide == 9) {
                MgOpenTextBox(336, 160, 32, 88, 16, 16);
                MgPrintf(g_hanaLines[28]);
                g_hanaStep = 10234;
                YIELD
            }
            g_hanaStep = 10233;
            continue;
        case 10234:
            if (MgIsTextRunning())
                YIELD
            D_00676AB0 = 0;
            MgCloseTextBox();
            ++g_hanaGuide;
            g_hanaStep = g_hanaGuideNext;
            break;
        case 10233:
            g_hanaStep = 10235;
        case 10235:
            if (g_hanaGuide == 100) {
                MgSetMenuLocked(1);
                MgOpenTextBox(336, 160, 32, 88, 16, 16);
                MgPrintf(g_hanaLines[29]);
                g_hanaStep = 10237;
                YIELD
            }
            g_hanaStep = 10236;
            continue;
        case 10237:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[30]);
            g_hanaStep = 10238;
            YIELD
        case 10238:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[31]);
            g_hanaStep = 10239;
            YIELD
        case 10239:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[32]);
            g_hanaStep = 10240;
            YIELD
        case 10236:
            g_hanaStep = 10241;
        case 10241:
            if (g_hanaGuide == 200) {
                MgOpenTextBox(336, 160, 32, 88, 16, 16);
                MgPrintf(g_hanaLines[34]);
                g_hanaStep = 10243;
                YIELD
            }
            g_hanaStep = 10242;
            continue;
        case 10242:
            if (g_hanaGuide != 300) {
                g_hanaStep = 10245;
                continue;
            }
            goto to_10246;
        case 10244:
            if (g_hanaGuide != 300) {
                g_hanaStep = 10245;
                continue;
            }
            goto to_10246;
        to_10246:
            g_hanaStep = 10246;
            ++D_00676494;
        case 10246:
            if (D_00676494 == 2) {
                MgOpenTextBox(16, 160, 32, 88, 16, 16);
                MgSetObjectWithZ(70, (((g_hanaPlayers[0].f198[1]-1) * g_hanaTakenDX[0])+g_hanaTakenX[0]+-64), (g_hanaTakenDY[0]+g_hanaTakenY[0]+15), 32, 78, 0);
                MgPrintf(g_hanaLines[60]);
                g_hanaStep = 10248;
                YIELD
            }
            g_hanaStep = 10247;
            continue;
        case 10247:
            MgOpenTextBox(16, 160, 32, 88, 16, 16);
            MgSetObjectWithZ(70, (((g_hanaPlayers[0].f198[2]-1) * g_hanaTakenDX[0])+g_hanaTakenX[0]+-64), (g_hanaTakenY[0]+g_hanaTakenDY[0]*2+15), 32, 78, 0);
            MgPrintf(g_hanaLines[35]);
            g_hanaStep = 10249;
            YIELD
        case 10249:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[36]);
            g_hanaStep = 10250;
            YIELD
        case 10250:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[37]);
            g_hanaStep = 10251;
            YIELD
        case 10251:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[38]);
            g_hanaStep = 10252;
            YIELD
        case 10252:
            if (MgIsTextRunning())
                YIELD
            MgSetObjectAnime(70, 0);
            MgPrintf(g_hanaLines[39]);
            g_hanaStep = 10253;
            YIELD
        case 10253:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[40]);
            g_hanaStep = 10254;
            YIELD
        case 10254:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[41]);
            g_hanaStep = 10255;
            YIELD
        case 10255:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[42]);
            g_hanaStep = 10256;
            YIELD
        case 10256:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[43]);
            g_hanaStep = 10257;
            YIELD
        case 10257:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[44]);
            g_hanaStep = 10258;
            YIELD
        case 10258:
            if (MgIsTextRunning())
                YIELD
            MgSetObjectWithZ(70, (((g_hanaPlayers[0].f198[1]-1) * g_hanaTakenDX[0])+g_hanaTakenX[0]+-64), (g_hanaTakenDY[0]+g_hanaTakenY[0]+15), 32, 78, 0);
            MgPrintf(g_hanaLines[45]);
            g_hanaStep = 10259;
            YIELD
        case 10259:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[46]);
            g_hanaStep = 10260;
            YIELD
        case 10260:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[47]);
            g_hanaStep = 10261;
            YIELD
        case 10261:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[48]);
            g_hanaStep = 10262;
            YIELD
        case 10262:
            if (MgIsTextRunning())
                YIELD
            MgSetObjectAnime(70, 0);
            MgPrintf(g_hanaLines[49]);
            g_hanaStep = 10263;
            YIELD
        case 10263:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[50]);
            g_hanaStep = 10264;
            YIELD
        case 10245:
            if (g_hanaGuide != 301) {
                g_hanaStep = 10266;
                continue;
            }
            goto to_10267;
        case 10265:
            if (g_hanaGuide != 301) {
                g_hanaStep = 10266;
                continue;
            }
            goto to_10267;
        to_10267:
            g_hanaStep = 10267;
        case 10267:
            if (D_00676494 == 2) {
                MgOpenTextBox(16, 160, 32, 88, 16, 16);
                MgPrintf(g_hanaLines[63]);
                g_hanaStep = 10269;
                YIELD
            }
            g_hanaStep = 10268;
            continue;
        case 10268:
            MgOpenTextBox(16, 160, 32, 88, 16, 16);
            MgPrintf(g_hanaLines[57]);
            g_hanaStep = 10270;
            YIELD
        case 10270:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[58]);
            g_hanaStep = 10271;
            YIELD
        case 10271:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[59]);
            g_hanaStep = 10272;
            YIELD
        case 10272:
            if (MgIsTextRunning())
                YIELD
        l_45767b:
            MgCloseTextBox();
            ++g_hanaGuide;
            g_hanaStep = g_hanaGuideNext;
            break;
        case 10266:
            if (g_hanaGuide != 400) {
                g_hanaStep = 10274;
                continue;
            }
            goto to_10275;
        case 10273:
            if (g_hanaGuide != 400) {
                g_hanaStep = 10274;
                continue;
            }
            goto to_10275;
        to_10275:
            g_hanaStep = 10275;
        case 10275:
            if (D_00676494 == 2) {
                MgOpenTextBox(16, 160, 32, 88, 16, 16);
                MgPrintf(g_hanaLines[61]);
                g_hanaStep = 10277;
                YIELD
            }
            g_hanaStep = 10276;
            continue;
        case 10277:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[62]);
            g_hanaStep = 10278;
            YIELD
        case 10278:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[53]);
            g_hanaStep = 10279;
            YIELD
        case 10279:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[54]);
            g_hanaStep = 10280;
            YIELD
        case 10280:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[55]);
            g_hanaStep = 10281;
            YIELD
        case 10281:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[56]);
            g_hanaStep = 10282;
            YIELD
        case 10276:
            MgOpenTextBox(16, 160, 32, 88, 16, 16);
            MgPrintf(g_hanaLines[51]);
            g_hanaStep = 10284;
            YIELD
        case 10284:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[52]);
            g_hanaStep = 10285;
            YIELD
        case 10285:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[53]);
            g_hanaStep = 10286;
            YIELD
        case 10286:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[54]);
            g_hanaStep = 10287;
            YIELD
        case 10287:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[55]);
            g_hanaStep = 10288;
            YIELD
        case 10288:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[56]);
            g_hanaStep = 10289;
            YIELD
        case 10282:
            if (MgIsTextRunning())
                YIELD
            MgCloseTextBox();
            g_hanaStep = 10283;
            break;
        case 10289:
            if (MgIsTextRunning())
                YIELD
            MgCloseTextBox();
            g_hanaStep = 10283;
            break;
        case 10274:
            g_hanaStep = 10290;
        case 10290:
            if (g_hanaGuide == 500) {
                MgOpenTextBox(16, 160, 32, 88, 16, 16);
                MgSetObjectWithZ(70, (((g_hanaPlayers[1].f198[2]-1) * g_hanaTakenDX[1])+g_hanaTakenX[1]+-64), (g_hanaTakenY[1]+g_hanaTakenDY[1]*2+15), 32, 78, 0);
                MgPrintf(g_hanaLines[64]);
                g_hanaStep = 10292;
                YIELD
            }
            g_hanaStep = 10291;
            continue;
        case 10292:
            if (MgIsTextRunning())
                YIELD
            MgSetObjectAnime(70, 0);
            MgPrintf(g_hanaLines[65]);
            g_hanaStep = 10293;
            YIELD
        case 10293:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[66]);
            g_hanaStep = 10294;
            YIELD
        case 10294:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[67]);
            g_hanaStep = 10295;
            YIELD
        case 10295:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[68]);
            g_hanaStep = 10296;
            YIELD
        case 10296:
            if (MgIsTextRunning())
                YIELD
            MgPrintf(g_hanaLines[69]);
            g_hanaStep = 10297;
            YIELD
        case 10297:
            if (MgIsTextRunning())
                YIELD
            MgCloseTextBox();
            g_hanaStep = 10283;
            break;
        case 10283:
            MgSetFade(256, 0);
            g_hanaStep = 10298;
            g_hanaYield = 1;
            return 1;
        case 10298:
            if (MgGetFade() > 0) {
                MgSetFade(MgGetFade() - 8, 0);
                g_hanaYield = 1;
                return 1;
            }
            if (GetMinigameRegister(3) == 5) {
                EndMinigame();
                g_hanaYield = 1;
                return 1;
            }
            MgReturnFromMinigame(1);
            g_hanaYield = 1;
            return 1;
        default:
            continue;
        }
        if (g_hanaYield)
            return 1;
    }
yield:
    g_hanaYield = 1;
    return 1;
}

int MgHanaProc(int mode)
{
    switch (RunMinigameFrontScreen(mode)) {
    case 1:
        return 1;
    case 2:
        mode = 2;
        RunMinigameFrontScreen(mode);
        break;
    case 3:
        EndMinigame();
        return 1;
    }
    if (GetMinigameRegister(3) == 4) {
        if (mode == 2) {
            g_hanaEndFade = 0;
            g_hanaEndTime = 0;
        } else {
            if (MgTakeKey(1)) {
                g_hanaEndTime = GetMinigameRegister(8);
                MgSetObjectAnime(160, 0);
            }
            ++g_hanaEndTime;
            if (g_hanaEndFade == 0) {
                if (g_hanaEndTime > GetMinigameRegister(8))
                    g_hanaEndFade = 256;
            } else {
                g_hanaEndFade -= 8;
                MgSetFade(g_hanaEndFade, 32);
                if (g_hanaEndFade == 0)
                    MgReturnFromMinigame(1);
                return 1;
            }
        }
    }
    if (mode == 2)
        g_hanaStep = -1;
    return run_loop();
}
