/* 18 functions from 0x00459600 to 0x0045B540: one original object (its .data from 0x5413F4, its .bss from
   0x676AB8, its five initialisers in .CRT$XCU from 0x529078): the cooking minigame ("sakura3\\od\\mg_cook.od",
   CookMinigame): Maria and the captain make borscht in three parts, each scored out of its share of 100 and
   commented on by Maria: cutting the carrot (CookRunPart's part 0: a press brings the knife down; 30 points, less
   for uneven slices and for fewer than 8), the seasoning (the recipe's five amounts, 1 to 3, are drawn at random and
   shown; then asked in a random order: 30 points, 6 off for each wrong answer) and the simmering (part 2: a press
   raises the heat, which falls otherwise, for 900 frames; 40 points for the frames at medium heat). The messages
   (Shift-JIS) are Maria's unless marked. First, MgSetBustupFromString, which another minigame calls. */
#include "common.h"
#include <windows.h>
#include <stdlib.h>

/* Its data, in the order the game has it. */
char* D_005413F4 = "\r\202\250\202\242\202\265\202\242\227\277\227\235\202\360\215\354\202\350\202\334\202\265\202\345\202\244\202\313\201I";   /* Let's make a delicious dish! */
char* D_005413F8 = "\r\202\305\202\315\221\340\222\267\201A\n\202\263\202\301\202\273\202\255\216n\202\337\202\334\202\265\202\345\202\244\201B";   /* Well, Captain, let's begin. */
char* D_005413FC = "\r\215\305\217\211\202\315\201A\215\336\227\277\202\314\227p\210\323\202\305\202\267\201B\n\202\306\202\350\202\240\202\246\202\270\201A\203j\203\223\203W\203\223\202\360\n\220\330\202\301\202\304\211\272\202\263\202\242\201B";   /* First the ingredients: cut the carrot. */
char* D_00541400 = "\r\202\334\202\270\201A\216\204\202\252\202\250\216\350\226{\202\360\214\251\202\271\202\334\202\267\202\313\201B\n\202\346\202\255\214\251\202\304\202\304\211\272\202\263\202\242\201B";   /* I'll show you how first; watch. */
char* D_00541404 = "\r\202\250\216\350\226{\202\360\214\251\202\310\202\255\202\304\202\242\202\242\217\352\215\207\202\315\201A\n\202a\203{\203^\203\223\202\360\211\237\202\265\202\304\211\272\202\263\202\242\201B";   /* If you don't need the example, press the B button. (nothing refers to it by its address) */
char* D_00541408 = "\r\203{\203^\203\223\202\360\211\237\202\267\202\306\201A\225\357\222\232\202\305\n\202\311\202\361\202\266\202\361\202\360\220\330\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202\267\201B";   /* Press the button to cut the carrot with the knife. */
char* D_0054140C = "\r\220\330\202\352\226\332\202\311\202\240\202\355\202\271\202\304\201A\n\202\253\202\352\202\242\202\311\220\330\202\301\202\304\202\255\202\276\202\263\202\242\202\313\201B";   /* Cut neatly along the marks. */
char* D_00541410 = "\r\202\305\202\315\221\340\222\267\201A\202\250\212\350\202\242\202\265\202\334\202\267\201B\n\216\204\202\315\203s\203\215\203V\203L\202\360\215\354\202\350\202\334\202\267\202\251\202\347\201B";   /* Now, Captain, please; I'll make the pirozhki. */
char* D_00541414 = "\r\202\346\201`\202\265\201A\202\266\202\341\202\240\n\202\311\202\361\202\266\202\361\202\360\220\330\202\351\202\306\202\267\202\351\202\251\201I";   /* (Ogami) Right, let's cut this carrot! */
char* D_00541418 = "\r\203j\203\223\203W\203\223\202\315\220\330\202\352\202\275\202\346\202\244\202\305\202\267\202\313\201B\n\202\266\202\341\201A\216\237\202\315\226\241\225t\202\257\202\305\202\267\201B";   /* The carrot is cut. Next, the seasoning. */
char* D_0054141C = "\r\225K\227v\202\310\222\262\226\241\227\277\202\306\225\252\227\312\202\360\n\202\265\202\301\202\251\202\350\202\250\202\332\202\246\202\304\202\255\202\276\202\263\202\242\202\313\201B\n\202\266\202\341\201A\202\242\202\253\202\334\202\267\202\346\201B";   /* Remember the seasonings and their amounts. */
char* D_00541420 = "\r\203g\203}\203g\203y\201[\203X\203g\202\360\221\345\202\263\202\266\007\201A\n\202\240\202\324\202\347\220g\202\360\221\345\202\263\202\266\007\201A\n\203\217\203C\203\223\203r\203l\203K\201[\202\360\221\345\202\263\202\266\007\201c\201c";   /* The recipe, first part: tomato paste, fat, wine vinegar, \a the amounts */
char* D_00541424 = "\r\203P\203`\203\203\203b\203v\202\360\221\345\202\263\202\266\007\201A\n\211\226\202\261\202\265\202\345\202\244\202\360\007\202\323\202\350\201B\n\210\310\217\343\202\305\202\267\201B\202\250\212\350\202\242\202\265\202\334\202\267\202\313\201B";   /* The recipe, second part: ketchup, salt and pepper, \a the amounts */
char* D_00541428 = "\r\202\246\201[\202\301\202\306\201A\n\203g\203}\203g\203y\201[\203X\203g\202\315\201c\201c\n\221\345\202\263\202\266\211\275\202\315\202\242\202\276\202\301\202\275\202\251\202\310\201H";   /* (Ogami) How many spoons of tomato paste? */
char* D_0054142C = "\r\202\246\201[\202\301\202\306\201A\n\202\240\202\324\202\347\220g\202\315\201c\201c\n\221\345\202\263\202\266\211\275\202\315\202\242\202\276\202\301\202\275\202\251\202\310\201H";   /* (Ogami) How many spoons of fat? */
char* D_00541430 = "\r\202\246\201[\202\301\202\306\201A\n\203\217\203C\203\223\203r\203l\203K\201[\202\315\201c\201c\n\221\345\202\263\202\266\211\275\202\315\202\242\202\276\202\301\202\275\202\251\202\310\201H";   /* (Ogami) How many spoons of wine vinegar? */
char* D_00541434 = "\r\202\246\201[\202\301\202\306\201A\n\203g\203}\203g\203P\203`\203\203\203b\203v\202\315\201c\201c\n\221\345\202\263\202\266\211\275\202\315\202\242\202\276\202\301\202\275\202\251\202\310\201H";   /* (Ogami) How many spoons of ketchup? */
char* D_00541438 = "\r\202\246\201[\202\301\202\306\201A\n\211\226\202\261\202\265\202\345\202\244\202\315\201c\201c\n\202\307\202\352\202\255\202\347\202\242\202\276\202\301\202\275\202\251\202\310\201H";   /* (Ogami) How much salt and pepper? */
char* D_0054143C = "\t\r\201u\221\345\202\263\202\266\202P\202\315\202\242\201v\n\201u\221\345\202\263\202\266\202Q\202\315\202\242\201v\n\201u\221\345\202\263\202\266\202R\202\315\202\242\201v";   /* the choices: 1, 2, 3 spoons */
char* D_00541440 = "\t\r\201u\210\352\202\323\202\350\201v\n\201u\223\361\202\323\202\350\201v\n\201u\216O\202\323\202\350\201v";   /* the choices: 1, 2, 3 shakes */
char* D_00541444 = "\r\202\346\201[\202\265\201B\n\202\261\202\352\202\305\226\241\225t\202\257\212\256\227\271\201A\202\306\201B";   /* (Ogami) The seasoning's done. */
char* D_00541448 = "\r\226\241\225t\202\257\202\315\217I\202\355\202\301\202\275\202\346\202\244\202\305\202\267\202\313\201B\n\202\266\202\341\201A\202\242\202\346\202\242\202\346\216\317\215\236\202\335\202\305\202\267\201B";   /* Seasoned. Now the simmering. */
char* D_0054144C = "\r\216\204\202\252\216\350\223`\202\301\202\304\202\340\202\242\202\242\202\361\202\305\202\267\202\257\202\307\201A\n\202\271\202\301\202\251\202\255\202\305\202\267\202\251\202\347\215\305\214\343\202\334\202\305\221\340\222\267\202\311\n\202\342\202\301\202\304\202\340\202\347\202\244\202\261\202\306\202\311\202\265\202\334\202\265\202\345\202\244\201B";   /* I could help, but you'll do it to the end. */
char* D_00541450 = "\r\202\334\202\251\202\271\202\306\202\257\202\301\202\304\201I\n\202\306\202\261\202\353\202\305\201A\216\317\215\236\202\335\202\251\202\275\202\315\n\202\307\202\244\202\267\202\352\202\316\202\242\202\242\202\314\202\251\202\310\201H";   /* (Ogami) Leave it to me! How do I simmer it? */
char* D_00541454 = "\r\211\316\227\315\202\360\203{\203^\203\223\202\305\222\262\220\337\202\265\202\304\n\222\206\211\316\202\251\202\347\213\255\211\316\202\314\212\324\202\305\n\202R\202O\225\252\201A\216\317\215\236\202\361\202\305\211\272\202\263\202\242\201B";   /* Set the heat with the button, medium to high, for 30 minutes. */
char* D_00541458 = "\r\211\316\202\252\216\343\202\267\202\254\202\351\202\306\220\266\216\317\202\246\202\311\202\310\202\351\202\265\n\213\255\202\267\202\254\202\351\202\306\202\261\202\260\202\302\202\253\202\334\202\267\202\251\202\347\n\213C\202\360\202\302\202\257\202\304\211\272\202\263\202\242\202\313\201B";   /* Too low leaves it raw, too high burns it. */
char* D_0054145C = "\r\202\263\202\240\201A\203{\203\213\203V\203`\202\252\202\305\202\253\202\334\202\265\202\275\201B\n\221\340\222\267\201A\202\250\224\346\202\352\202\263\202\334\202\305\202\265\202\275\201B\n\202\263\202\301\202\273\202\255\216\216\220H\202\265\202\304\202\335\202\334\202\265\202\345\202\244\201B";   /* The borscht is ready. Let's taste it. */
char* D_00541460 = "\r\202\311\202\361\202\266\202\361\202\315\n\202\306\202\304\202\340\217\343\216\350\202\311\220\330\202\352\202\304\202\242\202\334\202\267\201B\n\220\\\202\265\225\252\202\310\202\265\202\305\202\267\202\313\201B";   /* carrot: cut very well */
char* D_00541464 = "\r\202\311\202\361\202\266\202\361\202\315\n\202\277\202\345\202\301\202\306\202\323\202\274\202\353\202\242\202\305\202\267\202\313\201B\n\202\334\202\240\201A\202\261\202\361\202\310\202\340\202\314\202\305\202\265\202\345\202\244\201B";   /* carrot: a little uneven */
char* D_00541468 = "\r\202\311\202\361\202\266\202\361\202\314\221\345\202\253\202\263\202\252\n\202\337\202\277\202\341\202\255\202\277\202\341\202\305\202\267\202\313\201B\n\202\261\202\352\202\305\202\315\220H\202\327\202\303\202\347\202\242\202\305\202\267\202\346\201B";   /* carrot: sizes all over the place */
char* D_0054146C = "\r\226\241\225t\202\257\202\315\201A\202\267\202\316\202\347\202\265\202\242\202\305\202\267\201I\n\222\262\226\241\227\277\202\306\215\336\227\277\202\252\201A\220\342\226\255\202\310\n\203n\201[\203\202\203j\201[\202\360\202\251\202\310\202\305\202\304\202\242\202\334\202\267\201I";   /* seasoning: splendid */
char* D_00541470 = "\r\226\241\225t\202\257\202\315\201c\201c\202\334\202\240\202\334\202\240\202\305\202\267\202\313\201B\n\220H\215\336\202\314\202\244\202\334\202\335\202\315\n\202\273\202\261\202\310\202\301\202\304\202\242\202\334\202\271\202\361\202\265\201B";   /* seasoning: so-so */
char* D_00541474 = "\r\226\241\225t\202\257\202\315\201c\201c\202\244\201`\202\361\201B\n\222\262\226\241\227\277\202\252\203G\203S\202\360\216\345\222\243\202\265\202\304\202\242\202\304\n\202\334\202\306\202\334\202\350\202\252\202\240\202\350\202\334\202\271\202\361\202\313\201B";   /* seasoning: the flavours clash */
char* D_00541478 = "\r\216\317\215\236\202\335\202\251\202\260\202\361\202\315\225\266\213\345\202\310\202\265\202\276\202\355\201B\n\202\311\202\361\202\266\202\361\202\252\214\373\202\314\222\206\202\305\203z\203N\203z\203N\202\306\n\202\265\202\304\201c\201c\211\316\202\314\222\312\202\265\202\315\212\256\340\370\202\305\202\267\201I";   /* simmering: perfect */
char* D_0054147C = "\r\216\317\215\236\202\335\202\315\201c\201c\n\202\277\202\345\202\301\202\306\211\316\202\252\213\255\202\267\202\254\202\334\202\265\202\275\202\313\201B\n\216\317\202\255\202\270\202\352\202\304\202\242\202\334\202\267\201B";   /* simmering: the heat was too high */
char* D_00541480 = "\r\216\317\215\236\202\335\202\315\201c\201c\n\202\240\202\347\202\240\202\347\201A\220\266\216\317\202\246\202\305\202\267\202\313\201B\n\202\277\202\345\202\301\202\306\211\316\202\252\216\343\202\267\202\254\202\275\202\346\202\244\202\305\202\267\201B";   /* simmering: underdone, the heat was too low */
char* D_00541484 = "\r\202\263\202\304\201c\201c\n\202\250\227\277\227\235\221S\221\314\202\314\225]\211\277\202\305\202\267\202\252\201c\201c\n\202P\202O\202O\223_\226\236\223_\202\305\214\276\202\246\202\316\201c\201c";   /* And the dish overall, out of 100... */
char* D_00541488 = "\r%d\223_\202\306\202\242\202\244\202\306\202\261\202\353\202\305\202\267\202\313\201B";   /* "%d points." */
char* D_0054148C = "\r\202\250\202\251\202\260\202\305\202\267\202\316\202\347\202\265\202\242\203{\203\213\203V\203`\202\252\n\202\305\202\253\202\334\202\265\202\275\201B\n\221\340\222\267\201A\202\240\202\350\202\252\202\306\202\244\202\262\202\264\202\242\202\334\202\267\201I";   /* the result: a splendid borscht, thank you */
char* D_00541490 = "\r\217\255\202\265\203c\203\201\202\252\212\303\202\251\202\301\202\275\202\346\202\244\202\305\202\267\202\313\201B\n\216c\224O\201I";   /* the result: not quite, a pity */
char* D_00541494 = "\r\202\240\202\240\201c\201c\n\202\307\202\244\202\265\202\304\202\261\202\361\202\310\202\261\202\306\202\311\n\202\310\202\301\202\304\202\265\202\334\202\301\202\275\202\361\202\305\202\265\202\345\202\244\201c\201c";   /* the result: how did this happen... */
/* The patterns of the face by the message window (sprite 23) that the messages are shown with (unclear which). */
int D_00541498 = 1;
int D_0054149C = 2;
int D_005414A0[3] = {3, 5, 7};
int D_005414AC = 100;
int D_005414B0 = 101;
int D_005414B4 = 102;
int D_005414B8 = 104;
int D_005414BC = 106;
/* the sound effects loaded (MgSetSoundList) */
char* g_cookSounds[7] = {"sakura3\\se\\system00.wav", "sakura3\\se\\system01.wav", "sakura3\\se\\system02.wav", "sakura3\\se\\system03.wav", "sakura3\\se\\cook07.wav", "sakura3\\se\\cook08.wav", 0};

