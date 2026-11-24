/* 14 functions from 0x00481590 to 0x00482230: the damage gauges (one original object: its .data from 0x545AD4, its
   .bss from 0xAF890C): the life and kiai bars that show over a unit when it is hit or heals ("DGaugeTask:%2d", up
   to 16 at once), their number of digits flying in, and a message's wait (StartSlgMessage, WaitSlgMessage). */
#include "common.h"
#include <windows.h>
#include "string.h"
#include "slg.h"
#include "gamestate.h"
#include "macro.h"

/* What the caller gives a gauge (20 bytes, copied to the start of DamageGauge). */
struct GaugeSource {
    short hp;                       /* +0x00 the unit's values (SlgUnitData's) */
    short kiai;                     /* +0x02 */
    short maxHp;                    /* +0x04 */
    short maxKiai;                  /* +0x06 */
    int pos[2];                     /* +0x08 the unit's position on the map, 16.16 */
    short field_10;                 /* +0x10 (the caller's last parameter; unclear) */
    short kind;                     /* +0x12 2 or 3 (D_00545AD4, D_00545AD8) */
};
LAYOUT_CHECK(GaugeSource, sizeof(GaugeSource) == 20 && OFFSET_IS(GaugeSource, kind, 0x12));

/* What DrawGaugeBars draws of a gauge: its frame and its two bars. */
struct GaugeView {
    int scale;                      /* +0x00 16.16: grows to 1 as the gauge opens, shrinks as it closes */
    short offsetX;                  /* +0x04 (-0x50) */
    short offsetY;                  /* +0x06 slides as it opens and closes */
    short bar[2];                   /* +0x08 the life and kiai bars' lengths now (0-128; kiai -1: none) */
    short start[2];                 /* +0x0C their lengths before the change */
    short field_10;                 /* +0x10 (toggles when the kiai bar is none; unclear) */
    short field_12;                 /* +0x12 (8) */
    short blink;                    /* +0x14 the marker's offset, 0 to -3 */
    short field_16;                 /* +0x16 (2) */
};
LAYOUT_CHECK(GaugeView, sizeof(GaugeView) == 0x18 && OFFSET_IS(GaugeView, blink, 0x14));

struct Seg_00481A20 { short x, y; };
/* The change's number, up to 6 digits, each flying in from its own place. */
struct GaugeNumber {
    Seg_00481A20 seg[6];            /* +0x00 where each digit is */
    Seg_00481A20 src[6];            /* +0x18 where it started */
    signed char digit[6];           /* +0x30 its value (+12 for a negative number's), -1: none */
    signed char shade[6];           /* +0x36 how it is drawn, -1: not yet */
};
LAYOUT_CHECK(GaugeNumber, sizeof(GaugeNumber) == 0x3C && OFFSET_IS(GaugeNumber, shade, 0x36));

/* A damage gauge's task data (0x8C bytes). */
struct DamageGauge {
    short hp;                       /* +0x00 the GaugeSource; hp and kiai become the bars' final lengths */
    short kiai;                     /* +0x02 */
    short maxHp;                    /* +0x04 */
    short maxKiai;                  /* +0x06 */
    int pos[2];                     /* +0x08 */
    short field_10;                 /* +0x10 */
    short kind;                     /* +0x12 */
    GaugeView view;                 /* +0x14 */
    GaugeNumber number;             /* +0x2C */
    short hpDelta;                  /* +0x68 the life's change, then the life bar's speed per frame */
    short hpSteps;                  /* +0x6A then its frames */
    short kiaiDelta;                /* +0x6C the same for the kiai */
    short kiaiSteps;                /* +0x6E (first: 1 to show the kiai's change as the number) */
    short digits;                   /* +0x70 the number's digits left to fly in */
    short wait;                     /* +0x72 frames to wait (D_00545AD4, then D_00545AD8, by kind) */
    short pad_74;
    short digit;                    /* +0x76 the digit flying now */
    short frame;                    /* +0x78 */
    short slot;                     /* +0x7A its index in g_damageGauges */
    int frames;                     /* +0x7C a digit's frames to fly in (10) */
    int startX;                     /* +0x80 when the life bar started */
    int startY;                     /* +0x84 the kiai bar */
    int startDigit;                 /* +0x88 the digit */
};
LAYOUT_CHECK(DamageGauge, sizeof(DamageGauge) == 0x8C && OFFSET_IS(DamageGauge, view, 0x14) &&
             OFFSET_IS(DamageGauge, number, 0x2C) && OFFSET_IS(DamageGauge, startDigit, 0x88));

