/* 5 functions from 0x00450F80 to 0x004522B0: mg_maigo, the lost children minigame (its procedure at 0x451390): with
   Kanna ("Captain, let's do our best!": g_maigoLines), Ogami finds the children their parents ask for (g_maigoRequests) by
   their names and colours. */
#include "common.h"
#include "minigame.h"
#include <stdlib.h>

/* A lost child's place (g_maigoPlaces, 9 of them): its objects, where it stands, whether it was found. */
struct MaigoPlace {
    int object;   /* +0x00 the child's object */
    int mark;     /* +0x04 the object drawn on it (its parent) */
    int x;        /* +0x08 */
    int y;        /* +0x0C */
    int found;    /* +0x10 */
    int anime;    /* +0x14 the child's first animation (+1 found, +2 wrong, +3 leaving) */
};
LAYOUT_CHECK(MaigoPlace, sizeof(MaigoPlace) == 0x18 && OFFSET_IS(MaigoPlace, anime, 0x14));

/* mg_maigo's data, in the order the game has it (.data from 0x53E198: the map, the steps, the places, the voices'
   names, the texts (char arrays) and the tables of them, the sound effects' names, then its strings; .bss from
   0x676258). */
unsigned short D_0053E198[45][20] = {
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,0,0,0,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,0,0,0,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,0,0,0,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,0,0,0,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,0,0,0,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,0,0,0,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,0,0,0,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,0,0,0,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,0,0,0,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,0,0,0,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,0,0,0,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,0,0,0,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,0,0,0,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,0,0,0,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,0,0,0,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,0,0,0,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
};
/* Where each child stands in the closing line-up (x, y from its place in the row), by child. */
int g_maigoLineup[15][2] = {{-48,0},{16,0},{-16,-32},{-16,32},{-64,-24},{24,-32},{-72,-32},{-32,-24},{-96,-8},{56,16},{-112,32},{72,-24},{-104,-40},{88,40},{64,-48}};
MaigoPlace g_maigoPlaces[9] = {
  {30,50,96,152,0,0},
  {31,51,96,232,0,0},
  {32,52,96,312,0,0},
  {33,53,256,152,0,0},
  {34,54,256,232,0,0},
  {35,55,256,312,0,0},
  {36,56,416,152,0,0},
  {37,57,416,232,0,0},
  {38,58,416,312,0,0}
};
/* Kanna's voices: 0-5 a child found, 6-7 a wrong one. */
char *g_maigoVoices[8] = {"sakura3\\voice\\2413a.wav", "sakura3\\voice\\2413b.wav", "sakura3\\voice\\2413c.wav", "sakura3\\voice\\2414a.wav", "sakura3\\voice\\2414b.wav", "sakura3\\voice\\2414c.wav", "sakura3\\voice\\2415.wav", "sakura3\\voice\\2416.wav"};
char D_0053EA10[] = "\r\221\340\222\267\201A\202\252\202\361\202\316\202\353\202\244\202\272\201I";
char D_0053EA28[] = "\r\202\335\202\361\202\310\201A\202\250\202\313\202\246\202\277\202\341\202\361\202\275\202\277\202\311\n\226\274\221O\202\360\213\263\202\246\202\304\202\255\202\352\202\351\202\251\202\310\201H";
char D_0053EA60[] = "\r\221\340\222\267\201A\202\252\202\361\202\316\202\353\202\244\202\272\201I";
char D_0053EA78[] = "\r\202\244\202\355\201`\202\301\201I\n\202\335\201A\202\335\202\361\202\310\201A\n\217\237\216\350\202\311\223\256\202\253\202\334\202\355\202\351\202\310\201`\201I";
char D_0053EAA8[] = "\r\202\342\202\301\202\275\202\240\201A\221\340\222\267\201I\n\203o\203b\203`\203\212\202\276\202\346\201I";
char D_0053EACC[] = "\r\202\346\202\251\202\301\202\275\202\310\201A\202\335\202\361\202\310\201I";
char D_0053EAE4[] = "\r\202\277\202\345\202\301\202\306\216\350\202\261\202\270\202\301\202\277\202\341\202\301\202\275\202\310\201B";
char D_0053EB04[] = "\r\202\320\202\341\202\240\201`\201A\202\340\202\244\203_\203\201\202\276\202\240\201`\201B";
char D_0053EB20[] = "\202\240\202\253\202\320\202\261";
char D_0053EB2C[] = "\202\334\202\263\202\335\202\277";
char D_0053EB38[] = "\202\257\202\242\202\267\202\257";
char D_0053EB44[] = "\202\275\202\257\202\265";
char D_0053EB4C[] = "\202\344\202\244\202\242\202\277";
char D_0053EB58[] = "\202\261\202\244\202\242\202\277";
char D_0053EB64[] = "\202\306\202\250\202\351";
char D_0053EB6C[] = "\202\277\202\246";
char D_0053EB74[] = "\202\253\202\346\202\335";
char D_0053EB7C[] = "\202\334\202\263\202\261";
char D_0053EB84[] = "\202\306\202\340\202\261";
char D_0053EB8C[] = "\202\306\202\265\202\246";
char D_0053EB94[] = "\202\334\202\263\202\335";
char D_0053EB9C[] = "\202\240\202\344\202\335";
char D_0053EBA4[] = "\202\335\202\302\202\261";
char D_0053EBAC[] = "\220\324";
char D_0053EBB0[] = "\220\302";
char D_0053EBB4[] = "\211\251";
char D_0053EBB8[] = "\227\316";
char D_0053EBBC[] = "\216\207";
char D_0053EBC0[] = "\224\222";
char D_0053EBC4[] = "\r\007\202\277\202\341\202\361\202\252\226\300\216q\202\310\202\361\202\305\202\267\201B\n\202\250\212\350\202\242\201A\222T\202\265\202\304\211\272\202\263\202\242\201I";
char D_0053EBF4[] = "\r\007\202\277\202\341\201`\202\361\201I\n\217o\202\304\202\250\202\242\202\305\201`\201I";
char D_0053EC10[] = "\r\202\244\202\277\202\314\007\202\306\n\202\315\202\256\202\352\202\277\202\334\202\301\202\275\202\361\202\305\202\267\201B\n\222T\202\265\202\304\202\340\202\347\202\246\202\334\202\271\202\361\202\251\201H";
char D_0053EC4C[] = "\r\210\352\217\217\202\311\227\210\202\275\216q\202\252\226\300\216q\202\310\202\361\202\305\202\267\201B\n\202\246\201H\202\315\202\342\202\255\226\274\221O\202\360\213\263\202\246\202\353\202\301\202\304\201H\n\226\274\221O\202\315\201A\007\202\305\202\267\201B";
char D_0053EC98[] = "\r\202\244\202\277\202\314\201A\007\202\306\202\242\202\244\203o\203J\202\360\n\202\263\202\252\202\265\202\304\202\340\202\347\202\246\202\334\202\271\202\361\202\251\201H";
char D_0053ECC8[] = "\r\007\202\277\202\341\202\361\201I\n\007\202\277\202\341\202\361\201I\n\202\250\225\352\202\263\202\361\202\346\202\250\201`\201I";
char D_0053ECF0[] = "\r\007\202\360\201I\n\202\244\202\277\202\314\007\202\360\222T\202\265\202\304\211\272\202\263\202\242\201I";
char D_0053ED10[] = "\r\007\202\252\226\300\216q\202\311\202\310\202\301\202\275\202\361\202\305\202\267\201B\n\202\240\202\240\201c\201c\007\202\277\202\341\201`\202\361\201I";
char D_0053ED40[] = "\r\007\201I\202\307\202\261\202\311\202\242\202\351\202\361\202\276\201I\n\202\336\202\251\202\246\202\311\202\253\202\275\202\274\201[\201I";
char D_0053ED68[] = "\r\007\202\342\201`\201B\217o\202\304\202\250\202\242\202\305\201`\201B";
char D_0053ED80[] = "\r\226\274\221O\202\315\201A\202\275\202\353\202\244\202\306\220\\\202\265\202\334\202\267\201B\n\202\240\201A\202\273\202\352\202\315\216\204\202\314\226\274\221O\202\305\202\265\202\304\201c\201c\n\216q\213\237\202\314\226\274\221O\202\315\201A\007\202\305\202\267\201B";
char D_0053EDD0[] = "\r\007\202\301\202\275\202\347\201A\202\240\202\352\202\331\202\307\n\216\350\202\360\227\243\202\265\202\277\202\341\202\242\202\257\202\310\202\242\202\306\n\214\276\202\301\202\275\202\314\202\311\201c\201c";
char D_0053EE0C[] = "\r\220e\220\312\202\311\227\212\202\334\202\352\202\304\201A\007\202\360\n\230A\202\352\202\304\202\253\202\275\202\361\202\305\202\267\202\257\202\307\201c\201c";
char D_0053EE3C[] = "\r\210\352\217\217\202\311\227\210\202\275\201A\007\202\277\202\341\202\361\202\252\n\202\242\202\310\202\255\202\310\202\301\202\277\202\341\202\301\202\275\202\361\202\276\201I";
char D_0053EE6C[] = "\r\007\201I\202\315\202\342\202\255\227\210\202\310\202\242\202\306\n\202\250\202\242\202\304\202\301\202\277\202\341\202\244\202\274\201[\201I";
char D_0053EE94[] = "\r\007\220F\202\314\225\236\202\360\222\205\202\304\202\242\202\334\202\267\201B";
char D_0053EEAC[] = "\r\007\220F\202\314\202\251\202\355\202\242\202\242\225\236\202\314\216q\202\305\202\267\202\355\201B";
char D_0053EECC[] = "\r\225\236\202\314\220F\202\315\007\220F\202\305\202\265\202\304\202\313\201B";
char D_0053EEE4[] = "\r\225\236\202\314\220F\202\305\202\267\202\251\201H\202\361\201[\201A\007\202\251\202\310\201B";
char D_0053EF04[] = "\r\222\205\202\304\202\242\202\275\225\236\202\315\201A\007\220F\202\305\202\267\201B";
char D_0053EF20[] = "\r\202\244\202\277\202\314\216q\202\315\007\220F\202\314\225\236\202\360\222\205\202\304\202\334\202\267\201B";
char D_0053EF40[] = "\r\007\220F\201A\007\220F\202\314\225\236\202\360\222\205\202\304\202\334\202\267\201I";
char D_0053EF5C[] = "\r\007\220F\202\314\215\202\213\211\225\236\202\360\222\205\202\304\202\334\202\267\202\355\201B";
char D_0053EF78[] = "\r\225\236\202\314\220F\201H\007\220F\202\276\202\301\202\275\202\251\202\310\201B";
char D_0053EF94[] = "\r\007\220F\202\314\225\236\202\360\222\205\202\304\202\250\202\350\202\334\202\265\202\304\202\310\201B";
char D_0053EFB4[] = "\r\225\236\202\314\220F\202\305\202\267\202\251\201H\202\361\201`\201c\007\202\276\202\310\201B";
char D_0053EFD4[] = "\r\225\236\202\315\201A\202\275\202\265\202\251\007\220F\202\276\202\301\202\275\202\251\202\310\201H";
char D_0053EFF4[] = "\r\007\220F\202\314\225\236\202\360\222\205\202\304\202\334\202\265\202\304\201c\201c";
char D_0053F010[] = "\r\225\236\202\314\220F\202\315\007\220F\202\276\202\346\201B";
char D_0053F024[] = "\r\225\236\202\314\220F\201H\202\246\201[\202\301\202\306\201c\201c\201c\007\201I";
char D_0053F040[] = "\r\202\332\202\244\202\270\223\252\202\310\202\314\202\305\201A\202\251\202\310\202\350\n\226\332\227\247\202\302\202\315\202\270\202\310\202\361\202\305\202\267\202\257\202\307\201c\201c";
char D_0053F074[] = "\r\224\257\202\314\226\321\202\315\202\240\202\350\202\334\202\271\202\361\201B\n\202\332\202\244\202\270\223\252\202\305\202\267\201B";
char D_0053F09C[] = "\r\226X\216q\202\360\202\251\202\324\202\301\202\304\202\334\202\267\201B";
char D_0053F0B4[] = "\r\203\210\201[\203\210\201[\202\305\227V\202\324\202\314\202\252\215D\202\253\202\305\202\267\202\313\201B";
char D_0053F0D4[] = "\r\223\301\222\245\202\315\201c\201c\202\306\202\255\202\311\202\310\202\242\202\305\202\267\202\313\201B";
char D_0053F0F4[] = "\r\202\334\202\276\203n\203C\203n\203C\202\265\202\251\202\305\202\253\202\310\202\242\n\220\324\202\277\202\341\202\361\202\305\202\267\201B";
char D_0053F120[] = "\r\203\212\203{\203\223\202\360\202\265\202\304\202\242\202\334\202\267\201B";
char D_0053F138[] = "\r\210\271\202\360\202\340\202\301\202\304\202\242\202\351\202\315\202\270\202\305\202\267\201B";
char D_0053F154[] = "\r\226X\216q\202\360\202\251\202\324\202\301\202\304\202\334\202\267\202\346\201B";
char D_0053F16C[] = "\r\202\306\202\301\202\304\202\340\222\267\202\242\224\257\202\360\202\265\202\304\202\242\202\334\202\267\201B";
char D_0053F18C[] = "\r\222p\202\270\202\251\202\265\202\252\202\350\211\256\202\310\216q\202\305\201A\n\221\212\216\350\202\311\224w\202\360\214\374\202\257\202\304\202\265\202\334\202\244\202\361\202\305\202\267\201B";
char D_0053F1C4[] = "\r\202\267\202\256\213\203\202\242\202\304\202\265\202\334\202\244\216q\202\310\202\361\202\305\202\267\201B";
char D_0053F1E4[] = "\r\202\244\201[\202\361\201c\201c\n\202\261\202\352\202\306\202\242\202\301\202\275\223\301\222\245\202\315\202\310\202\242\202\310\202\240\201B";
char D_0053F210[] = "\r\202\334\202\276\217\254\202\263\202\310\220\324\202\361\226V\202\305\202\267\201B";
char D_0053F228[] = "\r\225\236\202\314\220F\202\305\202\267\202\251\201H\n\225\236\202\310\202\361\202\251\222\205\202\304\202\334\202\271\202\361\202\346\201B";
char D_0053F250[] = "\r\221\253\202\305\212\347\202\360\202\251\202\255\202\314\202\252\203N\203Z\202\310\202\361\202\305\202\267\201B";
char D_0053F270[] = "\r\202\320\202\260\202\252\202\315\202\246\202\304\202\351\202\251\202\347\n\214\251\202\352\202\316\202\267\202\256\202\311\202\355\202\251\202\351\202\315\202\270\202\276\202\346\201B";
char D_0053F2A4[] = "\r\225\236\202\314\220F\201H\225\236\202\306\202\242\202\244\202\251\201A\n\202\246\201[\202\306\201A\226\321\202\314\220F\202\315\224\222\202\305\202\267\201B";
char D_0053F2D4[] = "\r\214\200\217\352\202\305\226\300\216q\202\311\202\310\202\351\202\310\202\361\202\304\n\203z\203\223\203g\202\311\203o\203J\214\242\202\276\201I\202\334\202\301\202\275\202\255\201B";
char D_0053F30C[] = "\r\211\275\202\305\202\340\220H\202\327\202\351\202\361\202\305\202\267\202\257\202\307\201A\n\223\301\202\311\215\234\202\252\221\345\215D\225\250\202\305\202\267\202\355\201B";
char D_0053F340[] = "\r\216\204\202\360\214\251\202\351\202\306\201A\202\265\202\301\202\333\202\360\202\323\202\301\202\304\n\202\255\202\352\202\351\202\361\202\305\202\267\201I";
char D_0053F36C[] = "\r\202\240\202\240\201A\007\201I\n\202\250\216\350\201A\202\250\202\267\202\355\202\350\201A\n\211\275\202\305\202\340\202\305\202\253\202\351\202\250\227\230\214\373\202\263\202\361\202\305\202\267\201B";
char D_0053F3A8[] = "\r\202\315\202\342\202\255\227\210\202\310\202\242\202\306\216\314\202\304\202\304\202\242\202\255\202\274\201[\201B\n\226\354\227\307\214\242\202\256\202\347\202\265\202\315\221\345\225\317\202\266\202\341\202\274\201I";
char D_0053F3E4[] = "\r\202\331\202\361\202\306\202\244\202\314\216q\213\237\202\314\202\346\202\244\202\311\n\202\251\202\355\202\242\202\242\202\342\202\302\202\310\202\361\202\266\202\341\201B\n\215\234\202\252\221\345\215D\225\250\202\305\202\314\202\244\201B";
char D_0053F428[] = "\r\225@\202\252\215\225\202\255\202\304\201A\202\320\202\260\202\252\202\315\202\246\202\304\202\334\202\267\201B\n\202\265\202\301\202\333\202\314\222\267\202\263\202\315\225\201\222\312\202\305\202\267\202\251\202\310\201B";
char D_0053F468[] = "\r\216\350\202\306\202\242\202\244\202\251\201A\n\216\361\227\326\202\314\202\320\202\340\202\252\202\315\202\270\202\352\202\275\202\251\202\347\n\226\300\216q\202\311\202\310\202\301\202\275\202\361\202\305\202\267\202\257\202\307\202\313\201B";
char D_0053F4AC[] = "\r\223d\222\214\202\360\214\251\202\351\202\306\202\250\202\265\202\301\202\261\202\360\n\202\320\202\301\202\251\202\257\202\334\202\267\202\251\202\347\202\313\201c\201c\n\202\261\202\261\202\314\222\214\202\311\202\265\202\310\202\257\202\352\202\316\202\242\202\242\202\257\202\307\201B";
char D_0053F4FC[] = "\r\221\345\216\226\202\310\225\250\202\315\201A\214\212\202\360\214@\202\301\202\304\n\202\251\202\255\202\267\203N\203Z\202\252\202\240\202\351\202\361\202\276\201B\n\202\250\202\340\202\265\202\353\202\242\203\204\203c\202\276\202\346\201B";
char D_0053F540[] = "\r\203P\203\223\203J\202\315\216\343\202\242\202\255\202\271\202\311\n\202\342\202\275\202\347\202\331\202\246\202\351\202\361\202\276\201B";
char *g_maigoLines[8] = {D_0053EA10, D_0053EA28, D_0053EA60, D_0053EA78, D_0053EAA8, D_0053EACC, D_0053EAE4, D_0053EB04};
char *g_maigoNames[15] = {D_0053EB20, D_0053EB2C, D_0053EB38, D_0053EB44, D_0053EB4C, D_0053EB58, D_0053EB64, D_0053EB6C, D_0053EB74, D_0053EB7C, D_0053EB84, D_0053EB8C, D_0053EB94, D_0053EB9C, D_0053EBA4};
char *g_maigoColours[6] = {D_0053EBAC, D_0053EBB0, D_0053EBB4, D_0053EBB8, D_0053EBBC, D_0053EBC0};
char *g_maigoRequests[15] = {D_0053EBC4, D_0053EBF4, D_0053EC10, D_0053EC4C, D_0053EC98, D_0053ECC8, D_0053ECF0, D_0053ED10, D_0053ED40, D_0053ED68, D_0053ED80, D_0053EDD0, D_0053EE0C, D_0053EE3C, D_0053EE6C};
/* A child's answer about its clothes (\7 its colour, g_maigoColours), by request text; g_maigoChildLines: what it
   adds, by child; g_maigoNameAnswers: the answer of a child with no colour (\7 its name). */
