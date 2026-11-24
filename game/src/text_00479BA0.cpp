/* 27 functions from 0x00479BA0 to 0x0047BB40: one original object (its .data from 0x5452EC; no .bss: the map's tables are
   an earlier object's): the player's battle commands (move and its undo, attack and special, heal, kiai, defend,
   Ogami's cover ("kabau"), the pair attack, a unit's info) and the enemies' AI's versions of some, each run once a
   frame by its mode of the battle (text_0046D500) until it returns 0 (done) or 2 (cancelled); and the hits of an
   attack (the damage, the deaths and their kill counts). */
#include "common.h"
#include "slg.h"

/* Its data, in the order the game has it. */
int g_slgKillVars[7] = {0, 12, 22, 32, 52, 62, 42};    /* by character (1 Sakura ... 6 Kanna): the variable that counts
                                                     * the enemies the character has defeated (SlgSetMacroVar) */
int g_slgFallVars[7] = {0, 13, 23, 33, 53, 63, 43};    /* by character: the variable set when the character's unit falls */
unsigned short g_kabauMessages[10] = {19990, 19991, 19992, 19993, 19994, 19995, 19996, 0, 0, 0};  /* by character: what
                                                     * Ogami's cover passes to SlgFaceMessage (unclear) */
/* The attacks' reach (SlgAttackRange: by unit type, then normal and special; text_0047BB40 reads it too). */
short g_slgAttackRanges[104][8] = {
    {0, 1, 0, 0, 0, 0, 0, 0}, {0, 1, 0, 0, 0, 0, 0, 0}, {0, 1, 0, 0, 0, 0, 0, 0}, {0, 256, 0, 0, 1, 256, 0, 0},
    {0, 2, 0, 0, 1, 2, 0, 0}, {1, 3, 0, 0, 2, 3, 0, 1}, {0, 5, 0, 1, 0, 0, 0, 0}, {0, 5, 0, 1, 3, 1, 0, 0},
    {1, 2, 0, 0, 2, 2, 0, 1}, {1, 3, 0, 0, 2, 3, 0, 1}, {2, 4, 1, 0, 3, 1, 0, 1}, {2, 2, 0, 0, 0, 0, 0, 0},
    {0, 1, 0, 0, 0, 0, 0, 0}, {0, 1, 0, 0, 0, 0, 0, 0}, {0, 1, 0, 0, 0, 0, 0, 0}, {0, 1, 0, 0, 0, 0, 0, 0},
    {0, 1, 0, 0, 0, 0, 0, 0}, {0, 256, 0, 0, 4, 256, 0, 0}, {0, 2, 0, 0, 1, 2, 0, 0}, {1, 5, 0, 0, 2, 5, 0, 1},
    {0, 5, 0, 1, 0, 0, 0, 0}, {0, 5, 0, 0, 2, 2, 0, 1}, {1, 2, 0, 0, 2, 2, 0, 1}, {1, 3, 0, 0, 2, 3, 0, 1},
    {2, 4, 1, 0, 3, 1, 0, 0}, {2, 2, 0, 0, 0, 0, 0, 0}, {0, 1, 0, 0, 0, 0, 0, 0}, {0, 1, 0, 0, 0, 0, 0, 0},
    {0, 1, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 3, 1, 1, 3, 0, 0, 0}, {0, 0, 0, 1, 0, 0, 0, 0},
    {2, 4, 1, 0, 3, 1, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 1, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 3, 1, 1, 3, 0, 0, 0}, {0, 0, 0, 1, 0, 0, 0, 0}, {2, 4, 1, 0, 3, 1, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 0, 0, 0, 0, 0, 0}, {1, 5, 0, 0, 2, 5, 0, 1}, {0, 1, 0, 0, 0, 0, 0, 0}, {0, 1, 0, 0, 0, 0, 0, 0},
    {0, 1, 0, 0, 0, 0, 0, 0}, {0, 1, 0, 0, 0, 0, 0, 0}, {0, 1, 0, 0, 0, 0, 0, 0}, {0, 1, 0, 0, 2, 2, 0, 1},
    {0, 2, 0, 0, 1, 2, 0, 0}, {0, 1, 0, 0, 2, 2, 0, 1}, {0, 5, 0, 0, 1, 5, 0, 0}, {0, 1, 0, 0, 0, 0, 0, 0},
    {0, 5, 0, 0, 1, 5, 0, 0}, {2, 2, 0, 0, 2, 5, 0, 1}, {0, 5, 0, 0, 1, 5, 0, 0}, {2, 2, 0, 0, 2, 5, 0, 1},
    {0, 2, 0, 0, 1, 2, 0, 0}, {0, 256, 0, 0, 4, 256, 0, 0}, {2, 3, 1, 1, 3, 1, 0, 1}, {2, 2, 0, 0, 2, 3, 0, 1},
    {2, 4, 1, 1, 0, 0, 0, 0}, {2, 4, 1, 2, 2, 2, 2, 1}, {0, 1, 0, 0, 0, 0, 0, 0}, {1, 2, 0, 0, 2, 5, 0, 0},
    {0, 1, 0, 0, 0, 0, 0, 0}, {2, 2, 0, 0, 2, 5, 0, 1}, {2, 25, 0, 0, 2, 5, 0, 1}, {1, 25, 0, 0, 2, 25, 0, 1},
    {0, 1, 0, 0, 0, 0, 0, 0}, {1, 0, 0, 0, 0, 0, 0, 0}, {0, 1, 0, 0, 0, 0, 0, 0}, {1, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 0, 0, 0, 0, 0, 0}, {1, 5, 0, 0, 2, 5, 0, 1}, {0, 1, 0, 0, 0, 0, 0, 0}, {1, 5, 0, 0, 2, 5, 0, 1},
    {5, 256, 0, 2, 0, 0, 2, 0}, {0, 0, 0, 2, 0, 2, 0, 0}, {0, 1, 0, 0, 0, 0, 0, 0}, {1, 5, 0, 0, 2, 5, 0, 0},
    {0, 1, 0, 0, 0, 0, 0, 0}, {1, 5, 0, 0, 2, 5, 0, 0}, {0, 1, 0, 0, 0, 0, 0, 0}, {1, 5, 0, 0, 2, 5, 0, 0},
    {0, 1, 0, 0, 0, 0, 0, 0}, {1, 5, 0, 0, 2, 5, 0, 0}, {0, 1, 0, 0, 0, 0, 0, 0}, {1, 5, 0, 0, 2, 5, 0, 0},
    {0, 1, 0, 0, 0, 0, 0, 0}, {1, 5, 0, 0, 2, 5, 0, 0}, {2, 5, 0, 0, 2, 2, 0, 1}, {1, 5, 0, 0, 2, 5, 0, 1},
    {0, 1, 0, 0, 0, 0, 0, 0}, {1, 5, 0, 0, 2, 5, 0, 0}, {0, 1, 0, 0, 0, 0, 0, 0}, {1, 5, 0, 0, 2, 5, 0, 0},
    {0, 1, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 3, 1, 1, 3, 0, 0, 0}, {0, 0, 0, 1, 0, 0, 0, 0},
    {2, 4, 1, 0, 3, 1, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 1, 0, 0, 0, 0, 0, 0}, {1, 5, 0, 0, 2, 5, 0, 0}};