/* Its data, in the order the game has it. */
unsigned char D_00545AD4[4] = {60, 40, 30, 5};      /* the wait before the bars move, by kind */
unsigned char D_00545AD8[5] = {60, 40, 40, 30, 60}; /* the wait after, by kind */

int D_00AF890C = 0;                 /* when the last gauge started */
int D_00AF8910[2] = {0};  /* (nothing refers to it by its address) */
DamageGauge* g_damageGauges[16] = {0};  /* the gauges shown (their task data), by slot */
int D_00AF8958 = 0;       /* (nothing refers to it by its address) */
int D_00AF895C = 0;                 /* WaitSlgMessage's step */
int D_00AF8960 = 0;       /* (nothing refers to it by its address) */
int D_00AF8964 = 0;
int D_00AF8968[2] = {0};  /* (nothing refers to it by its address) */

void DamageGaugeDelayTask(SlgTask*);
/* Start a gauge in a free slot ("DGaugeTask:%2d"): the unit's values, the life's change, the kiai's, c (unclear)
   and whether the number shows the kiai's change. Its slot, or -1. */
short StartDamageGauge(void* src, unsigned short hpDelta, short kiaiDelta, short c, short showKiai) {
    int SlgStartDataTask(...); int SetUpDamageGauge(...);
    char name[256];
    short i = 0;
    for (i = 0; i < 16; i++) {
        if (!g_damageGauges[i]) break;
    }
    if (i == 16) return -1;
    wsprintfA(name, "DGaugeTask:%2d", (int)i);
    SlgTask* task = (SlgTask*)SlgStartDataTask(DamageGaugeDelayTask, 0x8c, name);
    if (!task) return -1;
    DamageGauge* g = (DamageGauge*)task->data[0];
    g_damageGauges[i] = g;
    memcpy(g, src, 20);
    g->hpDelta = hpDelta;
    g->hpSteps = c;
    g->slot = i;
    g->kiaiDelta = (short)kiaiDelta;
    g->kiaiSteps = (short)showKiai;
    SetUpDamageGauge(g);
    D_00AF890C = task->now;
    return i;
}

/* Set a gauge up: clamp the values, make the bars' lengths and speeds (faster with the fast button) and the
   number's digits. */
void SetUpDamageGauge(DamageGauge* g) {
    int GaugeLength(int, int); short MakeGaugeNumber(GaugeNumber*, short); int IsButtonHeld(int);
    short v;
    short len;
    int max;
    short kiaiMax;
    int kiaiTo;
    int hpTo;
    v = g->kiaiSteps;
    g->wait = (unsigned short)(unsigned char)D_00545AD4[g->kind];
    g->frames = 10;
    if (v == 0) {
        g->digits = g->hpDelta;
    } else {
        g->digits = g->kiaiDelta;
    }
    v = MakeGaugeNumber(&g->number, g->digits);
    g->digits = v;
    if (v == 0) {
        g->digits = 1;
    }
    hpTo = (int)g->hp + (int)g->hpDelta;
    if (g->maxHp < 1) {
        g->maxHp = 1;
    }
    if (g->hp < 0) {
        g->hp = 0;
    }
    if (hpTo < 0) {
        hpTo = 0;
    }
    v = g->maxHp;
    if (g->hp > v) {
        g->hp = v;
    }
    max = (int)v;
    if (hpTo > max) {
        hpTo = max;
    }
    v = GaugeLength(hpTo, max);
    hpTo = hpTo - g->hp;
    g->hpDelta = (short)hpTo;
    len = GaugeLength((int)g->hp, (int)g->maxHp);
    g->view.bar[0] = len;
    g->view.start[0] = len;
    g->hp = v;
    kiaiTo = (int)g->kiai + (int)g->kiaiDelta;
    if (g->maxKiai < 1) {
        g->maxKiai = 1;
    }
    if (g->maxKiai < 1) g->maxKiai = 1;
    if (g->kiai < 0) {
        g->kiai = 0;
    }
    if (kiaiTo < 0) {
        kiaiTo = 0;
    }
    v = g->maxKiai;
    if (g->kiai > v) {
        g->kiai = v;
    }
    kiaiMax = (int)v;
    kiaiTo = kiaiTo > kiaiMax ? kiaiMax : kiaiTo;
    if (kiaiTo >= kiaiMax) {
        v = -1;
    } else {
        v = GaugeLength(kiaiTo, kiaiMax);
    }
    len = g->kiai;
    kiaiTo = kiaiTo - len;
    g->kiaiDelta = (short)kiaiTo;
    if (len >= g->maxKiai) g->view.bar[1] = -1;
    else g->view.bar[1] = GaugeLength((int)len, (int)g->maxKiai);
    g->kiai = v;
    g->view.start[1] = g->view.bar[1];
    g->view.field_12 = 8;
    g->view.field_16 = 2;
    g->view.blink = 0;
    g->view.offsetY = 0;
    g->view.field_10 = 0;
    g->view.scale = 0;
    g->view.offsetX = -0x50;
    int delta = hpTo;
    if (hpTo < 0) hpTo = -hpTo;
    v = GaugeLength(hpTo, (int)g->maxHp);
    max = (int)v;
    if (g->kind == 2) {
        g->hpDelta = 2;
        max = max / 2;
    } else {
        g->hpDelta = 4;
        max = max / 4;
    }
    int fast = IsButtonHeld(2);
    if (fast != 0) {
        g->hpDelta *= 4;
        max = max / 4;
        g->wait = g->wait / 4;
        g->frames = g->frames / 4;
    }
    if (max == 0) {
        max = 1;
        g->hpDelta = 0;
    }
    if (delta < 0) {
        g->hpDelta = -g->hpDelta;
    }
    g->hpSteps = (short)max;
    if (kiaiTo != 0) {
        int deltaKiai = kiaiTo;
        if (kiaiTo < 0) kiaiTo = -kiaiTo;
        v = GaugeLength(kiaiTo, (int)g->maxKiai);
        hpTo = (int)v;
        if (g->kind == 3) {
            g->kiaiDelta = 8;
            hpTo = hpTo / 8;
        } else {
            g->kiaiDelta = 4;
            hpTo = hpTo / 4;
        }
        if (hpTo == 0) {
            g->kiaiDelta = 0;
            hpTo = 1;
        }
        if (deltaKiai < 0) {
            g->kiaiDelta = -g->kiaiDelta;
        }
        g->kiaiSteps = (short)hpTo;
    } else g->kiaiSteps = (short)kiaiTo;
}