char g_cookRecipe2[256] = {0};    /* D_00541424 with its amounts filled in */
char g_cookRecipe1[252] = {0};    /* D_00541420 with its amounts filled in */
int D_00676CB4 = 0;
int g_cookQuestionOrder[6] = {0};       /* the order the seasoning's amounts are asked in (a shuffle of 0-4) */
int g_cookPart = 0;
int g_cookCutCount = 0;
int g_cookWait = 0;
int D_00676CDC = 0;
int g_cookSimmerTimer = 0;
int g_cookSimmerScore = 0;
int g_cookPressed = 0;
int D_00676CEC = 0;        /* (nothing refers to it by its address) */
int g_cookKnifeX = 0;
int g_cookKnifeY = 0;
int g_cookAmounts[5] = {0};       /* the seasoning's five amounts (1-3) */
int g_cookCutScore = 0;
int g_cookTotal = 0;
int D_00676D14 = 0;        /* (nothing refers to it by its address) */
int g_cookCuts[160] = {0};     /* the knife's positions at each cut (g_cookCutCount of them) */
char* D_00676F98 = 0;
int g_cookHighFrames = 0;
int g_cookLowFrames = 0;
int g_cookHeatSpeed = 0;
int g_cookHeat = 0;
int g_cookKnifeState = 0;
int g_cookState = 0;
int D_00676FB4 = 0;
int g_cookMediumFrames = 0;
int D_00676FBC = 0;
int g_cookFrameDone = 0;
char* D_00676FC4 = 0;
int D_00676FC8 = 0;
int D_00676FCC = 0;        /* (nothing refers to it by its address) */
int D_00676FD0 = 0;
int g_cookSeasonScore = 0;
int D_00676FD8 = 0;        /* (nothing refers to it by its address) */
char* g_cookQuestions[5] = {0};     /* the questions, filled in by the initialisers below */
char* g_cookCarrotComments[3] = {0};     /* Maria's comments on the carrot (good, fair, bad) */
char* g_cookSeasonComments[3] = {0};     /* on the seasoning */
char* g_cookSimmerComments[3] = {0};     /* on the simmering (perfect, too high, too low) */
char* g_cookResultComments[3] = {0};     /* on the result */
int D_00677020 = 0;        /* (nothing refers to it by its address) */