/* An attack's reach: how its cells are picked (SlgFindAttackCells) and the area it hits (SlgFindAttackArea). */
struct SlgAttackRange {
    short shape;        /* +0x00 0, 2, 5: the reach's kind (SlgFindAttackCells); 1: no target to pick (it hits its area) */
    short field_02;     /* +0x02 the reach's sizes (SlgFindAttackCells's) */
    short field_04;
    short field_06;
    short area;         /* +0x08 the area's kind (SlgFindAttackArea); 0: one target, which turns to face the attacker */
    short field_0A;
    short field_0C;
    short field_0E;
};
LAYOUT_CHECK(SlgAttackRange, sizeof(SlgAttackRange) == 16 && OFFSET_IS(SlgAttackRange, area, 8));
/* (the table stays the game's short array: a struct array would be 8-aligned, and its object's .data starts 4-aligned) */
#define SLG_ATTACK_RANGE(unitType, kind) (((SlgAttackRange*)g_slgAttackRanges)[(kind) + (unitType) * 2])


/* An actor's member that slg.h's SlgUnitData has as padding (actor +0x5C). */
#define SLG_DAMAGE(a) ((a).unit.damage)    /* the damage the attack does it */
/* And the ones whose uses here are their names (SlgUnitData's own are unclear): */
#define SLG_REACH(a) ((a).unit.move)              /* +0x46 what the reach functions get (the move's reach) */
#define SLG_COVERS_LEFT(a) ((a).unit.covers)        /* +0x50 Ogami's: the covers he has left */

extern unsigned char D_00AEADE8;    /* the point the reach is centred on (SlgSnapToCell's) */
extern int D_00AE8EF4;
extern int D_00AEADDC;
extern int D_00AF4C34;              /* the reach's display: set 0 to show it, 3 to hide it; 127 once hidden */
extern int D_00AF609C;
extern unsigned short g_slgCellActors[];
extern short D_00AF34D8, D_00AF34DA;    /* where the move started (its undo puts the actor back): x, y in pixels */
extern int D_00AF34CC, D_00AF34E8, D_00AF34D0;  /* its height, cell and hp then */
extern unsigned short D_00AF34B8;   /* the actor picked */

short SlgFindCharacterActor(...);   /* (as the game's callers here read it: a short) */
void SlgSetActorState(SlgActor* actor, int state);
void SlgSnapToCell(void* point, int x, int y);
int SlgScrollStep(SlgState* slg);  
void SlgDrawRangeMarkers(void);
int SlgPressedOk(...), func_0046D990(...), SlgPressedCancel(...);    /* OK, (none), cancel pressed */

/* Frees every actor's animations, then SlgResetAnimePool's (unclear). */
void SlgFreeAllActorAnimes(void)
{
  void SlgFreeActorAnimes(SlgActor*); int SlgResetAnimePool(...);
  int i = 0;
  if (i < (unsigned short)SLG_ACTOR_COUNT32) {
    SlgActor* actor = g_slgState.actors;
    do {
      SlgFreeActorAnimes(actor);
      ++i;
      ++actor;
    } while (i < (int)SLG_ACTOR_COUNT32);
  }
  SlgResetAnimePool();
}

/* The move command (mode 1): shows the reach, waits for a cell, walks there; OK keeps the move, cancel undoes it.
   0: done, 2: cancelled, 1: going on. */
int SlgMoveCommand(int mainState, SlgActor* actor, SlgTurnState* turn)
{
  void SlgScrollToActor(int), SlgPutActorOnCell(SlgActor*);
  int SlgWalkPath(SlgActor*);
  int SlgFindCharacterMoveCells(unsigned short,void*,unsigned short);
  int SlgCanGoToCursor(...);
  int SlgDrawWalkCursor(...);
  void SlgUndoMovePosition(SlgActor*);
  struct { short x, y; } point;
  switch (turn->step) {
  case 0:
    D_00AE8EF4 = 1;
    point.x = (short)(actor->x >> 16);
    point.y = (short)(actor->y >> 16);
    SlgSnapToCell(&D_00AEADE8, point.x, point.y);
    SlgFindCharacterMoveCells(actor->character, &point, SLG_REACH(*actor));
    D_00AF4C34 = 0;
    ++turn->step;
    break;
  case 1:
    if (SlgPressedOk() || func_0046D990()) {
      if (SlgCanGoToCursor(actor)) {
        SlgSetActorState(actor, 3);
        D_00AF4C34 = 3;
        D_00AF34D8 = actor->x >> 16;
        D_00AF34DA = actor->y >> 16;
        D_00AF34CC = actor->height;
        D_00AF34E8 = actor->cell;
        D_00AF34D0 = actor->unit.hp;
        turn->flags = (turn->flags & 0xfff7) | 1;
        actor->flags &= ~0x800;
        D_00AEADDC = 1;
        ++turn->step;
      }
    } else if (SlgPressedCancel()) {
      actor->flags &= ~0x800;
      SlgScrollToActor(g_slgActorIndex);
      D_00AF4C34 = 3;
      turn->step = 6;
    }
    break;
  case 2:
    if (SlgWalkPath(actor) == 1) {
      SlgSetActorState(actor, 4);
      ++turn->step;
    }
    SlgScrollToActor(g_slgActorIndex);
    SlgScrollStep(&g_slgState);
    SlgDrawWalkCursor();
    break;
  case 3:
    if (actor->state == 8) {
      SlgScrollToActor(g_slgActorIndex);
      SlgScrollStep(&g_slgState);
      ++turn->step;
    }
    SlgDrawWalkCursor();
    break;
  case 4:
    if (SlgPressedOk() || func_0046D990()) {
      SlgScrollToActor(g_slgActorIndex);
      turn->flags = (turn->flags & 0xfffe) | 8;
      D_00AEADDC = 0;
      SlgPutActorOnCell(actor);
      ++turn->step;
    } else if (SlgPressedCancel()) {
      D_00AF4C34 = 0;
      D_00AEADDC = 0;
      turn->step = 1;
      turn->flags = (turn->flags & 0xfffe) | 8;
      SlgUndoMovePosition(actor);
    }
    SlgDrawWalkCursor();
    break;
  case 5:
    if (D_00AF4C34 == 127) {
      SlgDrawRangeMarkers();
      D_00AE8EF4 = 0;
      return 0;
    }
    break;
  case 6:
    if (D_00AF4C34 == 127) {
      SlgDrawRangeMarkers();
      D_00AE8EF4 = 0;
      return 2;
    }
    break;
  }
  SlgDrawRangeMarkers();
  return 1;
}