/* A value's bar length: 128 for the maximum (16.16, rounded). */
int GaugeLength(int value, int max) {
    return ((value << 0x10) / max + 0x100) * 0x80 >> 0x10;
}

/* Make the number's digits (a negative number's with the other font, +12) at their starting places; the count of
   its digits. */
short MakeGaugeNumber(GaugeNumber* number, short n) {
    int sign;
    if (n < 0) {
        sign = 12;
        n = -n;
    } else sign = 0;
    int divisor = 100000, v = n;
    short result = 0, digit = 6;
    signed char* out = number->digit;
    do {
        *out = (char)(v / divisor);
        if (*out) {
            if (result == 0) result = digit;
        } else if (result == 0 && digit != 1) *out = -1;
        if (*out >= 0) *out += sign;
        v %= divisor;
        --digit;
        ++out;
        divisor /= 10;
    } while (digit > 0);
    int i = 0;
    Seg_00481A20* q = number->seg;
    do {
        number->shade[i] = -1;
        q->x = -128;
        q->y = -64;
        q[6] = *q;  /* (src[i]) */
        ++i;
        ++q;
    } while (i < 6);
    return result;
}

/* A gauge's first step: wait until the frames reach its field_10, then run DamageGaugeTask. */
void DamageGaugeDelayTask(SlgTask* task) {
    void DamageGaugeTask(SlgTask*);
    if (((DamageGauge*)task->data[0])->field_10 <= task->frames) {
        task->proc = DamageGaugeTask;
        DamageGaugeTask(task);
    }
}