/* The runtime calls func_00459690 ... func_004597A0 at startup: each fills one of the five tables above from the
   messages (a global initialised from other globals). The compiler makes such a function pair and its entry in the
   initialisers' list itself, naming them $E1... as in every file (functions.json's "names" can't give two files' $E1
   different addresses), so the functions are written out and their entries too. */
void func_00459690(void);
void func_004596E0(void);
void func_00459720(void);
void func_00459760(void);
void func_004597A0(void);
#pragma data_seg(".CRT$XCU")
void (*D_00529078)() = func_00459690;
void (*D_0052907C)() = func_004596E0;
void (*D_00529080)() = func_00459720;
void (*D_00529084)() = func_00459760;
void (*D_00529088)() = func_004597A0;
#pragma data_seg()

int MgSetObjectWithZ(int,int,int,int,int,int);
char* MgGetString(int);
int MgSetBustupObject(int,char*,int);

/* Shows message a + 100 (MgGetString's: "text,number") on sprite 55; called by text_00453680's minigame. */
int MgSetBustupFromString(int a) {
char buf[256]; int n=0;
MgSetObjectWithZ(55,0,0,128,1,0);
char* p=buf;
((char* (__stdcall *)(char*,const char*))lstrcpy)(buf,MgGetString(a+100));
while(*p && *p!=',') ++p;
if(*p==',') n=atoi(p+1);
*p=0;
MgSetBustupObject(55,buf,n);
return 1;
}

/* The five initialisers: each fills one table of messages. */
void func_00459690(void) {
    int func_004596A0(...);
    func_004596A0();
}

void func_004596A0(void) {
    g_cookQuestions[0] = D_00541428;
    g_cookQuestions[1] = D_0054142C;
    g_cookQuestions[2] = D_00541430;
    g_cookQuestions[3] = D_00541434;
    g_cookQuestions[4] = D_00541438;
}

void func_004596E0(void);
void func_004596E0(void) {
    int func_004596F0(...);
    func_004596F0();
}

void func_004596F0(void) {
    g_cookCarrotComments[0] = D_00541460;
    g_cookCarrotComments[1] = D_00541464;
    g_cookCarrotComments[2] = D_00541468;
}

void func_00459720(void);
void func_00459720(void) {
    int func_00459730(...);
    func_00459730();
}

void func_00459730(void) {
    g_cookSeasonComments[0] = D_0054146C;
    g_cookSeasonComments[1] = D_00541470;
    g_cookSeasonComments[2] = D_00541474;
}