char *g_maigoColourAnswers[15] = {D_0053EE94, D_0053EEAC, D_0053EECC, D_0053EEE4, D_0053EF04, D_0053EF20, D_0053EF40, D_0053EF5C, D_0053EF78, D_0053EF94, D_0053EFB4, D_0053EFD4, D_0053EFF4, D_0053F010, D_0053F024};
char *g_maigoChildLines[15] = {D_0053F040, D_0053F074, D_0053F09C, D_0053F0B4, D_0053F0D4, D_0053F0F4, 0, D_0053F120, D_0053F138, D_0053F154, D_0053F16C, D_0053F18C, D_0053F1C4, D_0053F1E4, D_0053F210};
char *g_maigoNameAnswers[15] = {D_0053F228, D_0053F250, D_0053F270, D_0053F2A4, D_0053F2D4, D_0053F30C, D_0053F340, D_0053F36C, D_0053F3A8, D_0053F3E4, D_0053F428, D_0053F468, D_0053F4AC, D_0053F4FC, D_0053F540};
/* Each child's colour (g_maigoColours; -1: it answers with its name). */
int g_maigoChildColour[15] = {5,2,1,0,1,5,-1,1,2,3,3,4,3,5,5};
/* By request text: passed to MgSetFaceObject with the request's object (unclear). */
int D_0053F708[15] = {350,350,352,352,352,354,354,354,356,356,356,358,358,360,360};
char *g_maigoSounds[10] = {"sakura3\\se\\system00.wav", "sakura3\\se\\system01.wav", "sakura3\\se\\system02.wav", "sakura3\\se\\system03.wav", "sakura3\\se\\maigo09.wav", "sakura3\\se\\maigo10.wav", "sakura3\\se\\maigo07.wav", "sakura3\\se\\maigo11.wav", "sakura3\\se\\maigo12.wav", 0};
int g_maigoChildren[15] = {0};
int D_00676294 = 0; /* (the end of the one before: nothing else refers to it) */
int g_maigoStep = 0;
int g_maigoChances = 0;
char g_maigoText[128] = {0};
int g_maigoRequestText[15] = {0};
int g_maigoChildName[15] = {0};
int D_00676398 = 0; /* (the end of the one before: nothing else refers to it) */
int g_maigoOrder[15] = {0};      /* the order the parents ask in (places 0..8) */
int D_006763D8 = 0; /* (the end of the one before: nothing else refers to it) */
int g_maigoFrameDone = 0;        /* set when the frame's step is done (the procedure's loop ends) */
int D_006763E0 = 0; /* (nothing refers to it by its address) */
int g_maigoTimer = 0;            /* a step's wait, in frames */
int D_006763E8 = 0;              /* (cleared at the start, never read: unclear) */
int g_maigoIndex = 0;            /* the place chosen, and the steps' loop counter */
int D_006763F0 = 0; /* (nothing refers to it by its address) */
int g_maigoTextStep = 0;         /* the request's text: 1 shows it, 62 the child's answer (counts frames) */
int D_006763F8 = 0; /* (nothing refers to it by its address) */
int g_maigoFound = 0;            /* the children found (9: all) */
int D_00676400 = 0; /* (nothing refers to it by its address) */
int g_maigoTime = 0;             /* the frames played (shown by object 1) */
int g_maigoClockOn = 0;          /* g_maigoTime runs */
int g_maigoScore = 0;            /* the time recorded (0x57030 when lost) */
int g_maigoFootsteps = 0;        /* frames to the next footstep sound while Ogami walks (0: none) */

