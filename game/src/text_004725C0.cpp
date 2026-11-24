/* 57 functions from 0x004725C0 to 0x004741B0: one original object (its .data from 0x544DE0, its .bss from 0xAF22F8,
   its 1/65536.0 in .rdata at 0x51E880). The SLG's helpers: the actors an attack hits ("DamageMember") and their
   damage gauges ("SakuraSlgFunc::DamageGage"), the anime objects of units and effects and the tasks that run them
   ("AutoPtnChg"), key-framed paths, the screen's scroll to a point, 16.16 arithmetic. */
#include "common.h"
#include <windows.h>
#include "string.h"
#include <stdlib.h>
#include "math.h"
#include "stdlib.h"
#include "slg.h"

/* A path of key frames (SlgStartPath): {x, y, frames} shorts, ended by frames <= 0. */
struct SlgPath {
    short* key;                     /* +0x00 the key being moved to */
    int x, y;                       /* +0x04 now, 16.16 over the divisors */
    int dx, dy;                     /* +0x0C a frame's step */
    short divX, divY;               /* +0x14 */
    short keyX, keyY;               /* +0x18 the key's position */
    short frames;                   /* +0x1C left to the key (-1: done) */
    short index;                    /* +0x1E the key's number */
};
LAYOUT_CHECK(SlgPath, sizeof(SlgPath) == 0x20 && OFFSET_IS(SlgPath, frames, 0x1C));

/* An attack's effect (0xA0 bytes, SlgNewAttackFx; region F's attacks fill it). */
struct SlgAttackFx {
    int pad_00;
    int sprites;                    /* +0x04 the unit type's effect sprites (SlgLoadUnitImages) */
    int sprites2;                   /* +0x08 the second ones */
    SlgActor* actor;                /* +0x0C the attacker */
    char pad_10[8];
    int field_18, field_1C;         /* +0x18 */
    char pad_20[0x28];
    SlgAnime* parts[16];        /* +0x48 (unclear how many) */
    short field_88, field_8A;       /* +0x88 (-1 at first) */
    char field_8C, field_8D;        /* +0x8C */
    short numParts;                 /* +0x8E */
    char pad_90[0x10];
};
LAYOUT_CHECK(SlgAttackFx, sizeof(SlgAttackFx) == 0xA0 && OFFSET_IS(SlgAttackFx, parts, 0x48) &&
             OFFSET_IS(SlgAttackFx, numParts, 0x8E));

/* Its data, in the order the game has it. */
int D_00544DE0[2] = {0x10000, 0x10000};   /* (nothing refers to it by its address) */

SlgActor* g_slgAttacker = 0;     /* the actor whose attack it is (its position: the damage members' order) */
signed char g_slgDamageCount = 0;   /* how many actors the attack hits */
char D_00AF22FD = 0;      /* (nothing refers to it by its address) */
char D_00AF22FE = 0;      /* (nothing refers to it by its address) */
char D_00AF22FF = 0;
signed char g_slgDamageMembers[72] = {0};   /* the actors it hits, the nearest first (-1 after them) */
int D_00AF2348 = 0;       /* the numbers of the "AutoPtnChg" tasks' names */
int D_00AF234C = 0;       /* "AutoPtnChg2"'s */
int g_slgDamageGageRunning = 0;       /* 1 while the damage gauges' task runs */
int D_00AF2354 = 0;       /* (nothing refers to it by its address) */
extern int g_slgCellHeights[];

int SlgLoadUnitImages(...), SlgStartAutoPtnChg(...), SetHandleCallback(...), SetFixTasksAlpha(...);
SlgTask* SlgStartDataTask(SlgTaskProc proc, int size, const char* name);
void SlgUnitAutoPtnChgDone(int);
void SlgEndDataTask(SlgTask* task);
void SlgToneChangeTask(SlgTask* task);
void SlgSetPlaneAlpha(int plane, int alpha);

/* "DamageMember": the actors an attack hits (flags 0x2000 and 1), up to SlgCountFlag1Actors's count, sorted by their
   distance from the attacker (g_slgAttacker). */
short SlgFindDamageMembers(void)
{
    int SlgCountFlag1Actors(...), DebugTrace0(...), DebugTrace1(...);
    int left = (short)SlgCountFlag1Actors();
    int n = 0, c = 0;
    SlgActor* q = g_slgState.actors;
    do {
        if ((q->flags & 0x2000) && (q->flags & 1)) {
            g_slgDamageMembers[n++] = c;
            if (--left <= 0) break;
        }
        q++;
        c++;
    } while ((int)&q->flags < (int)&g_slgState.actors[64].flags);   /* (a signed comparison of the addresses, as the game's) */
    int origin[2];
    memcpy(origin, &g_slgAttacker->x, 8);
    for (int i = 0; i < n - 1; ++i) {
        int best = i;
        int c0 = g_slgDamageMembers[i];
        register SlgActor* p0 = &g_slgState.actors[c0];
        int d = abs(p0->x - origin[0]) + abs(p0->y - origin[1]);
        for (int j = i + 1; j < n; ++j) {
            int c2 = g_slgDamageMembers[j];
            register SlgActor* p2 = &g_slgState.actors[c2];
            int e = abs(p2->x - origin[0]) + abs(p2->y - origin[1]);
            if (d > e) { best = j; d = e; }
        }
        if (best != i) { g_slgDamageMembers[i] = g_slgDamageMembers[best]; g_slgDamageMembers[best] = c0; }
    }
    if (n < 0x40) { for (int z = n; z < 64; ++z) g_slgDamageMembers[z] = -1; }
    g_slgDamageCount = n;
    DebugTrace0("DamageMember\n");
    for (int k = 0; k < n; ++k) DebugTrace1("%4d ", g_slgDamageMembers[k]);
    DebugTrace0("\n");
    return n;
}