void func_00459760(void);
void func_00459760(void) {
    int func_00459770(...);
    func_00459770();
}

void func_00459770(void) {
    g_cookSimmerComments[0] = D_00541478;
    g_cookSimmerComments[1] = D_0054147C;
    g_cookSimmerComments[2] = D_00541480;
}

void func_004597A0(void);
void func_004597A0(void) {
    int func_004597B0(...);
    func_004597B0();
}

void func_004597B0(void) {
    g_cookResultComments[0] = D_0054148C;
    g_cookResultComments[1] = D_00541490;
    g_cookResultComments[2] = D_00541494;
}



int RunMinigameFrontScreen(...),EndMinigame(...),MgIsTextRunning(...),MgPrintf(...),MgOpenMenu(...),MgAddMenuItem(...),MgRunObjectScript(...),MgIsObjectScriptRunning(...),MgSetFaceObject(...),MgPlayVoiceFile(...),MgCheckKey(...),MgSetTextWaitKey(...),MgClearText(...),MgAreObjectsStill(...),MgSetObjectWithZ(...),MgPlaySound(...),MgIsObjectAnimating(...),MgTakeKey(...),MgGetFade(...),MgSetFade(...),MgClearAll(...),MgSetCursorObject(...),MgSetSoundList(...),MgSetClearScreen(...),MgOpenTextBox(...),MgSetTextPrompt(...),MgSetHitBox(...),MgSetObjectParent(...),MgPlayBgm(...),MgGetMenuSelection(...),MgCloseMenu(...),SetMinigameRegister(...),MinigameRecordScore(...),MgEndBgm(...),MgSetObjectAnime(...);
int MgIsVoiceOn(...),MgEndVoice(...);
void CookPressButton(void); void CookStartPart(int); void CookEndPart(void); void CookRunPart();
/* The cooking minigame's frame, after the common start (CookMinigame). g_cookState is its state: 0x2710 fades in,
   0x2711-0x2724 the carrot (Maria's example, then the player's turn after a count of three), 0x2725 scores it and
   makes the recipe, 0x2726-0x2734 the seasoning, 0x2735-0x2742 the simmering, 0x2743-0x274E the scores, 0x274F fades
   out. g_cookFrameDone is set when the frame is done; g_cookWait counts the waits down. */