void MaigoShuffle(void);
void MaigoShowChances(void);

/* Shuffles the children (g_maigoChildren), their names (g_maigoChildName: the boys' and the girls' among
   themselves) and the requests' texts. */
void MaigoShuffle(void)
{
  int i;
  int *p;
  int a,b,t,n;
  i=0; p=g_maigoChildName;
  while((int)p<(int)((int*)&D_00676398)) *p++=i++;
  for(n=32;n;--n){
    a=rand()%7;
    b=rand()%7;
    t=g_maigoChildName[a]; g_maigoChildName[a]=g_maigoChildName[b]; g_maigoChildName[b]=t;
  }
  for(n=32;n;--n){
    a=(rand()&7)+7;
    b=(rand()&7)+7;
    t=g_maigoChildName[a]; g_maigoChildName[a]=g_maigoChildName[b]; g_maigoChildName[b]=t;
  }
  i=0; p=g_maigoChildren;
  while((int)p<(int)((int*)&D_00676294)) *p++=i++;
  for(n=64;n;--n){
    a=rand()%15;
    b=rand()%15;
    t=g_maigoChildren[a]; g_maigoChildren[a]=g_maigoChildren[b]; g_maigoChildren[b]=t;
    t=g_maigoOrder[a]; g_maigoOrder[a]=g_maigoOrder[b]; g_maigoOrder[b]=t;
  }
  i=0; p=g_maigoOrder;
  while((int)p<(int)((int*)&D_006763D8)) *p++=i++;
  for(n=64;n;--n){
    a=rand()%9;
    b=rand()%9;
    t=g_maigoOrder[a]; g_maigoOrder[a]=g_maigoOrder[b]; g_maigoOrder[b]=t;
  }
  i=0; p=g_maigoRequestText;
  while((int)p<(int)g_maigoChildName) *p++=i++;
  for(n=64;n;--n){
    a=rand()%15;
    b=rand()%15;
    t=g_maigoRequestText[a]; g_maigoRequestText[a]=g_maigoRequestText[b]; g_maigoRequestText[b]=t;
  }
}

