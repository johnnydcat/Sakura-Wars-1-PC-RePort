/* 9 functions from 0x004D1E20 to 0x004D2520: the parser of the scripts' conditions, made by Berkeley yacc 1.9: its
   lexer (yylex, with FindKeyword looking up the keywords) and yyparse (yyparse). One original object:
   its data is its C's (.data from 0x549410: yysccsid, the parser's tables, the keywords; .bss from 0xB00C64). */
#include "common.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

int SlgIsSideOut();
int SlgIsUnitTypeOut();
int SlgIsHanagumiOut();
int SlgChance();
int SlgGetTrust();
int SlgMostTrusted();
int SlgIsTurnActorCharacter();
int func_00477B20();
int SlgIsTurnActorSideUnitType();
int func_00477C00();
int SlgSnapToCellHeightX();
int SlgSnapToCellHeightY();
int SlgFindSideUnitTypeCellX();
int SlgFindSideUnitTypeCellY();
int func_00478000();
int SlgGetEventRound();
int SlgFacingBetween();
int SlgGetMacroVar();
int func_004781A0();
int SlgIsKillerCharacter();
int SlgIsKillerSideUnitType();
int SlgIsCharacterHpAtPercent();
int SlgIsSideUnitTypeHpAtPercent();
int SlgIsCoveredCharacter();
int SlgGetEventFlag();

/* The tokens (byacc's numbering: the grammar's %token order). */
enum { NUMBER = 257, GE, LE, NE, TOKEN_261 /* (unused by the lexer) */, CONST, FUNC0, FUNC1, FUNC2, FUNC3, FUNC4 };

/* A keyword: a constant (CONST: the units, IOG ... IKA and UOG ... UKA the Flower Division's, 0 Ogami, 1 Sakura,
   2 Sumire, 3 Maria, 4 Iris, 5 Kohran, 6 Kanna) or a function of the game's with that many arguments. */
struct Keyword { const char* name; int token; void* value; };