static __forceinline int body_004597E0(void)
{
  int r;
  int i;
  g_cookFrameDone = 0;

next_state:
  switch (g_cookState) {
  case -1: 
        D_00676FC8 = 0;
        MgClearAll();
        MgSetCursorObject(199,0x1ef);
        MgSetSoundList(g_cookSounds);
        MgSetClearScreen(1);
        MgOpenTextBox(0x70,0x160,0x80,0xc,0,0);
        MgSetTextWaitKey(1);
        MgSetObjectWithZ(1,0x140,0x1b8,0x80,0x136,0x40);
        MgSetTextPrompt(1);
        g_cookPart = 0;
        D_00676FD0 = 0;
        g_cookState = 0;
  case 0:       MgSetHitBox(0xf,0x20,0x10,0x300,0,0);
      MgSetObjectWithZ(0x16,0,0,0x300,10,0);
      MgSetObjectParent(0xd,0xf);
      MgSetObjectParent(0xe,0xf);
      MgSetObjectParent(0xc,0xf);
      MgSetObjectParent(0xb,0xf);
      MgSetObjectParent(10,0xf);
      MgRunObjectScript(0xd,0);
      MgRunObjectScript(0xe,100);
      MgRunObjectScript(0xc,200);
      MgRunObjectScript(0xb,0xc9);
      MgSetHitBox(0x12,0x70,0x160,0x81,0x1e0,0x20);
      MgSetHitBox(0x13,0x70,0x180,0x81,0x1e0,0x20);
      MgSetHitBox(0x14,0x70,0x1a0,0x81,0x1e0,0x20);
      MgSetObjectWithZ(0x17,0x20,0x160,0x80,0,0);
      MgSetFaceObject(0x17,D_005414AC);
      MgPlayBgm("sakura1\\bgm\\maria.wav");
      MgSetFade(0,0);
      g_cookState = 10000;
      goto frame_done;
  case 0x2710: 
        r = MgGetFade();
        if (r < 0x100) {
          MgSetFade(MgGetFade() + 8, 0);
          goto frame_done;
        }
        else {
          MgSetFaceObject(0x17,D_005414B4);
          MgPlayVoiceFile("sakura3\\voice\\2331.wav");
          MgPrintf(D_005413F4);
          g_cookState = 0x2711;
        }
        goto frame_done;
  case 0x2711: 
          r = MgIsTextRunning();
          if (r == 0) {
            MgRunObjectScript(0xd,1);
            MgRunObjectScript(0xe,0x65);
            MgSetFaceObject(0x17,D_005414AC);
            MgPrintf(D_005413F8);
            g_cookState = 0x2712;
          }
          goto frame_done;
  case 0x2712:
    if (MgIsTextRunning() != 0) goto frame_done;
    MgPlayVoiceFile("sakura3\\voice\\2332.wav");
    g_cookState = 0x2713;
  case 0x2713:   r = MgIsVoiceOn();
  if ((r == 0) || (r = MgCheckKey(1), r != 0)) {
    MgEndVoice();
    MgPrintf(D_005413FC);
    g_cookState = 0x2714;
  }
  goto frame_done;
  case 0x2714: 
      r = MgIsTextRunning();
      if (r == 0) {
        MgPrintf(D_00541400);
        g_cookState = 0x2715;
      }
      goto frame_done;
  case 0x2715: 
      r = MgIsTextRunning();
      if (r == 0) {
        CookStartPart(0);
        g_cookState = 0x2716;
        goto LAB_000027c0;
      }
      goto frame_done;
  case 0x2716: 
LAB_000027c0:
    r = MgAreObjectsStill();
    if (r != 0) {
      D_00676FD0 = 2;
      MgPrintf(D_00541408);
      g_cookState = 0x2717;
    }
    goto frame_done;
    case 0x2717:
      r = MgIsTextRunning();
      if (r == 0) {
        MgPrintf(D_0054140C);
        g_cookState = 0x2718;
      }
      goto frame_done;
    case 0x2718:
      r = MgIsTextRunning();
      if (r == 0) {
        CookEndPart();
        MgPrintf(D_00541410);
        g_cookState = 0x2719;
      }
      goto frame_done;
    case 0x2719:
      r = MgIsTextRunning();
      if (r != 0) goto frame_done;
      MgRunObjectScript(0xd,2);
      MgRunObjectScript(0xe,0x66);
      g_cookState = 0x271a;
    case 0x271a:
      r = MgIsObjectScriptRunning(0xe);
      if (r == 0) {
        MgRunObjectScript(0xd,3);
        MgRunObjectScript(0xe,0x67);
        MgSetFaceObject(0x17,D_0054149C);
        MgPrintf(D_00541414);
        g_cookState = 0x271b;
      }
      goto frame_done;
  case 0x271b:
    if(MgIsTextRunning()!=0) goto frame_done;
    CookStartPart(0);
    g_cookState=0x271c;
  case 0x271c:
    if(MgAreObjectsStill()==0) goto frame_done;
    MgSetObjectWithZ(0x10,0x30,0x30,0x80,300,0x40000);
    MgPlaySound("sakura3\\se\\system00.wav");
    g_cookWait=60;
    g_cookState=0x271d;
  case 0x271d:
    if(g_cookWait-- !=0) goto frame_done;
    MgPlaySound("sakura3\\se\\system00.wav");
    g_cookWait=60;
    g_cookState=0x271e;
  case 0x271e:
    if(g_cookWait-- !=0) goto frame_done;
    MgPlaySound("sakura3\\se\\system00.wav");
    g_cookWait=60;
    g_cookState=0x271f;
  case 0x271f:
    if(g_cookWait-- !=0) goto frame_done;
    MgPlaySound("sakura3\\se\\system01.wav");
    g_cookState=0x2720;
  case 0x2720:
    if(MgIsObjectAnimating(0x10)!=0) goto frame_done;
    D_00676FD0=1;
    g_cookState=0x2721;
    goto do2721;
  case 0x2721:
    if(D_00676FD0!=1) {
      g_cookState=0x2722; goto run_on;
    }
do2721:
    if(MgTakeKey(1)) CookPressButton();
    g_cookWait=1;
    g_cookState=0x2723;
  case 0x2723:
    if(g_cookWait-- !=0) goto frame_done;
    g_cookState=0x2721; goto run_on;
    case 0x2722:
      MgRunObjectScript(0xd,4);
      MgRunObjectScript(0xe,0x68);
      g_cookState = 0x2724;
    case 0x2724:
      r = MgIsObjectScriptRunning(0xe);
      if (r == 0) {
        MgSetFaceObject(0x17,D_005414AC);
        MgPrintf(D_00541418);
        g_cookState = 0x2725;
      }
      goto frame_done;
    case 0x2725:
      r = MgIsTextRunning();
      if (r != 0) goto frame_done;
      g_cookCutScore=30;
      for(i=1; i<g_cookCutCount; ++i) {
        D_00676CDC=abs(g_cookCuts[i]-g_cookCuts[i-1]-16)*2;
        if(D_00676CDC>=10) g_cookCutScore-=5;
        else if(D_00676CDC>=8) g_cookCutScore-=4;
        else if(D_00676CDC>=6) g_cookCutScore-=3;
        else if(D_00676CDC>=4) g_cookCutScore-=2;
        else if(D_00676CDC>=3) g_cookCutScore--;
      }
      if(i<8) g_cookCutScore+=(i*5-40)*2;
      if (g_cookCutScore < 0) {
        g_cookCutScore = 0;
      }
      g_cookSeasonScore=30;
      for(D_00676FB4=0;D_00676FB4<5;D_00676FB4++) {
        g_cookAmounts[D_00676FB4]=rand()%3+1;
        g_cookQuestionOrder[D_00676FB4]=D_00676FB4;
      }
      for(D_00676FB4=0;D_00676FB4<5;D_00676FB4++) {
        D_00676CDC=rand()%5;
        D_00676FBC=g_cookQuestionOrder[D_00676FB4];
        g_cookQuestionOrder[D_00676FB4]=g_cookQuestionOrder[D_00676CDC];
        g_cookQuestionOrder[D_00676CDC]=D_00676FBC;
      }
      D_00676FB4=0;
      D_00676FC4=D_00541420;
      D_00676F98=g_cookRecipe1;
      while(*D_00676FC4) {
        if(*D_00676FC4=='\a') {
          *D_00676F98++ = g_cookAmounts[D_00676FB4++]+'0';
          ++D_00676FC4;
          continue;
        }
        *D_00676F98++ = *D_00676FC4;
        ++D_00676FC4;
      }
      *D_00676F98=0;
      D_00676FC4=D_00541424;
      D_00676F98=g_cookRecipe2;
      while(*D_00676FC4) {
        if(*D_00676FC4=='\a') {
          *D_00676F98++ = g_cookAmounts[D_00676FB4++]+'0';
          ++D_00676FC4;
          continue;
        }
        *D_00676F98++ = *D_00676FC4;
        ++D_00676FC4;
      }
      *D_00676F98=0;
      MgPlayVoiceFile("sakura3\\voice\\2333.wav");
      g_cookState = 0x2726;
    case 0x2726:
      r = MgIsVoiceOn();
      if ((r == 0) || (r = MgCheckKey(1), r != 0)) {
        MgEndVoice();
        MgPrintf(D_0054141C);
        g_cookState = 0x2727;
      }
      goto frame_done;
    case 0x2727:
      r = MgIsTextRunning();
      if (r == 0) {
        MgSetTextWaitKey(0);
        MgPrintf(g_cookRecipe1);
        g_cookState = 0x2728;
        goto _L0045A3D1;
      }
      goto frame_done;
    case 0x2728:
_L0045A3D1:
      r = MgIsTextRunning();
      if (r == 0) {
        g_cookWait = 0x3c;
        g_cookState = 0x2729;
_L0045A3ED:
        if (g_cookWait-- == 0) {
          MgPrintf(g_cookRecipe2);
          g_cookState = 0x272a;
_L0045A415:
          r = MgIsTextRunning();
          if (r == 0) {
            g_cookWait = 0x3c;
            g_cookState = 0x272b;
_L0045A431:
            if (g_cookWait-- == 0) {
              MgClearText();
              MgSetTextWaitKey(1);
              MgRunObjectScript(0xd,5);
              MgRunObjectScript(0xe,0x69);
              g_cookState = 0x272c;
_L0045A46D:
              r = MgIsObjectScriptRunning(0xe);
              if (r == 0) {
                CookStartPart(1);
                MgSetFaceObject(0x17,D_00541498);
                D_00676FB4 = 0;
                g_cookState = 0x272d;
LAB_00002cca:
                MgPrintf(g_cookQuestions[g_cookQuestionOrder[D_00676FB4]]);
                g_cookState = 0x272f;
              }
            }
          }
        }
      }
      goto frame_done;
    case 0x2729:
      goto _L0045A3ED;
    case 0x272a:
      goto _L0045A415;
    case 0x272b:
      goto _L0045A431;
    case 0x272c:
      goto _L0045A46D;
    case 0x272d:
      if (D_00676FB4 < 5) goto LAB_00002cca;
      g_cookState = 0x272e;
      r = 0x272e;
      goto run_on;
    case 0x272e:
      CookEndPart();
      MgSetFaceObject(0x17,D_005414A0[0]);
      MgPrintf(D_00541444);
      g_cookState = 0x2733;
      goto frame_done;
  case 0x272f: 
      r = MgIsTextRunning();
      if (r == 0) {
        if (g_cookQuestionOrder[D_00676FB4] == 4)
          MgPrintf(D_00541440);
        else
          MgPrintf(D_0054143C);
        MgOpenMenu(0x15,0xe);
        D_00676CDC = 0;
        do {
          MgAddMenuItem(D_00676CDC,D_00676CDC + 0x12);
          D_00676CDC = D_00676CDC + 1;
        } while (D_00676CDC < 3);
        g_cookState = 0x2730;
      }
      goto frame_done;
  case 0x2730:
    r = MgCheckKey(1);
    if (r == 0) goto frame_done;
    MgPlaySound("sakura3\\se\\system01.wav");
    D_00676CDC = MgGetMenuSelection();
    MgCloseMenu();
    if (g_cookAmounts[g_cookQuestionOrder[D_00676FB4]] != D_00676CDC + 1)
    {
      g_cookSeasonScore = g_cookSeasonScore + -6;
    }
    if (g_cookQuestionOrder[D_00676FB4] == 4)
      MgRunObjectScript(0x65,D_00676CDC+0xd3);
    else MgRunObjectScript(0x65,D_00676CDC+0xd6);
    if (D_00676FB4 == 2) {
      MgRunObjectScript(0xd,6);
      MgRunObjectScript(0xe,0x6a);
      g_cookState = 0x2731;
      goto _L00459B2C;
    }
    goto next2732;
  case 0x2731:
_L00459B2C:
    r = MgIsObjectScriptRunning(0xe);
    if (r != 0) goto frame_done;
    MgRunObjectScript(10,0xca);
    goto next2732;
  case 0x2732:
    goto _L00459B57;
  case 0x2733:
    goto _L0045A57A;
  case 0x2734:
    goto _L0045A5AE;
  case 0x2735:
    r = MgIsTextRunning();
    if (r != 0) goto frame_done;
    MgPlayVoiceFile("sakura3\\voice\\2334.wav");
    g_cookState = 0x2736;
  case 0x2736:
    r = MgIsVoiceOn();
    if ((r == 0) || (r = MgCheckKey(1), r != 0)) {
      MgEndVoice();
      MgPrintf(D_0054144C);
      g_cookState = 0x2737;
    }
    goto frame_done;
  case 0x2737:
    r = MgIsTextRunning();
    if (r == 0) {
      MgSetFaceObject(0x17,D_00541498);
      MgPrintf(D_00541450);
      g_cookState = 0x2738;
    }
    goto frame_done;
  case 0x2738:
    r = MgIsTextRunning();
    if (r != 0) goto frame_done;
    CookStartPart(2);
    g_cookState = 0x2739;
  case 0x2739:
    r = MgAreObjectsStill();
    if (r != 0) {
      D_00676FD0 = 2;
      MgSetFaceObject(0x17,D_005414AC);
      MgPrintf(D_00541454);
      g_cookState = 0x273a;
    }
    goto frame_done;
  case 0x273a:
    r = MgIsTextRunning();
    if (r == 0) {
      MgPrintf(D_00541458);
      g_cookState = 0x273b;
    }
    goto frame_done;
  case 0x273b:
    r = MgIsTextRunning();
    if (r != 0) goto frame_done;
    MgSetObjectWithZ(0x10,0x30,0x30,0x80,300,0x40000);
    MgPlaySound("sakura3\\se\\system00.wav");
    g_cookWait = 0x3c;
    g_cookState = 0x273c;
  case 0x273c:
    if (g_cookWait-- != 0) goto frame_done;
    MgPlaySound("sakura3\\se\\system00.wav");
    g_cookWait = 0x3c;
    g_cookState = 0x273d;
  case 0x273d:
    if (g_cookWait-- != 0) goto frame_done;
    MgPlaySound("sakura3\\se\\system00.wav");
    g_cookWait = 0x3c;
    g_cookState = 0x273e;
  case 0x273e:
    if (g_cookWait-- != 0) goto frame_done;
    MgPlaySound("sakura3\\se\\system01.wav");
    g_cookState = 0x273f;
  case 0x273f:
    r = MgIsObjectAnimating(0x10);
    if (r != 0) goto frame_done;
    D_00676FD0 = 1;
    g_cookState = 0x2740;
    goto LAB_00002490;
  case 0x2740:
    if (D_00676FD0 != 1) {
      g_cookState = 0x2741;
      r = 0x2741;
      goto next_state;
    }
LAB_00002490:
    r = MgTakeKey(0x10000);
    if (r != 0) {
      CookPressButton();
    }
    g_cookWait = 1;
    g_cookState = 0x2742;
_L00459C91:
    if (g_cookWait-- != 0) goto frame_done;
    g_cookState = 0x2740;
    goto run_on;
  case 0x2741:
    MgPrintf(D_0054145C);
    g_cookState = 0x2743;
    goto frame_done;
  case 0x2742:
    goto _L00459C91;
  case 0x2743:
    r = MgIsTextRunning();
    if (r != 0) goto frame_done;
    g_cookSimmerScore = (g_cookMediumFrames * 0x28) / 900;
    g_cookTotal = g_cookSimmerScore + g_cookSeasonScore + g_cookCutScore;
    MgRunObjectScript(10,0xcb);
    if (g_cookTotal > 60) {
      MgRunObjectScript(0xd,8); MgRunObjectScript(0xe,0x6c);
    } else {
      MgRunObjectScript(0xd,9); MgRunObjectScript(0xe,0x6d);
    }
    g_cookWait = 0x96;
    g_cookState = 0x2744;
  case 0x2744:
    if (g_cookWait-- == 0) {
      if(g_cookTotal >= 80) MgPlayVoiceFile("sakura3\\voice\\2335.wav");
      else if(g_cookTotal >= 60) MgPlayVoiceFile("sakura3\\voice\\2336.wav");
      else if(g_cookTotal >= 40) MgPlayVoiceFile("sakura3\\voice\\2337.wav");
      else MgPlayVoiceFile("sakura3\\voice\\2338.wav");
      g_cookState = 0x2745;
    }
    goto frame_done;
  case 0x2745: {
    int done=1;
    if (!MgCheckKey(done)) {
      g_cookFrameDone=done;CookRunPart();return done;
    }
      if (g_cookCutScore >= 20) { D_00676FB4=0; MgSetFaceObject(0x17,D_005414B4); } else { D_00676FB4=2; MgSetFaceObject(0x17,D_005414BC); }
      MgRunObjectScript(0xd,D_00676FB4 + 0xb);
      MgRunObjectScript(0xe,D_00676FB4 + 0x6f);
      MgPrintf(g_cookCarrotComments[D_00676FB4]);
      g_cookState = 0x2746;
      g_cookFrameDone=done;CookRunPart();return 1;
    }
  case 0x2746:
    r = MgIsTextRunning();
    if (r == 0) {
      MgPrintf(D_00541488,(g_cookCutScore * 100) / 0x1e);
      g_cookState = 0x2747;
    }
    goto frame_done;
  case 0x2747:
    r = MgIsTextRunning();
    if (r == 0) {
      if (g_cookSeasonScore >= 20) { D_00676FB4=0; MgSetFaceObject(0x17,D_005414B4); } else { D_00676FB4=2; MgSetFaceObject(0x17,D_005414BC); }
      MgRunObjectScript(0xd,D_00676FB4 + 0xb);
      MgRunObjectScript(0xe,D_00676FB4 + 0x6f);
      MgPrintf(g_cookSeasonComments[D_00676FB4]);
      g_cookState = 0x2748;
    }
    goto frame_done;
  case 0x2748:
    r = MgIsTextRunning();
    if (r == 0) {
      MgPrintf(D_00541488,(g_cookSeasonScore * 100) / 0x1e);
      g_cookState = 0x2749;
    }
    goto frame_done;
  case 0x2749:
    r = MgIsTextRunning();
    if (r == 0) {
      if(g_cookSimmerScore>=25) { D_00676FB4=0; D_00676CDC=0; }
      else if(g_cookHighFrames>g_cookLowFrames) { D_00676FB4=1; D_00676CDC=2; }
      else { D_00676CDC=D_00676FB4=2; }
      if(D_00676FB4==0) MgSetFaceObject(0x17,D_005414B4); else MgSetFaceObject(0x17,D_005414BC);
      MgRunObjectScript(0xd,D_00676CDC + 0xb);
      MgRunObjectScript(0xe,D_00676CDC + 0x6f);
      MgPrintf(g_cookSimmerComments[D_00676FB4]);
      g_cookState = 0x274a;
    }
    goto frame_done;
  case 0x274a:
    r = MgIsTextRunning();
    if (r == 0) {
      MgPrintf(D_00541488,(g_cookSimmerScore * 100) / 0x28);
      g_cookState = 0x274b;
    }
    goto frame_done;
  case 0x274b:
    r = MgIsTextRunning();
    if (r == 0) {
      if(g_cookTotal>70) D_00676FB4=0;
      else D_00676FB4=(g_cookTotal<=40)+1;
      MgRunObjectScript(0xd,10);
      MgRunObjectScript(0xe,0x6e);
      MgSetFaceObject(0x17,D_005414B0);
      MgPrintf(D_00541484);
      g_cookState = 0x274c;
    }
    goto frame_done;
  case 0x274c:
    r = MgIsTextRunning();
    if (r == 0) {
      if(D_00676FB4==0) MgSetFaceObject(0x17,D_005414B4);
      else if(D_00676FB4==1) MgSetFaceObject(0x17,D_005414AC);
      else MgSetFaceObject(0x17,D_005414B8);
      MgRunObjectScript(0xd,D_00676FB4 + 0xb);
      MgRunObjectScript(0xe,D_00676FB4 + 0x6f);
      MgPrintf(D_00541488,g_cookTotal);
      g_cookState = 0x274d;
    }
    goto frame_done;
  case 0x274d:
    r = MgIsTextRunning();
    if (r == 0) {
      MgPrintf(g_cookResultComments[D_00676FB4]);
      g_cookState = 0x274e;
    }
    goto frame_done;
  case 0x274e:
    r = MgIsTextRunning();
    if (r == 0) {
      if(g_cookTotal>=80) SetMinigameRegister(2,2);
      else if(g_cookTotal>=60) SetMinigameRegister(2,1);
      else SetMinigameRegister(2,0);
      if (g_cookTotal >= 90) {
        SetMinigameRegister(9,1);
      }
      MinigameRecordScore(g_cookTotal);
      MgSetFade(0x100,0);
      g_cookState = 0x274f;
    }
    goto frame_done;
  case 0x274f:
    r = MgGetFade();
    if (r > 0) {
      MgSetFade(MgGetFade() - 8, 0);
    } else {
      MgEndBgm(); EndMinigame();
    }
    goto frame_done;
  default:
    goto next_state;
  }
next2732:
  g_cookState = 0x2732;
_L00459B57:
  r = MgIsObjectScriptRunning(0x65);
  if (r != 0) goto frame_done;
  D_00676FB4 = D_00676FB4 + 1;
  g_cookState = 0x272d;
run_on:
  r = g_cookState;
  i = g_cookWait;
  if (g_cookFrameDone != 0) goto frame_done_set;
  goto next_state;
_L0045A57A:
  r = MgIsTextRunning();
  if (r == 0) {
    MgSetObjectAnime(10,0);
    MgRunObjectScript(0xd,7);
    MgRunObjectScript(0xe,0x6b);
    g_cookState = 0x2734;
_L0045A5AE:
    r = MgIsObjectScriptRunning(0xe);
    if (r == 0) {
      MgRunObjectScript(0xd,1);
      MgRunObjectScript(0xe,0x65);
      MgSetFaceObject(0x17,D_005414AC);
      MgPrintf(D_00541448);
      g_cookState = 0x2735;
    }
  }
frame_done:
  g_cookFrameDone = 1;
frame_done_set:
  CookRunPart();
  return 1;
}
/* The cooking minigame's frame (mode 2: start it). */
int CookMinigame(int mode)
{
  switch (RunMinigameFrontScreen(mode)) {
  case 3: EndMinigame();
  case 1: return 1;
  case 2: RunMinigameFrontScreen(2); g_cookState = -1; break;
  default: goto entry_default;
  }
  if(0) { entry_default: if(mode == 2) g_cookState = -1; }
  return body_004597E0();
}