int MgSetFaceObject(...);
/* g_maigoText: request a's text ("\7-chan is lost ..."), the \7 its child's name; shown by object 7. */
void MaigoMakeRequest(int a)
{
    char i = 0;
    int n = g_maigoRequestText[a];
    int b = g_maigoChildren[a];
    char j = 0;
    int v = D_0053F708[n];
    char* s = (char*)Port_MinigameText(g_maigoRequests[n]);   /* PORT: -english, the pieces' English */
    char c;
    g_maigoText[0] = c = *s;
    while (c != 0) {
        if (g_maigoText[j] == 7) {
            char k = 0;
            char* t = (char*)Port_MinigameText(g_maigoNames[g_maigoChildName[b]]);
            g_maigoText[j] = c = *t;
            while (c != 0) {
                k++;
                j++;
                g_maigoText[j] = c = t[k];
            }
        } else {
            j++;
        }
        i++;
        g_maigoText[j] = c = s[i];
    }
    MgSetFaceObject(7, v);
}

/* g_maigoText: child n's answer, with its colour (g_maigoColours) or its name in place of the \7. */
void MaigoMakeAnswer(int n) {
 int id=g_maigoChildren[n];
 int index=g_maigoRequestText[n];
 char a=0;
 char b=0;
 int kind=g_maigoChildColour[id];
 char *p,*q;
 if(kind>=0) {
 p=(char*)Port_MinigameText(g_maigoColourAnswers[index]);   /* PORT: -english, the pieces' English */
 while(g_maigoText[a]=p[b]) {
 if(g_maigoText[a]==7) { char c=0; q=(char*)Port_MinigameText(g_maigoColours[kind]); while(g_maigoText[a]=q[c]) { ++c; ++a; } }
 else ++a;
 ++b;
 }
 char c=0; q=(char*)Port_MinigameText(g_maigoChildLines[id]);
 g_maigoText[a++]=13;
 while(g_maigoText[a]=q[c]) { ++c; ++a; }
 } else {
 p=(char*)Port_MinigameText(g_maigoNameAnswers[index]);
 while(g_maigoText[a]=p[b]) {
 if(g_maigoText[a]==7) { char c=0; q=(char*)Port_MinigameText(g_maigoNames[g_maigoChildName[id]]); while(g_maigoText[a]=q[c]) { ++c; ++a; } }
 else ++a;
 ++b;
 }
 }
}