/* The place in the damage members of the actor whose field_05 (its index) is c, or -1. */
int SlgFindDamageMember(char c)
{
    short n = (signed char)g_slgDamageCount;
    int i;
    for (i = 0; (short)i < n; ++i) {
        if ((char)g_slgState.actors[g_slgDamageMembers[(short)i]].index == c) break;
    }
    if ((short)i == n) return -1;
    return i;
}

/* Sets flag 4 on the damage members (unclear). */
void func_004727E0()
{
    short n = g_slgDamageCount;
    if (n > 0) {
        signed char* p = g_slgDamageMembers;
        int i = n;
        do { g_slgState.actors[*p].flags |= 4; p++; } while (--i);
    }
}

/* Starts a path at its first key, the positions divided by (divX, divY). */
void SlgStartPath(SlgPath* p, short* keys, short divX, short divY)
{
    p->key = keys;
    p->divX = divX;
    p->divY = divY;
    p->keyX = keys[0];
    p->keyY = keys[1];
    p->frames = keys[2];
    p->index = 0;
    p->dx = 0;
    p->dy = 0;
    p->x = (p->keyX << 16) / divX;
    p->y = (p->keyY << 16) / divY;
}

/* Moves a path on a frame (on to the next key when one is reached); 0 once it's done. */
int SlgMovePath(SlgPath* p)
{
    if (p->frames < 0) return 0;
    if (--p->frames == 0) {
        short* q = p->key;
        ++p->index;
        q += 3;
        p->key = q;
        p->frames = q[2];
        if (p->frames > 0) {
            int x = (p->keyX << 16) / p->divX;
            int y = (p->keyY << 16) / p->divY;
            p->x = x;
            p->y = y;
            p->keyX = q[0];
            p->keyY = q[1];
            p->dx = ((p->keyX << 16) / p->divX - x) / p->frames;
            p->dy = ((p->keyY << 16) / p->divY - y) / p->frames;
            return 1;
        }
        p->frames = -1;
        return 0;
    }
    p->x += p->dx;
    p->y += p->dy;
    return 1;
}

int GeneralManeger(...);
SlgTask* SlgStartTask(int (*owner)(...), SlgTaskProc proc, const char* name);
int SlgIsTaskAlive(SlgTask* task);
void SlgEndTask(SlgTask* task);
int SlgMoveAnime(...);
int StopAnime(...);

/* Starts an SLG task whose data[0] is size bytes (zeroed); 0 if it can't. */
SlgTask* SlgStartDataTask(SlgTaskProc proc, int size, const char* name)
{
    int n = (size + 3) / 4 * 4;
    void* p = (void*)::operator new(n);
    if (!p) return 0;
    memset(p, 0, n);
    SlgTask* task = SlgStartTask(GeneralManeger, proc, name);
    if (!SlgIsTaskAlive(task)) { ::operator delete((void*)p); return 0; }
    task->data[0] = p;
    return task;
}

/* The same with an anime object (SlgAnime) for data[0]. */
SlgTask* SlgStartAnimeTask(SlgTaskProc proc, const char* name)
{
    void* p = (void*)::operator new(0x48);
    SlgTask* task;
    if (p == 0) { return 0; }
    memset(p, 0, 0x48);
    task = SlgStartTask(GeneralManeger, proc, name);
    if (!SlgIsTaskAlive(task)) { ::operator delete((void*)((int)p)); return 0; }
    task->data[0] = p;
    return task;
}

/* The same with size bytes for data[0], whose first word is an anime object. */
SlgTask* SlgStartAnimeDataTask(SlgTaskProc proc, int size, const char* name)
{
    int n = (size + 3) / 4 * 4;
    void* p = (void*)::operator new(0x48);
    if (!p) return 0;
    memset(p, 0, 0x48);
    void* q = (void*)::operator new(n);
    if (!q) { ::operator delete((void*)p); return 0; }
    memset(q, 0, n);
    SlgTask* task = SlgStartTask(GeneralManeger, proc, name);
    if (!SlgIsTaskAlive(task)) { ::operator delete((void*)p); ::operator delete((void*)q); return 0; }
    task->data[0] = q;
    *(void**)q = p;
    return task;
}

/* Ends a task of SlgStartAnimeTask: its anime stopped, its object freed. */
void SlgEndAnimeTask(SlgTask* task)
{
    StopAnime(&((SlgAnime*)task->data[0])->handle);
    ::operator delete((void*)task->data[0]);
    task->data[0] = 0;
    SlgEndTask(task);
}

void SlgEndDataTask(SlgTask* task) { SlgEndTask(task); }

/* Ends a task of SlgStartAnimeDataTask. */
void SlgEndAnimeDataTask(SlgTask* task)
{
    StopAnime(&(*(SlgAnime**)task->data[0])->handle);
    ::operator delete((void*)*(SlgAnime**)task->data[0]);
    *(SlgAnime**)task->data[0] = 0;
    SlgEndTask(task);
}

/* Makes an attack's effect for its actor: its unit type's two effect sprites for its attack's kind (the unit's
   attackKind); without them the attack's step back at once (SlgSkipAttack) and 0. */