/* A gauge's task: open, wait, move the bars and fly the digits in, wait, close; drawn every frame. */
void DamageGaugeTask(SlgTask* task) {
    int SlgMapPointToScreen(int*, int*), IsButtonHeld(int), SlgEndTask(...);
    void DrawGaugeNumber(GaugeNumber*, short*); void DrawGaugeBars(GaugeView*, short*);
    SlgTask* w = task;
    DamageGauge* g = (DamageGauge*)w->data[0];
    int v[2];
    short pos[2], off[2];
    int t;
    SlgMapPointToScreen(v, g->pos);
    pos[1] = (v[1] >> 16) + 0xf0;
    pos[0] = (v[0] >> 16) + 0x140;
    *(int*)off = *(int*)pos;
    pos[1] -= 0x60;
    off[0] -= 0x50;
    off[1] -= 0x20;
    switch (w->state) {
    case 0:
        g->view.offsetY = w->frames * -4;
        g->view.scale = w->frames << 13;
        if (g->view.scale >= 0x10000) {
            g->view.offsetY = -0x20;
            g->view.scale = 0x10000;
            w->startTime = w->now;
            ++w->state;
        }
        break;
    case 1:
        if (g->wait <= w->frames) {
            g->digit = 5;
            g->frame = g->frames;
            g->wait = D_00545AD8[g->kind];
            g->startX = g->startY = g->startDigit = w->now;
            ++w->state;
            if (IsButtonHeld(2)) g->wait /= 4;
        }
        break;
    case 2:
        if (g->hpSteps <= 0 && g->kiaiSteps <= 0 && g->digits <= 0) {
            if (w->frames >= g->wait) {
                ++w->state;
                w->startTime = w->now;
            }
            break;
        }
        if (g->hpSteps > 0) {
            t = (w->now < g->startX ? w->now - g->startX : w->now - g->startX) * 60 / 1000;
            g->view.bar[0] = g->hpDelta * t + g->view.start[0];
            if (g->hpSteps <= t) {
                g->hpSteps = 0;
                g->view.bar[0] = g->hp;
            }
        }
        if (g->kiaiSteps > 0) {
            t = (w->now < g->startY ? w->now - g->startY : w->now - g->startY) * 60 / 1000;
            g->view.bar[1] = g->kiaiDelta * t + g->view.start[1];
            if (g->kiaiSteps <= t) {
                g->kiaiSteps = 0;
                g->view.bar[1] = g->kiai;
            }
        }
        if (g->digits > 0) {
            t = (w->now < g->startDigit ? w->now - g->startDigit : w->now - g->startDigit) * 60 / 1000;
            if (t == 0) t = 1;
            g->frame = t;
            if (t >= g->frames) {
                g->number.seg[g->digit].x = g->digit << 4;
                g->number.seg[g->digit].y = 0;
                g->number.shade[g->digit] = 0x10;
                --g->digits;
                --g->digit;
                g->frame = g->frames;
                g->startDigit = w->now;
            } else {
                short d = g->digit;
                short target = d << 4;
                g->number.shade[d] = (char)g->frame * 3 + 0x10;
                g->number.seg[g->digit] = g->number.src[g->digit];
                for (int i = 0; i < t; i++) {
                    g->number.seg[g->digit].x = (target - g->number.seg[g->digit].x) / (i + 1) + g->number.seg[g->digit].x;
                    g->number.seg[g->digit].y = g->number.seg[g->digit].y - g->number.seg[g->digit].y / (i + 1);
                }
            }
        }
        w->startTime = w->now;
        break;
    case 3:
        g->view.offsetY = ((short)w->frames - 8) * 4;
        g->view.scale = (8 - w->frames) << 13;
        if (g->view.scale <= 0) {
            g_damageGauges[g->slot] = 0;
            SlgEndTask(w);
            return;
        }
        break;
    default:
        return;
    }
    DrawGaugeBars(&g->view, pos);
    DrawGaugeNumber(&g->number, off);
}

/* Draw the number's digits that are shown, at off. */
void DrawGaugeNumber(GaugeNumber* number, short* off) {
    int SlgDrawSystemSpriteSized(...);
    char shade, digit;
    int i = 0;
    Seg_00481A20* seg = number->seg;
    do {
        shade = number->shade[i];
        if (shade >= 0 && (digit = number->digit[i]) >= 0)
            SlgDrawSystemSpriteSized(8, (int)digit, (int)seg->x + (int)off[0], (int)seg->y + (int)off[1], shade - 1, shade * 2 - 1);
        ++i;
        ++seg;
    } while (i < 6);
}

/* Draw a gauge at pos: its frame (scaled), the blinking marker and the two bars (the kiai's, -1, as the other
   sprite, blinking). */
void DrawGaugeBars(GaugeView* view, short* pos) {
    int GetGameTime(); int SlgDrawSystemSpriteSized(...); int SlgDrawWindowSprite(...);
    int t = GetGameTime();
    int time = t >= D_00AF890C ? t - D_00AF890C : t - D_00AF890C;
    time = time * 60 / 1000;
    short x = view->offsetX + pos[0], y = view->offsetY + pos[1];
    short n = ((view->scale + 0x400) * 32) >> 16;
    if (n) --n;
    SlgDrawSystemSpriteSized(9, 2, (int)x, (int)y, 159, (int)n);
    view->blink = -(time / 8 % 4);
    SlgDrawWindowSprite(9, 3, pos[0] - 16, pos[1] + view->blink);
    if (view->bar[0]) {
        short h = ((view->scale + 0x800) * 16) >> 16;
        if (h <= 1) return;
        SlgDrawSystemSpriteSized(5, 0, x + 16, (int)y, view->bar[0] - 1, (int)(short)(h - 1));
    }
    short height = ((view->scale + 0x800) * 16) >> 16;
    if (height > 1) {
        short h = ((view->scale + 0x800) * 16) >> 16;
        --height;
        short v = view->bar[1];
        if (v < 0) {
            view->field_10 = ((char)view->field_10 - 1) & 1;
            SlgDrawSystemSpriteSized(9, (int)view->field_10, x + 16, h + y, 127, (int)height);
            return;
        }
        if (v) SlgDrawSystemSpriteSized(6, 0, x + 16, h + y, v - 1, (int)height);
    }
}