/* The chances left: up to three icons. */
void MaigoShowChances(void)
{
  
  for (int i = 0; i < 3; i++) {
    if (g_maigoChances > i)
      MgSetObjectWithZ(i + 4, 0x240 - i * 0x20, 0x13c, 0x100, 0x14d - g_maigoChances, 0);
    else
      MgSetObjectAnime(i + 4, 0);
  }
}

/* mg_maigo's procedure: the parents ask (g_maigoRequests), Ogami walks to a child (the menu of g_maigoPlaces) and
   brings it; three wrong ones end the game, all nine found end it too, scored by the time (g_maigoTime). */
int MgMaigoProc(int mode)
{
  int RunMinigameFrontScreen(...);
  int EndMinigame(...);
  int MgCheckKey(...);
  int MgPlayVoiceFile(...);
  int MgIsTextRunning(...);
  int MgSetSoundList(...);
  int MgSetFaceObject(...);
  int MaigoMakeRequest(...);
  int MaigoMakeAnswer(...);
  int MgEndBgm(...);
  int MgIsVoiceOn(...);
  int MgEndVoice(...);
  int MinigameRecordScore(...);
  int r;
  int at;

 switch(RunMinigameFrontScreen(mode)) {
 case 3: EndMinigame();
 case 1: return 1;
 case 2: RunMinigameFrontScreen(2); g_maigoStep = -1; break;
 default: goto entry_default;
 }
 if(0) { entry_default: if(mode == 2) g_maigoStep = -1; }
start_dispatch: g_maigoFrameDone=0;

dispatch:

  switch(g_maigoStep) {
case -1: goto state_neg;
case 0: goto state_0;
case 10000: goto state_10000;
case 10001: goto state_10001;
case 10002: goto state_10002;
case 10003: goto state_10003;
case 10004: goto state_10004;
case 10005: goto state_10005;
case 10006: goto state_10006;
case 10007: goto state_10007;
case 10008: goto state_10008;
case 10009: goto state_10009;
case 10010: goto state_10010;
case 10011: goto state_10011;
case 10012: goto state_10012;
case 10013: goto state_10013;
case 10014: goto state_10014;
case 10015: goto state_10015;
case 10016: goto state_10016;
case 10017: goto state_10017;
case 10018: goto state_10018;
case 10019: goto state_10019;
case 10020: goto state_10020;
case 10021: goto state_10021;
case 10022: goto state_10022;
case 10023: goto state_10023;
case 10024: goto state_10024;
case 10025: goto state_10025;
 default: goto dispatch;
 }

  if (10005 < r) {
    switch(r) {
    case 10006:
state_10006:
      goto step_10006;
    case 10007:
state_10007:
      goto step_10007;
    case 10008:
state_10008:
      r = MgCheckKey(1);
      if (r == 0) goto frame_done;
      g_maigoIndex = MgGetMenuSelection();
      MgCloseMenu();
      MgSetObjectAnime(0x14,0x119);
      g_maigoFootsteps = 1;
      MgMoveObject(0x14,0x200,g_maigoPlaces[g_maigoIndex].y,0x40);
      g_maigoStep = 10009;
    case 10009:
state_10009:
      r = MgIsObjectMoving(0x14);
      if (r == 0) {
        MgMoveObject(0x14,g_maigoPlaces[g_maigoIndex].x + 0x20,
                       g_maigoPlaces[g_maigoIndex].y,0x40);
        g_maigoStep = 10010;
step_10010:
        r = MgIsObjectMoving(0x14);
        if (r == 0) {
          g_maigoFootsteps = 0;
          if (g_maigoChildren[g_maigoIndex] ==
              g_maigoChildren[g_maigoOrder[g_maigoFound]]) {
            g_maigoStep = 10011;
            goto step_changed;
          }
            --g_maigoChances;
            if (g_maigoChildren[g_maigoIndex] != 6) {MgPlaySound("sakura3\\se\\maigo10.wav");} else {MgPlaySound("sakura3\\se\\maigo12.wav");}
      
            r = rand();
            MgPlayVoiceFile(g_maigoVoices[6 + (r >> 4 & 1U)]);
            MgSetObjectAnime(g_maigoPlaces[g_maigoIndex].object,
                           g_maigoPlaces[g_maigoIndex].anime + 2);
            MgSetObjectAnime(0x14,0x11a);
            MgSetObjectFlag(g_maigoIndex + 10,0x40,0);
            g_maigoTimer = 0x3c;
            g_maigoStep = 10012;

state_10012:
step_10012:
    if (g_maigoTimer-- == 0) {
      MgSetObjectFlag(g_maigoIndex + 10,0x40,1);
      MgSetObjectAnime(g_maigoPlaces[g_maigoIndex].object,
                     g_maigoPlaces[g_maigoIndex].anime);
      MgSetObjectAnime(0x14,0x119);
      MgSetObjectFlag(0x14,0x8000,1);
      g_maigoFootsteps = 1;
      MgMoveObject(0x14,0x200,g_maigoPlaces[g_maigoIndex].y,0x40);
      g_maigoStep = 10013;
      goto step_10013;
    }
    goto frame_done;
  
        }
      }
      goto frame_done;
    case 10010:
state_10010:
      goto step_10010;

    case 10011:
state_10011:
      g_maigoFound = g_maigoFound + 1;
      g_maigoPlaces[g_maigoIndex].found = 1;
      if (g_maigoChildren[g_maigoIndex] != 6) {MgPlaySound("sakura3\\se\\maigo09.wav");} else {MgPlaySound("sakura3\\se\\maigo11.wav");}

      r = rand();
      MgPlayVoiceFile(g_maigoVoices[(r >> 4) % 6]);
      MgSetObjectAnime(g_maigoPlaces[g_maigoIndex].object,
                     g_maigoPlaces[g_maigoIndex].anime + 1);
      MgSetObjectAnime(0x14,0x117);
      g_maigoTextStep = 0;
      g_maigoTimer = 0x3c;
      g_maigoStep = 10016;
state_10016:
step_10016:
    if (g_maigoTimer-- != 0) goto frame_done;
    MgSetObjectAnime(g_maigoPlaces[g_maigoIndex].object,
                   g_maigoPlaces[g_maigoIndex].anime + 3);
    MgMoveObject(g_maigoPlaces[g_maigoIndex].object,0x2c0,
                   g_maigoPlaces[g_maigoIndex].y,0x40);
    g_maigoTimer = 0x3c;
    g_maigoStep = 10017;
state_10017:
    if (g_maigoTimer-- != 0) goto frame_done;
    MgSetObjectAnime(0x14,0x119);
    MgSetObjectFlag(0x14,0x8000,1);
    g_maigoFootsteps = 1;
    MgMoveObject(0x14,0x200,g_maigoPlaces[g_maigoIndex].y,0x40);
    g_maigoStep = 10018;
step_10018:
    r = MgIsObjectMoving(0x14);
    if (r != 0) goto frame_done;
    MgMoveObject(0x14,0x240,0xf0,0x40);
    g_maigoStep = 10019;
step_10019:
    r = MgIsObjectMoving(0x14);
    if (r != 0) goto frame_done;
    g_maigoFootsteps = 0;
    if(g_maigoFound != 9) { g_maigoStep=10006; goto step_changed; }
    goto clear_all;

    }
    goto dispatch;
  }
  if (r == 10005) {
state_10005:
    r = MgIsTextRunning();
    if (r == 0) {
      MgSetTextWaitKey(0);
      g_maigoClockOn = 1;
      MgSetObjectFlag(0x14,0x1000,0);
step_10006:
      g_maigoTextStep = 1;
      g_maigoStep = 10007;
step_10007:
      MgSetObjectAnime(0x14,0x113);
      MgSetObjectFlag(0x14,0x8000,0);
      MgOpenMenu(2,10);
      MgSetMenuCursorOffset(0x18,0x10);
      g_maigoIndex = 0;
      do {
        if (g_maigoPlaces[g_maigoIndex].found == 0) {
          MgAddMenuItem(g_maigoIndex,g_maigoPlaces[g_maigoIndex].object);
        }
        ++g_maigoIndex;
      } while (g_maigoIndex < 9);
      g_maigoStep = 10008;
    }
    goto frame_done;
  }
  if (10001 < r) {
    if (r == 10002) goto step_10002;
    if (r == 10003) goto step_10003;
    if (r == 10004) goto step_10004;
    goto dispatch;
  }
  if (r == 10001) {
state_10001:
    r = MgIsTextRunning();
    if (r != 0) goto frame_done;
    MgSetTileMap((int)D_0053E198,0,0x20,0x20,0x14,0xf,0x14,0x2d);
    MgSetTileMapLayers(0x80,0x80);
    MgScrollTileMap(0x10,8);
    g_maigoIndex = 0;
    do {
      if(g_maigoIndex / 3 == 0) MgSetObjectFlag(g_maigoIndex+10,0x40,0); else MgSetObjectFlag(g_maigoIndex+10,0x40,1);
      ++g_maigoIndex;
    } while (g_maigoIndex < 9);
    g_maigoTimer = 0x78;
    g_maigoStep = 10002;
state_10002:
step_10002:
    if (g_maigoTimer-- == 0) {
      MgScrollTileMap(0x10,0x1e8);
      g_maigoIndex = 0;
      do {
        if(g_maigoIndex / 3 == 1) MgSetObjectFlag(g_maigoIndex+10,0x40,0); else MgSetObjectFlag(g_maigoIndex+10,0x40,1);
        ++g_maigoIndex;
      } while (g_maigoIndex < 9);
      g_maigoTimer = 0x78;
      g_maigoStep = 10003;
state_10003:
step_10003:
      if (g_maigoTimer-- != 0) goto frame_done;
      MgScrollTileMap(0x10,0x3c8);
      g_maigoIndex = 0;
      do {
        if(g_maigoIndex / 3 == 2) MgSetObjectFlag(g_maigoIndex+10,0x40,0); else MgSetObjectFlag(g_maigoIndex+10,0x40,1);
        ++g_maigoIndex;
      } while (g_maigoIndex < 9);
      g_maigoTimer = 0x78;
      g_maigoStep = 10004;
state_10004:
step_10004:
      if (g_maigoTimer-- == 0) {
        g_maigoIndex = 0;
        do {
          MgSetObjectFlag(g_maigoIndex + 10,0x40,1);
          ++g_maigoIndex;
        } while (g_maigoIndex < 9);
        MgClearTileMap();
        MgSetObjectAnime(0x14,0x115);
        MgPlayVoiceFile("sakura3\\voice\\2412.wav");
        MgPrintf(g_maigoLines[0]);
        g_maigoStep = 10005;
      }
    }
  }
  else {
    if (r == -1) {
state_neg:
      D_006763E8 = 0;
      MgClearAll();
      MgSetCursorObject(199,0x1ef);
      MgSetSoundList(g_maigoSounds);
      MgOpenTextBox(0x70,0x160,0x100,0x172,0,0);
      MgSetObjectWithZ(8,0x140,0x1b8,0x100,0x159,0x40);
      MgSetTextPrompt(8);
      g_maigoStep = 0;
    }
    else if (r != 0) {
      if (r == 10000) {
state_10000:
        r = MgGetFade();
        if (r < 0x100) {
          MgSetFade(MgGetFade() + 8,0);
        }
        else {
          MgSetTextWaitKey(1);
          MgPlayVoiceFile("sakura3\\voice\\2411.wav");
          MgPrintf(g_maigoLines[1]);
          g_maigoStep = 10001;
        }
        goto frame_done;
      }
      goto dispatch;
    }
state_0:
    MgSetObjectWithZ(3,0,0,0x300,9,0);
    MgSetObjectWithZ(7,0x20,0x160,0x100,0,0);
    MgSetFaceObject(7,0x81);
    g_maigoFound = 0;
    g_maigoClockOn = 0;
    g_maigoTime = 0;
    g_maigoFootsteps = 0;
    g_maigoTextStep = 0;
    g_maigoChances = 3;
    ((int (*)(...))MaigoShuffle)();
    g_maigoIndex = 0;
    do {
      /* (the place's byte offset, worked out first: the game's registers) */
      at = g_maigoIndex * sizeof(MaigoPlace);
      r = g_maigoChildren[g_maigoIndex] * 0x11 + 0x14;
      ((MaigoPlace*)((char*)g_maigoPlaces + at))->found = 0;
      ((MaigoPlace*)((char*)g_maigoPlaces + at))->anime = r;
      MgSetObjectWithZ(((MaigoPlace*)((char*)g_maigoPlaces + at))->object,((MaigoPlace*)((char*)g_maigoPlaces + at))->x - 0x18,
                     ((MaigoPlace*)((char*)g_maigoPlaces + at))->y,0x100,r,0);
      MgSetObjectWithZ(g_maigoPlaces[g_maigoIndex].mark,0x18,0,0x2ff,8,0x2000000);
      MgSetObjectParent(g_maigoPlaces[g_maigoIndex].mark,
                     g_maigoPlaces[g_maigoIndex].object);
      MgSetObjectWithZ(g_maigoIndex + 10,g_maigoPlaces[g_maigoIndex].x + 0x10,
                     g_maigoPlaces[g_maigoIndex].y - 0x30,0x80,
                     g_maigoChildName[g_maigoChildren[g_maigoIndex]] + 0x17c,
                     0x40);
      ++g_maigoIndex;
    } while (g_maigoIndex < 9);
    MgSetObjectWithZ(0x14,0x240,0xf0,0x100,0x114,0x1000);
    MgSetObjectWithZ(0x31,0,0,0x2ff,8,0x2000000);
    MgSetObjectParent(0x31,0x14);
    MgSetObjectWithZ(1,0x160,0x10,0x300,400,0x20000);
    ((int (*)(...))MaigoShowChances)();
    MgPlayBgm("sakura1\\bgm\\kanna.wav");
    MgSetFade(0,0);
    g_maigoStep = 10000;
  }
frame_done:
  g_maigoFrameDone = 1;
frame_end:
  MgSetObjectValue(1,g_maigoTime);
  if (g_maigoClockOn != 0) {
    g_maigoTime = g_maigoTime + 1;
  }
  if ((g_maigoFootsteps != 0) && (g_maigoFootsteps = g_maigoFootsteps - 1, g_maigoFootsteps == 0)) {
    g_maigoFootsteps = 10;
    MgPlaySound("sakura3\\se\\maigo07.wav");
  }
  switch(g_maigoTextStep) {
 case 0: case 999: break;
 case 1: MaigoMakeRequest(g_maigoOrder[g_maigoFound]); MgPrintf(g_maigoText); ++g_maigoTextStep; break;
 case 2: if(!MgIsTextRunning()) ++g_maigoTextStep; break;
 case 62: MaigoMakeAnswer(g_maigoOrder[g_maigoFound]); MgPrintf(g_maigoText); ++g_maigoTextStep;
 default: ++g_maigoTextStep;
 }
 return 1;
high_steps:
  switch(r) {
  case 10013:
state_10013:
step_10013:
    r = MgIsObjectMoving(0x14);
    if (r != 0) goto frame_done;
    MgMoveObject(0x14,0x240,0xf0,0x40);
    g_maigoStep = 10014;
  case 10014:
state_10014:
    r = MgIsObjectMoving(0x14);
    if (r != 0) goto frame_done;
    g_maigoFootsteps = 0;
    ((int (*)(...))MaigoShowChances)();
    g_maigoStep = (g_maigoChances ? -8 : 0) + 10015;
    break;
  case 10015:
state_10015:
    goto game_over;
    if (g_maigoFound == 9) {
clear_all:

      g_maigoClockOn = 0;
      MgSetObjectFlag(0x14,0x8000,0);
      MgSetObjectAnime(0x14,0x119);
      MgMoveObject(0x14,0x140,0xf0,0x40);
      g_maigoStep = 10020;
step_10020:
      r = MgIsObjectMoving(0x14);
      if (r != 0) goto frame_done;
      MgSetObjectAnime(0x14,0x117);
      MgSetObjectFlag(0x14,0x1000,1);
      g_maigoIndex = 0;
      do {
        /* (the place's byte offset, worked out first: the game's registers) */
        at = g_maigoIndex * sizeof(MaigoPlace);
        r = g_maigoLineup[g_maigoChildren[g_maigoIndex]][1];
        MgSetObjectWithZ(((MaigoPlace*)((char*)g_maigoPlaces + at))->object,
                       g_maigoLineup[g_maigoChildren[g_maigoIndex]][0] +
                       0x308 + g_maigoIndex * 0x40,r + 0xf0,
                       0x100 - (r / 8),
                       ((MaigoPlace*)((char*)g_maigoPlaces + at))->anime + 3,0x8000);
        MgMoveObject(g_maigoPlaces[g_maigoIndex].object,
                       g_maigoLineup[g_maigoChildren[g_maigoIndex]][0] +
                       0x128,g_maigoLineup[g_maigoChildren[g_maigoIndex]][1]
                             + 0xf0,0x40);
        ++g_maigoIndex;
      } while (g_maigoIndex < 9);
      g_maigoStep = 10021;
step_10021:
      g_maigoIndex = 0;
      do {
        r = MgIsObjectMoving(g_maigoPlaces[g_maigoIndex].object);
        if (r == 0) {
          MgSetObjectAnime(g_maigoPlaces[g_maigoIndex].object,
                         g_maigoPlaces[g_maigoIndex].anime + 1);
          MgSetObjectFlag(g_maigoPlaces[g_maigoIndex].object,0x1000,1);
          MgSetObjectFlag(g_maigoPlaces[g_maigoIndex].object,0x8000,0);
        }
        ++g_maigoIndex;
      } while (g_maigoIndex < 9);
      r = MgAreObjectsStill();
      if (r == 1) {
        g_maigoStep = 10022;
      }
      else {
        g_maigoTimer = 1;
        g_maigoStep = 10023;
step_10023:
        if (g_maigoTimer-- != 0) goto frame_done;
        g_maigoStep = 10021;
      }
    }
    else {
      g_maigoStep = 10006;
    }
    break;
  case 10018:
state_10018:
    goto step_10018;
  case 10019:
state_10019:
    goto step_10019;
  case 10020:
state_10020:
    goto step_10020;
  case 10021:
state_10021:
    goto step_10021;
  case 10022:
state_10022:
    g_maigoStep = 10015;
    goto game_over;
  case 10023:
state_10023:
    goto step_10023;
  case 10024:
state_10024:
    goto step_10024;
  case 10025:
state_10025:
    if(MgGetFade()>0) { MgSetFade(MgGetFade()-8,0); } else {MgEndBgm();EndMinigame();}
    goto frame_done;
  default:
    goto dispatch;
  }
step_changed:
  r = g_maigoStep;

  if (g_maigoFrameDone != 0) goto frame_end;
  goto dispatch;
game_over:
  g_maigoClockOn = 0;
  g_maigoTextStep = 0;
  MgSetFaceObject(7,0x81);
  g_maigoScore = g_maigoTime;
  if (g_maigoChances == 0) {
    g_maigoScore = 0x57030;
    MgSetObjectAnime(0x14,0x11a);
    MgSetObjectFlag(0x14,0x1000,1);
    MgPrintf(g_maigoLines[7]);
    MgPlayVoiceFile("sakura3\\voice\\2421.wav");
  }
  else {
    if (g_maigoTime <= 0xe10) {
      MgPrintf(g_maigoLines[4]);
      MgPlayVoiceFile("sakura3\\voice\\2418.wav");
    }
    else if (g_maigoTime <= 0x1518) {
      MgPrintf(g_maigoLines[5]);
      MgPlayVoiceFile("sakura3\\voice\\2419.wav");
    }
    else {
      MgPrintf(g_maigoLines[6]);
      MgPlayVoiceFile("sakura3\\voice\\2420.wav");
    }

  }
  g_maigoStep = 10024;
step_10024:
  r = MgIsVoiceOn();
  if ((r == 0) || (r = MgCheckKey(1), r != 0)) {
    MgEndVoice();
    if(g_maigoScore<=0x1518)SetMinigameRegister(2,2);else if(g_maigoScore<=0x1c20)SetMinigameRegister(2,1);else SetMinigameRegister(2,0);
    if (g_maigoScore <= 0xe10) {SetMinigameRegister(9,1);}
    MinigameRecordScore(g_maigoScore);
    MgSetFade(0x100,0);
    g_maigoStep = 10025;
  }
  goto frame_done;
}