SlgAttackFx* SlgNewAttackFx(SlgActor* actor)
{
    int SlgGetAttackBodySet(...);
    int SlgGetAttackEffectSet(...);
    int SlgSkipAttack(...);
    int SlgReleaseImages(...);
    SlgAttackFx* fx = (SlgAttackFx*)::operator new(0xa0);
    int kind = actor->unit.attackKind;
    fx->actor = actor;
    fx->sprites = SlgLoadUnitImages(actor->unitType, SlgGetAttackBodySet(kind));
    int sprites2 = SlgLoadUnitImages(actor->unitType, SlgGetAttackEffectSet(kind));
    int sprites = fx->sprites;
    fx->field_8A = -1;
    fx->field_88 = -1;
    fx->sprites2 = sprites2;
    fx->field_8D = 0;
    fx->field_8C = 0;
    fx->field_1C = 0;
    fx->field_18 = 0;
    if (sprites == 0 || sprites2 == 0) {
        SlgReleaseImages(&fx->sprites);
        SlgReleaseImages(&fx->sprites2);
        ::operator delete((void*)fx);
        fx = 0;
        SlgSkipAttack(actor);
    }
    return fx;
}

/* Frees an attack's effect. */
void SlgFreeAttackFx(SlgAttackFx* fx)
{
    int SlgReleaseImages(...);
    if (fx->sprites != 0) SlgReleaseImages(&fx->sprites);
    if (fx->sprites2 != 0) SlgReleaseImages(&fx->sprites2);
    ::operator delete((void*)fx);
}

/* Makes count anime objects (at src's position and depth, if any). */
void SlgNewAnimes(SlgAnime** dst, SlgAnime* src, int count)
{
    if (0 < count) {
        int n = count;
        do {
            *dst = (SlgAnime*)::operator new(0x48);
            memset(*dst, 0, 0x48);
            if (src != 0) {
                SlgAnime* d = *dst;
                d->x = src->x;
                d->y = src->y;
                (*dst)->depth = src->depth;
            }
            (*dst)->flags = 0;
            (*dst)->timer = 0;
            (*dst)->userState = 0;
            ++dst;
        } while (--n != 0);
    }
}

/* Frees n anime objects (their animes stopped). */
void SlgFreeAnimes(SlgAnime** p, int n)
{
    for (int i = 0; i < n; ++i) {
        int* anime = &p[i]->handle;
        if (*anime) StopAnime(anime);
        ::operator delete((void*)p[i]);
    }
}

void SlgAutoPtnChgTask(SlgTask* task);
void SlgAutoPtnChg2Task(SlgTask* task);
int SlgPlayAnimeFlip(...), SlgPlayAnimeOnce(...);

/* Starts an "AutoPtnChg" task: an anime of sprites (pattern a) at pos and depth z, that ends with its anime. */
SlgTask* SlgStartAutoPtnChg(short a, int* pos, short z, int d, int sprites, int f)
{
    char name[256];
    wsprintfA(name, "AutoPtnChg:No%d", D_00AF2348);
    D_00AF2348++;
    SlgTask* task = SlgStartAnimeTask(SlgAutoPtnChgTask, name);
    if (task != 0) {
        SlgAnime* o = (SlgAnime*)task->data[0];
        task->field_10 = 0;
        o->depth = z;
        o->x = pos[0];
        o->y = pos[1];
        SlgPlayAnimeFlip(sprites, (int)a, o, f, d);
        SlgPlayAnimeOnce(&o->handle);
    }
    return task;
}

/* Its task: moves the anime with the map (SlgMapPointToScreen: to the screen), ends when it has. */
void SlgAutoPtnChgTask(SlgTask* task)
{
    int SlgMapPointToScreen(...);
    char screen[8];
    if (!task->state) task->state = 1;
    SlgMapPointToScreen(screen, &((SlgAnime*)task->data[0])->x);
    SlgMoveAnime(((SlgAnime*)task->data[0])->handle, screen);
    if (!((SlgAnime*)task->data[0])->handle) SlgEndAnimeTask(task);
}

/* "AutoPtnChg2": the same, its position already the screen's. */
SlgTask* SlgStartAutoPtnChg2(short a, int* pos, short z, int d, int sprites, int f)
{
    char name[256];
    wsprintfA(name, "AutoPtnChg2:No%d", D_00AF234C);
    D_00AF234C++;
    SlgTask* task = SlgStartAnimeTask(SlgAutoPtnChg2Task, name);
    if (task != 0) {
        SlgAnime* o = (SlgAnime*)task->data[0];
        task->field_10 = 0;
        o->depth = z;
        o->x = pos[0];
        o->y = pos[1];
        SlgPlayAnimeFlip(sprites, (int)a, o, f, d);
        SlgPlayAnimeOnce(&o->handle);
    }
    return task;
}

void SlgAutoPtnChg2Task(SlgTask* task)
{
    if (task->state == '\0') task->state = 1;
    SlgMoveAnime(((SlgAnime*)task->data[0])->handle, &((SlgAnime*)task->data[0])->x);
    if (((SlgAnime*)task->data[0])->handle == 0) SlgEndAnimeTask(task);
}

/* What SlgUnitAutoPtnChgDone gets when the anime ends: the sprites to free and the variable holding the anime's handle. */
struct SpritesAnimeRef {
    int sprites;    /* +0x00 SlgLoadUnitImages's */
    int* handle;    /* +0x04 the SlgAnime's handle, cleared */
};