/* Puts the actor back where its move started. */
void SlgUndoMovePosition(SlgActor* actor)
{
  void SlgTakeActorOffCell(SlgActor*), SlgScrollToActor(int), SlgPutActorOnCell(SlgActor*), func_00478ED0(SlgActor*);
  SlgTakeActorOffCell(actor);
  actor->x = D_00AF34D8 << 16;
  actor->y = D_00AF34DA << 16;
  actor->height = D_00AF34CC;
  actor->cell = D_00AF34E8;
  actor->unit.hp = (short)D_00AF34D0;
  SlgScrollToActor(g_slgActorIndex);
  SlgPutActorOnCell(actor);
  func_00478ED0(actor);
}

/* Undoing the move (mode 0x1D): the actor goes back, the screen follows it. 0 once there. */
int SlgUndoMoveCommand(int mainState, SlgActor* actor, SlgTurnState* turn)
{
  void SlgScrollToActor(int);
  switch (turn->step) {
  case 0:
    D_00AE8EF4 = 1;
    SlgUndoMovePosition(actor);
    SlgScrollToActor(g_slgActorIndex);
    turn->step++;
    break;
  case 1:
    if (SlgScrollStep(&g_slgState) == 1) {
      D_00AE8EF4 = 0;
      return 0;
    }
    break;
  }
  return 1;
}

/* The AI's move: to the cell it chose (AiMoveToCell), walking there. 0 once there. */
int AiMove(int mainState, SlgActor* actor, SlgTurnState* turn)
{
  int SlgFindMoveCells(short*, unsigned short);
  int AiMoveToCell(...);
  int SlgWalkPath(...);
  void SlgScrollToActor(int);
  int SlgPutActorOnCell(...);
  short point[2];
  switch (turn->step) {
  case 0:
    {
      SlgActor* a = actor;
      point[0] = (short)(a->x >> 16);
      point[1] = (short)(a->y >> 16);
      SlgFindMoveCells(point, SLG_REACH(*a));
      if (AiMoveToCell(a) != 0) {
        SlgSetActorState(a, 3);
        turn->flags &= 0xfff7;
        D_00AEADDC = 1;
        a->flags &= ~0x800;
        turn->step = 1;
      }
    }
    break;
  case 1:
    {
      SlgActor* a = actor;
      if (SlgWalkPath(a) == 1) {
        SlgSetActorState(a, 4);
        turn->step = 2;
      }
      SlgScrollToActor(g_slgActorIndex);
      SlgScrollStep(&g_slgState);
    }
    break;
  case 2:
    {
      char state = actor->state;
      if (state == 8)
        goto advance;
      if (state != 0)
        break;
advance:
      ++turn->step;
    }
    break;
  case 3:
    D_00AEADDC = 0;
    SlgScrollToActor(g_slgActorIndex);
    SlgPutActorOnCell(actor);
    return 0;
  }
  return 1;
}

/* The attack's hits: every actor on the cells of its area (D_00AF5040) not of the attacker's side is hit, or, if
   Ogami covers it and has covers left, Ogami takes the hit instead ("kabau": state 14). Iris's special heals.
   How many were hit. */
short SlgHitActorsInArea(SlgActor* attacker)
{
  void SlgPixelToCell(void*, int, int);
  int SlgApplyAction(...);
  void func_00478ED0(SlgActor*);
  int i;
  struct { short x, y; } cell;
  int count;
  attacker->anime->field_1E = 0;
  count = 0;
  for (i = 0; (short)i < D_00AF5850; ++i) {
    SlgPixelToCell(&cell, D_00AF5040[(short)i * 2], D_00AF5040[(short)i * 2 + 1]);
    unsigned short id = g_slgCellActors[cell.y * 22 + cell.x];
    if (id == 65535) continue;
    if (g_slgState.actors[id].index == attacker->index || g_slgState.actors[id].step == 255) continue;
    g_slgState.actors[id].anime->field_1E = 0;
    short ogami = SlgFindCharacterActor(0);
    if ((g_slgState.actors[id].flags & 16) && attacker->character != 4 && SLG_COVERS_LEFT(g_slgState.actors[ogami]) > 0) {
      /* Ogami covers it: he takes the hit */
      g_slgState.actors[ogami].flags |= 0x89;
      g_slgState.actors[ogami].unit.covered = (unsigned char)id;
      g_slgState.actors[ogami].unit.attackKind = attacker->index;
      g_slgState.actors[ogami].unit.field_25 = 0;
      SLG_DAMAGE(g_slgState.actors[ogami]) = 0;
      g_slgState.actors[ogami].unit.pair = 0;
      g_slgState.actors[ogami].flags |= 0x80;
      --SLG_COVERS_LEFT(g_slgState.actors[ogami]);
      SlgSetActorState(&g_slgState.actors[ogami], 14);
      g_slgState.actors[ogami].anime->field_1E = 0;
      SlgSetActorState(&g_slgState.actors[id], 0);
      func_00478ED0(&g_slgState.actors[id]);
    } else {
      /* (Ogami himself, while he covers someone flagged: not hit) */
      if (g_slgState.actors[id].character == 0 && (g_slgState.actors[g_slgState.actors[id].unit.covered].flags & 16) && g_slgState.actors[id].unit.covered) continue;
      g_slgState.actors[id].flags |= 0x89;
      g_slgState.actors[id].unit.attackKind = attacker->index;
      g_slgState.actors[id].unit.field_27[0] = 0;
      SlgActor* target = &g_slgState.actors[id];
      SlgSetActorState(target, 9);
      if (attacker->character == 4 && attacker->unit.attackKind == ATTACK_SPECIAL) {
        D_00AF609C = 1;
        SlgApplyAction(target, 12);
        ++attacker->unit.heals;
        D_00AF609C = 0;
      } else
        SlgApplyAction(target, 9);
      if (SLG_DAMAGE(g_slgState.actors[id]) == 0) SlgSetActorState(target, 0);
    }
    ++count;
  }
  return count;
}