/* Show an actor's gauge for a life change n (its kind 2) with the change of its unit.healHp (the hp a heal gives back). */
#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void ShowActorLifeGauge(SlgActor* actor, short n) {
    short StartDamageGauge(void*, unsigned short, short, short, short);
    GaugeSource data;
    data.hp = actor->unit.hp;
    data.maxHp = actor->unit.maxHp;
    data.kiai = actor->unit.kiai;
    data.maxKiai = actor->unit.maxKiai;
    data.pos[0] = actor->x;
    data.pos[1] = actor->y;
    data.kind = 2;
    data.field_10 = n;
    StartDamageGauge(&data, actor->unit.healHp, 0, 0, 0);
}
#pragma optimize("", on)

/* Show an actor's gauge for a kiai gain by its trust (SlgGetTrustLevel, SlgTrustKiai), the number showing it. */
#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void ShowActorKiaiGauge(SlgActor* actor, short n) {
    int SlgGetTrustLevel(...); int SlgTrustKiai(...); int StartDamageGauge(...);
    GaugeSource data;
    data.kind = 2;
    data.hp = actor->unit.hp;
    data.maxHp = actor->unit.maxHp;
    data.kiai = actor->unit.kiai;
    data.maxKiai = actor->unit.maxKiai;
    data.pos[0] = actor->x;
    data.pos[1] = actor->y;
    data.field_10 = n;
    int x = SlgGetTrustLevel(actor);
    x = SlgTrustKiai(x);
    StartDamageGauge(&data, 0, x, 0, 1);
}
#pragma optimize("", on)

/* 1 while the gauge in a slot is shown. */
int IsGaugeShown(short slot) {
    if (slot < 0) return 0;
    return g_damageGauges[slot] != 0;
}

/* 1 if the gauge in a slot is shown, at a point SlgScrollToCell accepts, and SlgScrollStep says 0 (unclear). */
int func_00482080(short slot) {
    int SlgScrollToCell(...); int SlgScrollStep(...);
    if (slot >= 0 && g_damageGauges[slot]) {
        if (SlgScrollToCell(g_damageGauges[slot]->pos)) return SlgScrollStep(&g_slgState) == 0;
    }
    return 0;
}

/* Start a message by its number (MacroFindMessage finds it: "MessageData not Found!"), with its voice unless the
   options turn the voices off (SystemData.voiceOff); WaitSlgMessage then waits for it. */
void StartSlgMessage(int a, int b, int c, unsigned short id) {
    int PrintMessage(...); int SlgPlayVoice(...); int DebugTrace2(...);
    MacroMessage message;
    if (MacroFindMessage(&message, id)) {
        PrintMessage(message.text, message.name);
        if (message.voice != -1) {
            if (!GetSystemData()->voiceOff) SlgPlayVoice(message.voice);
        }
        D_00AF895C = 0;
        D_00AF8964 = 0;
        return;
    }
    DebugTrace2("MessageData not Found!:0x%x %d\n", id, id);
}

/* Wait for the message: 1 once it has been shown and closed by OK, cancel or the fast button (or skipped). */
int WaitSlgMessage() {
    int ShowWaitIcon(...); int IsButtonHeld(...); int IsButtonPressed(...); int IsVoicePlaying(...);
    int VoiceStop(...); int SlgPlaySe(...);
    int HideWaitIcon(...); int IsMessageTextDone(...);
    int result = 0;
    switch (D_00AF895C) {
    case 1:
        ShowWaitIcon();
        if (((IsButtonHeld(2) || IsButtonPressed(1)) && IsVoicePlaying()) || GetSystemData()->field_68 == 1 ||
            GetGameState()->forceSkip == 1)
            VoiceStop();
        if ((IsButtonPressed(0) || IsButtonPressed(1) || IsButtonHeld(2) || GetGameState()->forceSkip == 1) &&
            !IsVoicePlaying()) {
            SlgPlaySe(15);
            HideWaitIcon();
            VoiceStop();
            ++D_00AF895C;
        }
        break;
    case 0:
        if (IsMessageTextDone()) {
            if (D_00AF8964 == 1) result = 1;
            else ++D_00AF895C;
        }
        break;
    default: result = 1;
    }
    return result;
}