/* SlgStartAutoPtnChg with the actor's unit type's sprites n, freed when the anime ends (SlgUnitAutoPtnChgDone). */
SlgTask* SlgStartUnitAutoPtnChg(int a0, int a1, int a2, int a3, SlgActor* actor, int n, int a6)
{
    int sprites = SlgLoadUnitImages((int)actor->unitType, n);
    SlgTask* task = (SlgTask*)SlgStartAutoPtnChg(a0, a1, a2, a3, sprites, a6);
    SpritesAnimeRef* ref = (SpritesAnimeRef*)::operator new(sizeof(SpritesAnimeRef));
    ref->sprites = sprites;
    ref->handle = (int*)&((SlgAnime*)task->data[0])->handle;
    SetHandleCallback(((SlgAnime*)task->data[0])->handle, &SlgUnitAutoPtnChgDone, ref);
    return task;
}

/* The callback: the anime handle cleared, the sprites freed. */
void SlgUnitAutoPtnChgDone(int data)
{
    int SlgReleaseImages(...);
    SpritesAnimeRef* ref = (SpritesAnimeRef*)data;
    *ref->handle = 0;
    SlgReleaseImages(ref);
    ::operator delete(ref);
}

/* SlgStartAutoPtnChg2's. */
SlgTask* SlgStartUnitAutoPtnChg2(int a0, int a1, int a2, int a3, SlgActor* actor, int n, int a6)
{
    SlgTask* SlgStartAutoPtnChg2(...);
    int sprites = SlgLoadUnitImages((int)actor->unitType, n);
    SlgTask* task = SlgStartAutoPtnChg2(a0, a1, a2, a3, sprites, a6);
    SpritesAnimeRef* ref = (SpritesAnimeRef*)::operator new(sizeof(SpritesAnimeRef));
    ref->sprites = sprites;
    ref->handle = (int*)&((SlgAnime*)task->data[0])->handle;
    SetHandleCallback(((SlgAnime*)task->data[0])->handle, &SlgUnitAutoPtnChgDone, ref);
    return task;
}
/* Scatters count "AutoPtnChg2" animes (pattern a) around actor id's feet raised by height: random within width x
   depth, a quarter turn apart, a random frame of frames. */
void func_00473050(int a, short count, short id, unsigned height, unsigned short width, unsigned short depth,
                   unsigned short frames, int sprites, int f)
{
    int SlgMapPointToScreen(...), SetAnimeOverrideDuration(...), HideAnime(...);
    SlgTask* SlgStartAutoPtnChg2(int, int*, short, int, int, int);
    unsigned SlgRand27();
    int pos[2], base[2];
    int index = id;
    SlgMapPointToScreen(base, &g_slgState.actors[index].x);
    base[1] += -(height & 65535) << 16;
    unsigned direction = SlgRand27() & 3;
    int total = (int)count;
    if (total > 0) {
        int n = total;
        do {
            pos[0] = width ? (SlgRand27() % width) << 16 : 0;
            pos[1] = depth ? (SlgRand27() % depth) << 16 : 0;
            switch (direction) {
            case 2: pos[0] = -pos[0];
            case 0: pos[1] = -pos[1]; break;
            case 1: pos[0] = -pos[0]; break;
            }
            pos[0] += base[0];
            pos[1] += base[1];
            direction = (direction + 1) & 3;
            int delta = (SlgRand27() & 1) ? 1 : -1;
            SlgTask* task = SlgStartAutoPtnChg2(a, pos, ((SlgAnime*)g_slgState.actors[index].anime)->depth + delta, 0, sprites, f);
            if (task && frames) {
                SetAnimeOverrideDuration(((SlgAnime*)task->data[0])->handle, SlgRand27() % frames);
                HideAnime(((SlgAnime*)task->data[0])->handle);
            }
        } while (--n);
    }
}

/* Moves an effect's n parts with it (the first's anime finished, the others' too or hidden); the parts still
   running. */
short SlgMoveFxParts(SlgAnime** p, short n)
{
    int IsAnimeFinished(...);
    int IsAnimeEnded(...);
    SlgMoveAnime((*p)->handle, &(*p)->x);
    if (IsAnimeFinished((*p)->handle)) (*p)->userState = 0x80;
    short r;
    if ((char)(*p)->userState == -128) r = n - 1;
    else r = n;
    int total = n;
    if (total > 1) {
        ++p;
        int count = total - 1;
        do {
            SlgMoveAnime((*p)->handle, &(*p)->x);
            if (!((*p)->flags & 1)) {
                int a = (*p)->handle;
                if (!a || IsAnimeFinished(a)) --r;
            } else if (IsAnimeEnded((*p)->handle)) --r;
            if (IsAnimeFinished((*p)->handle)) (*p)->userState = 0x80;
            ++p;
        } while (--count);
    }
    return r;
}

/* The screen's scroll (text_00474EF0's .bss): its target, its step a frame, where it started, where it is, when, in
   how many frames (16.16, the screen's top left). */
extern int g_slgScrollTargetX, g_slgScrollStepX, g_slgScrollFromX, g_slgScrollBaseX, g_slgScrollTargetY, g_slgScrollStepY, g_slgScrollFromY, g_slgScrollBaseY, g_slgScrollStart, g_slgScrollFrames;
int GetGameTime(...);

/* An effect's count parts start their animes: pattern data[0] of images' first sprites for the first, of the
   second for the others (4 bytes each: the pattern, -, the depth's change), mirrored by direction mode. */