void func_0047A310(void) {
    extern short D_00AF34E6;
    D_00AF34E6 = 0;
}

int func_0047A320(int mainState, SlgActor* actor) {
    return 1;
}

int func_0047A330(void) {
    return 1;
}

void func_0047AB50(int mainState);
void func_0047AB60(int mainState);
void SlgEndAttackFlags(void);
void func_0047AC10(void);
int SlgApplyDamage(SlgActor* attacker);

/* The attack command (modes 2 and 0x14: the attack and the special, turn->attackKind): shows the reach, waits for a
   target (or, for an attack with no target to pick, its area), then attacks: the actor's attack state (5), the hits
   (SlgHitActorsInArea), Ogami's cover, the damage (SlgApplyDamage). 0: done, 2: cancelled, 1: going on. The AI's attacks
   come here too (AiAttack: the target is g_aiTarget). */
int SlgAttackCommand(int mainState, SlgActor* actor, SlgTurnState* turn)
{
  int GetGameTime(...);
  void SlgScrollToActor(int);
  int SlgFindAttackArea(short*,SlgActor*,unsigned short), SlgFindNearestReachActor(...), SlgFindAttackCells(short*,SlgActor*,unsigned short);
  int SlgGetFacingTowards(SlgActor*,unsigned short);
  int SlgHideActors(...), SlgPickAttackVoice(...), func_0046BA10(...), SlgPlayAttackVoice(...);
  int SlgApplyAction(...);
  void func_00478ED0(SlgActor*);
  extern int D_00AF34D4, g_slgAttackVoice, D_00AE11AC, g_slgAttackVoiceDue;
  extern short D_00AF34DE, D_00AF34DC, D_00AF34C8;
  extern unsigned short g_aiTarget;
  int SlgGetActorAtPoint(int,int);
  short n;
  int r; int now;
  int frames;
  SlgActor* a = actor;

  now = GetGameTime();
  frames = now >= D_00AF34D4 ? now - D_00AF34D4 : now - D_00AF34D4;   /* (both the same: the game's wrap test) */
  frames = frames * 60 / 1000;
  switch (turn->step) {
  case 0:
    g_slgAttackVoice = -1;
    D_00AE11AC = -1;
    a->unit.attackKind = turn->attackKind;
    func_0047A310();
    func_0047A320(mainState, a);
    D_00AF34DC = (short)(g_slgState.actors[g_slgActorIndex].x >> 16);
    D_00AF34DE = (short)(g_slgState.actors[g_slgActorIndex].y >> 16);
    SlgSnapToCell(&D_00AEADE8, D_00AF34DC, D_00AF34DE);
    if (SLG_ATTACK_RANGE(a->unitType, turn->attackKind).shape == 1) {
      SlgFindAttackArea(&D_00AF34DC, a, turn->attackKind);
      n = SlgFindNearestReachActor(a);
      SlgScrollToActor(n);
      D_00AF4C34 = 0;
      turn->step = 10;
      return 1;
    }
    SlgFindAttackCells(&D_00AF34DC, a, turn->attackKind);
    n = SlgFindNearestReachActor(a);
    SlgScrollToActor(n);
    func_0047AB50(mainState);
    SlgDrawRangeMarkers();
    turn->step = 9;
    return 1;
  case 9:
    func_0047A320(mainState, a);
    SlgDrawRangeMarkers();
    r = SlgScrollStep(&g_slgState);
    if (r != 0) {
      turn->step = 1;
      return 1;
    }
    break;
  case 10:
    func_0047A320(mainState, a);
    SlgDrawRangeMarkers();
    r = SlgScrollStep(&g_slgState);
    if (r != 0) {
      turn->step = 3;
      return 1;
    }
    break;
  case 1:
    func_0047A320(mainState, a);
    if (SlgPressedOk() || func_0046D990()) {
      if (a->side == 0) D_00AF34B8 = SlgGetActorAtPoint(g_slgState.mapX, g_slgState.mapY);
      else { if (g_aiTarget == 0xffff) goto cancel1; D_00AF34B8 = g_aiTarget; }
      if (D_00AF34B8 != 0xffff) {
        if ((unsigned)D_00AF34B8 == (int)g_slgActorIndex) { SlgDrawRangeMarkers(); return 1; }
        func_0047AB60(mainState);
        turn->step = 2;
      }
    } else if (SlgPressedCancel()) {
cancel1:
      SlgScrollToActor(g_slgActorIndex);
      func_0047AB60(mainState);
      turn->step = 8;
    }
    SlgDrawRangeMarkers();
    return 1;
  case 2:
    func_0047A320(mainState, a);
    if (D_00AF4C34 == 127) {
      if (a->side == 0) {
        D_00AF34DC = g_slgState.mapX; D_00AF34DE = g_slgState.mapY;
        D_00AF34B8 = SlgGetActorAtPoint(D_00AF34DC, D_00AF34DE);
        if (D_00AF34B8 == 0xffff || (unsigned)D_00AF34B8 == (int)g_slgActorIndex) { SlgDrawRangeMarkers(); return 1; }
      } else {
        int x = g_slgState.actors[g_aiTarget].x;
        int y = g_slgState.actors[g_aiTarget].y;
        D_00AF34DC = (short)(x >> 16); D_00AF34DE = (short)(y >> 16); D_00AF34B8 = g_aiTarget;
      }
      D_00AF4C34 = 0;
      a->facing = SlgGetFacingTowards(a, D_00AF34B8);
      SlgSnapToCell(&D_00AEADE8, D_00AF34DC, D_00AF34DE);
      SlgFindAttackArea(&D_00AF34DC, a, turn->attackKind);
      turn->step = 3;
    }
    SlgDrawRangeMarkers();
    break;
  case 3:
    func_0047A320(mainState, a);
    if (SlgPressedOk() || func_0046D990()) {
      if (a->side == 0) D_00AF34B8 = SlgGetActorAtPoint(g_slgState.mapX, g_slgState.mapY); else D_00AF34B8 = g_aiTarget;
      if (D_00AF34B8 != 0xffff && (unsigned)D_00AF34B8 != (int)g_slgActorIndex) {
        turn->flags = (turn->flags & 0xfff7) | 1;
        D_00AEADDC = 1;
        a->unit.targetIndex = (unsigned char)D_00AF34B8;
        a->field_04 = (char)D_00AF34B8;
        if (SLG_ATTACK_RANGE(a->unitType, turn->attackKind).area == 0)
          g_slgState.actors[D_00AF34B8].facing = (a->facing - 2) & 3;
        func_0047AB60(mainState);
        D_00AF34C8 = 20;
        D_00AF34D4 = now;
        turn->step = 5;
      }
    } else if (SlgPressedCancel()) {
      if (SLG_ATTACK_RANGE(a->unitType, turn->attackKind).shape == 1) {
        func_0047AB60(mainState); turn->step = 8;
      } else { D_00AF4C34 = 3; turn->step = 11; }
    }
    SlgDrawRangeMarkers();
    break;
  case 11:
    if (D_00AF4C34 == 127) {
      turn->step = 0;
      return 1;
    }
wait:
    SlgDrawRangeMarkers();
    return 1;
  case 5:
    r = func_0047A320(mainState, a);
    if (r == 0) {
      SlgDrawRangeMarkers();
      break;
    }
    if (D_00AF34C8 <= frames) {
      D_00AF34C8 = 1;
      SlgHideActors();
      a->flags |= 0x8a;
      SlgSetActorState(a, 5);
      SlgApplyAction(a, 5);
      SlgPickAttackVoice(a);
      n = SlgHitActorsInArea(a);
      if (n == 0) {
        a->unit.attackKind = 0;
        SlgEndAttackFlags();
        D_00AEADDC = 0;
        SlgSetActorState(a, 7);
        return 0;
      }
      if (n == 1) {
        func_0046BA10(a);
      }
      n = SlgFindCharacterActor(0);
      if (g_slgState.actors[n].state == 14) {
        turn->step = 12;
        SlgSetActorState(a, 0);
        SlgDrawRangeMarkers();
        break;
      }
      turn->step = 6;
    }
    SlgDrawRangeMarkers();
    break;
  case 6:
    if (a->state == 7) {
      --D_00AF34C8;
      if (D_00AF34C8 == 0) {
        turn->flags |= 2;
        func_0047AC10();
        func_00478ED0(a);
        turn->step = 7;
        SlgDrawRangeMarkers();
        break;
      }
    } else {
      if (a->unit.attackKind != ATTACK_SPECIAL && g_slgAttackVoiceDue == 1 && g_slgAttackVoice != -1) {
        SlgPlayAttackVoice();
        g_slgAttackVoiceDue = 0;
        g_slgAttackVoice = -1;
      }
      SlgDrawRangeMarkers();
      break;
    }
    break;
  case 7:
    if (a->state == 0 || a->state == 8) {
      if (g_slgState.actors[SlgFindCharacterActor(0)].state == 14) {
        /* Ogami covered someone: the cover's over (and the game clears the covered one's, then reads it again: 0) */
        unsigned char* done = &g_slgState.actors[SlgFindCharacterActor(0)].unit.field_25;  /* (through a pointer, as the game's) */
        *done = 0;
        g_slgState.field_53D4 |= 0x10;
        g_slgState.covered = g_slgState.actors[SlgFindCharacterActor(0)].unit.covered;
        g_slgState.actors[SlgFindCharacterActor(0)].unit.covered = 0;
        func_00478ED0(&g_slgState.actors[g_slgState.actors[SlgFindCharacterActor(0)].unit.covered]);
      }
      a->unit.attackKind = 0;
      SlgApplyDamage(a);
      SlgEndAttackFlags();
      D_00AEADDC = 0;
      return 0;
    }
    break;
  case 8:
    if (D_00AF4C34 == 127) {
      SlgEndAttackFlags();
      turn->flags = turn->flags & 0xfffe;
      func_0047A310();
      return 2;
    }
    goto wait;
  case 12:
    n = SlgFindCharacterActor(0);
    if (g_slgState.actors[n].unit.field_25 != 0) {
      turn->step = 6;
      SlgSetActorState(a, 5);
    }
  }
  return 1;
}