int LexGetc(void);
void LexUngetc(void);
char yysccsid[] = "@(#)yaccpar\t1.9 (Berkeley) 02/21/93";   /* byacc's yysccsid (nothing refers to it) */
/* yylhs */
short yylhs[23] = {
    -1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1,
};
/* yylen */
short yylen[23] = {
    2, 0, 2, 3, 3, 1, 1, 3, 4, 6, 8, 10, 3, 3, 3, 3,
    3, 3, 3, 3, 2, 3, 2,
};
/* yydefred */
short yydefred[63] = {
    1, 0, 0, 5, 0, 6, 0, 0, 0, 0, 0, 2, 0, 0, 0, 4,
    20, 0, 0, 0, 0, 0, 0, 22, 0, 0, 0, 0, 0, 0, 0, 0,
    3, 7, 0, 0, 0, 0, 21, 0, 0, 14, 16, 15, 17, 18, 19, 8,
    0, 0, 0, 0, 0, 0, 9, 0, 0, 0, 0, 10, 0, 0, 11,
};
/* yydgoto */
short yydgoto[2] = {
    1, 14,
};
/* yysindex */
short yysindex[63] = {
    0, -33, -55, 0, -22, 0, -35, -31, -30, -27, -26, 0, -22, -22, -32, 0,
    0, -25, -22, -22, -22, -22, -21, 0, -22, -22, -22, -22, -22, -22, -22, -22,
    0, 0, -7, -2, 5, 8, 0, 44, -59, 0, 0, 0, 0, 0, 0, 0,
    -22, -22, -22, 23, 12, 19, 0, -22, -22, 37, 33, 0, -22, 48, 0,
};
/* yyrindex */
short yyrindex[63] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 3, 74, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
/* yygindex */
short yygindex[2] = {
    0, 155,
};
/* yytable */
short yytable[309] = {
    4, 28, 26, 27, 15, 17, 25, 12, 0, 18, 19, 4, 13, 20, 21, 0,
    33, 25, 12, 0, 38, 0, 0, 13, 0, 0, 11, 32, 28, 26, 27, 25,
    0, 0, 47, 0, 25, 0, 0, 28, 26, 27, 48, 25, 12, 0, 25, 12,
    0, 49, 25, 0, 50, 28, 26, 27, 55, 25, 28, 26, 27, 25, 12, 56,
    54, 28, 26, 27, 28, 26, 27, 25, 28, 26, 27, 25, 0, 60, 59, 28,
    26, 27, 25, 28, 26, 27, 25, 0, 0, 62, 0, 0, 24, 28, 26, 27,
    0, 28, 26, 27, 0, 0, 0, 24, 28, 26, 27, 0, 28, 26, 27, 0,
    13, 0, 0, 13, 0, 24, 13, 0, 0, 0, 24, 0, 0, 0, 0, 12,
    0, 24, 0, 0, 24, 13, 0, 0, 24, 0, 0, 0, 0, 0, 0, 24,
    0, 0, 0, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 24, 0, 16,
    0, 24, 0, 0, 0, 0, 0, 22, 23, 0, 0, 0, 24, 34, 35, 36,
    37, 0, 0, 39, 40, 41, 42, 43, 44, 45, 46, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 13, 29, 30, 31, 0, 51, 52, 53, 0, 0,
    0, 0, 57, 58, 0, 0, 0, 61, 0, 0, 0, 0, 0, 0, 0, 2,
    3, 0, 29, 30, 31, 5, 6, 7, 8, 9, 10, 3, 0, 29, 30, 31,
    5, 6, 7, 8, 9, 10, 0, 0, 0, 0, 0, 29, 30, 31, 0, 0,
    29, 30, 31, 0, 0, 0, 0, 29, 30, 31, 29, 30, 31, 0, 29, 30,
    31, 0, 0, 0, 0, 29, 30, 31, 0, 29, 30, 31, 0, 0, 0, 0,
    0, 0, 0, 29, 30, 31, 0, 29, 30, 31, 0, 0, 0, 0, 29, 30,
    31, 0, 29, 30, 31,
};
/* yycheck */
short yycheck[309] = {
    33, 60, 61, 62, 59, 40, 38, 40, -1, 40, 40, 33, 45, 40, 40, -1,
    41, 38, 40, -1, 41, -1, -1, 45, -1, -1, 59, 59, 60, 61, 62, 38,
    -1, -1, 41, -1, 38, -1, -1, 60, 61, 62, 44, 38, 41, -1, 38, 44,
    -1, 44, 38, -1, 44, 60, 61, 62, 44, 38, 60, 61, 62, 38, 59, 44,
    41, 60, 61, 62, 60, 61, 62, 38, 60, 61, 62, 38, -1, 44, 41, 60,
    61, 62, 38, 60, 61, 62, 38, -1, -1, 41, -1, -1, 124, 60, 61, 62,
    -1, 60, 61, 62, -1, -1, -1, 124, 60, 61, 62, -1, 60, 61, 62, -1,
    38, -1, -1, 41, -1, 124, 44, -1, -1, -1, 124, -1, -1, -1, -1, 124,
    -1, 124, -1, -1, 124, 59, -1, -1, 124, -1, -1, -1, -1, -1, -1, 124,
    -1, -1, -1, 124, -1, -1, -1, -1, -1, -1, -1, -1, -1, 124, -1, 4,
    -1, 124, -1, -1, -1, -1, -1, 12, 13, -1, -1, -1, 124, 18, 19, 20,
    21, -1, -1, 24, 25, 26, 27, 28, 29, 30, 31, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, 124, 258, 259, 260, -1, 48, 49, 50, -1, -1,
    -1, -1, 55, 56, -1, -1, -1, 60, -1, -1, -1, -1, -1, -1, -1, 256,
    257, -1, 258, 259, 260, 262, 263, 264, 265, 266, 267, 257, -1, 258, 259, 260,
    262, 263, 264, 265, 266, 267, -1, -1, -1, -1, -1, 258, 259, 260, -1, -1,
    258, 259, 260, -1, -1, -1, -1, 258, 259, 260, 258, 259, 260, -1, 258, 259,
    260, -1, -1, -1, -1, 258, 259, 260, -1, 258, 259, 260, -1, -1, -1, -1,
    -1, -1, -1, 258, 259, 260, -1, 258, 259, 260, -1, -1, -1, -1, 258, 259,
    260, -1, 258, 259, 260,
};
/* the lexer's keywords: name, token, value (a function of the game's for the commands) */
Keyword g_conditionKeywords[62] = {
    {"F", FUNC1, (void*)SlgGetEventFlag},
    {"FAD", FUNC1, (void*)SlgGetMacroVar},
    {"R", FUNC1, (void*)SlgChance},
    {"M", FUNC1, (void*)func_00478000},
    {"T", FUNC0, (void*)SlgGetEventRound},
    {"NG", FUNC1, (void*)SlgIsSideOut},
    {"NP", FUNC1, (void*)SlgIsHanagumiOut},
    {"NU", FUNC1, (void*)SlgIsUnitTypeOut},
    {"UAJ", FUNC4, (void*)SlgFacingBetween},
    {"PP", FUNC1, (void*)SlgIsTurnActorCharacter},
    {"PFP", FUNC1, (void*)func_00477B20},
    {"PGU", FUNC2, (void*)SlgIsTurnActorSideUnitType},
    {"FGU", FUNC2, (void*)func_00477C00},
    {"HP", FUNC2, (void*)SlgIsCharacterHpAtPercent},
    {"HGU", FUNC3, (void*)SlgIsSideUnitTypeHpAtPercent},
    {"IMR", FUNC0, (void*)SlgMostTrusted},
    {"RI", FUNC1, (void*)SlgGetTrust},
    {"KP", FUNC1, (void*)SlgIsKillerCharacter},
    {"KGU", FUNC2, (void*)SlgIsKillerSideUnitType},
    {"CP", FUNC1, (void*)SlgIsCoveredCharacter},
    {"LP", FUNC4, (void*)func_004781A0},
    {"XF", FUNC2, (void*)SlgSnapToCellHeightX},
    {"YF", FUNC2, (void*)SlgSnapToCellHeightY},
    {"XGU", FUNC2, (void*)SlgFindSideUnitTypeCellX},
    {"YGU", FUNC2, (void*)SlgFindSideUnitTypeCellY},
    {"GPL", CONST, (void*)0},
    {"GBO", CONST, (void*)2},
    {"GZA", CONST, (void*)1},
    {"GTR", CONST, (void*)4},
    {"IOG", CONST, (void*)0},
    {"ISA", CONST, (void*)1},
    {"ISU", CONST, (void*)2},
    {"IMA", CONST, (void*)3},
    {"IIR", CONST, (void*)4},
    {"IKO", CONST, (void*)5},
    {"IKA", CONST, (void*)6},
    {"UOG", CONST, (void*)0},
    {"USA", CONST, (void*)1},
    {"USU", CONST, (void*)2},
    {"UMA", CONST, (void*)3},
    {"UIR", CONST, (void*)4},
    {"UKO", CONST, (void*)5},
    {"UKA", CONST, (void*)6},
    {"UKM", CONST, (void*)20},
    {"UKT", CONST, (void*)32},
    {"UZO", CONST, (void*)21},
    {"UHW", CONST, (void*)22},
    {"USK", CONST, (void*)23},
    {"UBE", CONST, (void*)34},
    {"UAK", CONST, (void*)31},
    {"UST", CONST, (void*)33},
    {"UHF", CONST, (void*)29},
    {"UKF", CONST, (void*)28},
    {"USF", CONST, (void*)30},
    {"UJD", CONST, (void*)38},
    {"UGK", CONST, (void*)24},
    {"UAM", CONST, (void*)26},
    {"UAT", CONST, (void*)27},
    {"UKJ", CONST, (void*)25},
    {"MA", CONST, (void*)2},
    {"MAD", CONST, (void*)18},
    {0, 0, 0},
};