/* The button was pressed this frame. */
void CookPressButton();
void CookPressButton(void) {
    g_cookPressed = 1;
}

/* Sets one of the three parts up (0 the carrot, 1 the seasoning, 2 the simmering) in the window (sprite 100). */
void CookStartPart(int mode)
{
    int MgSetObjectAnime(...);
    int MgSetHitBox(...);
    int MgMoveObject(...);
    int MgSetObjectFlag(...);
    int MgSetObjectWithZ(...);
    int MgSetObjectParent(...);
    int MgSetObjectClip(...);
    int MgSetObjectSurface(...);
    int MgRunObjectScript(...);
    int i;

    for(i=0;i<20;i++)MgSetObjectAnime(i+100,0);
    g_cookPart=mode;
    D_00676FD0=0;
    MgSetHitBox(100,0xa0,0xfffffef0,0x100,0,0);
    MgMoveObject(100,0xa0,0x30,0x100);
    MgSetObjectFlag(100,0x100000,1);
    switch(g_cookPart){
    case 2:
        MgSetObjectWithZ(0x77,-4,-4,0x80,0x33,0);
        MgSetObjectParent(0x77,100);
        MgSetObjectWithZ(0x66,0,8,0x80,0x7d,0x1000);
        MgSetObjectParent(0x66,100);
        MgSetObjectWithZ(0x65,0x6a,0x88,0x80,0x15e,0);
        MgSetObjectParent(0x65,100);
        MgSetObjectWithZ(0x68,0x30,0xc8,0x80,0x172,0);
        MgSetObjectParent(0x68,100);
        MgSetObjectWithZ(0x67,0x30,0xc8,0x80,0x173,0);
        MgSetObjectParent(0x67,100);
        MgSetObjectWithZ(0x6a,8,0xc0,0x80,0x186,0);
        MgSetObjectParent(0x6a,100);
        g_cookHeatSpeed=0;
        g_cookHeat=0;
        g_cookSimmerTimer=0x384;
        g_cookLowFrames=0;
        g_cookMediumFrames=0;
        g_cookHighFrames=0;
        MgSetObjectClip(0x67,0x30,0xc8,0x30,0xe8);
        break;
    case 1:
        MgSetObjectWithZ(0x77,-4,-4,0x80,0x33,0);
        MgSetObjectParent(0x77,100);
        MgRunObjectScript(0x65,0xd2);
        MgSetObjectParent(0x65,100);
        break;
    case 0:
        g_cookKnifeX=0;
        g_cookKnifeY=0;
        g_cookKnifeState=0;
        MgSetObjectWithZ(0x77,-4,-4,0x80,0x32,0);
        MgSetObjectParent(0x77,100);
        MgSetObjectWithZ(0x74,-0x28,-0x20,0x80,0xe0,0);
        MgSetObjectParent(0x74,100);
        MgSetObjectClip(0x74,0,0,0x140,0xe0);
        MgSetObjectWithZ(0x65,-0x28,-0x20,0x80,0xe1,0);
        MgSetObjectParent(0x65,100);
        MgSetObjectClip(0x65,0,0,0x140,0xe0);
        MgSetObjectWithZ(0x76,0,0,0x300,0x109,0x20000000);
        MgSetObjectSurface(0x76,0xf);
        MgSetObjectWithZ(0x6e,0x10,0x86,0x80,0xf,0);
        MgSetObjectParent(0x6e,100);
        MgSetObjectWithZ(0x75,0,0,0x80,0xe2,0);
        MgSetObjectParent(0x75,100);
        for(i=0;i<8;i++){
            MgSetObjectWithZ(i+0x66,i*0x20+0x34,0x70,0x80,0xdc,0);
            MgSetObjectParent(i+0x66,100);
        }
        g_cookCutCount=0;
        break;
    }
}