/* The reach's display: shown again (0) or hidden (3). */
void func_0047AB50(int mainState) {
    D_00AF4C34 = 0;
}

void func_0047AB60(int mainState) { D_00AF4C34 = 3; }

/* The AI's attack: a normal or special one only (any other kind hangs here, as in the game). */
int AiAttack(int mainState, SlgActor* actor, SlgTurnState* turn)
{
  if (turn->attackKind != ATTACK_NORMAL && turn->attackKind != ATTACK_SPECIAL) {
    do {
    } while (1);
  }
  return SlgAttackCommand(mainState, actor, turn);
}

/* After an attack: the actors are shown again (SlgShowActors) and the attack's flags (1-8) of those in play cleared. */
void SlgEndAttackFlags(void)
{
  void SlgShowActors(void); void func_00478ED0(SlgActor*);
  SlgShowActors();
  for (short i = 0; i < (unsigned short)SLG_ACTOR_COUNT32; ++i) {
    if (g_slgState.actors[i].step != 255) {
      g_slgState.actors[i].flags &= ~15;
      if (g_slgState.actors[i].anime) func_00478ED0(&g_slgState.actors[i]);
    }
  }
}

/* The actors the attack hit (flag 1): their field_27[0] set (unclear). */
void func_0047AC10(void)
{
  short i = 0;
  if (i < (unsigned short)g_slgState.actorCount) {
    unsigned int limit;
    do {
      if (g_slgState.actors[i].flags & 1) g_slgState.actors[i].unit.field_27[0] = 1;
      limit = *(volatile unsigned int*)&g_slgState.actorCount;   /* (re-read before ++i, as the game does) */
      ++i;
    } while (i < (int)(limit & 65535));
  }
}