/* yacc's state, then the lexer's (its input: the condition's text, set by SlgEvalCondition before it calls yyparse) */
int yyerrflag = 0;
int yylval = 0;
int yychar = 0;
short yyss[100] = {0};
unsigned yyvs[100] = {0};
int yyval = 0;
short* yyssp = 0;
int yynerrs = 0;
unsigned* yyvsp = 0;
int D_00B00ED8 = 0;           /* (nothing refers to it by its address: yydebug?) */
char* g_conditionInput = 0;
int D_00B00EE0[2] = {0};      /* (nothing refers to it by its address) */
int g_conditionLines = 0;     /* the line ends (and ends of text) the lexer read */
int D_00B00EEC = 0;   /* (nothing refers to it by its address) */


Keyword* FindKeyword(Keyword* keywords, char* name)
{
  char* p;
  Keyword* k;
  int i;
  i = 0;
  k = keywords;
  p = (char*)k->name;
  while (p != 0) {
    if (strcmp(name, p) == 0)
      return keywords + i;
    k = k + 1;
    p = (char*)k->name;
    ++i;
  }
  return 0;
}

/* The next character is expect: the token ifYes; else (it's put back) ifNo. */
int LexFollow(int expect, int ifYes, int ifNo)
{
  if (LexGetc() == expect) return ifYes;
  LexUngetc();
  return ifNo;
}