void SlgStartFxParts(SlgAnime** p, unsigned char* data, short count, char mode, SlgAttackFx* images, int flags)
{
    int SlgPlayAnime(...);
    short flip;
    unsigned short offset;
    switch (mode) {
    case 2: flip = 16; offset = 0; break;
    case 0: flip = 0; offset = 1; break;
    case 3: flip = 16; offset = 1; break;
    case 1: offset = 0; flip = 0; break;
    default: offset = 0; flip = 0;
    }
    (*p)->flip = flip;
    (*p)->depth += (short)((char*)data + offset)[2];
    (*p)->flags = 1;
    if ((*p)->handle) StopAnime(&(*p)->handle);
    (*p)->handle = SlgPlayAnime(images->sprites, (unsigned char)((char*)data + offset)[0], *p, flags);
    int total = count;
    if (total > 1) {
        char* q = (char*)data + offset;
        ++p;
        q += 4;
        int n = total - 1;
        do {
            (*p)->flip = flip;
            (*p)->flags = 0;
            (*p)->depth += (short)q[2];
            if ((*p)->handle) StopAnime(&(*p)->handle);
            (*p)->handle = SlgPlayAnime(images->sprites2, (unsigned char)q[0], *p, flags);
            q += 4;
            ++p;
            --n;
        } while (n);
    }
}

/* One part's: as SlgStartFxParts's others. */
void SlgStartFxPart(SlgAnime* p, unsigned char* q, signed char mode, SlgAttackFx* images, int flags)
{
    int SlgPlayAnime(...);
    unsigned short index;
    short flip;
    switch (mode) {
    case 2: flip = 16; index = 0; break;
    case 0: flip = 0; index = 1; break;
    case 3: flip = 16; index = 1; break;
    case 1: index = 0; flip = 0; break;
    default: index = 0; flip = 0; break;
    }
    int* out = &p->handle;
    p->flip = flip;
    p->flags = 0;
    if (*out) StopAnime(out);
    *out = SlgPlayAnime(images->sprites2, q[index], p, flags);
    p->depth += ((signed char*)q)[index + 2];
}

/* The effect's parts still running (as SlgMoveFxParts, without moving them; only its first part is tested). */
short SlgCountFxParts(int a, SlgAttackFx* fx)
{
    int IsAnimeEnded(...);
    int count = fx->numParts;
    if (IsAnimeEnded(fx->parts[0]->handle)) fx->parts[0]->userState = 128;
    int result;
    if (fx->parts[0]->userState == 128) result = count - 1;
    else result = count;
    for (int i = 1; i < count; ++i) {
        if (IsAnimeEnded(fx->parts[0]->handle)) --result;
    }
    return result;
}

/* Jumps the scroll to centre p. */
void SlgScrollJump(int* p)
{
    g_slgScrollTargetX = p[0] - 0x1400000;
    g_slgScrollStepX = g_slgScrollTargetX - (g_slgState.scrollX << 16);
    g_slgScrollFromX = g_slgState.scrollX << 16;
    g_slgScrollTargetY = p[1] - 0xf00000;
    g_slgScrollStepY = g_slgScrollTargetY - (g_slgState.scrollY << 16);
    g_slgScrollFromY = g_slgState.scrollY << 16;
    g_slgScrollBaseX = g_slgScrollFromX;
    g_slgScrollBaseY = g_slgScrollFromY;
    g_slgScrollStart = GetGameTime();
}

/* Scrolls over 16 frames to centre p raised by offset, kept within the map; 0 if it had to stop at an edge. */
int SlgScrollTo(int* p, short offset)
{
    short x = p[0] >> 16, y = p[1] >> 16;
    int ok = 1;
    if ((int)x - 320 > g_slgState.mapData->width - 640) { g_slgScrollTargetX = (g_slgState.mapData->width - 640) << 16; ok = 0; }
    else if ((int)x - 320 < 0) { g_slgScrollTargetX = 0; ok = 0; }
    else g_slgScrollTargetX = p[0] - 0x1400000;
    g_slgScrollFromX = g_slgState.scrollX << 16;
    g_slgScrollStepX = (g_slgScrollTargetX - g_slgScrollFromX) / 16;

    if ((int)y - offset - 240 > g_slgState.mapData->height - 480) { g_slgScrollTargetY = (g_slgState.mapData->height - 480) << 16; ok = 0; }
    else if ((int)y - offset - 240 < 0) { g_slgScrollTargetY = 0; ok = 0; }
    else g_slgScrollTargetY = p[1] - ((offset + 240) * 65536);
    g_slgScrollFromY = g_slgState.scrollY << 16;
    g_slgScrollStepY = (g_slgScrollTargetY - g_slgScrollFromY) / 16;
    g_slgScrollBaseX = g_slgScrollFromX;
    g_slgScrollBaseY = g_slgScrollFromY;
    g_slgScrollStart = GetGameTime();
    g_slgScrollFrames = 16;
    return ok;
}

/* The same, raised by the height of the cell under p (0x30 pixels a step). */
int SlgScrollToCell(int* p)
{
    int SlgCellAt(int*, int);
    int ok = 1;
    short x = p[0] >> 16, y = p[1] >> 16;
    short offset = (SlgCellAt(p, 0) & 31) * 48;
    int w = g_slgState.mapData->width - 640, left = x - 320;
    if (x - 320 > g_slgState.mapData->width - 640) { g_slgScrollTargetX = w << 16; ok = 0; }
    else if (left < 0) { g_slgScrollTargetX = 0; ok = 0; }
    else g_slgScrollTargetX = p[0] - 0x1400000;
    int sx = g_slgState.scrollX << 16;
    g_slgScrollFromX = sx;
    g_slgScrollStepX = (g_slgScrollTargetX - sx) / 16;
    int top = y - offset - 240, h = g_slgState.mapData->height - 480;
    if ((int)y - offset - 240 > g_slgState.mapData->height - 480) { g_slgScrollTargetY = h << 16; ok = 0; }
    else if (top < 0) { g_slgScrollTargetY = 0; ok = 0; }
    else g_slgScrollTargetY = p[1] - ((offset + 240) * 65536);
    int sy = g_slgState.scrollY << 16;
    g_slgScrollFromY = sy;
    g_slgScrollStepY = (g_slgScrollTargetY - sy) / 16;
    g_slgScrollBaseX = sx;
    g_slgScrollBaseY = sy;
    g_slgScrollStart = GetGameTime();
    g_slgScrollFrames = 16;
    return ok;
}