/* The battle's variables cleared: the falls and the kills of each character, and variable 72 (unclear). */
void SlgClearBattleVars(void)
{
  void SlgSetMacroVar(int, unsigned short);
  int* p = &g_slgFallVars[1];
  do { SlgSetMacroVar(*p, 0); ++p; } while ((int)p < (int)&g_kabauMessages);
  p = &g_slgKillVars[1];
  do { SlgSetMacroVar(*p, 0); ++p; } while ((int)p < (int)&g_slgFallVars);
  SlgSetMacroVar(72, 0);
}

/* The damage: each actor the attack hit (flag 1) loses its damage's hp and gains kiai (unit.pair holds the kiai the hit
   gives; not for Iris's special, which heals); one whose hp runs out falls (state 15): a Flower Division unit's fall,
   or the attacker's kill, counted in its character's variable. 1 if any fell. */
int SlgApplyDamage(SlgActor* attacker)
{
  void SlgSetActorState(SlgActor*, int);
  int SlgSetMacroVar(...);
  int SlgGetMacroVar(int);
  short i = 0, fallen = 0;
  if (fallen < (unsigned short)g_slgState.actorCount) {
    do {
      if (g_slgState.actors[i].flags & 1) {
        g_slgState.actors[i].unit.hp -= SLG_DAMAGE(g_slgState.actors[i]);
        if (g_slgState.actors[i].unit.hp < 0) g_slgState.actors[i].unit.hp = 0;
        if (g_slgState.actors[i].unit.hp > g_slgState.actors[i].unit.maxHp) g_slgState.actors[i].unit.hp = g_slgState.actors[i].unit.maxHp;
        if (g_slgState.actors[i].unit.hp <= 0) {
          if (!g_slgState.actors[i].side && g_slgState.actors[i].character) SlgSetMacroVar(g_slgFallVars[g_slgState.actors[i].character], 1);
          else if (!attacker->side && attacker->character) {
            unsigned kills = SlgGetMacroVar(g_slgKillVars[attacker->character]);
            SlgSetMacroVar(g_slgKillVars[attacker->character], (kills & 65535) + 1);
          }
          SlgSetActorState(&g_slgState.actors[i], 15);
          g_slgState.felledBy = attacker->index;
          g_slgState.actors[i].flags |= 0x20;
          ++fallen;
        }
        if (attacker->character != 4 || attacker->unit.attackKind != ATTACK_SPECIAL) g_slgState.actors[i].unit.kiai += g_slgState.actors[i].unit.pair;
        if (g_slgState.actors[i].unit.kiai > g_slgState.actors[i].unit.maxKiai) g_slgState.actors[i].unit.kiai = g_slgState.actors[i].unit.maxKiai;
      }
      unsigned limit = *(unsigned*)&g_slgState.actorCount;   /* (read as 32 bits, as the game does) */
      ++i;
      if (i >= (int)(limit & 65535)) break;
    } while (1);
    if (fallen) return 1;
  }
  return 0;
}

/* The heal command (mode 9): shows the reach (SlgFindActorCells's 6), waits for an actor; it is healed (state 12, which
   shows its life gauge; its attackKind keeps the healer). 0: done, 2: cancelled, 1: going on. */
int SlgHealCommand(int mainState, SlgActor* actor, SlgTurnState* turn)
{
  extern short D_00AF34E0, D_00AF34E2, D_00AF34F0;
  void SlgScrollToActor(int);
  int SlgFindActorCells(...);
  short SlgGetActorAtPoint(int, int);
  switch (turn->step) {
  case 0: turn->step = 2; break;
  case 2:
    D_00AF34E0 = (short)(actor->x >> 16);
    D_00AF34E2 = (short)(actor->y >> 16);
    SlgSnapToCell(&D_00AEADE8, D_00AF34E0, D_00AF34E2);
    SlgFindActorCells(actor, 6, 0); D_00AF4C34 = 0; ++turn->step; break;
  case 3:
    if (SlgPressedOk() || func_0046D990()) {
      D_00AF34B8 = SlgGetActorAtPoint(g_slgState.mapX, g_slgState.mapY);
      if (D_00AF34B8 != 65535) { D_00AF4C34 = 3; ++turn->step; }
    } else if (SlgPressedCancel()) { SlgScrollToActor(g_slgActorIndex); D_00AF4C34 = 3; turn->step = 7; }
    SlgDrawRangeMarkers(); return 1;
  case 4: if (D_00AF4C34 == 127) ++turn->step; SlgDrawRangeMarkers(); return 1;
  case 5:
    D_00AF34F0 = D_00AF34B8;
    SlgSetActorState(&g_slgState.actors[D_00AF34B8], 12);
    g_slgState.actors[D_00AF34B8].unit.attackKind = actor->index;
    turn->flags = (turn->flags & 0xfff7) | 1; D_00AF4C34 = 3; ++turn->step; break;
  case 6:
    if (g_slgState.actors[D_00AF34F0].state != 0 && g_slgState.actors[D_00AF34F0].state != 8) break;
    turn->flags = (turn->flags & 0xfffe) | 8; return 0;
  case 7: if (D_00AF4C34 == 127) return 2; SlgDrawRangeMarkers(); return 1;
  }
  return 1;
}

/* The AI's heal: of the actor it chose (g_aiAlly). 0 once over. */
int AiHeal(int mainState, SlgActor* actor, SlgTurnState* turn)
{
  extern int D_00AF34EC; extern short g_aiAlly;   /* (D_00AF34EC: stored as 16 bits, read as 32 and masked) */
  switch (turn->step) {
  case 0:
    *(short*)&D_00AF34EC = g_aiAlly;
    g_slgState.actors[D_00AF34EC & 0xffff].unit.attackKind = actor->index;
    SlgSetActorState(&g_slgState.actors[D_00AF34EC & 0xffff], 12);
    ++turn->step;
    break;
  case 1:
    if (g_slgState.actors[D_00AF34EC & 0xffff].state == 0 || g_slgState.actors[D_00AF34EC & 0xffff].state == 8) return 0;
    break;
  }
  return 1;
}