int LexGetc(void)
{
  return *g_conditionInput++;
}

void LexUngetc(void)
{
  g_conditionInput = g_conditionInput + -1;
}

/* The tokens: numbers, keywords (up to three capitals: a constant or a function of the game's, yylval its
   value), the comparisons, else the character itself. */
int yylex()
{
  void LexNumber(int*);
  char buf[4];
  int c;
  do {
    c = LexGetc();
    if (c == 10 || c == 13 || !c) ++g_conditionLines;
  } while (c == 32 || c == 9 || c == 10);
  if (!c) return 0;
  if ((isdigit)(c)) {
    LexUngetc();
    LexNumber(&yylval);
    return NUMBER;
  }
  if ((isupper)(c)) {
    int i = 0;
    do {
      buf[i++] = (char)c;
      c = LexGetc();
    } while (c && (isupper)(c) && i < 3);
    LexUngetc();
    buf[i] = 0;
    Keyword* k = FindKeyword(g_conditionKeywords, buf);
    if (k) {
      yylval = (int)k->value;
      return k->token;
    }
  }
  switch (c) {
  case '!': return LexFollow('=', NE, '!');
  case '<': return LexFollow('=', LE, '<');
  case '>': return LexFollow('=', GE, '>');
  default: return c;
  }
}

void LexNumber(int* value)
{
  *value = (int)strtol(g_conditionInput, &g_conditionInput, 10);
}

int func_004D2010(void) {
    return 0;
}

int yyerror(const char* message)
{
  int func_004D2010(...);
  func_004D2010(message, 0);
  return 0;
}

/* byacc 1.9's skeleton (yaccpar). The grammar's actions: a function keyword called with its arguments (rules 7 to
   11: none to four), ||, &&, the comparisons, !, ( ), and unary minus; the value of the whole is what yyparse
   returns (rule 3). */