struct Point_00473500 { int x, y; };

/* Scrolls to centre p at speed scale (none if p is near the screen's centre already). */
void SlgScrollToward(int* p, int scale)
{
    int SlgMapPointToScreen(...), SlgRaiseByCellHeight(...), SlgAtan2(...), SlgVectorFromAngle(...);
    Point_00473500 q;
    SlgMapPointToScreen(&q, p);
    int xi = (short)(q.x >> 16), yi = (short)(q.y >> 16);
    q.x = xi;
    q.y = yi;
    if (xi > -200 && xi < 200 && yi > -50 && yi < 100) {
        g_slgScrollTargetX = 0; g_slgScrollFromX = 0; g_slgScrollTargetY = 0; g_slgScrollFromY = 0; g_slgScrollStepY = 0; g_slgScrollStepX = 0;
        return;
    }
    SlgRaiseByCellHeight(&q, p);
    short x = q.x >> 16, y = q.y >> 16;
    if ((int)x - 320 > g_slgState.mapData->width - 640) g_slgScrollTargetX = (g_slgState.mapData->width - 640) << 16;
    else if ((int)x - 320 < 0) g_slgScrollTargetX = 0;
    else g_slgScrollTargetX = q.x - 0x1400000;
    g_slgScrollFromX = g_slgState.scrollX << 16;
    g_slgScrollStepX = g_slgScrollTargetX - g_slgScrollFromX;
    if ((int)y - 240 > g_slgState.mapData->height - 480) g_slgScrollTargetY = (g_slgState.mapData->height - 480) << 16;
    else if ((int)y - 240 < 0) g_slgScrollTargetY = 0;
    else g_slgScrollTargetY = q.y - 0xf00000;
    g_slgScrollFromY = g_slgState.scrollY << 16;
    g_slgScrollStepY = g_slgScrollTargetY - g_slgScrollFromY;
    SlgVectorFromAngle((int*)&q, scale, SlgAtan2(g_slgScrollStepY, g_slgScrollStepX));
    int d;
    if (q.x | q.y) {
        int ay = abs(q.y);
        int ax = abs(q.x);
        int v, m;
        if (ax > ay) { v = abs(g_slgScrollStepX); m = ax; } else { v = abs(g_slgScrollStepY); m = ay; }
        d = v / m;
        if (v % m) ++d;
        g_slgScrollStepX /= d;
        g_slgScrollStepY /= d;
    } else d = *(volatile int*)&p;   /* (steering: the game's code leaves d what the parameter's slot holds) */
    g_slgScrollBaseX = g_slgScrollFromX;
    g_slgScrollBaseY = g_slgScrollFromY;
    g_slgScrollStart = GetGameTime();
    g_slgScrollFrames = d;
}

/* Whether a point (16.16) is on the map (2048 x 2048 without map data). */
int SlgIsOnMap(int* p)
{
    short x = p[0] >> 16, y = p[1] >> 16;
    if (x >= 0) {
        if (g_slgState.mapData) {
            if (x < g_slgState.mapData->width && y >= 0 && y < g_slgState.mapData->height) return 1;
        } else if (x < 2048 && y >= 0 && y < 2048) return 1;
    }
    return 0;
}

/* The cell under point b (SlgGetCellActor's, -1 off the map) if it isn't the cell a, which becomes it. */
short func_004739C0(short* a, int* b)
{
    int SlgSnapToCell(...);
    int SlgPixelToCell(...);
    int SlgGetCellActor(...);
    int result = -1;
    SlgCell& cell = *(SlgCell*)&b;   /* (the cell is written over the parameter's slot, as the game's code does) */
    SlgSnapToCell(&cell, (int)(short)(b[0] >> 16), (int)(short)(b[1] >> 16));
    SlgPixelToCell(&cell, cell.x, cell.y);
    if (cell.x != a[0] || cell.y != a[1]) {
        *(SlgCell*)a = cell;
        if (cell.x < 22 && cell.y < 88) result = SlgGetCellActor(&cell);
    }
    return result;
}

/* The same for (x, y), whatever the cell. */
short SlgGetActorAtPixel(int x, int y)
{
    int SlgSnapToCell(...);
    int SlgPixelToCell(...);
    int SlgGetCellActor(...);
    int result = -1;
    SlgCell& cell = *(SlgCell*)&y;   /* (y's slot, as the game's) */
    SlgSnapToCell(&cell, x >> 16, y >> 16);
    SlgPixelToCell(&cell, cell.x, cell.y);
    if (cell.x < 22 && cell.y < 88) result = SlgGetCellActor(&cell);
    return result;
}

/* A hit box: its centre (16.16) and half its size in pixels. */
struct SlgHitBox { int x, y; short halfW, halfH; };