/* Ends the part being played: closes the window. */
void CookEndPart(void)
{
  int MgMoveObject(...);
  int MgSetObjectFlag(...);
  D_00676FD0 = 0;
  MgMoveObject(100,0xa0,0xfffffef0,0x100);
  MgSetObjectFlag(100,0x200000,1);
  return;
}

/* Runs the part being played a frame (D_00676FD0: 1 the player's, 2 Maria's example): the simmering's heat
   (g_cookHeat, its speed g_cookHeatSpeed; the frames below 160, above 192 and between counted) and timer, or the
   carrot's knife (g_cookKnifeX across, g_cookKnifeY down; g_cookKnifeState its state), which cuts the carrot's picture. */
void CookRunPart(){
 int MgSetObjectWithZ(...),MgSetObjectParent(...),MgSetObjectNumber(...),MgChangeObjectAnime(...),MgSetObjectClip(...),MgSetObjectAnime(...),MgIsColorKeyAt(...),MgPutPixel(...),MgPlaySound(...),MgSetObjectX(...),MgSetObjectY(...);
 int i=0,j;
 if(D_00676FD0){
 switch(g_cookPart){
 case 2:
 switch(D_00676FD0){
 case 1:
 if(!g_cookPressed)g_cookHeatSpeed-=24;else g_cookHeatSpeed+=48;
 g_cookHeat+=g_cookHeatSpeed;
 if(g_cookHeatSpeed/256 < -4)g_cookHeatSpeed=-1024;else if(g_cookHeatSpeed/256>4)g_cookHeatSpeed=1024;
 if(g_cookHeat/256<0)g_cookHeat=0;else if(g_cookHeat/256>256)g_cookHeat=65536;
 if(--g_cookSimmerTimer==0)CookEndPart();
 MgSetObjectWithZ(105,224,160,128,400,128);MgSetObjectParent(105,100);MgSetObjectNumber(105,g_cookSimmerTimer/30,2);
 MgSetObjectWithZ(107,288,160,128,413,0);MgSetObjectParent(107,100);break;
 case 2:if(g_cookHeat/256<176)g_cookHeat+=512;else D_00676FD0=0;break;
 }
 if(g_cookHeat/256<160){MgChangeObjectAnime(102,125);MgChangeObjectAnime(101,350);if(D_00676FD0==1)++g_cookLowFrames;}
 else if(g_cookHeat/256>192){MgChangeObjectAnime(102,126);MgChangeObjectAnime(101,352);if(D_00676FD0==1)++g_cookHighFrames;}
 else{MgChangeObjectAnime(102,124);MgChangeObjectAnime(101,351);if(D_00676FD0==1)++g_cookMediumFrames;}
 MgSetObjectClip(103,48,200,g_cookHeat/256+48,232);
 MgSetObjectAnime(106,((g_cookHeat/256+14)*9)/256+390);
 break;
 case 0:
 if(D_00676FD0==2){g_cookPressed=0;if((g_cookKnifeX+8)%16==0)CookPressButton();}
 switch(g_cookKnifeState){
 case 0:
 if(g_cookPressed&&g_cookKnifeX>=16&&g_cookKnifeX<=144){g_cookKnifeState=1;if(D_00676FD0==1&&g_cookCutCount<160){g_cookCuts[g_cookCutCount]=g_cookKnifeX;++g_cookCutCount;}}
 ++g_cookKnifeX;break;
 case 1:
 ++g_cookKnifeY;
 for(j=0;j<8;++j){for(i=0;i<2;++i){int x=i+g_cookKnifeX*2-15;int y=j+g_cookKnifeY*8-32;
 if(MgIsColorKeyAt(15,x,y)!=1){unsigned color=((unsigned char)(112-i*32)<<8)|(unsigned char)(192-i*32);MgPutPixel(15,x,y,(unsigned)color);}
 }}
 if(g_cookKnifeY>=14){g_cookKnifeState=2;MgPlaySound("sakura3\\se\\cook07.wav");}break;
 case 2:if(--g_cookKnifeY<=0){g_cookKnifeState=0;++g_cookKnifeX;}break;
 }
 MgSetObjectX(116,g_cookKnifeX*2-40);MgSetObjectY(116,g_cookKnifeY*8-32);MgSetObjectX(101,g_cookKnifeX*2-40);MgSetObjectY(101,g_cookKnifeY*8-32);
 if(g_cookKnifeX>=160){g_cookKnifeX=160;if(D_00676FD0==1)CookEndPart();}
 break;
 }}
 g_cookPressed=0;
}