#define YYFINAL 1
#define YYTABLESIZE 308
#define YYMAXDEPTH 100
#define YYERRCODE 256
int yyparse()
{
  int yystate, yyn, yym;
  unsigned* vsp;
  unsigned* next;
  yynerrs = 0;
  yyerrflag = 0;
  yychar = -1;
  yyssp = yyss;
  yyvsp = yyvs;
  yystate = 0;
  *yyssp = 0;
yyloop:
  if ((yyn = yydefred[yystate]) != 0) goto yyreduce;
  if (yychar < 0) {
    if ((yychar = yylex()) < 0) yychar = 0;
  }
  if ((yyn = yysindex[yystate]) != 0 && (yyn += yychar) >= 0 && yyn <= YYTABLESIZE && yycheck[yyn] == yychar) {
    if (yyssp >= &yyss[YYMAXDEPTH - 1]) goto yyoverflow;
    yystate = yytable[yyn];
    *++yyssp = yystate;
    *++yyvsp = yylval;
    yychar = -1;
    if (yyerrflag > 0) --yyerrflag;
    goto yyloop;
  }
  if ((yyn = yyrindex[yystate]) != 0 && (yyn += yychar) >= 0 && yyn <= YYTABLESIZE && yycheck[yyn] == yychar) {
    yyn = yytable[yyn];
    goto yyreduce;
  }
  goto yyerrlab;
yyreduce:
  yym = yylen[yyn];
  vsp = yyvsp;
  yyval = vsp[1 - yym];
  switch (yyn) {
  case 3:
    return vsp[-1];
  case 4:
    yyerrflag = 0;
    break;
  case 7:
    yyval = ((int (__cdecl*)(...))vsp[-2])();
    vsp = yyvsp;
    break;
  case 8:
    yyval = ((int (__cdecl*)(...))vsp[-3])(vsp[-1]);
    vsp = yyvsp;
    break;
  case 9:
    yyval = ((int (__cdecl*)(...))vsp[-5])(vsp[-3], vsp[-1]);
    vsp = yyvsp;
    break;
  case 10:
    yyval = ((int (__cdecl*)(...))vsp[-7])(vsp[-5], vsp[-3], vsp[-1]);
    vsp = yyvsp;
    break;
  case 11:
    yyval = ((int (__cdecl*)(...))vsp[-9])(vsp[-7], vsp[-5], vsp[-3], vsp[-1]);
    vsp = yyvsp;
    break;
  case 12: yyval = (vsp[-2] || *vsp); break;
  case 13: yyval = (vsp[-2] && *vsp); break;
  case 14: yyval = (unsigned)(vsp[-2] == *vsp); break;
  case 15: yyval = (unsigned)((int)vsp[-2] < (int)*vsp); break;
  case 16: yyval = (unsigned)((int)vsp[-2] > (int)*vsp); break;
  case 17: yyval = (unsigned)((int)vsp[-2] >= (int)*vsp); break;
  case 18: yyval = (unsigned)((int)vsp[-2] <= (int)*vsp); break;
  case 19: yyval = (unsigned)(vsp[-2] != *vsp); break;
  case 20: yyval = (unsigned)(*vsp == 0); break;
  case 21: yyval = vsp[-1]; break;
  case 22: yyval = -*vsp;
  }
  yyssp -= yym;
  next = yyvsp - yym;
  yystate = yylhs[yyn];
  yym = *yyssp;
  yyvsp = next;
  if (yym == 0 && yystate == 0) {
    yystate = YYFINAL;
    *++yyssp = yystate;
    *++yyvsp = yyval;
    if (yychar < 0) {
      if ((yychar = yylex()) < 0) yychar = 0;
    }
    if (yychar == 0) return 0;
    goto yyloop;
  }
  if ((yyn = yygindex[yystate]) != 0 && (yyn += yym) >= 0 && yyn <= YYTABLESIZE && yycheck[yyn] == yym)
    yystate = yytable[yyn];
  else
    yystate = yydgoto[yystate];
  if (yyssp >= &yyss[YYMAXDEPTH - 1]) goto yyoverflow;
  *++yyssp = yystate;
  *++yyvsp = yyval;
  goto yyloop;
yyerrlab:
  if (yyerrflag == 0) {
    yyerror("syntax error");
    ++yynerrs;
  }
  if (yyerrflag < 3) {
    yyerrflag = 3;
    for (;;) {
      if ((yyn = yysindex[*yyssp]) != 0 && (yyn += YYERRCODE) >= 0 && yyn <= YYTABLESIZE &&
          yycheck[yyn] == YYERRCODE) {
        if (yyssp >= &yyss[YYMAXDEPTH - 1]) goto yyoverflow;
        yystate = yytable[yyn];
        *++yyssp = yystate;
        *++yyvsp = yylval;
        goto yyloop;
      }
      if (yyssp <= yyss) return 1;
      --yyssp;
      --yyvsp;
    }
  }
  if (yychar == 0) return 1;
  yychar = -1;
  goto yyloop;
yyoverflow:
  yyerror("yacc stack overflow");
  return 1;
}