/* Mode 22: the actor heals itself (state 12; unclear when). 0 once over. */
int SlgSelfHealCommand(int mainState, SlgActor* actor, SlgTurnState* turn)
{
  switch (turn->step) {
  case 0: SlgSetActorState(actor, 12); turn->flags = (turn->flags & 0xfff7) | 1; turn->step++; break;
  case 1: if (actor->state == 0 || actor->state == 8) { turn->flags = (turn->flags & 0xfffe) | 8; return 0; } break;
  }
  return 1;
}

extern unsigned int D_00AF34E4, D_00AF34C4;     /* the actor looked at (stored as 16 bits) */
unsigned short SlgGetCellActor(...);
void SlgFindCharacterMoveCells(unsigned short, void*, unsigned short);
void SlgFindThreatCells(void*, SlgActor*, int);
int SlgPressedInfo(...), SlgPlaySe(...);

/* A unit's info (modes 0xB and 0x15: info pressed on it): its move's reach, then (info again) its attack's
   (SlgFindThreatCells); info closes it. 0 once closed. */
int SlgUnitInfoCommand(SlgTurnState* turn)
{
  short pos[2];
  switch (turn->step) {
  case 0: {
    short x, y;
    unsigned short id = SlgGetCellActor(&g_slgState.cursorCell);
    *(unsigned short*)&D_00AF34E4 = id; *(unsigned short*)&D_00AF34C4 = id;
    y = (short)(g_slgState.actors[id].y >> 16);
    x = (short)(g_slgState.actors[id].x >> 16);
    pos[0] = x; pos[1] = y;
    SlgSnapToCell(&D_00AEADE8, pos[0], pos[1]);
    SlgFindCharacterMoveCells(g_slgState.actors[id].character, pos, SLG_REACH(g_slgState.actors[id]));
    D_00AF4C34 = 0; turn->step = turn->step + 1;
    break;
  }
  case 1:
    if (SlgPressedInfo()) { SlgPlaySe(0xf); D_00AF4C34 = 3; turn->step = turn->step + 1; }
    break;
  case 2:
    if (D_00AF4C34 == 0x7f) {
      short x, y;
      x = (short)(g_slgState.actors[D_00AF34E4 & 0xffff].x >> 16);
      y = (short)(g_slgState.actors[D_00AF34E4 & 0xffff].y >> 16);
      pos[0] = x; pos[1] = y;
      SlgSnapToCell(&D_00AEADE8, pos[0], pos[1]);
      SlgFindThreatCells(pos, &g_slgState.actors[D_00AF34E4 & 0xffff], 0);
      D_00AF4C34 = 0; turn->step = turn->step + 1;
    }
    break;
  case 3:
    if (SlgPressedInfo()) { SlgPlaySe(0xf); D_00AF4C34 = 3; turn->step = 6; }
    break;
  case 4:
    if (SlgScrollStep(&g_slgState)) { turn->step = 3; }
    break;
  case 5:
    if (D_00AF4C34 == 0x7f) { turn->step = 0; }
    break;
  case 6:
    if (D_00AF4C34 == 0x7f) return 0;
    break;
  case 7:
    if (SlgScrollStep(&g_slgState)) {
      SlgSnapToCell(pos, (short)(g_slgState.actors[g_slgActorIndex].x >> 16), (short)(g_slgState.actors[g_slgActorIndex].y >> 16));
      SlgFindCharacterMoveCells(g_slgState.actors[g_slgActorIndex].character, pos, SLG_REACH(g_slgState.actors[g_slgActorIndex]));
      D_00AF4C34 = 0; turn->step = 1;
    }
    break;
  case 8:
    if (D_00AF4C34 == 0x7f && SlgScrollStep(&g_slgState)) turn->step = 0;
    break;
  }
  SlgDrawRangeMarkers();
  return 1;
}

/* The kiai command (mode 8): the actor gathers its spirit (state 11, its kiai gauge). 0 once over. */
int SlgKiaiCommand(int mainState, SlgActor* actor, SlgTurnState* turn)
{
  switch (turn->step) {
  case 0: SlgSetActorState(actor, 11); turn->step = 1; turn->flags = (turn->flags & 0xfff7) | 1; break;
  case 1: if (actor->state == 8) { turn->flags = (turn->flags & 0xfffe) | 8; return 0; } break;
  }
  return 1;
}

/* The defend command (mode 10): the actor defends (flag 0x40, state 13). 0 once over. */
int SlgDefendCommand(int mainState, SlgActor* actor, SlgTurnState* turn)
{
  switch (turn->step) {
  case 0: turn->step = 1; break;
  case 1: actor->flags |= 0x40; turn->flags = (turn->flags & 0xfff7) | 1; SlgSetActorState(actor, 13); D_00AF4C34 = 3; turn->step = 2; break;
  case 2: if (actor->state == 0 || actor->state == 8) { turn->flags = (turn->flags & 0xfffe) | 8; return 0; } break;
  }
  return 1;
}

/* The AI's defence: the acting actor defends. 0 once over. */
int AiDefend(int mainState, SlgActor* actor, SlgTurnState* turn)
{
  extern unsigned short D_00AF34C6;
  switch (turn->step) {
  case 0:
    D_00AF34C6 = g_slgActorIndex;
    SlgSetActorState(&g_slgState.actors[D_00AF34C6], 13);
    g_slgState.actors[D_00AF34C6].flags |= 0x40;
    ++turn->step;
    break;
  case 1:
    if (g_slgState.actors[D_00AF34C6].state == 0 || g_slgState.actors[D_00AF34C6].state == 8) return 0;
    break;
  }
  return 1;
}

/* The pair attack (mode 0x19, ATTACK_GATTAI): shows its reach, waits for an enemy on it, then every actor is shown
   and the pair attacks (state 0x13, GattaiAttack), the hits and the damage as an attack's. 0: done, 2: cancelled. */