/* Whether two hit boxes overlap. */
int SlgHitBoxesOverlap(SlgHitBox* a, SlgHitBox* b)
{
    if ((short)(abs(a->x - b->x) >> 16) >= a->halfW + b->halfW) return 0;
    return (short)(abs(a->y - b->y) >> 16) < a->halfH + b->halfH;
}

/* The vector of length scale (16.16) at angle (512 a turn). */
void SlgVectorFromAngle(int* out, int scale, unsigned short angle)
{
    int SlgSin(...);
    int SlgCos(...);
    int SlgFxMul(int, int);
    angle &= 511;
    int y = SlgSin(angle) << 2;
    int x = SlgCos(angle) << 2;
    out[0] = SlgFxMul(x, scale);
    out[1] = SlgFxMul(y, scale);
}

void SlgDamageGageTask(SlgTask* task);

/* Starts "SakuraSlgFunc::DamageGage" (g_slgDamageGageRunning while it runs). */
void SlgStartDamageGage()
{
    g_slgDamageGageRunning = SlgIsTaskAlive(SlgStartTask(GeneralManeger, SlgDamageGageTask, "SakuraSlgFunc::DamageGage")) != 0;
}

int SlgScrollStep(...), SlgScrollToActor(...);
int SlgShowDamageGauge(short, int, int, int);
int IsGaugeShown(short);

/* The damage gauges' task: for each damage member in turn, the screen scrolled to it (SlgScrollToActor) and its gauge
   shown (SlgShowDamageGauge) until it's done; then back to the attacker. data: SlgDamageGage. */
struct SlgDamageGage { short member, gauge; };
#define DAMAGE_GAGE(task) ((SlgDamageGage*)&(task)->field_10)   /* (shorts at +0x10 and +0x12: the task's own) */
void SlgDamageGageTask(SlgTask* task)
{
    switch (task->state) {
    case 0:
        if (!g_slgDamageCount) { SlgScrollToCell(&g_slgAttacker->x); task->state = 3; return; }
        DAMAGE_GAGE(task)->member = 0;
        SlgScrollToActor((int)g_slgDamageMembers[0]);
        ++task->state;
        break;
    case 1:
        if (SlgScrollStep(&g_slgState)) {
            if (g_slgDamageCount == 1) { DAMAGE_GAGE(task)->gauge = SlgShowDamageGauge((short)g_slgDamageMembers[0], -1, 2, 0); ++task->state; return; }
            DAMAGE_GAGE(task)->gauge = SlgShowDamageGauge((short)g_slgDamageMembers[DAMAGE_GAGE(task)->member], -1, 3, 0);
            ++task->state;
            return;
        }
        break;
    case 2:
        if (!IsGaugeShown(DAMAGE_GAGE(task)->gauge)) {
            ++DAMAGE_GAGE(task)->member;
            if (DAMAGE_GAGE(task)->member == (short)g_slgDamageCount) { SlgScrollToCell(&g_slgAttacker->x); ++task->state; return; }
            SlgScrollToActor((int)g_slgDamageMembers[DAMAGE_GAGE(task)->member]);
            task->state = 1;
            return;
        }
        break;
    default:
        if (SlgScrollStep(&g_slgState)) { g_slgDamageGageRunning = 0; g_slgDamageCount = 0; SlgEndTask(task); }
        break;
    }
}

/* Whether the damage gauges' task runs. */
int SlgIsDamageGageRunning(void) { return g_slgDamageGageRunning; }

/* 16.16 arithmetic (through doubles): a * b, b / a, the square root. */
int SlgFxMul(int a, int b) { return (int)((a * 1.52587890625e-05) * (b * 1.52587890625e-05) * 65536.0); }

#pragma intrinsic(abs)
int SlgFxDiv(int a, int b) { return (int)((b * 1.52587890625e-05) / (a * 1.52587890625e-05) * 65536.0); }

#pragma intrinsic(sqrt)
int SlgFxSqrt(int a) { return (int)(sqrt(a * 1.52587890625e-05) * 65536.0); }

/* Rotates a point (16.16, about 0.5, 0.5) by angle (512 a turn). */
void SlgRotatePoint(int* p, short angle)
{
    int SlgSin(...);
    int SlgCos(...);
    angle = (angle + 128) & 511;
    int y = SlgSin(angle) << 2;
    int x = SlgCos(angle) << 2;
    int a = SlgFxMul(p[1], x) + SlgFxMul(p[0], y);
    int b = 0x8000 - SlgFxMul(p[0], x) + SlgFxMul(p[1], y);
    p[1] = b;
    p[0] = a + 0x8000;
}

/* The value of the cell under a point (16.16), or fallback off the map. */
int SlgCellAt(int* p, int fallback)
{
    int SlgSnapToCell(...);
    int SlgPixelToCell(...);
    SlgCell& cell = *(SlgCell*)&p;   /* (the cell is written over the parameter's slot, as the game's code does) */
    SlgSnapToCell(&cell, (short)(p[0] >> 16), (short)(p[1] >> 16));
    SlgPixelToCell(&cell, cell.x, cell.y);
    if (cell.x < 22 && cell.y < 88) return g_slgState.mapCells[cell.y][cell.x];
    return fallback;
}

/* A point raised by the height of its cell (0x30 pixels a step). */
#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void SlgRaiseByCellHeight(int* out, int* p)
{
    unsigned cell = SlgCellAt(p, 0);
    out[0] = p[0];
    out[1] = p[1] + (cell & 0x1f) * -0x300000;
}
#pragma optimize("", on)