int SlgGattaiCommand(SlgTurnState* turn, SlgActor* actor)
{
  int SlgFindSquareAround(...);
  short SlgFindNearestReachActor(...);
  void SlgScrollToActor(int);
  short SlgGetActorAtPoint(int, int);
  void SlgHideActor(SlgActor*);
  int SlgApplyAction(...), SlgSetEventFlag(...);
  void func_00478ED0(SlgActor*);
  switch (turn->step) {
  case 0: {
    short x, y, pos[2];
    func_0047A310();
    actor->unit.pair = actor->character;
    x = (short)(actor->x >> 16);
    y = (short)(actor->y >> 16);
    pos[1] = y;
    actor->unit.attackKind = ATTACK_GATTAI;
    pos[0] = x;
    SlgSnapToCell(&D_00AEADE8, x, y);
    SlgFindSquareAround(pos, actor);
    SlgScrollToActor(SlgFindNearestReachActor(actor));
    SlgScrollStep(&g_slgState);
    D_00AF4C34 = 0;
    SlgDrawRangeMarkers();
    turn->step = 1;
    break;
  }
  case 1:
    if (SlgScrollStep(&g_slgState) != 0) turn->step = 2;
done:
    SlgDrawRangeMarkers();
    return 1;
  case 2: {
    if (SlgPressedCancel()) {
      D_00AF4C34 = 3;
      turn->step = 3;
      SlgDrawRangeMarkers();
      return 1;
    }
    if (SlgPressedOk()) {
      D_00AF34B8 = (unsigned short)SlgGetActorAtPoint(g_slgState.mapX, g_slgState.mapY);
      if (D_00AF34B8 != 0xffff) {
        if (g_slgState.actors[D_00AF34B8].side != actor->side) {
          D_00AF4C34 = 3;
          turn->step = 4;
          SlgDrawRangeMarkers();
          return 1;
        }
      }
    }
    SlgDrawRangeMarkers();
    return 1;
  }
  case 3:
    if (D_00AF4C34 == 0x7f) return 2;
    SlgDrawRangeMarkers();
    return 1;
  case 4: {
    short i;
    if (D_00AF4C34 != 0x7f) {
      SlgDrawRangeMarkers();
      return 1;
    }
    for (i = 0; i < (unsigned short)SLG_ACTOR_COUNT32; ++i) {
      if (&g_slgState.actors[i] != actor) {
        g_slgState.actors[i].flags &= ~0x80;
        SlgHideActor(&g_slgState.actors[i]);
      }
    }
    actor->flags |= 0x8a;
    turn->flags = (turn->flags & 0xfff7) | 1;
    D_00AEADDC = 1;
    SlgSetActorState(actor, 0x13);
    SlgApplyAction(actor, 0x13);
    SlgHitActorsInArea(actor);
    turn->step = 5;
    goto done;
  }
  case 5:
    if (actor->state != 0) {
      SlgDrawRangeMarkers();
      return 1;
    }
    turn->flags = (turn->flags & 0xfffe) | 0xa;
    D_00AEADDC = 0;
    func_0047AC10();
    turn->step = 6;
    SlgDrawRangeMarkers();
    return 1;
  case 6: {
    short i;
    if (actor->state != 0 && actor->state != 8) return 1;
    SlgSetEventFlag(actor->character + 0x3b7);
    SlgApplyDamage(actor);
    SlgEndAttackFlags();
    func_00478ED0(actor);
    i = SlgFindCharacterActor(0);
    func_00478ED0(&g_slgState.actors[i]);
    return 0;
  }
  }
  return 1;
}

int SlgKabauSteps(SlgActor* actor, SlgTurnState* turn);

/* Ogami's cover command (mode 0xE, "kabau"). */
int SlgKabauCommand(SlgActor* actor, SlgTurnState* turn)
{
  return SlgKabauSteps(actor, turn);
}

/* Its steps: shows who Ogami covers now (flag 16), waits for an ally (Ogami himself: no one), then his line to them
   (g_kabauMessages's message). 0: done, 2: cancelled. */
int SlgKabauSteps(SlgActor* actor, SlgTurnState* turn)
{
  extern unsigned short D_00AF34EE;     /* the ally picked */
  int SlgFaceMessage(unsigned short, unsigned short);
  void SlgScrollToActor(int);
  int SlgFindActorCells(...);
  short SlgGetActorAtPoint(int, int);
  switch (turn->step) {
  case 0: {
    SlgScrollToActor(SlgFindCharacterActor(0));
    short i = 0;
    if (i < (unsigned short)g_slgState.actorCount) do {
      if (g_slgState.actors[i].flags & 16) SlgScrollToActor(i);
      unsigned limit = *(unsigned*)&g_slgState.actorCount;   /* (read as 32 bits, as the game does) */
      ++i;
      if (i >= (int)(limit & 65535)) break;
    } while (1);
    SlgFindActorCells(actor, 5, 0); D_00AF4C34 = 0; turn->step = 100;
    break; }
  case 100: if (SlgScrollStep(&g_slgState)) turn->step = 1; break;
  case 1:
    if (!SlgPressedOk() && !func_0046D990()) {
      if (SlgPressedCancel()) { SlgScrollToActor(g_slgActorIndex); D_00AF4C34 = 3; turn->step = 3; }
    } else {
      short i = 0;
      if (i < (unsigned short)g_slgState.actorCount) {
        unsigned limit;
        do {
          g_slgState.actors[i].flags &= ~16;
          ++i;
          limit = *(volatile unsigned*)&g_slgState.actorCount;   /* (re-read after ++i, as the game does) */
        } while (i < (int)(limit & 65535));
      }
      D_00AF34EE = SlgGetActorAtPoint(g_slgState.mapX, g_slgState.mapY);
      if (D_00AF34EE != 65535) {
        if (D_00AF34EE == actor->index) { SlgScrollToActor(g_slgActorIndex); D_00AF4C34 = 3; turn->step = 2; }
        else { D_00AF4C34 = 3; g_slgState.actors[D_00AF34EE].flags |= 16; ++turn->step; }
      }
    } break;
  case 2: if (D_00AF4C34 == 127 && SlgFaceMessage(*g_slgState.faces, g_kabauMessages[g_slgState.actors[D_00AF34EE].character])) return 0; break;
  case 3: if (D_00AF4C34 == 127) return 2; break;
  }
  SlgDrawRangeMarkers();
  return 1;
}