/* A map point (16.16) to the screen's (from its centre). */
void SlgMapToScreen(int* a, int* b)
{
    a[0] = b[0] - ((g_slgState.scrollX + 320) * 65536);
    a[1] = b[1] - ((g_slgState.scrollY + 216) * 65536);
}

/* Which way to turn from angle b to a (512 a turn): 1, -1, or 0 if they're the same. */
int SlgTurnDirection(short a, short b)
{
    if (a != b) {
        a -= b;
        a -= 0x100;
        a &= 0x1ff;
        if (a > 0x100) return 1;
        return -1;
    }
    return 0;
}

/* Hides an actor's anime (SlgHideAnime; type 43, WAKIJI_FACTORY in g_slgUnitTypeNames's names, its own way: WakijiFactoryHide). */
void SlgHideActor(SlgActor* actor)
{
    int WakijiFactoryHide(...);
    int SlgHideAnime(...);
    if (actor->unitType == '+') {
        WakijiFactoryHide(actor);
        return;
    }
    if (actor->anime != 0) SlgHideAnime(actor->anime->handle);
}

/* Shows it (SlgShowActorAnime; WAKIJI_FACTORY: WakijiFactoryShow). */
void SlgShowActor(SlgActor* actor)
{
    int WakijiFactoryShow(...);
    int SlgShowActorAnime(...);
    if (actor->unitType == '+') {
        WakijiFactoryShow(actor);
        return;
    }
    if (actor->anime != 0) SlgShowActorAnime(actor->anime);
}

/* Hides the damage members that are the map's objects (types 38 to 46: JOKIDAMA, DRUMCAN, BOX, JOKI_3RIN,
   FAKE_WAKIJI, WAKIJI_FACTORY, KOUMA_GEN, DENGEKI_BAKO, CAR2), flag 0x80 cleared. */
void SlgHideDamagedMapObjects()
{
    short i;
    for (i = 0; i < g_slgDamageCount; i++) {
        SlgActor* p = &g_slgState.actors[g_slgDamageMembers[i]];
        char c = p->unitType;
        if (c == 0x26 || c == 0x27 || c == 0x28 || c == 0x2a || c == 0x2b || c == 0x2c || c == 0x29 || c == 0x2e || c == 0x2d) {
            p->flags &= ~0x80;
            SlgHideActor(p);
        }
    }
}

/* Shows the first n damage members again (flag 0x80 set; SlgShowActor). */
void SlgShowDamageMembers(short n)
{
    if (n > 0) {
        signed char* p = g_slgDamageMembers;
        int i = n;
        do {
            int index = *p;
            g_slgState.actors[index].flags |= 0x80;
            SlgShowActor(&g_slgState.actors[index]);
            p++;
        } while (--i);
    }
}

/* Hides them (flag 0x80 cleared; SlgHideActor). */
void SlgHideDamageMembers(short n)
{
    if (n > 0) {
        signed char* p = g_slgDamageMembers;
        int i = n;
        do {
            int index = *p;
            g_slgState.actors[index].flags &= ~0x80;
            SlgHideActor(&g_slgState.actors[index]);
            p++;
        } while (--i);
    }
}

/* Hides every actor in play that isn't flagged 0x8000 (flag 0x80 cleared); SlgShowActors shows them again. */
void SlgHideActors()
{
    int i = 0;
    if (i < (unsigned short)SLG_ACTOR_COUNT32) {
        unsigned* p = &g_slgState.actors[0].flags;
        do {
            unsigned a = *p;
            if (a != 255 && !(a & 32768)) { *p = a & ~128; SlgHideActor((SlgActor*)(p - 11)); }
            ++i;
            p += 53;
        } while (i < (int)SLG_ACTOR_COUNT32);
    }
}

void SlgShowActors()
{
    int i = 0;
    if (i < (unsigned short)SLG_ACTOR_COUNT32) {
        unsigned* p = &g_slgState.actors[0].flags;
        do {
            unsigned a = *p;
            if (a != 255 && !(a & 32768)) { *p = a | 128; SlgShowActor((SlgActor*)(p - 11)); }
            ++i;
            p += 53;
        } while (i < (int)SLG_ACTOR_COUNT32);
    }
}

void SlgSkipNormalAttack(SlgActor* actor);
void SlgSkipSpecialAttack(SlgActor* actor);
/* Skips the rest of an attack (the button held): by its kind. */
void SlgSkipAttack(SlgActor* actor)
{
    switch (actor->unit.attackKind) {
    case 0: case 2: SlgSkipNormalAttack(actor); break;
    default: SlgSkipSpecialAttack(actor); break;
    }
}

void SlgSkipNormalAttack(SlgActor* actor)
{
    int SlgHitActorsInArea(...);
    int SlgSetActorState(...);
    SlgHitActorsInArea(actor);
    actor->unit.attackKind = 0;
    SlgSetActorState(actor, 7);
}

/* The same for a kind 1 attack: the screen faded back, the members shown again (SlgShowDamageMembers), the BGM back. */
void SlgSkipSpecialAttack(SlgActor* actor)
{
    int SlgFadeFromBlack(...);
    int func_0046BBA0(...);
    int SlgFadeBgmToFull(...);
    int SlgHitActorsInArea(...);
    int SlgSetActorState(...);
    SlgFadeFromBlack(18);
    SlgShowDamageMembers((short)g_slgDamageCount);
    func_0046BBA0();
    SlgFadeBgmToFull();
    SlgHitActorsInArea(actor);
    actor->unit.attackKind = 0;
    SlgSetActorState(actor, 7);
}
